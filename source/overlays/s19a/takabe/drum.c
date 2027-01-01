#include "mgstype.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libgcl/libgcl.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "bullet/blast.h"
#include "takabe/thing.h"

#define BODY_DATA 0xFAEE
#define BODY_FLAG (DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE | DG_FLAG_BOUND | DG_FLAG_ONEPIECE)

typedef struct _Work {
    GV_ACT   actor;
    int      where;
    CONTROL  control;
    OBJECT   body;
    MATRIX   light[ 2 ];
    SVECTOR  target_size;
    TARGET  *target;
    TARGET  *target2;
    char     pad1D4[ 0x20 ];
    HOMING  *hom;
    int      field_1F8;
    int      field_1FC;
    int      field_200;
    int      field_204;
    int      field_208;
    int      n_segs;
    HZD_HDL *hzd;
    HZD_SEG  segs[ 8 ];
    int      end_proc;
    int      bounce_cnt;
    int      has_force;
    SVECTOR  rot_spd;
    SVECTOR  force;
} Work;

extern BLAST_DATA blast_data_8009F4B8[];
extern void      *NewDrumSmoke( MATRIX *mat, int flag, int time );
extern void      *NewDrumFire( MATRIX *mat, int flag, int time );

SVECTOR s19a_800C37BC[ 8 ] = {
    { -500,    0, -250 }, { -250, 1000, -500 },
    {  250,    0, -500 }, {  500, 1000, -250 },
    {  500,    0,  250 }, {  250, 1000,  500 },
    { -250,    0,  500 }, { -500, 1000,  250 },
};

SVECTOR s19a_800C37FC[ 4 ] = {
    { -250, -500, -250 }, {  250,  500, -250 },
    { -250, -500,  250 }, {  250,  500,  250 },
};

void s19a_800D7E50( Work *work )
{
    MATRIX   mat;
    CONTROL *ctrl;
    TARGET  *target;
    int      changed;
    OBJECT  *body;
    HZD_SEG *seg;
    int      n;
    int      i;
    SVECTOR *p1;
    SVECTOR *p2;

    ctrl = &work->control;
    GM_CurrentMap = work->where;
    DG_GetLightMatrix( &ctrl->mov, work->light );

    changed = 0;

    if ( work->field_200 == 0 )
    {
        GM_ConfigControlAttribute( ctrl, RADAR_VISIBLE );
    }
    else
    {
        GM_ConfigControlAttribute( ctrl, RADAR_OFF );
    }

    target = work->target;
    if ( target->damaged & TARGET_POWER )
    {
        target->damaged &= ~TARGET_POWER;
        if ( work->field_200 == 0 )
        {
            if ( target->vital < 0 || target->a_mode == 2 )
            {
                work->field_1FC = 1;
                work->field_200 = 1;
                target->vital = 255;
                work->hom->flag = 0;
                target->class = TARGET_AVAIL;
            }
        }
    }

    if ( work->field_200 != 0 )
    {
        if ( work->field_200 < 7 )
        {
            work->field_200++;
        }
        else if ( work->field_200 == 7 )
        {
            body = &work->body;
            work->field_200 = 8;
            GM_FreeObject( body );
            GM_InitObject( body, 0xFAEF, 0x5D, 0 );
            GM_ConfigObjectJoint( body );
            GM_ConfigObjectLight( body, work->light );
            GM_ConfigObjectStep( body, &ctrl->step );

            ctrl->mov.vy = work->field_208 - body->objs->def->models[ 0 ].ly;
            ctrl->height = -body->objs->def->models[ 0 ].ly;
            ctrl->grounded = 0;

            n = work->n_segs;
            seg = work->segs;
            while ( n > 0 )
            {
                HZD_DequeueDynamicSegment( work->hzd, seg++ );
                n--;
            }

            changed = 1;
            if ( work->end_proc != 0 )
            {
                GCL_ExecProc( work->end_proc, NULL );
            }

            GM_ConfigControlHazard( ctrl, ctrl->height, 400, 400 );

            if ( work->has_force == 0 )
            {
                ctrl->step.vy = GV_RandU( 128 ) + 150;
                ctrl->step.vx = GV_RandS( 128 );
                ctrl->step.vz = GV_RandS( 128 );
            }
            else
            {
                ctrl->step = work->force;
            }

            ctrl->seg_flag = 4;
            work->rot_spd.vx = 0;
            work->rot_spd.vy = GV_RandS( 128 );
            work->rot_spd.vz = GV_RandS( 128 );
            work->field_204 = 1;
            work->bounce_cnt = 0;
        }
        else if ( work->field_204 != 0 )
        {
            GV_AddVec3( &work->rot_spd, &ctrl->turn, &ctrl->turn );
            if ( ctrl->grounded != 0 )
            {
                work->bounce_cnt++;
                ctrl->grounded = 0;
                ctrl->step.vy = -ctrl->step.vy / 2;
                ctrl->step.vx /= 2;
                ctrl->step.vz /= 2;
                if ( ctrl->step.vy < 20 )
                {
                    GM_ConfigControlHazard( ctrl, -1, 0, -1 );
                    work->field_204 = 0;
                }
            }

            ctrl->step.vy -= 20;

            if ( work->bounce_cnt >= 3 )
            {
                if ( ctrl->rot.vz < 2048 )
                {
                    ctrl->turn.vz = 1024;
                }
                else
                {
                    ctrl->turn.vz = 3072;
                }
            }

            ctrl->rot = ctrl->turn;

            mat = DG_ZeroMatrix;
            RotMatrixY( ctrl->rot.vy, &mat );

            seg = work->segs;
            for ( i = 0; i < 4; i++ )
            {
                p1 = &s19a_800C37FC[ i ];
                p2 = &s19a_800C37FC[ ( i + 1 ) & 3 ];
                mat.t[ 0 ] = ctrl->mov.vx;
                mat.t[ 1 ] = ctrl->mov.vy;
                mat.t[ 2 ] = ctrl->mov.vz;
                THING_Hzd_800C45C4( seg, &mat, p1, p2 );
                HZD_QueueDynamicSegment2( work->hzd, seg++, 0x144 );
            }
            work->n_segs = 4;
        }
    }

    GM_ActControl( ctrl );
    GM_ActObject2( &work->body );

    if ( changed != 0 )
    {
        NewBlast( &work->body.objs->world, blast_data_8009F4B8 );
        NewDrumSmoke( &work->body.objs->world, 0, 100 );
        NewDrumFire( &work->body.objs->world, 0, 55 );
        NewDrumSmoke( &work->body.objs->world, 1, 200 );
    }

    GM_MoveTarget( target, &work->control.mov );
}

void s19a_800D833C( Work *work )
{
    int      n;
    HZD_SEG *seg;

    n = work->n_segs;
    seg = work->segs;
    while ( n > 0 )
    {
        HZD_DequeueDynamicSegment( work->hzd, seg++ );
        n--;
    }

    GM_ResetHomingTarget( work->hom );
    GM_FreeControl( &work->control );
    GM_FreeObject( &work->body );
    GM_FreeTarget( work->target );
    GM_FreeTarget( work->target2 );
}

void s19a_800D83CC( Work *work )
{
    TARGET  *target;
    TARGET  *target2;
    DG_MDL  *mdl;
    SVECTOR *size;

    target = GM_AllocTarget();
    work->target = target;
    target2 = GM_AllocTarget();
    work->target2 = target2;

    mdl = &work->body.objs->def->models[ 0 ];
    size = &work->target_size;
    work->target_size.vx = 550;
    work->target_size.vy = ( mdl->uy - mdl->ly ) / 2 + 10;
    work->target_size.vz = 550;

    GM_SetTarget( target, TARGET_POWER | TARGET_SEEK, ENEMY_SIDE, size );
    GM_SetTarget( target2, TARGET_POWER | TARGET_SEEK, PLAYER_SIDE, size );
    GM_SetPowerTarget( target, POWER_DECREASE, -1, 150, 0, &DG_ZeroVector );
    GM_SetPowerTarget( target2, POWER_DECREASE, -1, 150, 0, &DG_ZeroVector );

    work->field_208 = work->control.mov.vy;
    work->control.mov.vy -= mdl->ly;
    GM_MoveTarget( target, &work->control.mov );
    GM_MoveTarget( target2, &work->control.mov );
    target2->class = TARGET_AVAIL;
}

int s19a_800D8504( Work *work, int name, int where )
{
    MATRIX   mat;
    CONTROL *ctrl;
    char    *pos;
    char    *dir;
    OBJECT  *body;
    HOMING  *hom;
    HZD_SEG *seg;
    int      min_y;
    int      max_y;
    int      i;
    SVECTOR *p1;
    SVECTOR *p2;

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

    work->end_proc = THING_Gcl_GetInt( 'e' );
    if ( GCL_GetOption( 'f' ) )
    {
        GCL_StrToSV( GCL_NextStr(), (short *)&work->force );
        work->has_force = 1;
    }

    body = &work->body;
    GM_InitObject( body, BODY_DATA, BODY_FLAG, 0 );
    GM_ConfigObjectLight( body, work->light );

    s19a_800D83CC( work );

    hom = GM_SetHomingTarget( &body->objs->world, ctrl );
    work->hom = hom;
    if ( hom != NULL )
    {
        hom->flag = 1;
    }

    seg = work->segs;
    work->hzd = GM_GetMap( where )->hzd;
    DG_SetPos2( &ctrl->mov, &work->control.rot );
    ReadRotMatrix( &mat );

    min_y = work->body.objs->def->models[ 0 ].ly;
    max_y = work->body.objs->def->models[ 0 ].uy;
    for ( i = 0; i < 8; i++ )
    {
        p1 = &s19a_800C37BC[ i ];
        p2 = &s19a_800C37BC[ ( i + 1 ) & 7 ];
        p1->vy = min_y;
        p2->vy = max_y;
        THING_Hzd_800C45C4( seg, &mat, p1, p2 );
        HZD_QueueDynamicSegment2( work->hzd, seg++, 0x100 );
    }

    work->n_segs = 8;
    work->where = where;
    work->field_200 = 0;
    work->field_1FC = 0;
    work->field_204 = 0;
    return 0;
}

void *NewDrum( int name, int where, int argc, char **argv )
{
    Work *work;

    work = (Work *)GV_NewActor( GV_ACTOR_USER, sizeof( Work ) );
    if ( work != NULL )
    {
        GV_SetNamedActor( &work->actor, (GV_ACTFUNC)s19a_800D7E50, (GV_ACTFUNC)s19a_800D833C, "drum.c" );
        if ( s19a_800D8504( work, name, where ) < 0 )
        {
            GV_DestroyActor( &work->actor );
            return NULL;
        }
    }
    return (void *)work;
}
