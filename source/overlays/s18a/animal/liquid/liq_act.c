#include "liquid.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

static void CheckDamage(Work *work)
{
    TARGET *target;
    int     damaged;

    target = work->target;
    damaged = target->damaged;

    work->damage_mode = 0;

    if (damaged & (TARGET_POWER | TARGET_CAPTURE))
    {
        work->damage_mode = target->a_mode;
    }
}

static void CheckPlayer(Work *work)
{
    SVECTOR diff;

    GV_SubVec3(&GM_PlayerPosition, &work->control.mov, &diff);
    diff.vy = 0;

    work->player_dir = GV_VecDir2(&diff);
    work->player_dist = GV_VecLen3(&diff);
}

void LiquidActionMain(Work *work)
{
    CheckPlayer(work);
    CheckDamage(work);
    LiquidThink(work);
    LIQUID_Action(work);
    LIQUID_ExecPutChars(work);
}
