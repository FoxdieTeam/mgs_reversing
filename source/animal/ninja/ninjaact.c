#include "ninja.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

static void CheckDamage(Work *work)
{
    TARGET *trg;
    int damaged;

    trg = work->target;
    damaged = trg->damaged;

    work->damage_mode = 0;

    if (damaged & TARGET_POWER)
    {
        work->damage_mode = trg->a_mode;
    }
    else if (damaged & TARGET_CAPTURE)
    {
        if (trg->a_mode == 36)
        {
            work->damage_mode = 6;
        }
    }
}

static void CheckPlayer(Work *work)
{
    SVECTOR diff;
    SVECTOR *pos;
    MAP *map;

    pos = &work->control.mov;
    GV_SubVec3(&GM_PlayerPosition, pos, &diff);
    diff.vy = 0;

    work->player_dir = GV_VecDir2(&diff);
    work->player_dist = GV_VecLen3(&diff);
    work->player_visible = 0;

    if ((GV_Time & 3) == 0)
    {
        map = work->control.map;
        if (HZD_OnlineHazardCheck(map->hzd, &GM_PlayerPosition, pos, HZD_CHK_ALL, HZD_SEG_NO_NAVIGATE)
            || GM_OnlineTargetCheckAny(pos, &GM_PlayerPosition, map->index, &diff))
        {
            work->player_visible = 0;
            return;
        }

        work->player_visible = 1;
    }
}

/*---------------------------------------------------------------------------*/

void NinjaActionMain(Work *work)
{
    CheckPlayer(work);
    CheckDamage(work);
    NinjaThink(work);
    NINJA_Action(work);
    NINJA_ExecPutChars(work);
}
