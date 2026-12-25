#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

#define MAX_SMOKE 4

typedef struct _Work
{
    GV_ACT  actor;
    SVECTOR pos[MAX_SMOKE];
    u_char  phase[MAX_SMOKE];
    int     count;
    int     timer;
} Work;

/*---------------------------------------------------------------------------*/

extern void AN_Smoke_800CE55C(SVECTOR *pos);

/*---------------------------------------------------------------------------*/

static void Act(Work *work)
{
    int i;

    for (i = 0; i < work->count; i++)
    {
        if ((work->timer % 8) == work->phase[i])
        {
            AN_Smoke_800CE55C(&work->pos[i]);
        }
    }

    work->timer++;
}

static void Die(Work *work)
{
}

static int ReadPositions(char *opt, SVECTOR *out)
{
    int   count;
    char *res;

    count = 0;

    while ((res = GCL_NextStr()) && count < MAX_SMOKE)
    {
        GCL_StrToSV(res, (short *)out);
        out++;
        count++;
    }

    return count;
}

static int GetResources(Work *work, int where)
{
    char *opt;
    int   i;

    opt = GCL_GetOption('p');
    if (opt == NULL)
    {
        return -1;
    }

    work->count = ReadPositions(opt, work->pos);
    if (work->count < 0)
    {
        return -1;
    }

    for (i = 0; i < work->count; i++)
    {
        work->phase[i] = i * (8 / work->count);
    }

    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewBlackSmoke(int name, int where, int argc, char **argv)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_USER, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, Act, Die, "b_smoke.c");

        if (GetResources(work, where) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }

    return (void *)work;
}
