#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"

#include "bullet/blast.h"
#include "takabe/thing.h"

/*---------------------------------------------------------------------------*/

#define BODY_FLAG   (DG_FLAG_TEXT|DG_FLAG_PAINT|DG_FLAG_TRANS|DG_FLAG_BOUND\
                    |DG_FLAG_ONEPIECE)

#define TARGET_FLAG (TARGET_POWER|TARGET_PUSH|TARGET_SEEK)

typedef struct _Work {
    GV_ACT  actor;
    int     map;
    CONTROL control;
    OBJECT  body;
    char    unused1[64];
    SVECTOR target_size;
    TARGET *target;
    char    unused2[36];
    int     field_1F4;
    int     field_1F8;
    int     field_1FC;
    int     height;
    int     field_204;
    SVECTOR bound_min;
    SVECTOR bound_max;
    int     end_proc;
} Work;

/*---------------------------------------------------------------------------*/

extern void *NewDrumSmoke( MATRIX *world, int flag, int time );
extern void *NewDrumFire( MATRIX *world, int flag, int time );

/*---------------------------------------------------------------------------*/

extern BLAST_DATA blast_data_8009F4B8[];

static SVECTOR BlastPos[2] = {
    {-875, 1000, 0},
    {875, 1000, 0},
};

/*---------------------------------------------------------------------------*/

static void GetModelBound( DG_DEF *def, SVECTOR *min, SVECTOR *max )
{
    int lx, ly, lz, ux, uy, uz, i;
    DG_MDL *mdl;

    lx = ly = lz = 32767;
    ux = uy = uz = -32768;

    mdl = def->models;
    for ( i = def->n_models; i > 0; i-- )
    {
        lx = MIN( mdl->lx, lx );
        ly = MIN( mdl->ly, ly );
        lz = MIN( mdl->lz, lz );
        ux = MAX( mdl->ux, ux );
        uy = MAX( mdl->uy, uy );
        uz = MAX( mdl->uz, uz );
        mdl++;
    }

    min->vx = lx;
    min->vy = ly;
    min->vz = lz;
    max->vx = ux;
    max->vy = uy;
    max->vz = uz;
}

static void Act( Work *work )
{
    MATRIX world;
    TARGET *target;
    CONTROL *ctrl;

    target = work->target;
    ctrl = &work->control;

    GM_SetCurrentMap( work->map );

    if ( target->damaged & ( TARGET_POWER | TARGET_PUSH ) )
    {
        if ( target->vital < 0 || target->a_mode == 2 || ( target->damaged & TARGET_PUSH ) )
        {
            if ( work->end_proc != 0 )
            {
                GCL_ExecProc( work->end_proc, NULL );
            }

            DG_SetPos( &work->body.objs->world );
            DG_MovePos( &BlastPos[ 0 ] );
            ReadRotMatrix( &world );
            NewBlast( &world, blast_data_8009F4B8 );
            world.t[ 1 ] = 0;
            NewDrumSmoke( &world, 0, 150 );
            NewDrumFire( &world, 0, 100 );

            DG_SetPos( &work->body.objs->world );
            DG_MovePos( &BlastPos[ 1 ] );
            ReadRotMatrix( &world );
            NewBlast( &world, blast_data_8009F4B8 );
            world.t[ 1 ] = 0;
            NewDrumSmoke( &world, 0, 150 );
            NewDrumFire( &world, 0, 100 );

            GV_DestroyActor( work );
        }

        target->damaged &= ~( TARGET_POWER | TARGET_PUSH );
    }

    GM_ActControl( ctrl );
    GM_ActObject2( &work->body );
    GM_MoveTarget( target, &work->control.mov );
    GM_PushTarget( target );

    if ( ctrl->msg->message_len != 0 && ctrl->msg->message[ 0 ] == HASH_DESTROY )
    {
        target->vital = -1;
        target->a_mode = 2;
        target->damaged |= TARGET_POWER;
    }
}

static void Die( Work *work )
{
    GM_FreeControl( &work->control );
    DG_FreePreshade( work->body.objs );
    GM_FreeObject( &work->body );
    GM_FreeTarget( work->target );
}

static void InitTarget( Work *work )
{
    TARGET *trg;

    work->target = trg = GM_AllocTarget();
    work->target_size.vx = ( work->bound_max.vx - work->bound_min.vx ) / 4;
    work->target_size.vy = ( work->bound_max.vy - work->bound_min.vy ) / 4;
    work->target_size.vz = ( work->bound_max.vz - work->bound_min.vz ) / 4;

    GM_SetTarget( trg, TARGET_FLAG, NO_SIDE, &work->target_size );
    GM_SetPowerTarget( trg, POWER_DECREASE, -1, 20, 0, &DG_ZeroVector );

    work->height = work->control.mov.vy;
    work->control.mov.vy -= work->bound_min.vy;
    GM_MoveTarget( trg, &work->control.mov );
}

static int GetResources( Work *work, int name, int map )
{
    CONTROL *ctrl;
    OBJECT *body;
    DG_LITS *lit;

    ctrl = &work->control;
    if ( GM_InitControl( ctrl, name, map ) < 0 ) return -1;

    GM_ConfigControlHazard( ctrl, -1, -2, -1 );
    GM_ConfigControlInterp( ctrl, 0 );

    GM_ConfigControlString( ctrl, GCL_GetOption( 'p' ), GCL_GetOption( 'd' ) );

    work->end_proc = THING_Gcl_GetInt( 'e' );
    work->field_204 = THING_Gcl_GetIntDefault( 'r', 500 );

    body = &work->body;
    GM_InitObject( body, THING_Gcl_GetInt( 'm' ), BODY_FLAG, 0 );

    DG_SetPos2( &ctrl->mov, &work->control.rot );
    DG_PutObjs( body->objs );

    lit = ctrl->map->lit;
    DG_MakePreshade( body->objs, lit->lights, lit->n_lights );

    GetModelBound( body->objs->def, &work->bound_min, &work->bound_max );
    InitTarget( work );

    work->map = map;
    work->field_1F8 = 0;
    work->field_1F4 = 0;
    work->field_1FC = 0;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewDrum2( int name, int where, int argc, char **argv )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof( Work ) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "drum2.c" );
        if ( GetResources( work, name, where ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}
