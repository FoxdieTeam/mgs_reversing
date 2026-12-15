#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libgcl/libgcl.h"
#include "game/game.h"
#include "takabe/thing.h"

extern char  blast_data_8009F4B8[];
extern void  NewBlast( MATRIX *world, void *blast_data );
extern void      *s08b_bunsin2_800D594C( MATRIX *mat, int flag, int time );
extern void      *s17a_800D2E68( MATRIX *mat, int flag, int time );

SVECTOR s17a_800C3560[ 2 ] = {
    { -875, 1000, 0, 0 },
    {  875, 1000, 0, 0 },
};

typedef struct _JDrumWork {
    GV_ACT   actor;
    int      where;
    CONTROL  control;
    OBJECT   body;
    char     pad184[ 0x40 ];
    SVECTOR  target_size;
    TARGET  *target;
    char     pad1D0[ 0x24 ];
    int      field_1F4;
    int      field_1F8;
    int      field_1FC;
    int      field_200;
    int      field_204;
    SVECTOR  min;
    SVECTOR  max;
    int      proc;
} JDrumWork;

void s17a_800CEF1C( DG_DEF *def, SVECTOR *min, SVECTOR *max )
{
    int     min_x, min_y, min_z;
    int     max_x, max_y, max_z;
    int     n_models;
    DG_MDL *mdl;

    min_x = min_y = min_z = 32767;
    max_x = max_y = max_z = -32768;

    n_models = *(int *)def;
    mdl = (DG_MDL *)( def + 1 );
    while ( n_models > 0 )
    {
        if ( mdl->lx < min_x )
        {
            min_x = mdl->lx;
        }
        if ( mdl->ly < min_y )
        {
            min_y = mdl->ly;
        }
        if ( mdl->lz < min_z )
        {
            min_z = mdl->lz;
        }
        if ( mdl->ux > max_x )
        {
            max_x = mdl->ux;
        }
        if ( mdl->uy > max_y )
        {
            max_y = mdl->uy;
        }
        if ( mdl->uz > max_z )
        {
            max_z = mdl->uz;
        }
        n_models--;
        mdl++;
    }

    min->vx = min_x;
    min->vy = min_y;
    min->vz = min_z;
    max->vx = max_x;
    max->vy = max_y;
    max->vz = max_z;
}

void s17a_800CEFFC( JDrumWork *work )
{
    TARGET  *target;
    CONTROL *ctrl;
    MATRIX   mat;

    target = work->target;
    GM_CurrentMap = work->where;
    ctrl = &work->control;

    if ( target->damaged & ( TARGET_POWER | TARGET_PUSH ) )
    {
        if ( target->vital < 0 || target->a_mode == 2 || ( target->damaged & TARGET_PUSH ) )
        {
            if ( work->proc != 0 )
            {
                GCL_ExecProc( work->proc, NULL );
            }

            DG_SetPos( &work->body.objs->world );
            DG_MovePos( &s17a_800C3560[ 0 ] );
            ReadRotMatrix( &mat );
            NewBlast( &mat, blast_data_8009F4B8 );
            mat.t[ 1 ] = 0;
            s08b_bunsin2_800D594C( &mat, 0, 150 );
            s17a_800D2E68( &mat, 0, 100 );

            DG_SetPos( &work->body.objs->world );
            DG_MovePos( &s17a_800C3560[ 1 ] );
            ReadRotMatrix( &mat );
            NewBlast( &mat, blast_data_8009F4B8 );
            mat.t[ 1 ] = 0;
            s08b_bunsin2_800D594C( &mat, 0, 150 );
            s17a_800D2E68( &mat, 0, 100 );

            GV_DestroyActor( &work->actor );
        }
        target->damaged &= ~( TARGET_POWER | TARGET_PUSH );
    }

    GM_ActControl( ctrl );
    GM_ActObject2( &work->body );
    GM_MoveTarget( target, &work->control.mov );
    GM_PushTarget( target );

    {
        GV_MSG *msg = ctrl->msg;
        if ( msg->message_len != 0 && msg->message[ 0 ] == 0xC39B )
        {
            target->vital = -1;
            target->a_mode = 2;
            target->damaged |= TARGET_POWER;
        }
    }
}

void s17a_800CF1BC( JDrumWork *work )
{
    GM_FreeControl( &work->control );
    DG_FreePreshade( work->body.objs );
    GM_FreeObject( &work->body );
    GM_FreeTarget( work->target );
}

void s17a_800CF204( JDrumWork *work )
{
    TARGET *target;

    work->target = target = GM_AllocTarget();
    work->target_size.vx = ( work->max.vx - work->min.vx ) / 4;
    work->target_size.vy = ( work->max.vy - work->min.vy ) / 4;
    work->target_size.vz = ( work->max.vz - work->min.vz ) / 4;

    GM_SetTarget( target, 0x1C, NO_SIDE, &work->target_size );
    GM_SetPowerTarget( target, POWER_DECREASE, -1, 20, 0, &DG_ZeroVector );

    work->field_200 = work->control.mov.vy;
    work->control.mov.vy -= work->min.vy;
    GM_MoveTarget( target, &work->control.mov );
}

int s17a_800CF2EC( JDrumWork *work, int name, int where )
{
    CONTROL *ctrl;
    char    *pos;
    char    *dir;
    OBJECT  *body;
    int      model;
    DG_LITS *lit;

    ctrl = &work->control;
    if ( GM_InitControl( ctrl, name, where ) < 0 )
    {
        return -1;
    }

    GM_ConfigControlHazard( ctrl, -1, -2, -1 );
    GM_ConfigControlInterp( ctrl, 0 );

    pos = GCL_GetOption( 'p' );
    dir = GCL_GetOption( 'd' );
    GM_ConfigControlString( ctrl, pos, dir );

    work->proc = THING_Gcl_GetInt( 'e' );
    work->field_204 = THING_Gcl_GetIntDefault( 'r', 500 );

    body = &work->body;
    model = THING_Gcl_GetInt( 'm' );
    GM_InitObject( body, model, 0x57, 0 );

    DG_SetPos2( &ctrl->mov, &work->control.rot );
    DG_PutObjs( body->objs );

    lit = ctrl->map->lit;
    DG_MakePreshade( body->objs, lit->lights, lit->n_lights );

    s17a_800CEF1C( body->objs->def, &work->min, &work->max );
    s17a_800CF204( work );

    work->where = where;
    work->field_1F8 = 0;
    work->field_1F4 = 0;
    work->field_1FC = 0;
    return 0;
}

void *s17a_800CF424( int name, int where, int argc, char **argv )
{
    JDrumWork *work;

    work = (JDrumWork *)GV_NewActor( 5, sizeof( JDrumWork ) );
    if ( work != NULL )
    {
        GV_SetNamedActor( &work->actor, s17a_800CEFFC, s17a_800CF1BC, "drum2.c" );
        if ( s17a_800CF2EC( work, name, where ) < 0 )
        {
            GV_DestroyActor( &work->actor );
            return NULL;
        }
    }
    return (void *)work;
}
