#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

#define BODY_DATA   GV_StrCode("19b_o1")
#define BODY_FLAG   ( DG_FLAG_TEXT|DG_FLAG_TRANS|DG_FLAG_SHADE|DG_FLAG_GBOUND\
                    |DG_FLAG_ONEPIECE)

typedef struct _Work {
    GV_ACT  actor;
    CONTROL control;
    OBJECT  body;
    MATRIX  light[2];
    TARGET *target;
    MATRIX  world;
    int     side;
    int     dist;
} Work;

/*---------------------------------------------------------------------------*/

extern void *NewGlassSplash3( MATRIX * );

static VECTOR s19b_dword_800C3730 = {2048, 2048, 2048};
static SVECTOR s19b_dword_800C3740 = {0, 1062, 1625};
static SVECTOR s19b_dword_800C3748 = {0, 1062, 375};

/*---------------------------------------------------------------------------*/

static void Act(Work *work)
{
    MATRIX   world;
    CONTROL *control;
    TARGET  *trg;
    int      dead;

    dead = 0;

    control = &work->control;
    trg = work->target;
    if (trg->damaged & TARGET_POWER)
    {
        trg->damaged &= ~TARGET_POWER;

        if (trg->vital < 0)
        {
            trg->vital = 255;
            DG_InvisibleObjs(work->body.objs);
            work->target->class = TARGET_AVAIL;
            dead = 1;
            GM_SeSet(&control->mov, 179);
        }
    }

    GV_AddVec3(&control->mov, &Takabe_JeepSystem.pos, &control->mov);

    work->dist += Takabe_JeepSystem.pos.vz;
    if (work->dist > 32000)
    {
        GV_DestroyActor(work);
        return;
    }

    work->world.t[0] = control->mov.vx;
    work->world.t[1] = control->mov.vy;
    work->world.t[2] = control->mov.vz;

    GM_ActControl(control);
    GM_ActObject2(&work->body);
    ScaleMatrix(&work->body.objs->world, &s19b_dword_800C3730);

    if (dead == 1)
    {
        world = work->body.objs->world;
        NewGlassSplash3(&world);

        world = work->body.objs->world;
        RotMatrixY(1024, &world);
        NewGlassSplash3(&world);

        world = work->body.objs->world;
        RotMatrixY(3072, &world);
        NewGlassSplash3(&world);
    }

    GM_MoveTarget(trg, &work->control.mov);
}

static void Die(Work *work)
{
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body);
    GM_FreeTarget(work->target);
}

static void InitTarget(Work *work)
{
    SVECTOR size;
    SVECTOR force;
    DG_MDL *model;
    TARGET* trg;

    model = work->body.objs->def->models;

    size.vx = (model->ux - model->lx) / 4;
    size.vy = (model->uy - model->ly) / 4 + 100;
    size.vz = (model->uz - model->lz) / 4;

    force = DG_ZeroVector;

    trg = work->target = GM_AllocTarget();
    GM_SetTarget(trg, ( TARGET_POWER | TARGET_SEEK ), ENEMY_SIDE, &size);
    GM_SetPowerTarget(trg, POWER_DECREASE, -1, 3, 0, &force);
    GM_MoveTarget(trg, &work->control.mov);
}

static int GetResources(Work *work, int name, SVECTOR *pos)
{
    CONTROL *control;
    OBJECT  *body;

    control = &work->control;
    if (GM_InitControl(control, name, GM_CurrentMap) < 0)
    {
        return -1;
    }

    GM_ConfigControlHazard(control, -1, -2, -1);
    GM_ConfigControlInterp(control, 0);

    work->world = DG_ZeroMatrix;

    control->mov = *pos;
    control->turn = control->rot = DG_ZeroVector;

    if ( work->side == PLAYER_SIDE )
    {
        control->rot.vy = 2048;
        control->turn.vy = 2048;
    }

    control->step = DG_ZeroVector;

    work->dist = pos->vz;
    if (work->dist > 0)
    {
        work->dist -= 65536;
    }

    body = &work->body;
    GM_InitObject(body, BODY_DATA, BODY_FLAG, 0);
    GM_ConfigObjectLight(body, work->light);
    GM_ConfigObjectStep(body, &control->step);

    InitTarget(work);
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewJeepGlass( int name, SVECTOR *pos, int side )
{
    SVECTOR vec;
    Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "jeep_gls.c" );

        work->side = side;
        if ( side == NO_SIDE )
        {
            GV_AddVec3( pos, &s19b_dword_800C3740, &vec );
        }
        else
        {
            GV_AddVec3( pos, &s19b_dword_800C3748, &vec );
        }

        if ( GetResources( work, name, &vec ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}
