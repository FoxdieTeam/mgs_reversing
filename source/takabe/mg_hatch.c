#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "anime/animconv/anime.h"
#include "takabe/spark2.h"

/*---------------------------------------------------------------------------*/

#define BODY_DATA   GV_StrCode( "rex_mhat" )
#define BODY_FLAG   (DG_FLAG_TEXT|DG_FLAG_TRANS|DG_FLAG_SHADE|DG_FLAG_GBOUND\
                    |DG_FLAG_ONEPIECE)

typedef struct _Work {
    GV_ACT         actor;
    int            map;
    OBJECT_NO_ROTS body;
    MATRIX         light[2];
    char           unused[32];
    SVECTOR        turn;
    SVECTOR        pos;
    SVECTOR        rot;
    SVECTOR        step;
    int            time;
} Work;

/*---------------------------------------------------------------------------*/

static SVECTOR Step = {0, 0, 300};

/*---------------------------------------------------------------------------*/

static void Act( Work *work )
{
    GM_SetCurrentMap( work->map );

    if ( work->time < 6 )
    {
        AN_RecoilSmoke( &work->pos );
    }

    GV_AddVec3( &work->pos, &work->step, &work->pos );
    GV_AddVec3( &work->rot, &work->turn, &work->rot );

    work->step.vx -= work->step.vx / 8;
    work->step.vz -= work->step.vz / 8;
    work->step.vy -= 40;

    work->turn.vx -= work->turn.vx / 16;
    work->turn.vy -= work->turn.vy / 16;
    work->turn.vz -= work->turn.vz / 16;

    if ( work->pos.vy < 0 )
    {
        work->pos.vy = -work->pos.vy - 100;
        work->step.vy = -work->step.vy / 4;

        work->step.vx -= work->step.vx / 4;
        work->step.vz -= work->step.vz / 4;

        work->rot = DG_ZeroVector;

        work->turn.vx -= work->turn.vx / 2;
        work->turn.vy -= work->turn.vy / 2;
        work->turn.vz -= work->turn.vz / 2;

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
        GV_DestroyActor( work );
    }

    work->time++;
}

static void Die( Work *work )
{
    GM_FreeObject( (OBJECT *)&work->body );
}

static int GetResources( Work *work, MATRIX *world )
{
    OBJECT_NO_ROTS *body;

    body = &work->body;
    GM_InitObjectNoRots( body, BODY_DATA, BODY_FLAG, 0 );
    GM_ConfigObjectLight( (OBJECT *)body, work->light );

    ApplyMatrixSV( world, &Step, &work->step );

    DG_COPY_VEC( &work->pos, (VECTOR *)world->t );
    work->turn.vx = GV_RandU( 256 );
    work->turn.vy = GV_RandS( 256 );
    work->turn.vz = GV_RandS( 256 );

    work->time = 0;
    work->map = GM_CurrentMap;

    NewSpark2( world );
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewMGHatch( MATRIX *world )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof( Work ) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "mg_hatch.c" );
        if ( GetResources( work, world ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}
