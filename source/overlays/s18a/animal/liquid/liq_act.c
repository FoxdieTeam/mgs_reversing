#include "liquid.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

void s18a_liq_act_800CC73C(LiquidWork *work)
{
    TARGET *target;
    int     damaged;

    target = work->target;
    damaged = target->damaged;

    work->field_9B8 = 0;

    if (damaged & (TARGET_POWER | TARGET_CAPTURE))
    {
        work->field_9B8 = target->a_mode;
    }
}

void s18a_liq_act_800CC76C(LiquidWork *work)
{
    SVECTOR diff;

    GV_SubVec3(&GM_PlayerPosition, &work->control.mov, &diff);
    diff.vy = 0;

    work->field_9AC = GV_VecDir2(&diff);
    work->field_9B0 = GV_VecLen3(&diff);
}

void s18a_liq_act_800CC7BC(LiquidWork *work)
{
    s18a_liq_act_800CC76C(work);
    s18a_liq_act_800CC73C(work);
    s18a_liq_act_800D0D28(work);
    s18a_liq_act_800CC2A0(work);
    s18a_liq_act_800CC6DC(work);
}
