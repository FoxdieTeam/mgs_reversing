#include "zako19.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "mgstype.h"
#include "libgv/libgv.h"
#include "game/game.h"
#include "libhzd/libhzd.h"
#include "game/item.h"
#include "include/linkvar.h"
#include "enemy/asiato.h"
#include <stdio.h>
#include "libgcl/libgcl.h"
#include "include/strcode.h"
#include "chara/snake/shadow.h"
#include "enemy/glight.h"
#include "enemy/eyeflash.h"
#include "mts.h"

/* Forward declarations */
void s10a_800CC448(Work *work);
void s10a_800CC480(Work *work);
void s10a_800CC4C8(Work *work);
void s10a_800CC544(Work *work);
void s10a_800CC584( Work *work );
void s19a_800D3BE4( Work *work );
void s19a_800D3C6C( Work *work );
void s19a_800D3CCC( Work *work );
void s19a_800D3CE4( Work *work );
void s19a_800D3CFC( Work *work );
void s19a_800D3D6C( Work *work );
void s19a_800D3DD8( Work *work );
void s19a_800D3E9C( Work *work );
void s19a_800D3EB4( Work *work );
void s19a_800D3F70( Work *work );
void s19a_800D3F88( Work *work );
int s19a_800D3FC0( Work *work );
int s19a_800D4060( Work *work );
int s19a_800D40CC( Work *work );
int s19a_800D40E8( Work *work );
int s03d_800D2DBC( Work *work );
int s10a_800CCC58( Work *work );
int s19a_800D4438( Work *work );
int s19a_800D4530( Work *work );
int s19a_800D4580( Work *work );
int s19a_800D46B8( Work *work );
int s19a_800D4728( Work *work );
int s19a_800D479C( Work *work );
int s19a_800D480C( Work *work );
int s19a_800D4854( Work *work );
int s19a_800D48D0( Work *work );
int s19a_800D48E0( Work *work );
int s03d_800D3184(char *work);
int s14e_800CD0FC(char *work, int dist);
int s19a_800D49E8(SVECTOR *a, SVECTOR *b, int r);
int s19a_800D4A3C(char *work);
int s19a_800D4A88(char *work);
int s19a_800D4AF8(char *work);
int s14e_800CD184(char *work);
int s14e_800CD218(char *work);
int s19a_800D4C7C(char *work);
int s19a_800D4CD8(char *work);
int s19a_800D4D3C(char *work);
int s14e_800CD4A8(char *work);
int s19a_800D4E04( Work *work );
int s19a_800D4F38( Work *work );
int s19a_800D4FB4( Work *work );
void s19a_800D5030( Work *work );
int s19a_800D50B0( Work *work );
int s19a_800D51A4( Work *work );
void s19a_800D5210( Work *work );
void s19a_800D53B8( Work *work );
void s19a_800D53C0( Work *work );
void s19a_800D5484( Work *work );
void s19a_800D5624( Work *work );
void s19a_800D57F4( Work *work );
void s19a_800D59B8( Work *work );
void s19a_800D5AB0( Work *work );
void s19a_800D5CB4( Work *work );
void s19a_800D5DAC( Work *work );
void s19a_800D5E58( Work *work );
void s19a_800D5F50( Work *work );
void s19a_800D607C( Work *work );
void s19a_800D61A4( Work *work );
void s19a_800D62D0( Work *work );
void s19a_800D6388( Work *work );
void Zako11EThink_800D99B8( Work *work );



typedef struct
{
    char    pad00[0xBD4];
    SVECTOR start_pos;
    SVECTOR target_pos;
    int     field_BE4;
    int     start_map;
    int     field_BEC;
    int     target_addr;
    int     target_map;
} ZakoWork;

typedef struct
{
    char    pad00[0x28];
    int     target_addr;
    int     target_map;
    SVECTOR target_pos;
} ZAKO_COMMAND;

extern CONTROL     *GM_WhereList[96];
extern SVECTOR      GM_NoisePosition;

void s10a_800CC448(Work *work)
{
    work->target_addr = work->field_BE8;
    work->target_pos = work->start_pos;
    work->target_map = work->start_map;
}

void s10a_800CC480(Work *work)
{
    work->target_addr = ZAKO14_PlayerAddress;
    work->target_pos = ZAKO14_PlayerPosition;
    work->target_map = ZAKO14_PlayerMap;
}

void s10a_800CC4C8(Work *work)
{
    work->target_addr = HZD_GetAddress(GM_WhereList[0]->map->hzd, &GM_NoisePosition, -1);
    work->target_pos = GM_NoisePosition;
    work->target_map = ZAKO14_PlayerMap;
}

void s10a_800CC544(Work *work)
{
    work->target_addr = ZAKO14Command.target_addr;
    work->target_pos = ZAKO14Command.target_pos;
    work->target_map = ZAKO14Command.target_map;
}


#define __ZAKO_BUGFIX__
#define MOTION_DATA OAR_ENEMY
#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_AMBIENT | DG_FLAG_IRTEXTURE )
#define WEAPON_FLAG ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_ONEPIECE )

extern void *NewLSight( SVECTOR *from, SVECTOR *to, int color );
extern void   *AN_HeadMark( MATRIX *world, int mark );
extern void   *NewItemPut( SVECTOR *pos, SVECTOR *step, ITEM_INFO *info );
extern int HZD_OnlineHazardCheck( HZD_HDL *hzd, SVECTOR *a, SVECTOR *b, int chk, int seg );
extern short ActionTable[];
extern void *NewHumanShadow2(CONTROL *control, OBJECT *parent, SVECTOR indices, int **enabled);
extern void *NewGunLight(MATRIX *world, int **pvisible);
extern void *NewEyeflash(MATRIX *world, SVECTOR *arg1, const char *texture, int arg3);
extern void AN_Breath(MATRIX *matrix);

static inline void SetModeZ14( Work *work, ACTION action )
{
    work->action = action;
    work->time = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
    GM_ConfigMotionAdjust( &work->body, NULL );
}

static inline void SetModeNoAdjustZ14( Work *work, ACTION action )
{
    work->action = action;
    work->time = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
}



void s10a_800CC584( Work *work )
{
    HZD_ZON *zone;

    zone = HZD_GetZone( work->control.map->hzd, work->param.next );
    work->target_addr = work->param.next | ( work->param.next << 8 );
    work->target_pos.vx = zone->x;
    work->target_pos.vy = zone->y;
    work->target_pos.vz = zone->z;
    work->target_map = work->start_map;
}

/* s19a_800D3BE4.c
 *
 * The 0x800D3BE4..0x800D4120 blob is the zako19 think-helper bank:
 * fifteen small state helpers that stage think1..think4 / count3 and the
 * target bookkeeping. Fourteen of them are direct ports of the zako10
 * twins in source/overlays/s10a/animal/zako10/zako10_think1.c, and the
 * three count3 walkers match source/enemy/merylthink.c /
 * source/enemy/think.c (s07a_meryl_unk_800DC4F4 / _800DC560,
 * s00a_command_800CB6CC, s10a_800CC95C).
 *
 * The target sources are the s19a copies: s10a_800CC544 (commander),
 * s10a_800CC584 (zone), s10a_800CC4C8 (noise) from s19a_800D3A4C.c and
 * zako10_t1.c, plus the two helpers at 0x800D2B4C / 0x800D2C50 and the
 * commander target refresh at 0x800D6620 which have no symbol yet.
 */




extern void AsiatoPos( int index, SVECTOR *dst ); /* 0x800D2B4C */
extern int  NearAsiato( void );                    /* 0x800D2C50 */
extern void s19a_800D6620( void );                    /* 0x800D6620 */

/* 0x800D3BE4 -- advance to the next patrol node. */
void s19a_800D3BE4( Work *work )
{
    int idx;

    idx = work->next_node + 1;
    if ( idx >= work->n_nodes )
    {
        idx = 0;
    }
    work->next_node = idx;
    work->target_pos = work->nodes[ idx ];
    work->target_addr = HZD_GetAddress( work->control.map->hzd, &work->target_pos, -1 );
    work->target_map = work->start_map;
}

/* 0x800D3C6C -- re-derive target_pos from the modetime[4] entry and
 * relocate the target address on the current map. */
void s19a_800D3C6C( Work *work )
{
    AsiatoPos( work->modetime[ 4 ], &work->target_pos );
    work->target_addr = HZD_GetAddress( work->control.map->hzd, &work->target_pos, -1 );
    work->target_map = work->control.map->index;
}

/* 0x800D3CCC */
void s19a_800D3CCC( Work *work )
{
    work->think1 = 0;
    work->think2 = 0;
    work->think3 = 0;
    work->count3 = 0;
    *(short *)&work->padB4C[ 0 ] = 0;
}

/* 0x800D3CE4 */
void s19a_800D3CE4( Work *work )
{
    work->think2 = 7;
    work->think3 = 11;
    work->count3 = 0;
}

/* 0x800D3CFC */
void s19a_800D3CFC( Work *work )
{
    if ( work->param.next == 0xFF )
    {
        work->think1 = 1;
        work->think2 = 8;
        work->think3 = 14;
    }
    else
    {
        work->think1 = 1;
        work->think2 = 10;
        work->think3 = 23;
        s10a_800CC584( work );
    }
    work->count3 = 0;
    work->pad.field_4 = 1;
}

/* 0x800D3D6C */
void s19a_800D3D6C( Work *work )
{
    if ( work->param.next == 0xFF )
    {
        s10a_800CC544( work );
    }
    else
    {
        s10a_800CC584( work );
    }
    work->think1 = 1;
    work->think2 = 10;
    work->think3 = 23;
    work->count3 = 0;
    work->pad.field_4 = 1;
}

/* 0x800D3DD8 */
void s19a_800D3DD8( Work *work )
{
    if ( work->param.next != 0xFF )
    {
        if ( !HZD_InsideZone( work->control.map->hzd, &work->control.mov, work->param.next ) )
        {
            s10a_800CC584( work );
            work->think1 = 2;
            work->think2 = 11;
            work->count3 = 0;
            work->pad.field_4 = 1;
            return;
        }
        work->think1 = 2;
        work->think2 = 13;
        work->think3 = 24;
        work->think4 = 2;
        work->count3 = 0;
        work->pad.field_4 = 0;
        return;
    }

    if ( work->chase_dis >= 7000 )
    {
        work->think1 = 2;
        work->think2 = 13;
        work->think3 = 24;
        work->think4 = 2;
        work->count3 = 0;
        work->pad.field_4 = 0;
        return;
    }

    s10a_800CC544( work );
    work->think1 = 2;
    work->think2 = 12;
    work->count3 = 0;
    work->pad.field_4 = 1;
}

/* 0x800D3E9C */
void s19a_800D3E9C( Work *work )
{
    work->think2 = 4;
    work->think3 = 4;
    work->count3 = 0;
    work->modetime[ 2 ] = 0;
}

/* 0x800D3EB4 */
void s19a_800D3EB4( Work *work )
{
    switch ( GM_NoisePower )
    {
    case 5:
        work->think2 = 1;
        work->think3 = 7;
        break;
    case 200:
    case 255:
        s10a_800CC4C8( work );
        s19a_800D6620();
        work->think2 = 7;
        work->think3 = 12;
        break;
    case 100:
    default:
        s10a_800CC4C8( work );
        work->think2 = 1;
        work->think3 = 5;
        work->modetime[ 0 ] = 0;
        break;
    }
    work->count3 = 0;
}

/* 0x800D3F70 */
void s19a_800D3F70( Work *work )
{
    work->think2 = 2;
    work->think3 = 5;
    work->count3 = 0;
}

/* 0x800D3F88 */
void s19a_800D3F88( Work *work )
{
    work->think2 = 5;
    work->think3 = 5;
    work->modetime[ 4 ] = NearAsiato();
    work->count3 = 0;
}

/* 0x800D3FC0 -- pattern driven pad taps. */
int s19a_800D3FC0( Work *work )
{
    int count;
    int v1;

    count = work->count3;
    v1 = count / 30;
    v1 = v1 + work->param.index;

    if ( v1 == 1 || v1 == 4 )
    {
        work->pad.press |= 0x2;
    }
    else if ( v1 == 2 || v1 == 5 )
    {
        work->pad.press |= 0x1;
    }

    if ( count > 90 )
    {
        return 1;
    }

    work->count3++;
    return 0;
}

/* 0x800D4060 -- random pad direction, refreshed every 32 frames. */
int s19a_800D4060( Work *work )
{
    int count3 = work->count3;

    if ( count3 & 31 )
    {
        if ( count3 > 64 )
        {
            return 1;
        }
    }
    else
    {
        work->field_B58 = GV_RandU( 8 ) << 9;
    }

    work->pad.dir = work->field_B58;
    work->count3++;
    return 0;
}

/* 0x800D40CC -- pad direction follows the recorded heading. */
int s19a_800D40CC( Work *work )
{
    work->count3++;
    work->pad.dir = work->sn_dir;
    return 0;
}

/* 0x800D40E8 */
int s19a_800D40E8( Work *work )
{
    if ( work->count3 == 0 )
    {
        work->pad.sound = 245;
    }
    else if ( work->count3 >= 33 )
    {
        return 1;
    }

    work->count3++;
    return 0;
}


extern int s19a_800D6698( int a0, int a1 );

int s03d_800D2DBC( Work *work )
{
    SVECTOR  dir;
    HZD_HDL *hzd;
    SVECTOR *pos;
    int      from, to;
    int      addr, addr2, addr3;
    HZD_ZON *zone;
    CONTROL *control;
    int      reach;

    hzd = work->control.map->hzd;

    if ( work->target_map == work->control.map->index )
    {
        pos = &work->target_pos;
        to = work->target_addr;
    }
    else
    {
        pos = &work->target_pos;
        addr = s19a_800D6698( work->control.map->index, work->target_map );
        to = ( addr << 8 ) | addr;

        zone = &hzd->def->zones[ addr ];
        pos->vx = zone->x;
        pos->vy = zone->y;
        pos->vz = zone->z;
    }

    control = &work->control;

    from = work->current_addr = HZD_GetAddress( hzd, &control->mov, work->current_addr );
    reach = HZD_ReachTo( hzd, from, work->next_addr );
    if ( to != work->last_addr || reach <= 0 )
    {
        work->last_addr = to;

        if ( HZD_ReachTo( hzd, from, to ) < 2 )
        {
            if ( work->target_map == work->control.map->index )
            {
                work->next_pos = *pos;
                work->next_addr = to;
                GV_SubVec3( &work->next_pos, &control->mov, &dir );
                work->pad.dir = GV_VecDir2( &dir );
                return -1;
            }

            addr2 = s19a_800D6698( work->target_map, control->map->index );
            control->map = GM_GetMap( work->target_map );

            zone = &control->map->hzd->def->zones[ addr2 ];
            control->mov.vx = zone->x;
            control->mov.vy = zone->y;
            control->mov.vz = zone->z;

            work->current_addr = -1;
            work->last_addr = -1;

            return control->rot.vy;
        }

        addr3 = HZD_Navigate( hzd, from, to, &control->mov );
        zone = &hzd->def->zones[ addr3 ];

        if ( work->chase_dis == 4000 )
        {
            work->next_pos.vx = zone->x + 250;
            work->next_pos.vy = zone->y;
            work->next_pos.vz = zone->z + 250;
        }
        else
        {
            work->next_pos.vx = zone->x;
            work->next_pos.vy = zone->y;
            work->next_pos.vz = zone->z;
        }

        work->next_pos.vx = zone->x;
        work->next_pos.vy = zone->y;
        work->next_pos.vz = zone->z;

        work->next_addr = ( addr3 & 0xff ) | ( addr3 & 0xff ) << 8;
    }

    GV_SubVec3( &work->next_pos, &work->control.mov, &dir );

    pos = &dir;
    return GV_VecDir2( pos );
}


u_short s19a_dword_800C36C4[] = {100, 50, 25, 10};
u_short s19a_dword_800C36CC[] = {300, 15, 30, 60, 90, 0, 0, 30000};
int s19a_dword_800C36DC[] = {
    0x0000, 0x0001, 0x0002, 0x0004, 0x0004, 0x0040, 0x0080, 0x0200,
    0x0400, 0x0800, 0x0100, 0x10000, 0, 0, 0, 0,
    0x0000, 0x0001, 0x0002, 0x0004, 0x0004, 0x0040, 0x0080, 0x0200,
    0x0400, 0x0800, 0, 0, 0, 0, 0, 0,
};


int s10a_800CCC58( Work *work )
{
    if ( work->pad.time != 0 )
    {
        work->pad.press |= work->pad.field_8;
        work->pad.time--;
    }
    return s14e_800CD0FC( (char *)work, 350 ) != 0;
}

int s19a_800D4438( Work *work )
{
    int con;
    int a0;
    int r;
    int command;
    int time, act;

    command = work->target_pos.pad;
    con = ( command & 0x1C00 ) >> 10;
    r = GV_RandU( 100 );
    a0 = con & 3;
    con = con & 4;

    if ( r >= s19a_dword_800C36C4[ a0 ] || *(short *)&work->padB4C[ 0 ] == 1 )
    {
        work->pad.time = 0;
        work->pad.field_8 = 0;
        *(short *)&work->padB4C[ 0 ] = 0;
        return 0;
    }

    if ( con != 0 )
    {
        *(short *)&work->padB4C[ 0 ] = 1;
    }

    time = ( command & 0xE0 ) >> 5;
    work->pad.time = s19a_dword_800C36CC[ time ];
    act = command & 0x1F;
    work->pad.field_8 = s19a_dword_800C36DC[ act ];

    if ( command & 0x10 )
    {
        return 0;
    }

    work->pad.dir = ( command & 0x300 ) << 2;
    return 1;
}

int s19a_800D4530( Work *work )
{
    if ( work->pad.time != 0 )
    {
        work->pad.press |= work->pad.field_8;
        work->pad.time--;
    }
    else if ( work->action2 == NULL )
    {
        return 1;
    }
    return 0;
}



/*
 * s19a_800D4580.s  (0x800D4580..0x800D48EF) -- 8 callables in one stub.
 *
 * Work offsets used here follow the s19a/s10a/s11a Work revision, which is
 * 4 bytes shorter than the zako14 comments between PARAM and alert_level:
 *   param      @0xB74 (14 bytes, ZAKO10_WORK)
 *   vision     @0xB88 (length @0xB8C)
 *   field_B94  @0xB90 / field_B96 @0xB92
 *   alert_level@0xB94 (int)   modetime[] @0xB98 (signed char[8])
 *   sn_dis     @0xC28         sn_dir     @0xC2C
 * Including zako10.h reproduces exactly those offsets.
 */

extern void   s14e_800CA49C( Work *work, int flag );   /* 0x800D17B4 */
extern int    s19a_800D3FC0( Work *work );             /* 0x800D3FC0 */

static inline void SetActionZ19( Work *work, int action, int interp )
{
    work->act.motion1 = action;
    GM_ConfigObjectAction( &work->body, ActionTable[ action ], 0, interp );
}

/* 0x800D4580 : sound/animation tick, reports alert mode byte */
int s19a_800D4580( Work *work )
{
    if ( work->count3 == 0 )
    {
        fprintf( 1, " watch act time = %d \n ", work->modetime[ 0 ] );   /* 0xB98 */

        if ( work->modetime[ 0 ] < 2 )
        {
            work->pad.sound = 0x88;
        }

        if ( work->modetime[ 0 ] == 0 )
        {
            s14e_800CA49C( work, 5 );
        }

        work->pad.dir = *(u_short *)&work->sn_dir;               /* 0xC2C */
    }
    else
    {
        work->pad.dir = -1;
    }

    switch ( work->modetime[ 0 ] )
    {
    case 0:
        if ( (u_int)work->count3 >= 16 )
        {
            work->pad.sound = 0xF1;
            return 1;
        }
        break;

    case 1:
        if ( (u_int)work->count3 >= 48 )
        {
            return 1;
        }
        break;

    case 2:
        if ( (u_int)work->count3 >= 48 )
        {
            work->pad.field_4 = 1;
            return 1;
        }
        break;

    case 3:
        work->alert_level = 0xFF;
        return 1;
    }

    work->count3++;
    return 0;
}

/* 0x800D46B8 : face the player, latch the "press" flag for one frame */
int s19a_800D46B8( Work *work )
{
    SVECTOR diff;

    GV_SubVec3( &GM_NoisePosition, &work->control.mov, &diff );
    work->pad.dir = GV_VecDir2( &diff );
    work->pad.press |= 0x20;

    if ( !( work->modetime[ 6 ] & 1 ) ) /* 0xB9E */
    {
        return 1;
    }

    work->count3++;
    return 0;
}

/* 0x800D4728 */
int s19a_800D4728( Work *work )
{
    if ( work->count3 == 0 )
    {
        work->pad.sound = 0x88;
        s14e_800CA49C( work, 5 );
        work->pad.dir = *(u_short *)&work->sn_dir;
    }
    else
    {
        work->pad.dir = -1;
    }

    if ( (u_int)work->count3 >= 16 )
    {
        return 1;
    }

    work->count3++;
    return 0;
}

/* 0x800D479C : leaf, waits out modetime[2] while the motion is idle */
int s19a_800D479C( Work *work )
{
    if ( work->act.motion1 == 0 )
    {
        if ( work->modetime[ 2 ] == 0 )
        {
            work->pad.dir = *(u_short *)&work->sn_dir;
        }

        work->modetime[ 2 ]++;

        if ( work->modetime[ 2 ] >= 0x1F )
        {
            return 1;
        }
    }
    else
    {
        work->modetime[ 2 ] = 0;
    }

    work->count3++;
    return 0;
}

/* 0x800D480C : immediate visibility test, no hold */
int s19a_800D480C( Work *work )
{
    if ( work->count3 == 0 )
    {
        work->pad.sound = 0x88;
        s14e_800CA49C( work, 5 );
    }

    return s19a_800D3FC0( work ) != 0;
}

/* 0x800D4854 : same as s19a_800D4728 but with mark flag 4 and an F3 tail */
int s19a_800D4854( Work *work )
{
    if ( work->count3 == 0 )
    {
        work->pad.sound = 0x88;
        s14e_800CA49C( work, 4 );
        work->pad.dir = *(u_short *)&work->sn_dir;
    }
    else
    {
        work->pad.dir = -1;
    }

    if ( (u_int)work->count3 >= 16 )
    {
        work->pad.sound = 0xF3;
        return 1;
    }

    work->count3++;
    return 0;
}

/*
 * 0x800D48D0 / 0x800D48E0 : two identical 4-insn stubs, `return 1`.
 * Retail keeps a 0x10 stack frame on both (a local whose address escapes was
 * removed by an #if), which plain `return 1;` will not reproduce.
 */
int s19a_800D48D0( Work *work )
{
    SVECTOR svec[ 2 ];
    (void)&svec;
    return 1;
}

int s19a_800D48E0( Work *work )
{
    SVECTOR svec[ 2 ];
    (void)&svec;
    return 1;
}


int s03d_800D3184(char *work)
{
    short dir;

    if ((*(int *)(work + 0xB28) & 0x1F) == 0)
    {
        *(int *)(work + 0xC08) = -1;
        *(int *)(work + 0xBEC) = -1;
        s03d_800D2DBC((Work *)work);
    }

    dir = s03d_800D2DBC((Work *)work);
    *(short *)(work + 0xB48) = dir;
    if (dir < 0)
    {
        return 1;
    }

    (*(int *)(work + 0xB28))++;
    return 0;
}


int s14e_800CD0FC(char *work, int dist)
{
    SVECTOR diff;
    int     dx, dz;

    dx = *(short *)(work + 0xBDC) - *(short *)(work + 0x20);
    diff.vx = dx;
    dz = *(short *)(work + 0xBE0) - *(short *)(work + 0x24);
    diff.vz = dz;

    if (dx > -dist && dx < dist && dz > -dist && dz < dist)
    {
        return 1;
    }

    *(short *)(work + 0xB48) = GV_VecDir2(&diff);
    (*(int *)(work + 0xB28))++;
    return 0;
}




int s19a_800D49E8(SVECTOR *a, SVECTOR *b, int r)
{
    int dx;
    int dz;

    dx = a->vx - b->vx;
    dz = a->vz - b->vz;

    if (dx > -r || dx < r || dz > -r || dz < r)
    {
        return 0;
    }

    return 1;
}

int s19a_800D4A3C(char *work)
{
    if (*(int *)(work + 0xB28) == 0x14)
    {
        s14e_800CA49C((Work *)work, 5);
        *(short *)(work + 0xB4A) = 0xF4;
    }

    return s19a_800D3FC0((Work *)work) != 0;
}

int s19a_800D4A88(char *work)
{
    int time;

    *(int *)(work + 0xB38) |= 4;

    time = *(int *)(work + 0xB28);

    if (time == 0x14)
    {
        s14e_800CA49C((Work *)work, 5);
        *(short *)(work + 0xB4A) = 0xF2;
    }

    time = *(int *)(work + 0xB28);

    if ((unsigned int)time >= 0x79)
    {
        return 1;
    }

    *(int *)(work + 0xB28) = time + 1;
    return 0;
}

int s19a_800D4AF8(char *work)
{
    int idx;

    idx = ((int (*)(void *, int))NextAsiato)(*(void **)(*(int *)(work + 0x4C) + 8), *(signed char *)(work + 0xB9C));

    if (idx >= 0)
    {
        *(signed char *)(work + 0xB9C) = idx;
        return 1;
    }

    *(signed char *)(work + 0xB9C) = -1;
    return 0;
}



int s14e_800CD184(char *work)
{
    int addr;

    s10a_800CC480((Work *)work);
    if ((*(MAP **)(work + 0x4C))->index != *(int *)(work + 0xBF4))
    {
        return -1;
    }

    if (*(int *)(work + 0xB28) & 0x10)
    {
        addr = HZD_GetAddress((*(MAP **)(work + 0x4C))->hzd, (SVECTOR *)(work + 0x20), -1);
        *(int *)(work + 0xC08) = addr;
        if (HZD_ReachTo((*(MAP **)(work + 0x4C))->hzd, addr, *(int *)(work + 0xBF0)) >= 2)
        {
            return -1;
        }
    }

    return s14e_800CD0FC(work, 1500);
}


int s14e_800CD218(char *work)
{
    int time;

    *(int *)(work + 0xB38) |= 0x10000;
    *(short *)(work + 0xB48) = *(short *)(work + 0xC2C);

    time = *(int *)(work + 0xB28);
    if (time == 0)
    {
        *(int *)(work + 0xB28) = GV_RandU(8);
    }

    if (time < 9 && (time & 1) == 0)
    {
        *(int *)(work + 0xB38) |= 0x40000;
    }

    if (time >= 12)
    {
        return 1;
    }

    (*(int *)(work + 0xB28))++;
    return 0;
}

int s19a_800D4C7C(char *work)
{
    int time;

    *(int *)(work + 0xB38) |= 0x20000;
    *(short *)(work + 0xB48) = *(short *)(work + 0xC2C);
    time = *(int *)(work + 0xB28);
    if (time == 0)
    {
        *(int *)(work + 0xB38) |= 0x80000;
    }
    else if (time == 8)
    {
        return 1;
    }

    (*(int *)(work + 0xB28))++;
    return 0;
}

int s19a_800D4CD8(char *work)
{
    int time;

    *(int *)(work + 0xB38) |= 0x10000;
    *(short *)(work + 0xB48) = *(short *)(work + 0xC2C);
    time = *(int *)(work + 0xB28);
    if (time == 30)
    {
        *(int *)(work + 0xB38) |= 0x100000;
    }
    else if (*(short *)(work + 0xB6) != 0)
    {
        return 1;
    }

    (*(int *)(work + 0xB28))++;
    return 0;
}

int s19a_800D4D3C(char *work)
{
    int time;

    *(int *)(work + 0xB38) |= 0x10000;
    time = *(int *)(work + 0xB28);
    if (time == 0)
    {
        *(int *)(work + 0xB38) |= 0x200000;
    }
    else if (*(short *)(work + 0xB6) != 0)
    {
        return 1;
    }

    *(short *)(work + 0xB48) = *(short *)(work + 0xC2C);
    (*(int *)(work + 0xB28))++;
    return 0;
}

int s14e_800CD4A8(char *work)
{
    int time;

    time = *(int *)(work + 0xB28);
    *(int *)(work + 0xB38) |= 0x10000;
    *(short *)(work + 0xB48) = *(short *)(work + 0xC2C);
    if (time < 10)
    {
        if ((time & 1) == 0)
        {
            *(int *)(work + 0xB38) |= 0x40000;
        }
    }
    else if (time >= 20)
    {
        return 1;
    }

    (*(int *)(work + 0xB28))++;
    return 0;
}


extern int       fprintf( int, const char *, ... );


extern void CleanAsiato( void );

/*
 * Head of this TU's .rdata (0x800E01D0): the eyeflash texture name, which
 * the s19a build of the think code no longer references, then the route
 * change message.  Both precede the switch tables emitted for this file.
 */
const char s19a_aKirari01_800E01D0[] = "kirari01";
const char s19a_aRootChange_800E01DC[] = " Root Change !!\n";


void s19a_800D65D4( void );
void s19a_800D6620( void );

int s19a_800D4E04( Work *work )
{
    work->pad.press |= 0x10000;
    work->pad.dir = work->sn_dir;

    if ( (unsigned char)work->param.next == 255 )
    {
        if ( work->count3 == 16 )
        {
            work->count3 += GV_RandU( 14 );
        }

        if ( (unsigned int)work->count3 >= 33 )
        {
            if ( work->sn_dis < 6500 && work->vision.pad == 2 )
            {
                if ( work->sn_dis < 1000 )
                {
                    if ( !( GM_PlayerStatus & 0x1060 ) )
                    {
                        return 20;
                    }
                    return 16;
                }
                return 16;
            }
        }
    }
    else
    {
        if ( work->sn_dis < 6500 && work->vision.pad == 2 && ( work->count3 & 1 ) )
        {
            if ( work->sn_dis < 1000 )
            {
                if ( !( GM_PlayerStatus & 0x1060 ) )
                {
                    return 20;
                }
                return 21;
            }
            return 21;
        }
    }

    work->count3++;
    return 0;
}

int s19a_800D4F38( Work *work )
{
    switch ( work->think4 )
    {
    case 2:
        if ( s19a_800D3FC0( work ) )
        {
            work->think4 = 3;
            work->count3 = 0;
        }
        break;
    case 3:
        if ( s19a_800D4060( work ) )
        {
            work->think4 = 2;
            work->count3 = 0;
        }
        break;
    }

    return 0;
}

int s19a_800D4FB4( Work *work )
{
    switch ( work->think4 )
    {
    case 2:
        if ( s19a_800D3FC0( work ) )
        {
            work->think4 = 0;
            work->count3 = 0;
            s10a_800CC480( work );
        }
        break;
    case 0:
        if ( s03d_800D3184( (char *)work ) )
        {
            work->think4 = 2;
            work->count3 = 0;
        }
        break;
    }

    return 0;
}

void s19a_800D5030( Work *work )
{
    if ( work->think3 == 3 )
    {
        if ( s19a_800D40E8( work ) )
        {
            s10a_800CC448( work );
            work->next_node = work->n_nodes - 1;
            s19a_800D3CCC( work );
            work->pad.field_4 = 1;
        }
    }

    if ( work->alert_level >= 2 )
    {
        s19a_800D3CE4( work );
    }
}

int s19a_800D50B0( Work *work )
{
    int      i;
    MAP     *map;
    HZD_PAT *pat;
    HZD_PTP *pt;

    map = GM_GetMap( work->start_map );
    pat = map->hzd->def->routes;
    pat += work->param.root;

    work->n_nodes = pat->n_points;
    if ( work->n_nodes <= 0 )
    {
        return -1;
    }

    pt = pat->points;
    for ( i = 0; i < work->n_nodes; i++ )
    {
        work->nodes[ i ].vx = pt->x;
        work->nodes[ i ].vy = pt->y;
        work->nodes[ i ].vz = pt->z;
        work->nodes[ i ].pad = pt->command;
        pt++;
    }

    work->start_pos = work->nodes[ 0 ];
    work->field_BE8 = HZD_GetAddress( map->hzd, &work->start_pos, -1 );
    return 0;
}

int s19a_800D51A4( Work *work )
{
    if ( (unsigned char)work->param.c_root != ZAKO14Command.field_20 )
    {
        fprintf( 1, s19a_aRootChange_800E01DC );
        work->param.c_root = ZAKO14Command.field_20;
        s19a_800D50B0( work );
        return 1;
    }

    return 0;
}

void s19a_800D5210( Work *work )
{
    switch ( work->think3 )
    {
    case 0:
        if ( s03d_800D3184( (char *)work ) )
        {
            work->pad.field_4 = 0;
            work->think2 = 0;
            work->think3 = 1;
            s19a_800D3BE4( work );
            work->count3 = 0;
        }
        break;
    case 1:
        if ( s10a_800CCC58( work ) )
        {
            if ( s19a_800D51A4( work ) )
            {
                s10a_800CC448( work );
                work->next_node = work->n_nodes - 1;
                s19a_800D3CCC( work );
                work->pad.field_4 = 1;
                return;
            }
            if ( s19a_800D4438( work ) )
            {
                work->think3 = 2;
            }
            else
            {
                s19a_800D3BE4( work );
                work->count3 = 0;
            }
        }
        break;
    case 2:
        if ( s19a_800D4530( work ) )
        {
            s19a_800D3BE4( work );
            work->think3 = 1;
            work->count3 = 0;
        }
        break;
    }

    if ( (unsigned char)work->modetime[ 6 ] & 0x4 )
    {
        s19a_800D3E9C( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x2 )
    {
        s19a_800D3F70( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x1 )
    {
        s19a_800D3EB4( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x10 )
    {
        s19a_800D3F88( work );
    }
    else if ( work->alert_level >= 3 )
    {
        s19a_800D65D4();
        s19a_800D3CE4( work );
    }
}

void s19a_800D53B8( Work *work )
{
}

void s19a_800D53C0( Work *work )
{
    switch ( work->think3 )
    {
    case 4:
        if ( s19a_800D479C( work ) )
        {
            work->think3 = 5;
            work->count3 = 0;
        }
        break;
    case 5:
        if ( s19a_800D480C( work ) )
        {
            if ( ZAKO14Command.alert_mode == 0 )
            {
                work->next_node--;
                s19a_800D3BE4( work );
                s19a_800D3CCC( work );
            }
            else
            {
                s19a_800D3DD8( work );
            }
        }
        break;
    }

    if ( work->alert_level >= 2 )
    {
        s19a_800D3CE4( work );
    }
}

void s19a_800D5484( Work *work )
{
    switch ( work->think3 )
    {
    case 5:
        if ( s19a_800D4728( work ) )
        {
            s10a_800CC480( work );
            work->think3 = 8;
            work->count3 = 0;
        }
        break;
    case 8:
        if ( s03d_800D3184( (char *)work ) )
        {
            work->think3 = 9;
            work->count3 = 0;
        }
        if ( s19a_800D49E8( &work->target_pos, &work->control.mov, 1500 ) )
        {
            work->think3 = 10;
            work->count3 = 0;
        }
        break;
    case 9:
        if ( s14e_800CD0FC( (char *)work, 1500 ) )
        {
            work->think3 = 10;
            work->count3 = 0;
        }
        break;
    case 10:
        if ( s19a_800D4A88( (char *)work ) )
        {
            work->next_node--;
            s19a_800D3BE4( work );
            s19a_800D3CCC( work );
        }
        break;
    }

    if ( work->alert_level >= 2 || ( *(int *)&work->modetime[ 4 ] & 0x120000 ) )
    {
        s19a_800D3CE4( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x1 )
    {
        switch ( GM_NoisePower )
        {
        case 100:
            s19a_800D3CE4( work );
            break;
        case 255:
            s10a_800CC4C8( work );
            s19a_800D6620();
            work->think2 = 7;
            work->think3 = 12;
            break;
        default:
            s19a_800D3CE4( work );
            break;
        }
        work->count3 = 0;
    }
}

void s19a_800D5624( Work *work )
{
    switch ( work->think3 )
    {
    case 5:
        if ( s19a_800D4580( work ) )
        {
            work->think3 = 8;
            work->count3 = 0;
            work->modetime[ 0 ]++;
        }
        break;
    case 8:
        if ( s03d_800D3184( (char *)work ) )
        {
            work->think3 = 10;
            work->count3 = 0;
        }
        if ( (unsigned int)work->count3 >= 33 && ( (unsigned char)work->modetime[ 6 ] & 0x1 ) )
        {
            s10a_800CC4C8( work );
            work->think3 = 5;
            work->count3 = 0;
        }
        break;
    case 10:
        if ( s19a_800D4A3C( (char *)work ) )
        {
            work->next_node--;
            s19a_800D3BE4( work );
            s19a_800D3CCC( work );
        }
        break;
    case 7:
        if ( s19a_800D46B8( work ) )
        {
            work->think2 = 0;
            work->think3 = 1;
            work->count3 = 0;
        }
        break;
    }

    if ( work->alert_level >= 3 )
    {
        s19a_800D3CE4( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x2 )
    {
        s19a_800D3F70( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x10 )
    {
        s19a_800D3F88( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x1 )
    {
        if ( GM_NoisePower == 200 || GM_NoisePower == 255 )
        {
            s10a_800CC4C8( work );
            s19a_800D6620();
            work->think2 = 7;
            work->think3 = 12;
            work->count3 = 0;
        }
    }
}

void s19a_800D57F4( Work *work )
{
    switch ( work->think3 )
    {
    case 5:
        if ( s19a_800D4854( work ) )
        {
            s19a_800D3C6C( work );
            work->think3 = 9;
            work->count3 = 0;
        }
        break;
    case 9:
        work->pad.press |= 0x4;
        if ( s14e_800CD0FC( (char *)work, 500 ) )
        {
            if ( s19a_800D4AF8( (char *)work ) )
            {
                s19a_800D3C6C( work );
                work->count3 = 0;
            }
            else
            {
                work->think3 = 10;
                CleanAsiato();
                work->count3 = 0;
            }
        }
        break;
    case 10:
        if ( s19a_800D4A3C( (char *)work ) )
        {
            if ( ZAKO14Command.alert_mode == 0 )
            {
                work->next_node--;
                s19a_800D3BE4( work );
                s19a_800D3CCC( work );
            }
            else
            {
                s19a_800D3DD8( work );
            }
        }
        break;
    }

    if ( work->alert_level >= 2 || ( (unsigned char)work->modetime[ 6 ] & 0x2 ) )
    {
        s19a_800D3CE4( work );
        work->pad.sound = 240;
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x1 )
    {
        if ( ZAKO14Command.alert_mode == 0 )
        {
            s19a_800D3EB4( work );
        }
        else if ( GM_NoisePower != 5 )
        {
            s10a_800CC4C8( work );
            s19a_800D6620();
            work->think2 = 7;
            work->think3 = 12;
            work->count3 = 0;
        }
        CleanAsiato();
    }
}

void s19a_800D59B8( Work *work )
{
    switch ( work->think3 )
    {
    case 11:
        if ( s19a_800D48D0( work ) )
        {
            s19a_800D3CFC( work );
            if ( ZAKO14Command.alert_mode != 0 )
            {
                work->pad.sound = 246;
            }
            else
            {
                work->pad.sound = 240;
            }
            work->alert_level = 255;
        }
        break;
    case 12:
        if ( s19a_800D48E0( work ) )
        {
            work->think1 = 1;
            work->think2 = 10;
            work->think3 = 23;
            work->pad.field_4 = 1;
            work->pad.sound = 240;
            work->count3 = 0;
            work->alert_level = 255;
        }
        break;
    case 13:
        if ( s19a_800D48E0( work ) )
        {
            s19a_800D3CFC( work );
            work->pad.sound = 240;
            work->alert_level = 255;
        }
        break;
    }
}

void s19a_800D5AB0( Work *work )
{
    int ret;

    switch ( work->think3 )
    {
    case 16:
        if ( s14e_800CD218( (char *)work ) )
        {
            work->think3 = 22;
            work->count3 = 0;
        }
        break;
    case 17:
        if ( s19a_800D4C7C( (char *)work ) )
        {
            work->think3 = 22;
            work->count3 = 0;
        }
        break;
    case 19:
        if ( s19a_800D4CD8( (char *)work ) )
        {
            work->think3 = 22;
            work->count3 = 0;
        }
        break;
    case 20:
        if ( s19a_800D4D3C( (char *)work ) )
        {
            work->think3 = 22;
            work->count3 = 0;
        }
        break;
    case 21:
        if ( s14e_800CD4A8( (char *)work ) )
        {
            work->think3 = 22;
            work->count3 = 0;
        }
        break;
    case 22:
        ret = s19a_800D4E04( work );
        if ( ret != 0 )
        {
            work->think3 = ret;
            work->count3 = 0;
        }
        break;
    }

    if ( ( ZAKO14Command.time / 4 ) % 4 == work->param.index )
    {
        if ( (unsigned char)work->param.next == 255 )
        {
            if ( work->current_addr != ZAKO14_PlayerAddress )
            {
                if ( work->chase_dis <= 4000 )
                {
                    if ( work->chase_dis < work->sn_dis )
                    {
                        s19a_800D3CFC( work );
                    }
                    else if ( work->vision.pad != 2 )
                    {
                        s19a_800D3CFC( work );
                    }
                }
                else
                {
                    if ( work->chase_dis < work->sn_dis )
                    {
                        s19a_800D3CFC( work );
                    }
                }
            }
        }
        else
        {
            if ( work->vision.pad != 2 )
            {
                if ( !HZD_InsideZone( work->control.map->hzd, &work->control.mov, (unsigned char)work->param.next ) )
                {
                    s19a_800D3CFC( work );
                }
            }
        }
    }

    if ( work->vision.pad == 2 )
    {
        s19a_800D65D4();
        work->alert_level = 255;
    }
}

void s19a_800D5CB4( Work *work )
{
    int ret;

    switch ( work->think3 )
    {
    case 14:
        s10a_800CC480( work );
        if ( s03d_800D3184( (char *)work ) )
        {
            work->think3 = 15;
            work->count3 = 0;
        }
        break;
    case 15:
        ret = s14e_800CD184( (char *)work );
        if ( ret < 0 )
        {
            work->think3 = 14;
            work->count3 = 0;
        }
        else if ( ret > 0 )
        {
            work->think2 = 9;
            work->think3 = 22;
            work->count3 = 0;
        }
        break;
    }

    if ( work->sn_dis < work->chase_dis )
    {
        if ( !( work->chase_dis < 7000 && work->vision.pad != 2 ) )
        {
            work->think2 = 9;
            work->think3 = 22;
            work->count3 = 0;
        }
    }

    if ( work->vision.pad == 2 )
    {
        work->alert_level = 255;
    }

    s19a_800D65D4();
}

void s19a_800D5DAC( Work *work )
{
    if ( work->think3 == 23 && s03d_800D3184( (char *)work ) )
    {
        work->think2 = 9;
        work->think3 = 22;
        work->count3 = 0;
    }

    if ( (unsigned char)work->param.next == 255 && ( (unsigned char)work->modetime[ 6 ] & 0x1 ) )
    {
        s19a_800D65D4();
        work->think2 = 7;
        work->think3 = 13;
        work->count3 = 0;
    }
    else if ( work->vision.pad == 2 )
    {
        work->think2 = 9;
        work->think3 = 22;
        work->count3 = 0;
    }
}

void s19a_800D5E58( Work *work )
{
    if ( s03d_800D3184( (char *)work ) )
    {
        work->think2 = 13;
        work->think3 = 24;
        work->think4 = 2;
        work->pad.field_4 = 0;
        work->count3 = 0;
    }

    if ( work->alert_level >= 2 || ( (unsigned char)work->modetime[ 6 ] & 0x2 ) )
    {
        s19a_800D3CE4( work );
    }

    if ( (unsigned char)work->modetime[ 6 ] & 0x1 )
    {
        if ( GM_NoisePower != 5 )
        {
            s10a_800CC4C8( work );
            s19a_800D6620();
            work->think2 = 7;
            work->think3 = 12;
            work->count3 = 0;
        }
    }

    if ( (unsigned char)work->modetime[ 6 ] & 0x10 )
    {
        s19a_800D3F88( work );
        work->pad.field_4 = 0;
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x4 )
    {
        s19a_800D3E9C( work );
        work->pad.field_4 = 0;
    }
}

void s19a_800D5F50( Work *work )
{
    s10a_800CC480( work );
    if ( s03d_800D3184( (char *)work ) || work->sn_dis < work->chase_dis || GM_AlertLevel == 100 )
    {
        work->think2 = 13;
        work->think3 = 24;
        work->think4 = 2;
        work->pad.field_4 = 0;
        work->count3 = 0;
    }

    if ( work->alert_level >= 2 || ( (unsigned char)work->modetime[ 6 ] & 0x2 ) )
    {
        s19a_800D3CE4( work );
    }

    if ( (unsigned char)work->modetime[ 6 ] & 0x1 )
    {
        if ( GM_NoisePower != 5 )
        {
            s10a_800CC4C8( work );
            s19a_800D6620();
            work->think2 = 7;
            work->think3 = 12;
            work->count3 = 0;
        }
    }

    if ( (unsigned char)work->modetime[ 6 ] & 0x10 )
    {
        s19a_800D3F88( work );
        work->pad.field_4 = 0;
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x4 )
    {
        s19a_800D3E9C( work );
        work->pad.field_4 = 0;
    }
}

void s19a_800D607C( Work *work )
{
    switch ( work->think3 )
    {
    case 24:
        s19a_800D4F38( work );
        break;
    case 25:
        s19a_800D40CC( work );
        break;
    case 26:
        s19a_800D4FB4( work );
        break;
    }

    if ( work->alert_level >= 2 || ( (unsigned char)work->modetime[ 6 ] & 0x2 ) )
    {
        s19a_800D3CE4( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x1 )
    {
        if ( GM_NoisePower != 5 )
        {
            s10a_800CC4C8( work );
            s19a_800D6620();
            work->think2 = 7;
            work->think3 = 12;
            work->count3 = 0;
        }
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x10 )
    {
        s19a_800D3F88( work );
    }
    else if ( (unsigned char)work->modetime[ 6 ] & 0x4 )
    {
        s19a_800D3E9C( work );
    }
}

void s19a_800D61A4( Work *work )
{
    switch ( work->think2 )
    {
    case 6:
        s19a_800D5030( work );
        break;
    case 0:
        s19a_800D5210( work );
        break;
    case 1:
        work->control.radar_atr |= 0x1000;
        s19a_800D5624( work );
        break;
    case 2:
        work->control.radar_atr |= 0x1000;
        s19a_800D5484( work );
        break;
    case 3:
        work->control.radar_atr |= 0x1000;
        s19a_800D53B8( work );
        break;
    case 4:
        work->control.radar_atr |= 0x1000;
        s19a_800D53C0( work );
        break;
    case 5:
        work->control.radar_atr |= 0x1000;
        s19a_800D57F4( work );
        break;
    case 7:
        work->control.radar_atr |= 0x1000;
        s19a_800D59B8( work );
        break;
    }

    if ( ZAKO14Command.alert_mode != 0 )
    {
        s19a_800D3D6C( work );
    }
}

void s19a_800D62D0( Work *work )
{
    switch ( work->think2 )
    {
    case 8:
        s19a_800D5CB4( work );
        break;
    case 9:
        s19a_800D5AB0( work );
        break;
    case 10:
        s19a_800D5DAC( work );
        break;
    case 7:
        s19a_800D59B8( work );
        break;
    }

    if ( ZAKO14Command.alert_mode != 1 )
    {
        s19a_800D3DD8( work );
    }
}

void s19a_800D6388( Work *work )
{
    switch ( work->think2 )
    {
    case 11:
        s19a_800D5E58( work );
        break;
    case 12:
        s19a_800D5F50( work );
        break;
    case 13:
        s19a_800D607C( work );
        break;
    case 5:
        s19a_800D57F4( work );
        break;
    case 4:
        s19a_800D53C0( work );
        break;
    case 7:
        s19a_800D59B8( work );
        break;
    }

    if ( ZAKO14Command.alert_mode == 1 )
    {
        s19a_800D3D6C( work );
    }

    if ( ZAKO14Command.alert_mode == 0 )
    {
        ZAKO14Command.field_10C |= 1;
        work->think1 = 0;
        work->think2 = 6;
        work->think3 = 3;
        work->count3 = 0;
    }
}

void Zako11EThink_800D99B8( Work *work )
{
    work->pad.dir = -1;
    work->pad.press = 0;

    switch ( work->think1 )
    {
    case 0:
        work->act.field_1E = 1;
        s19a_800D61A4( work );
        break;
    case 1:
        work->act.field_1E = 1;
        s19a_800D62D0( work );
        break;
    case 2:
        work->act.field_1E = 0;
        s19a_800D6388( work );
        break;
    }

    if ( ZAKO14_GameFlag > 0 )
    {
        work->alert_level = 255;
    }
    else
    {
        work->alert_level = 0;
        work->control.radar_atr = 0;
    }
}

