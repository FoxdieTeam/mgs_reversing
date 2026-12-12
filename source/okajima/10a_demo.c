#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "weapon/weapon.h"

/*---------------------------------------------------------------------------*/

typedef struct _Work {
    GV_ACT  actor;
    int     name;
    int     map;
    SVECTOR pos;
    SVECTOR target;
    SVECTOR current;
    char    unused[16];
    int     time;
    int     item_save;
    int     weapon_save;
    int     end_proc;
} Work;

/*---------------------------------------------------------------------------*/

static void Approach( SVECTOR *from, SVECTOR *to, int length )
{
    from->vx = ( from->vx * ( length - 1 ) + to->vx ) / length;
    from->vy = ( from->vy * ( length - 1 ) + to->vy ) / length;
    from->vz = ( from->vz * ( length - 1 ) + to->vz ) / length;
}

static void SetCamera( Work *work )
{
    SVECTOR pos, trg, next;

    GV_PadData[ 0 ].status &= ~PAD_UP;
    GV_PadData[ 0 ].press = GV_PadData[ 0 ].status;

    GV_PadData[ 1 ].status &= ~PAD_UP;
    GV_PadData[ 1 ].press = GV_PadData[ 1 ].status;

    next.vy = work->current.vy + ( rsin( GV_Time * 64 ) - rsin( GV_Time * 31 ) / 2 - rsin( GV_Time * 180 ) / 2 ) / 32;
    next.vx = work->current.vx + ( rsin( GV_Time * 23 ) - rsin( GV_Time * 45 ) / 2 - rsin( GV_Time * 139 ) / 2 ) / 32;
    next.vz = work->current.vz;

    pos = work->pos;
    trg.vx = pos.vx + ( next.vx - pos.vx ) / 8;
    trg.vy = pos.vy + ( next.vy - pos.vy ) / 8;
    trg.vz = pos.vz + ( next.vz - pos.vz ) / 8;

    DG_MakeCameraMatrix( DG_Chanl( 0 ), &pos, &trg, 5000 );

    GM_Camera.interp_mode = 0;
    GM_Camera.zoom = 5000;

    gUnkCameraStruct2.position = pos;
    gUnkCameraStruct2.target = trg;
}

static void Act( Work *work )
{
    GM_SetCurrentMap( work->map );

    if ( ( GV_Time % 60 ) == 0 )
    {
        GM_SeSet2( 0, 63, 135 );
    }

    if ( work->time == 0 )
    {
        work->item_save = GM_Item;
        work->weapon_save = GM_Weapon;

        if ( GM_Item == IT_Scope
             || GM_Item == IT_Camera
             || GM_Item == IT_NVG
             || GM_Item == IT_ThermG )
        {
            GM_Item = IT_None;
        }

        if ( GM_Weapon == WP_Rifle
             || GM_Weapon == WP_Stinger )
        {
            GM_Weapon = WP_None;
        }

        work->current = GM_PlayerPosition;
        work->current.vy += 10000;
        work->target = work->current;
    }
    else if ( work->time < 20 )
    {
        work->target = GM_PlayerPosition;
        Approach( &work->current, &work->target, 16 );
    }
    else if ( work->time < 100 )
    {
        work->target = GM_PlayerPosition;
        Approach( &work->current, &work->target, 8 );
    }
    else if ( work->time < 190 )
    {
        work->target.vx = 1000;
        work->target.vy = -29000;
        work->target.vz = 20500;
        Approach( &work->current, &work->target, 8 );
    }
    else
    {
        GV_DestroyActor( work );
    }

    SetCamera( work );
    work->time++;
}

static void Die( Work *work )
{
    GM_GameStatus &= ~STATE_PADRELEASE;

    if ( work->weapon_save == WP_Rifle
         || work->weapon_save == WP_Stinger )
    {
        GM_Weapon = work->weapon_save;
    }

    if ( work->item_save == IT_Scope
         || work->item_save == IT_Camera
         || work->item_save == IT_NVG
         || work->item_save == IT_ThermG )
    {
        GM_Item = work->item_save;
    }

    GCL_ForceExecProc( work->end_proc, NULL );
}

static int GetResources( Work *work, int name, int where )
{
    char *opt;

    work->name = name;
    work->map = where;

    GM_CurrentMap = where;

    opt = GCL_GetOption( 'p' );
    if ( opt != NULL )
    {
        work->end_proc = GCL_StrToInt( opt );
    }

    work->pos.vy = -28000;
    work->time = 0;
    work->pos.vx = 0;
    work->pos.vz = -23000;

    NewRifleSightFast();

    GM_GameStatus |= STATE_PADRELEASE;
    GM_GameStatus |= STATE_RADAR_OFF | STATE_MENU_DISABLE | STATE_LIFE_OFF;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewStage10ADemo( int name, int where )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_PREV, sizeof( Work ) );
    if ( work != NULL )
    {
        GV_SetNamedActor( &work->actor, Act, Die, "10a_demo.c" );
        if ( GetResources( work, name, where ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}
