#include "mel10.h"

#include "takabe/fadeio.h" // for NewFadeInOut

/*---------------------------------------------------------------------------*/

#define BODY_DATA   GV_StrCode( "mel_wlf" )
#define BODY_FLAG   ( 0x22D )

#define MOTION_DATA GV_StrCode( "mel10ad" )

/*---------------------------------------------------------------------------*/

static SVECTOR ShadowPos[2] = {
    {500, 0, 1000},
    {-500, 0, 1000}
};

static SVECTOR TargetSize = {500, 500, 500};

static char SECTION(".bss") LifebarName[16];

/*---------------------------------------------------------------------------*/

static int GetSvecs( char *opt, SVECTOR *data )
{
    int   count;
    char *res;

    count = 0;

    while ( ( res = GCL_NextStr() ) != NULL )
    {
        GCL_StrToSV( res, (short *)data );
        data++;
        count++;
    }

    return count;
}

static void GetInts( char *opt, int *data )
{
    char *res;

    while ( ( res = GCL_NextStr() ) != NULL )
    {
        *data = GCL_StrToInt( res );
        data++;
    }
}

static void MoveShadow( Work *work )
{
    SVECTOR diff, rot, pos;
    SVECTOR off[ 2 ];
    SVECTOR *verts;

    rot = work->control.rot;
    rot.vy -= 512;

    pos = DG_ZeroVector;
    pos.vz = -150;

    DG_SetPos2( &DG_ZeroVector, &rot );
    DG_PutVector( ShadowPos, off, 2 );
    DG_PutVector( &pos, &pos, 1 );

    verts = work->shadow.vertices;
    GV_SubVec3( &work->control.mov, &pos, &diff );

    verts[ 0 ].vx = diff.vx + off[ 0 ].vx;
    verts[ 3 ].vx = diff.vx - off[ 0 ].vx;
    verts[ 0 ].vz = diff.vz + off[ 0 ].vz;
    verts[ 3 ].vz = diff.vz - off[ 0 ].vz;

    verts[ 1 ].vx = diff.vx + off[ 1 ].vx;
    verts[ 2 ].vx = diff.vx - off[ 1 ].vx;
    verts[ 1 ].vz = diff.vz + off[ 1 ].vz;
    verts[ 2 ].vz = diff.vz - off[ 1 ].vz;

    verts[ 0 ].vy = verts[ 1 ].vy = verts[ 2 ].vy = verts[ 3 ].vy =
        diff.vy - work->control.height;
}

static void InitPacks( POLY_FT4 *pack, DG_TEX *tex )
{
    setPolyFT4( pack );
    setSemiTrans( pack, 1 );
    DG_SetPacketTexture4( pack, tex );
}

static void UpdateLifebar( Work *work )
{
    int now, rest;

    work->life = GM_VitalityMax * work->life_ratio / 256;

    now = ( work->life / 8 ) * 8;
    if ( now < 0 ) now = 0;

    rest = work->life_rest;
    if ( now > rest ) rest = now;

    MENU_DrawBar2( 40, rest, now, GM_VitalityMax, &work->lifebar );

    if ( now < rest )
    {
        work->life_rest -= 8;
    }
}

static void InitLifebar( Work *work )
{
    MENU_BAR_CONF *lifebar;

    strcpy( LifebarName, "MERYL" );
    lifebar = &work->lifebar;
    lifebar->name = LifebarName;

    lifebar->color_l[ 0 ] = 31;
    lifebar->color_l[ 1 ] = 191;
    lifebar->color_l[ 2 ] = 95;

    lifebar->color_r[ 0 ] = 31;
    lifebar->color_r[ 1 ] = 191;
    lifebar->color_r[ 2 ] = 95;

    lifebar->height = 1;
}

static void Act( Work *work )
{
    CONTROL *ctrl;

    if ( work->voices[ 0 ] != -1 )
    {
        if ( GM_GameOverTimer != 0 && work->stream_stop == 0 )
        {
            work->stream_stop = 1;
            GM_StreamPlayStop();
        }

        if ( work->stream_stop == 0 && GM_StreamStatus() == 1 )
        {
            GM_StreamPlayStop();
        }
    }

    ctrl = &work->control;

    GM_SetCurrentMap( work->map );
    UpdateLifebar( work );

    if ( work->fade <= ( 256 - work->life_ratio ) )
    {
        work->fade++;

        if ( work->f7A8 != 0 )
        {
            work->fade = 255;
            work->life_rest = work->life = GM_VitalityMax * work->life_ratio / 256;
            work->target->vital = 1024;
        }
        else
        {
            work->life = GM_VitalityMax * ( 256 - work->fade ) / 256;
            work->target->vital = 1024;
        }
    }

    ML10_Act( work );
    MoveShadow( work );

    if ( work->state == 0 )
    {
        GM_ActControl( ctrl );
        GM_ActObject2( &work->body );

        if ( GM_Item == IT_ThermG )
        {
            DG_AmbientObjs( work->body.objs );
        }
        else
        {
            DG_UnAmbientObjs( work->body.objs );
        }

        DG_GetLightMatrix2( &ctrl->mov, work->light );
    }

    if ( work->state == 1 )
    {
        work->state = 2;
    }

    if ( work->state == 2 )
    {
        work->state = 3;
        work->time = 30;
        NewFadeInOut( 0, 20 );
    }

    if ( work->state == 3 )
    {
        if ( work->time-- < 0 )
        {
            GV_DestroyActor( work );
        }
    }
}

static int InitOption( Work *work, int name, int where )
{
    CONTROL *ctrl;
    OBJECT *body;
    char *opt;
    DG_PRIM *prim;
    DG_TEX  *tex;

    ctrl = &work->control;

    work->map = where;
    GM_CurrentMap = where;

    work->f7B4 = 0;

    if ( GM_InitControl( ctrl, name, where ) < 0 )
    {
        return -1;
    }

    GM_ConfigControlAttribute( ctrl, 5 );
    GM_ConfigControlHazard( ctrl, -1, -2, -1 );
    GM_ConfigControlInterp( ctrl, 4 );

    opt = GCL_GetOption( 'm' );
    if ( opt != NULL )
    {
        work->f7A8 = GCL_StrToInt( opt );
    }
    else
    {
        work->f7A8 = 0;
    }

    opt = GCL_GetOption( 'h' );
    if ( opt != NULL )
    {
        work->life_ratio = GCL_StrToInt( opt );
    }
    else
    {
        work->life_ratio = 128;
    }

    opt = GCL_GetOption( 'c' );
    if ( opt != NULL )
    {
        work->f7AC = GCL_StrToInt( opt );
    }
    else
    {
        work->f7AC = 10;
    }

    opt = GCL_GetOption( 'p' );
    if ( opt != NULL )
    {
        GetSvecs( opt, &work->control.mov );
    }

    opt = GCL_GetOption( 'd' );
    if ( opt != NULL )
    {
        GetSvecs( opt, &work->control.turn );
        work->control.rot = work->control.turn;
    }

    opt = GCL_GetOption( 'v' );
    if ( opt != NULL )
    {
        GetInts( opt, work->voices );
    }
    else
    {
        work->voices[0] = -1;
    }

    opt = GCL_GetOption( 'n' );
    if ( opt != NULL )
    {
        work->f780 = GCL_StrToInt( opt );
    }

    opt = GCL_GetOption( 'o' );
    if ( opt != NULL )
    {
        work->f784 = GCL_StrToInt( opt );
    }
    else
    {
        work->f784 = -1;
    }

    opt = GCL_GetOption( 'a' );
    if ( opt != NULL )
    {
        work->f788 = GCL_StrToInt( opt );
    }
    else
    {
        work->f788 = -1;
    }

    opt = GCL_GetOption( 'b' );
    if ( opt != NULL )
    {
        work->f78C = GCL_StrToInt( opt );
    }
    else
    {
        work->f78C = -1;
    }

    body = &work->body;
    GM_InitObject( body, BODY_DATA, BODY_FLAG, MOTION_DATA );
    GM_ConfigObjectJoint( body );
    GM_ConfigMotionControl( body, &work->m_ctrl, MOTION_DATA, work->m_segs, NULL, ctrl, work->rots );
    GM_ConfigObjectLight( body, work->light );

    ML10_Init( work );
    MoveShadow( work );

    work->shadow.prim = prim = GM_MakePrim( DG_PRIM_POLY_FT4, 1, work->shadow.vertices, NULL );
    if ( work->shadow.prim == NULL ) return -1;

    tex = DG_GetTexture( GV_StrCode( "shadow" ) );
    if ( tex == NULL ) return -1;

    InitPacks( prim->packs[ 0 ], tex );
    InitPacks( prim->packs[ 1 ], tex );

    setRGB0( (POLY_FT4 *)prim->packs[ 0 ], 50, 50, 50 );
    setRGB0( (POLY_FT4 *)prim->packs[ 1 ], 50, 50, 50 );

    NewFadeInOut( 1, 20 );

    work->state = 0;
    work->time = 0;
    work->f770 = 0;
    work->f774 = 0;
    work->f6B0 = 0;

    work->hom = GM_SetHomingTarget( &work->hom_mat, ctrl );
    work->hom->flag = 1;
    work->stream_stop = 0;

    return 0;
}

static void Die( Work *work )
{
    GM_FreeControl( &work->control );
    GM_FreeObject( &work->body );
    GM_FreePrim( work->shadow.prim );
    GM_FreeTarget( work->target );
    GM_FreeTarget( work->target2 );
    GM_ResetHomingTarget( work->hom );
}

static int InitTarget( Work *work )
{
    TARGET *target;

    work->target = target = GM_AllocTarget();
    if ( work->target == NULL ) return -1;

    GM_SetTarget( target, TARGET_FLAG, PLAYER_SIDE, &TargetSize );
    GM_SetPowerTarget( target, POWER_DECREASE, -1, GM_VitalityMax, 255, &DG_ZeroVector );
    GM_MoveTarget( target, &work->control.mov );

    work->target2 = target = GM_AllocTarget();
    if ( work->target2 == NULL ) return -1;

    GM_SetTarget( target, TARGET_FLAG, ENEMY_SIDE, &TargetSize );
    GM_SetPowerTarget( target, POWER_DECREASE, -1, GM_VitalityMax, 255, &DG_ZeroVector );
    GM_MoveTarget( target, &work->control.mov );

    return 0;
}

static int GetResources( Work *work, int name, int where )
{
    if ( InitOption( work, name, where ) < 0 )
    {
        return -1;
    }

    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewBloodyMeryl( int name, int where, int argc, char **argv )
{
    SVECTOR pos;
    Work *work;

    work = GV_NewActor( GV_ACTOR_PREV, sizeof( Work ) );
    if ( work != NULL )
    {
        GV_SetNamedActor( &work->actor, Act, Die, "mel10.c" );

        if ( GetResources( work, name, where ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }

        if ( InitTarget( work ) < 0 )
        {
            return NULL;
        }

        pos = work->target->center;
        pos.vy += 300;

        DG_SetPos2( &pos, &DG_ZeroVector );
        ReadRotMatrix( &work->hom_mat );

        if ( work->f7A8 == 0 )
        {
            work->life_rest = GM_VitalityMax;
        }

        InitLifebar( work );
        UpdateLifebar( work );
    }

    return (void *)work;
}
