#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"

#include "mts.h"        // for mts_get_tick_count

#include "enemy/enemy.h"
#include "bullet/blast.h"       // for AN_Blast_Mini
#include "okajima/spark.h"      // for NewSpark
#include "takabe/spark2.h"      // for NewSpark2

/* in command.c */
extern TOPCOMMAND_STRUCT TOPCOMMAND;
extern int               COM_VibTime;

extern void AN_CameraSmoke( SVECTOR *pos );

/*---------------------------------------------------------------------------*/

#define ARM_DATA        GV_StrCode( "cam_arm" )
#define LED_TEXTURE     GV_StrCode( "camera_l" )

#define BODY_FLAG       ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                        | DG_FLAG_GBOUND | DG_FLAG_AMBIENT | DG_FLAG_IRTEXTURE )

#define ARM_FLAG        ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                        | DG_FLAG_GBOUND | DG_FLAG_ONEPIECE \
                        | DG_FLAG_AMBIENT | DG_FLAG_IRTEXTURE )

#undef TARGET_FLAG
#define TARGET_FLAG     ( TARGET_POWER | TARGET_SEEK )

#define SEGMENT_ATR     ( HZD_SEG_NO_NAVIGATE )

#define MAX_TURN_X      768
#define MAX_TURN_Y      1024

#define LENS_DX         0
#define LENS_DY         175
#define LENS_DZ         600

typedef struct _Work {
    GV_ACT          actor;
    CONTROL         control;
    OBJECT_NO_ROTS  body;
    OBJECT_NO_ROTS  arm;
    SVECTOR         arm_pos;
    SVECTOR         arm_rot;
    MATRIX          arm_light[ 2 ];
    SVECTOR         rot[ 2 ];
    MATRIX          light[ 2 ];
    SVECTOR         vertices[ 2 ];
    DG_PRIM         *led_prim;
    DG_TEX          *led_tex;
    short           field_19C;
    short           field_19E;
    SVECTOR         field_1A0;
    SVECTOR         field_1A8;
    int             field_1B0;
    int             field_1B4;
    SVECTOR         lens_shift;
    SVECTOR         center_rot;
    int             field_1C8;
    TARGET          *target;
    SVECTOR         field_1D0;
    int             field_1D8;
    int             player_seen;
    int             think1;
    int             field_1E4;
    int             state;
    unsigned int    time;
    int             damage_time;
    short           field_1F4;
    short           field_1F6;
    int             field_1F8;
    SVECTOR         smoke_speed[ 8 ];
    SVECTOR         smoke_pos[ 8 ];
    unsigned short  mode;
    unsigned short  length;
    unsigned short  width;
    unsigned short  max_turn;
    short           field_284;
    unsigned short  field_286;
    short           field_288;
    short           field_28A;
    int             field_28C;
} Work;

/*---------------------------------------------------------------------------*/

static RECT Rect = {120, 120, 240, 240};
static SVECTOR Size = {300, 300, 300, 0};

/*---------------------------------------------------------------------------*/

static void ShadePacks( DG_PRIM *prim, DG_TEX *tex, int r, int g, int b )
{
    POLY_FT4 *poly;

    poly = prim->packs[0];
    setRGB0( poly, r, g, b );

    poly = prim->packs[1];
    setRGB0( poly, r, g, b );
}

static int GetSvecs( char *opt, SVECTOR *data )
{
    int i;
    char *str;

    for ( i = 0; (str = GCL_NextStr()); data++, i++ ){
        GCL_StrToSV( str, (short *)data );
    }
    return i;
}

static void GetDir( SVECTOR *from, SVECTOR *to, SVECTOR *dir )
{
    SVECTOR diff;
    int     vy;

    GV_SubVec3( to, from, &diff );
    dir->vy = ratan2( diff.vx, diff.vz ) & 4095;

    vy = diff.vy;
    diff.vy = 0;

    dir->vx = ( ratan2( GV_VecLen3( &diff ), vy ) & 4095 ) - 1024;
    if ( dir->vx < 0 ) dir->vx += 4096;
}

static int CheckVisible( Work *work )
{
    SVECTOR dir;
    CONTROL *ctrl;
    int dx, dy;

    if ( GM_Item == IT_Stealth ){
        work->player_seen = FALSE;
        return 0;
    }

    ctrl = &work->control;
    if ( !( ctrl->map->index & GM_PlayerMap ) ){
        work->player_seen = FALSE;
        return 0;
    }

    GetDir( &ctrl->mov, &GM_PlayerPosition, &dir );
    dx = GV_DiffDirAbs( dir.vy, ctrl->rot.vy );
    dy = GV_DiffDirAbs( dir.vx, ctrl->rot.vx );

    if ( work->width < dy || work->width < dx ||
        GV_DiffVec3( &ctrl->mov, &GM_PlayerPosition ) > work->length )
    {
        work->player_seen = FALSE;
        return 0;
    }
    if ( work->field_1C8 != 0 ){
        if ( HZD_OnlineHazardCheck( ctrl->map->hzd, &ctrl->mov,
                &GM_PlayerPosition, HZD_CHK_ALL, SEGMENT_ATR ) != 0 ){
            work->player_seen = FALSE;
            return 0;
        }
    }
    if ( TOPCOMMAND.mode != 1 ){
        if ( GM_PlayerStatus & PLAYER_CB_BOX ){
            if ( !work->player_seen ){
                work->field_1D0 = GM_PlayerPosition;
                work->field_1D8 = GM_WhereList[0]->rot.vy;
                work->player_seen = TRUE;
                return 0;
            }
            if ( GV_DiffVec3( &work->field_1D0, &GM_PlayerPosition ) < 50 ){
                if ( work->field_1D8 == GM_WhereList[0]->rot.vy ){
                    work->player_seen = TRUE;
                    return 0;
                }
            }
        }
    }
    work->player_seen = TRUE;
    return 1;
}

static void ClampTurn( SVECTOR *start, SVECTOR *turn, int step )
{
    int diff;

    if ( step < 8 ){
        turn->vx = start->vx;
    }
    else if ( turn->vx > MAX_TURN_X ){
        turn->vx = MAX_TURN_X;
    }

    diff = GV_DiffDirS( start->vy, turn->vy );
    if ( step < diff ){
        turn->vy = (start->vy + step) & 4095;
    }
    else if ( diff < -step ){
        turn->vy = (start->vy - step) & 4095;
    }
}

static void FollowPlayer( Work *work )
{
    GetDir( &work->control.mov, &GM_PlayerPosition, &work->control.turn );
    ClampTurn( &work->center_rot, &work->control.turn, work->max_turn );
}

static void FollowPlayerQuick( Work *work )
{
    GetDir( &work->control.mov, &GM_PlayerPosition, &work->control.turn );
    ClampTurn( &work->center_rot, &work->control.turn, work->max_turn );
    work->control.rot = work->control.turn;
}

static int ActAlert( Work *work )
{
    int time;

    time = work->time;

    if ( time == 0 ){
        GM_SeSet( &work->control.mov, SE_CAMERA_LENS );
        ShadePacks( work->led_prim, work->led_tex, 255, 0, 0 );
    }

    FollowPlayer( work );

    if ( time == 15 ){
        COM_CallBikkuriSe( &work->control.mov, 0x20 );
        AN_HeadMark( &work->body.objs[1].world, 0 );
        COM_VibTime = 10;
        FollowPlayerQuick( work );
    }

    if ( time == 35 ){
        ENE_SetTopCommAL( 255 );
        ENE_SetGopointLast();
        return 1;
    }

    work->time++;
    return 0;
}

static void s01a_camera_800D522C( Work *work )
{
    if ( mts_get_tick_count() - work->field_286 >= 13 ){
        if ( work->field_28A != 0 ){
            GM_SeSet( &work->control.mov, SE_CAMERA_SCAN );
        }
        work->field_286 = mts_get_tick_count();
    }
}

static int TurnRight( Work *work )
{
    SVECTOR *turn;

    if ( work->time > 60 ){
        if ( !( work->time & 3 ) ){
            s01a_camera_800D522C( work );
        }
        if ( work->max_turn >= 8 ){
            turn = &work->control.turn;
            turn->vy = ( turn->vy + 8 ) & 4095;
            if ( GV_DiffDirAbs( work->center_rot.vy, turn->vy ) >= work->max_turn ) return 1;
        } else {
            return 0;
        }
    }
    work->time++;
    return 0;
}

static int TurnLeft( Work *work )
{
    SVECTOR *turn;

    if ( work->time > 60 ){
        if ( !( work->time & 3 ) ){
            s01a_camera_800D522C( work );
        }
        if ( work->max_turn >= 8 ){
            turn = &work->control.turn;
            turn->vy = ( turn->vy - 8 ) & 4095;
            if ( GV_DiffDirAbs( work->center_rot.vy, turn->vy ) >= work->max_turn ) return 1;
        } else {
            return 0;
        }
    }
    work->time++;
    return 0;
}

static void TurnFrantic( Work *work )
{
    CONTROL *ctrl;
    SVECTOR *turn;
    int      dx, dy;
    int      vy;

    ctrl = &work->control;
    if ( ( work->time % 64 ) == 0 )
    {
        work->time += GV_RandU( 16 );
        work->control.interp = 48;

        turn = &work->control.turn;
        vy = work->center_rot.vy - ( 1024 - GV_RandU( 2048 ) );
        turn->vy = vy & 4095;
        turn->vx = GV_RandU( MAX_TURN_X );
        ClampTurn( &work->center_rot, turn, work->max_turn );
        work->field_1F4 = ctrl->rot.vx;
        work->field_1F6 = ctrl->rot.vy;
    }

    dx = GV_DiffDirAbs( work->field_1F4, ctrl->rot.vx );
    dy = GV_DiffDirAbs( work->field_1F6, ctrl->rot.vy );
    if ( ( dx > 16 || dy > 16 ) && work->field_28A != 0 ){
        GM_SeSet( &ctrl->mov, SE_CAMERA_SCAN );
    }

    work->field_1F4 = ctrl->rot.vx;
    work->field_1F6 = ctrl->rot.vy;
    work->time++;
}

// Same as TurnFrantic, but because it's jammed.
static void TurnRandom( Work *work )
{
    CONTROL *ctrl;
    SVECTOR *turn;
    int      dx, dy;
    int      vy;

    ctrl = &work->control;
    if ( ( work->time % 64 ) == 0 )
    {
        work->time += GV_RandU(16);
        work->control.interp = 48;

        turn = &work->control.turn;
        vy = work->center_rot.vy - ( 1024 - GV_RandU( 2048 ) );
        turn->vy = vy & 4095;
        turn->vx = GV_RandU( MAX_TURN_X );
        ClampTurn( &work->center_rot, turn, work->max_turn );
        work->field_1F4 = ctrl->rot.vx;
        work->field_1F6 = ctrl->rot.vy;
    }

    dx = GV_DiffDirAbs( work->field_1F4, ctrl->rot.vx );
    dy = GV_DiffDirAbs( work->field_1F6, ctrl->rot.vy );
    if ( ( dx > 16 || dy > 16 ) && work->field_28A != 0 ){
        GM_SeSet( &ctrl->mov, SE_CAMERA_JAMMED );
    }

    work->field_1F4 = ctrl->rot.vx;
    work->field_1F6 = ctrl->rot.vy;
    work->time++;
}

static int TurnCenter( Work *work )
{
    CONTROL *ctrl;
    SVECTOR *turn;
    SVECTOR *center;
    int      dir, dx, dy;

    center = &work->center_rot;
    turn = &work->control.turn;
    ctrl = &work->control;

    dir = GV_DiffDirS( center->vy, turn->vy );
    if ( dir < -10 ){
        turn->vy += 8;
    } else if ( dir < 10 ){
        turn->vy = center->vy;
    } else {
        turn->vy -= 8;
    }
    turn->vy &= 4095;

    dir = GV_DiffDirS( center->vx, turn->vx );
    if ( dir < -10 ){
        turn->vx += 8;
    } else if ( dir < 10 ){
        turn->vx = center->vx;
    } else {
        turn->vx -= 8;
    }
    turn->vx &= 4095;

    if ( turn->vx == center->vx && turn->vy == center->vy && work->time > 96 ){
        return 1;
    }

    dx = GV_DiffDirAbs( work->field_1F4, ctrl->rot.vx );
    dy = GV_DiffDirAbs( work->field_1F6, ctrl->rot.vy );
    if ( ( dx > 16 || dy > 16 ) && work->field_28A != 0 ){
        GM_SeSet( &work->control.mov, SE_CAMERA_SCAN );
    }

    work->field_1F4 = ctrl->rot.vx;
    work->field_1F6 = ctrl->rot.vy;
    work->time++;
    return 0;
}

static void Phase0( Work *work )
{
    switch ( work->state ){
    case 1:
        if ( TurnRight( work ) ){
            work->state = 2;
            work->time = 0;
        }
        if ( CheckVisible( work ) ){
            work->state = 5;
            work->time = 0;
        }
        break;
    case 2:
        if ( TurnLeft( work ) ){
            work->state = 1;
            work->time = 0;
        }
        if ( CheckVisible( work ) ){
            work->state = 5;
            work->time = 0;
        }
        break;
    case 3:
        work->state = 1;
        work->time = 0;
        break;
    case 5:
        if ( ActAlert( work ) ){
            work->think1 = 1;
            work->state = 4;
            work->time = 0;
            return;
        }
        break;
    case 7:
        if ( TurnCenter( work ) ){
            if ( work->mode == 2 ){
                work->state = 3;
            } else {
                work->state = 1;
            }
            work->time = 0;
            ShadePacks( work->led_prim, work->led_tex, 0, 255, 0 );
        }
        break;
    }

    if ( TOPCOMMAND.mode == 1 ){
        work->think1 = TOPCOMMAND.mode;
        work->state = 0;
        work->time = 0;
        ShadePacks( work->led_prim, work->led_tex, 255, 0, 0 );
    }
    if ( GM_GameStatus & STATE_CHAFF ){
        work->think1 = 3;
        work->state = 6;
        work->time = 0;
        ShadePacks( work->led_prim, work->led_tex, 255, 255, 0 );
    }
}

static void Phase1( Work *work )
{
    switch ( work->state ){
    case 4:
        FollowPlayer( work );
        ENE_SetTopCommAL( 255 );
        ENE_SetGopointLast();
        if ( !CheckVisible( work ) ) work->state = 0;
        break;
    case 0:
        if ( CheckVisible( work ) ) work->state = 4;
        break;
    }

    if ( TOPCOMMAND.mode != 1 ){
        work->think1 = 2;
        work->state = 6;
        work->time = 0;
        ShadePacks( work->led_prim, work->led_tex, 255, 255, 0 );
    }
    if ( GM_GameStatus & STATE_CHAFF ){
        work->think1 = 3;
        work->state = 6;
        work->time = 0;
        ShadePacks( work->led_prim, work->led_tex, 255, 255, 0 );
    }
}

static void Phase2( Work *work )
{
    if ( work->state == 6 ){
        TurnFrantic( work );
        if ( TOPCOMMAND.mode == 0 ){
            work->think1 = 0;
            work->state = 7;
            work->time = 0;
        }
    }

    if ( CheckVisible( work ) ){
        ENE_SetTopCommAL( 255 );
        ENE_SetGopointLast();
        COM_VibTime = 10;
        COM_CallBikkuriSe( &work->control.mov, 0x20 );
        AN_HeadMark( &work->body.objs[1].world, 0 );
        FollowPlayerQuick( work );
        work->think1 = 1;
        work->state = 4;
        work->time = 0;
        ShadePacks( work->led_prim, work->led_tex, 255, 0, 0 );
    } else if ( TOPCOMMAND.mode == 1 ){
        work->think1 = TOPCOMMAND.mode;
        work->state = 0;
        work->time = 0;
        ShadePacks( work->led_prim, work->led_tex, 255, 0, 0 );
    }

    if ( GM_GameStatus & STATE_CHAFF ){
        work->think1 = 3;
        work->state = 6;
        work->time = 0;
        ShadePacks( work->led_prim, work->led_tex, 255, 255, 0 );
    }
}

static void Phase3( Work *work )
{
    int state;

    state = work->state;
    if ( state == 6 ){
        if ( GM_GameStatus & STATE_CHAFF ){
            TurnRandom( work );
            return;
        }
        switch ( TOPCOMMAND.mode ){
        case 0:
            work->think1 = 0;
            work->state = 7;
            work->time = 0;
            break;
        case 1:
            work->think1 = TOPCOMMAND.mode;
            work->state = 0;
            work->time = 0;
            ShadePacks( work->led_prim, work->led_tex, 255, 0, 0 );
            break;
        case 2:
            work->think1 = TOPCOMMAND.mode;
            work->state = state;
            work->time = 0;
            ShadePacks( work->led_prim, work->led_tex, 255, 255, 0 );
            break;
        }
    }
}

static void Think( Work *work )
{
    switch ( work->think1 ){
    case 0:
        Phase0( work );
        break;
    case 1:
        Phase1( work );
        break;
    case 2:
        Phase2( work );
        break;
    case 3:
        Phase3( work );
        break;
    }
}

static void s01a_camera_800D5D10( Work *work )
{
    work->control.radar_param.dir = work->control.rot.vy;
}

static void s01a_camera_800D5D1C( Work *work )
{
    MATRIX  world;
    SVECTOR rot;
    int     i;

    if ( ++work->damage_time >= 10 ){
        rot.vx = GV_RandU( 1024 );
        rot.vy = GV_RandU( 2048 );
        rot.vz = 0;
        DG_SetPos2( &work->control.mov, &rot );
        ReadRotMatrix( &world );

        if ( (work->damage_time % 8) == 0 ){
            NewSpark( &world, GV_RandU( 2 ) );
        }
        if ( ( work->damage_time % 12 ) == 0 ){
            NewSpark2( &world );
        }
    }

    DG_InvisibleObjs( work->body.objs );
    DG_InvisibleObjs( work->arm.objs );
    ShadePacks( work->led_prim, work->led_tex, 0, 0, 0 );

    for ( i = 0; i < 8; i++ ){
        work->smoke_speed[i].vy -= 15;
        work->smoke_pos[i].vx += work->smoke_speed[i].vx;
        work->smoke_pos[i].vy += work->smoke_speed[i].vy;
        work->smoke_pos[i].vz += work->smoke_speed[i].vz;
        AN_CameraSmoke( &work->smoke_pos[i] );
    }

    if ( work->damage_time >= 40 ){
        GV_DestroyActor( work );
    }
}

static int CheckMessage( Work *work )
{
    GV_MSG *msg;
    int     code;

    if ( GV_ReceiveMessage( work->control.name, &msg ) <= 0 ){
        return -1;
    }

    // They just randomly decided not to use a switch here...
    code = msg->message[0];
    if ( code == HASH_LEAVE ){
        work->field_284 = 0;
        work->control.radar_atr &= ~RADAR_SIGHT;
    } else if ( code == HASH_ENTER ){
        do {
            work->field_284 = 1;
            work->control.radar_atr |= RADAR_SIGHT;
        } while ( 0 );
    } else if ( code == HASH_SOUND_ON ){
        work->field_28A = 1;
    } else if ( code == HASH_SOUND_OFF ){
        work->field_28A = 0;
    }
    return code;
}

/*---------------------------------------------------------------------------*/

static void Act( Work *work )
{
    MATRIX   mat;
    SVECTOR  rot;
    SVECTOR  pos;
    CONTROL *ctrl;
    TARGET  *target;
    int      i;

    CheckMessage( work );

    ctrl = &work->control;
    if ( work->damage_time == 0 ){
        GM_ActControl( ctrl );
        GM_ActObject2( (OBJECT *)&work->body );
        DG_PutPrim( work->led_prim );
        if ( work->body.objs->bound_mode != 0 ){
            DG_GetLightMatrix2( &ctrl->mov, work->light );
        }

        target = work->target;
        GM_MoveTarget( target, &ctrl->mov );

        if ( target->damaged & TARGET_POWER ){
            if ( target->a_mode != 2 ){
                target->damage = 0;
                target->damaged = 0;
            } else {
                if ( work->field_28C >= 0 ){
                    GCL_ExecProc( work->field_28C, NULL );
                }
                work->damage_time = 1;
                AN_Blast_Mini( &ctrl->mov );

                for ( i = 0; i < 8; i++ ){
                    rot.vz = 0;
                    pos.vx = GV_RandS( 128 );
                    pos.vy = GV_RandU( 256 ) + 32;
                    pos.vz = 0;
                    rot.vx = GV_RandU( 256 ) + 64;

                    rot.vy = work->control.rot.vy + GV_RandS( 1024 );
                    RotMatrixYXZ_gte( &rot, &mat );
                    ApplyMatrixSV( &mat, &pos, &work->smoke_speed[i] );
                    work->smoke_pos[i] = work->control.mov;
                }
            }
        }
    } else {
        s01a_camera_800D5D1C( work );
    }

    if ( work->field_284 != 0 ){
        Think( work );
        s01a_camera_800D5D10( work );
        DG_VisiblePrim( work->led_prim );
        work->control.radar_atr |= RADAR_SIGHT;
    } else {
        DG_InvisiblePrim( work->led_prim );
        work->control.radar_atr &= ~RADAR_SIGHT;
    }
}

static void InitRadar( Work *work )
{
    CONTROL *ctrl;
    RADAR_SIGHT_PARAM *r_param;

    ctrl = &work->control;
    ctrl->radar_atr |= RADAR_UNK3;

    r_param = &work->control.radar_param;
    r_param->dir = 0;
    r_param->dis = work->length;
    r_param->range = work->width * 2;
    r_param->r = 0;
}

static int InitOption( Work *work, int name, int map )
{
    char *opt;

    opt = GCL_GetOption( 'm' );
    if ( opt != NULL ){
        work->mode = GCL_StrToInt( opt );
    } else {
        work->mode = 0;
    }

    work->mode = 0; // lol

    opt = GCL_GetOption('l');
    if ( opt != NULL ){
        work->length = GCL_StrToInt( opt );
    } else {
        work->length = 0;
    }

    opt = GCL_GetOption( 'w' );
    if ( opt != NULL ){
        work->width = GCL_StrToInt( opt );
        if (work->width > 512) work->width = 512;
    } else {
        work->width = 0;
    }

    work->field_1C8 = 0;
    if ( GCL_GetOption( 'h' ) ){
        work->field_1C8 = 1;
    }

    opt = GCL_GetOption( 'x' );
    if ( opt != NULL ){
        work->max_turn = GCL_StrToInt( opt );
        if ( work->max_turn > 1024 ) work->max_turn = 1024;
    } else {
        work->max_turn = 0;
    }

    work->control.mov.vy += 25;
    work->control.mov.vz += 450;

    work->center_rot = work->arm_rot = work->control.rot;
    if ( work->center_rot.vx > 512 ) work->center_rot.vx = 512;

    work->arm_rot.vx = 0;

    ShadePacks( work->led_prim, work->led_tex, 0, 255, 0 );

    DG_SetPos2( &work->control.mov, &work->arm_rot );
    DG_MovePos( &work->arm_pos );
    GM_ActObject2( (OBJECT *)&work->arm );

    opt = GCL_GetOption( 'r' );
    if ( opt != NULL ){
        work->field_19C = GetSvecs( opt, &work->field_1A0 );
        work->field_19E = 0;
    } else {
        work->field_19C = 0;
    }

    if ( work->mode == 2 ){
        work->field_1A8 = work->field_1A0;
    }

    if ( GCL_GetOption( 'e' ) ){
        work->field_28C = GCL_StrToInt( GCL_NextStr() );
    } else {
        work->field_28C = -1;
    }

    InitRadar( work );

    work->think1 = 0;

    if ( work->mode == 2 ){
        work->state = 3;
    } else {
        work->state = 1;
    }

    work->time = 0;
    work->damage_time = 0;
    return 0;
}

static int InitArm( Work *work )
{
    OBJECT_NO_ROTS *arm;

    arm = &work->arm;
    GM_InitObjectNoRots( arm, ARM_DATA, ARM_FLAG, 0 );
    GM_ConfigObjectLight( (OBJECT *)arm, work->arm_light );
    DG_GetLightMatrix2( &work->control.mov, work->arm_light );
    work->arm_pos.vy = -25;
    work->arm_pos.vx = 0;
    work->arm_pos.vz = -450;
    return 0;
}

static void TextPacks( POLY_FT4 *packs, DG_TEX *tex, int v )
{
    setPolyFT4( packs );
    setRGB0( packs, v, v, v );
    setSemiTrans( packs, 1 );
    DG_SetPacketTexture4( packs, tex );
}

static int InitLed( Work *work )
{
    DG_PRIM *prim;
    DG_TEX  *tex;

    work->vertices[0].vx = 50;
    work->vertices[0].vy = 300;
    work->vertices[0].vz = 350;

    work->led_prim = prim = GM_MakePrim( DG_PRIM_RECTANGLE | DG_PRIM_POLY_FT4, 1, work->vertices, &Rect );
    if ( prim != NULL ){
        DG_RaisePrim( prim, 500 );
        work->led_tex = tex = DG_GetTexture( LED_TEXTURE );
        if ( tex != NULL ){
            TextPacks( prim->packs[0], tex, 128 );
            TextPacks( prim->packs[1], tex, 100 );
            return 0;
        }
    }
    return -1;
}

static int GetResources( Work *work, int name, int map )
{
    CONTROL *ctrl;
    OBJECT_NO_ROTS *body;
    TARGET *target;
    int type;
    char *opt;

    ctrl = &work->control;
    if ( GM_InitControl( ctrl, name, map ) < 0) return -1;

    GM_ConfigControlString( ctrl, GCL_GetOption( 'p' ), GCL_GetOption( 'd' ) );
    GM_ConfigControlAttribute( ctrl, 0x49 );
    GM_ConfigControlHazard( ctrl, -1, -2, -1 );

    work->control.step = DG_ZeroVector;

    type = 0x41;
    body = &work->body;

    opt = GCL_GetOption( 'n' );
    if ( opt ){
        type = GCL_StrToInt( opt );
    }

    // Dead code (if with identical cases):
    if (type == 0x41){
        opt = "s_camera";
    } else {
        opt = "s_camera";
    }
    GM_InitObjectNoRots( body, GV_StrCode( opt ), BODY_FLAG, 0 );

/***** BEGIN MEMLEAK *****/
/*...リ稼ぎ */
    body->objs->rots = work->rot ;
//#else
//    GM_ConfigObjectJoint( body ) ;
//#endif
    GM_ConfigObjectLight( (OBJECT*)body, work->light ) ;
    GM_ConfigObjectStep( (OBJECT*)body, &( work->control.step ) ) ;
    DG_GetLightMatrix2( &(ctrl->mov), work->light ) ;

    work->lens_shift.vx = LENS_DX ;
    work->lens_shift.vy = LENS_DY ;
    work->lens_shift.vz = LENS_DZ ;

    InitArm( work );
    InitLed( work );
#ifdef DEBUGVIEW
    InitView( work );
#endif

/* ターゲット確保 */
    work->target = target = GM_AllocTarget() ;
    if( target != NULL ){
        GM_SetTarget( target, TARGET_FLAG, ENEMY_SIDE, &Size ) ;
    }else{
        return -1;
    }
/***** END MEMLEAK *****/

    work->field_284 = 1;
    work->field_286 = 0;
    work->field_288 = 1;
    work->field_28A = 1;
    return 0;
}

/*---------------------------------------------------------------------------*/

static void Die( Work *work )
{
    GM_FreeControl( &work->control );
    GM_FreeObject( (OBJECT *)&work->body );
    GM_FreeObject( (OBJECT *)&work->arm );
    GM_FreePrim( work->led_prim );
    GM_FreeTarget( work->target );
}

/*---------------------------------------------------------------------------*/

void *NewCameraSet( int name, int where, int argc, char **argv )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_PREV, sizeof( Work ) );
    if ( work != NULL ){
        GV_SetNamedActor( work, Act, Die, "camera.c" );
        if ( GetResources( work, name, where ) < 0 ){
            GV_DestroyActor( work );
            return NULL;
        }
        InitOption( work, name, where );
    }
    return (void *)work;
}
