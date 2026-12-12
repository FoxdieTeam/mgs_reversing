#include "equip.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

extern int       dword_8009F46C;

/*---------------------------------------------------------------------------*/
// Goggle Manager

typedef struct _Work
{
    GV_ACT  actor;
    int     type; // type of goggles (5 = night vision, 6 = thermal)
    int     time;
    GV_ACT *sight;
} Work;

/*---------------------------------------------------------------------------*/

static void Act(Work *work)
{
    if (GM_Camera.first_person != 0)
    {
        if (GM_Weapon == WP_Stinger ||
            GM_Weapon == WP_Rifle ||
            dword_8009F46C == 1 ||
            (GM_PlayerStatus & PLAYER_NOT_SIGHT))
        {
            work->time = 0;

            if (work->sight)
            {
                GV_DestroyOtherActor(work->sight);
                work->sight = NULL;
            }
        }
        else if (++work->time == 8)
        {
            work->sight = NewGoggleSight(work->type);
        }
    }
    else
    {
        if (work->sight)
        {
            GV_DestroyOtherActor(work->sight);
            work->sight = NULL;
        }

        work->time = 0;
    }
}

static void Die(Work *work)
{
    if (work->sight)
    {
        GV_DestroyOtherActor(work->sight);
    }
}

/*---------------------------------------------------------------------------*/

void *NewGoggleManager(int type)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_AFTER2, sizeof(Work));
    if (work)
    {
        GV_SetNamedActor(&work->actor, Act, Die, "gglmng.c");
        work->type = type;
        work->time = 0;
        work->sight = NULL;
    }

    return (void *)work;
}
