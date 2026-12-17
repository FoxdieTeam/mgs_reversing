#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "anime/animconv/anime.h"
#include "takabe/spark2.h"

/*---------------------------------------------------------------------------*/
/* mg_hatch.c -- Metal Gear REX hatch panel actor.                           */

typedef struct _Work
{
    GV_ACT         actor;      /* 0x00 */
    int            map;        /* 0x20 */
    OBJECT_NO_ROTS body;       /* 0x24 */
    MATRIX         light[ 2 ]; /* 0x48 */
    u_char         pad_88[ 0x20 ];
    SVECTOR        ang;        /* 0xA8 */
    SVECTOR        pos;        /* 0xB0 */
    SVECTOR        rot;        /* 0xB8 */
    SVECTOR        vel;        /* 0xC0 */
    int            time;       /* 0xC8 */
} Work;

static SVECTOR s17a_800C5430 = { 0, 0, 300 };

/*---------------------------------------------------------------------------*/

static void Act( Work *work )
{
    GM_SetCurrentMap( work->map );

    if ( work->time < 6 )
    {
        AN_RecoilSmoke( &work->pos );
    }

    GV_AddVec3( &work->pos, &work->vel, &work->pos );
    GV_AddVec3( &work->rot, &work->ang, &work->rot );

    work->vel.vx -= work->vel.vx / 8;
    work->vel.vz -= work->vel.vz / 8;
    work->vel.vy -= 40;

    work->ang.vx -= work->ang.vx / 16;
    work->ang.vy -= work->ang.vy / 16;
    work->ang.vz -= work->ang.vz / 16;

    if ( work->pos.vy < 0 )
    {
        work->pos.vy = -work->pos.vy - 100;

        work->vel.vy = -work->vel.vy / 4;
        work->vel.vx -= work->vel.vx / 4;
        work->vel.vz -= work->vel.vz / 4;

        work->rot = DG_ZeroVector;

        work->ang.vx -= work->ang.vx / 2;
        work->ang.vy -= work->ang.vy / 2;
        work->ang.vz -= work->ang.vz / 2;

        if ( work->pos.vy < 0 )
        {
            GV_DestroyActor( &work->actor );
        }
    }

    DG_SetPos2( &work->pos, &work->rot );
    GM_ActObject2( (OBJECT *)&work->body );

    if ( work->time > 60 )
    {
        if ( work->time & 1 )
        {
            DG_VisibleObjs( work->body.objs );
        }
        else
        {
            DG_InvisibleObjs( work->body.objs );
        }
    }

    if ( work->time > 80 )
    {
        GV_DestroyActor( &work->actor );
    }

    work->time++;
}

static void Die( Work *work )
{
    GM_FreeObject( (OBJECT *)&work->body );
}

static int GetResources( Work *work, MATRIX *mat )
{
    OBJECT_NO_ROTS *body;

    body = &work->body;

    GM_InitObjectNoRots( body, GV_StrCode( "rex_mhat" ), 0x6D, 0 );
    GM_ConfigObjectLight( (OBJECT *)body, work->light );

    ApplyMatrixSV( mat, &s17a_800C5430, &work->vel );

    work->pos.vx = mat->t[ 0 ];
    work->pos.vy = mat->t[ 1 ];
    work->pos.vz = mat->t[ 2 ];

    work->ang.vx = GV_RandU( 256 );
    work->ang.vy = GV_RandS( 256 );
    work->ang.vz = GV_RandS( 256 );

    work->time = 0;
    work->map = GM_CurrentMap;

    NewSpark2( mat );

    return 0;
}

void *NewMGHatch( MATRIX *mat )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof( Work ) );

    if ( work != NULL )
    {
        GV_SetNamedActor( &work->actor, Act, Die, "mg_hatch.c" );

        if ( GetResources( work, mat ) < 0 )
        {
            GV_DestroyActor( &work->actor );
            return NULL;
        }
    }

    return work;
}
