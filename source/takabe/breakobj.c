#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"

#include "anime/animconv/anime.h"
#include "takabe/thing.h"

void     Takabe_FreeObjs(DG_OBJS *objs);
DG_OBJS *Takabe_MakePreshade(int model, DG_LITS *lit);

/*---------------------------------------------------------------------------*/

typedef struct _Work
{
    GV_ACT  actor;
    int     where;
    int     name;
    OBJECT  object;
    MATRIX  light[2];
    TARGET *target;
    SVECTOR svec1;
    SVECTOR svec2;
    SVECTOR svec3;
    int     flag;
    int     raise;
    int     flag2;
    int     model;
    short   unused1;
    short   unused2;
} Work;

/*---------------------------------------------------------------------------*/

static unsigned short breakobj_msgs_800C36E8[2] = {HASH_DESTROY, HASH_RESTORE};
static SVECTOR        breakobj_svec_800C36EC = {100, 100, 100};

void BreakObj_800D5AC0(OBJECT *object, int model, int where, int flag);

/*---------------------------------------------------------------------------*/

static void Act(Work *work)
{
    SVECTOR svec;
    TARGET *target;
    int     flag;
    OBJECT *object;

    GM_CurrentMap = work->where;

    flag = THING_Msg_CheckMessage(work->name, 2, breakobj_msgs_800C36E8) == 0;

    if (work->flag2)
    {
        target = work->target;
        if ((target->damaged & TARGET_POWER) && !work->flag)
        {
            target->damaged &= ~TARGET_POWER;
            if (target->a_mode == 2)
            {
                work->flag = 1;
                svec = work->svec1;
                NewAnime_8005E090(&svec);
                flag |= 1;
            }
        }
        GM_MoveTarget(target, &work->svec3);
        target->damaged &= ~TARGET_PUSH;
    }

    if (flag)
    {
        object = &work->object;
        Takabe_FreeObjs(work->object.objs);
        DG_SetPos2(&work->svec1, &work->svec2);
        BreakObj_800D5AC0(object, work->model, work->where, 0x57);
        if (work->raise != 32767)
        {
            work->object.objs->objs[0].raise = work->raise;
        }
    }

    DG_SetPos2(&work->svec1, &work->svec2);
    GM_ActObject2(&work->object);
}

static void Die(Work *work)
{
    if (work->flag2)
    {
        GM_FreeTarget(work->target);
    }
    Takabe_FreeObjs(work->object.objs);
}

/*---------------------------------------------------------------------------*/

static void InitBreakTarget(Work *work)
{
    TARGET *target;

    if (work->flag2)
    {
        work->target = target = GM_AllocTarget();
        GM_SetTarget(target, 4, 2, &breakobj_svec_800C36EC);
        GM_SetPowerTarget(target, POWER_DECREASE, -1, 0, 0, &DG_ZeroVector);
        target->damaged = 0;
    }
}

static int GetResources(Work *work, int name, int where)
{
    DG_DEF  *def;
    OBJECT  *object;
    SVECTOR *svec1;
    SVECTOR *svec2;
    SVECTOR *svec3;
    int      model;

    svec1 = &work->svec1;

    work->name = name;
    GM_CurrentMap = where;
    work->where = where;

    THING_Gcl_GetSVector('p', svec1);

    svec2 = &work->svec2;
    THING_Gcl_GetSVector('d', svec2);

    work->flag2 = THING_Gcl_GetInt('a');

    object = &work->object;

    GCL_GetOption('m');
    model = GCL_StrToInt(GCL_NextStr());
    work->model = GCL_StrToInt(GCL_NextStr());

    DG_SetPos2(svec1, svec2);
    BreakObj_800D5AC0(object, model, work->where, 0x57);

    GM_ConfigObjectLight(object, work->light);
    InitBreakTarget(work);

    def = work->object.objs->def;
    svec3 = &work->svec3;

    svec3->vx = (def->ux - def->lx) / 2;
    svec3->vy = (def->uy - def->ly) / 2;
    svec3->vz = (def->uz - def->lz) / 2;

    GV_AddVec3(&work->svec3, svec1, svec3);

    work->flag = 0;
    work->unused1 = 0;

    if (GCL_GetOption('r'))
    {
        work->raise = GCL_StrToInt(GCL_NextStr());
        work->object.objs->objs[0].raise = work->raise;
    }
    else
    {
        work->raise = 32767;
    }

    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewBreakObject(int name, int where)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_USER, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, Act, Die, "breakobj.c");
        if (GetResources(work, name, where) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }
    return (void *)work;
}

void BreakObj_800D5AC0(OBJECT *object, int model, int where, int flag)
{
    GV_ZeroMemory(object, sizeof(OBJECT));

    object->flag = flag;
    object->map_name = where;
    object->objs = Takabe_MakePreshade(model, GM_GetMap(where)->lit);
    object->objs->flag = flag;
}
