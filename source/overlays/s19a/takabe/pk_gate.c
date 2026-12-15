#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "mgstype.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libgcl/libgcl.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "strcode.h"
#include "takabe/thing.h"

extern void     Takabe_FreeObjs(DG_OBJS *objs);
extern DG_OBJS *Takabe_ReshadeModel(DG_OBJS *objs, DG_LITS *lit);
extern void     s15c_dyncon_800D3EBC(OBJECT *obj, int id, int flag);

SVECTOR s19a_dword_800C392C = {2500, 2000, 500};
SVECTOR s19a_dword_800C3934 = {-500, 2000, -5000};
SVECTOR s19a_dword_800C393C = {-3500, 0, -5000};
SVECTOR s19a_dword_800C3944 = {1500, 4000, -5000};

typedef struct _GateWork
{
    GV_ACT   actor;                                     /* 0x000 */
    int      map;                                       /* 0x020 */
    OBJECT   body;                                      /* 0x024 */
    TARGET  *target;                                    /* 0x108 */
    HZD_HDL *hzd;                                       /* 0x10C */
    HZD_SEG  seg;                                       /* 0x110 */
    int      field_120;                                 /* 0x120 */
    int      field_124;                                 /* 0x124 */
} GateWork;

static void Act(GateWork *work)
{
    OBJECT *body;
    TARGET *target;
    int     map;

    map = work->map;
    GM_CurrentMap = map;

    if (work->field_124 == 0)
    {
        Takabe_ReshadeModel(work->body.objs, GM_GetMap(map)->lit);
        work->field_124 = 1;
    }

    target = work->target;
    if (target->damaged & TARGET_POWER)
    {
        target->damaged &= ~TARGET_POWER;

        if (target->a_mode == 2)
        {
            if (work->field_120 == 0)
            {
                work->field_120 = 1;
                body = &work->body;
                Takabe_FreeObjs(body->objs);
                s15c_dyncon_800D3EBC(body, GV_StrCode("19a_o1b"), 0x57);
                Takabe_ReshadeModel(body->objs, GM_GetMap(GM_CurrentMap)->lit);
                work->target->side = 3;
                work->seg.p1.x = 500;
            }
        }
    }

    DG_SetPos(&DG_ZeroMatrix);
    GM_ActObject2(&work->body);
}

static void Die(GateWork *work)
{
    HZD_DequeueDynamicSegment(work->hzd, &work->seg);
    Takabe_FreeObjs(work->body.objs);
    GM_FreeTarget(work->target);
}

static void InitTarget(GateWork *work)
{
    TARGET *target;

    target = GM_AllocTarget();
    work->target = target;

    GM_SetTarget(target, 0x14, 2, &s19a_dword_800C392C);
    GM_SetPowerTarget(target, 1, -1, 3, 0, &DG_ZeroVector);
    GM_MoveTarget(target, &s19a_dword_800C3934);
}

static int GetResources(GateWork *work, int name, int where)
{
    OBJECT *body;

    GM_CurrentMap = where;
    work->map = where;

    body = &work->body;
    s15c_dyncon_800D3EBC(body, GV_StrCode("19a_o1a"), 0x57);
    THING_Hzd_800C45C4(&work->seg, NULL, &s19a_dword_800C393C, &s19a_dword_800C3944);

    work->hzd = GM_GetMap(where)->hzd;
    HZD_QueueDynamicSegment2(work->hzd, &work->seg, 0x200);

    InitTarget(work);

    work->field_124 = 0;
    work->field_120 = 0;
    return 0;
}

void *NewParkingGate(int name, int where)
{
    GateWork *work;

    work = GV_NewActor(GV_ACTOR_USER, sizeof(GateWork));
    if (work != NULL)
    {
        GV_SetNamedActor(work, Act, Die, "pk_gate.c");

        if (GetResources(work, name, where) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }

    return work;
}



extern void *Takabe_MakeElevatorPreshade(int a0, void *a1);

void s15c_dyncon_800D3EBC(OBJECT *obj, int id, int flag)
{
    GV_ZeroMemory(obj, sizeof(OBJECT));
    obj->flag = flag;
    obj->map_name = GM_CurrentMap;
    obj->objs = Takabe_MakeElevatorPreshade(id, GM_GetMap(GM_CurrentMap)->lit);
}
