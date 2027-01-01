#include "mgstype.h"
#include "libgv/libgv.h"
#include "libgcl/libgcl.h"

extern void AN_Smoke_800CE55C(SVECTOR *pos);

typedef struct _Work
{
    GV_ACT        actor;
    SVECTOR       pos[4];
    unsigned char timing[4];
    int           count;
    int           frame;
} Work;

static void Act(Work *work)
{
    int i;

    for (i = 0; i < work->count; i++)
    {
        if (work->frame % 8 == work->timing[i])
        {
            AN_Smoke_800CE55C(&work->pos[i]);
        }
    }
    work->frame++;
}

static void Die(Work *work)
{
}

static int GetPos(unsigned char *opt, SVECTOR *out)
{
    int   count;
    char *param;

    count = 0;
    while ((param = GCL_NextStr()) != NULL)
    {
        if (count >= 4)
        {
            break;
        }
        GCL_StrToSV(param, (short *)out);
        out++;
        count++;
    }
    return count;
}

static int GetResources(Work *work, int map)
{
    unsigned char *opt;
    int            i;

    opt = GCL_GetOption('p');
    if (opt == NULL || (work->count = GetPos(opt, work->pos)) < 0)
    {
        return -1;
    }

    for (i = 0; i < work->count; i++)
    {
        work->timing[i] = i * (8 / work->count);
    }

    return 0;
}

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
    return work;
}
