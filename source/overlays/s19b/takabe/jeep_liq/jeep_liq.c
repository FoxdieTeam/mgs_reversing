#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "psxdefs.h"

#include "jeep_liq.h"

extern void  sna_act_helper2_helper2_80033054(int id, SVECTOR *vec);

const SVECTOR s19b_dword_800DDE60 = {0x15E, 0x3CF, -0x15E, 0};

void s19b_jeep_liq_800D8250(Work *work)
{
    OBJECT  *body = &work->body;
    CONTROL *ctl = &work->control;
    DG_OBJS *objs;
    SVECTOR *jpos = &Takabe_JeepSystem.liq_pos;
    SVECTOR  pos = s19b_dword_800DDE60;

    GM_ActMotion(body);
    ctl->rot = ctl->turn = DG_ZeroVector;
    ctl->mov = pos;
    GM_ActControl(ctl);
    GM_ActObject(body);
    objs = body->objs;
    CompMatrix(work->root_mat, &objs->world, &objs->world);
    DG_GetLightMatrix(&ctl->mov, &work->light[0]);
    ctl->mov.vx = objs->world.t[0];
    ctl->mov.vy = objs->world.t[1];
    ctl->mov.vz = objs->world.t[2];
    jpos->vx = body->objs->objs[6].world.t[0];
    jpos->vy = body->objs->objs[6].world.t[1];
    jpos->vz = body->objs->objs[6].world.t[2];
    GM_MoveTarget(work->target, &ctl->mov);
    s19b_spark2_m_800D964C(work);
    sna_act_helper2_helper2_80033054(0x7BF2, &work->head_adjust);
    work->adjust[6].vx = work->head_adjust.vx;
    if ((work->field_940 & 3) == 1)
    {
        body->objs->flag |= 0x80;
    }
    else
    {
        body->objs->flag &= ~0x80;
    }
}
int s19b_jeep_liq_800D8420(Work *work, int name)
{
    CONTROL *ctl = &work->control;
    OBJECT  *body;
    OBJECT  *gun;
    HOMING  *homing;

    if (GM_InitControl(ctl, name, GM_CurrentMap) < 0)
    {
        return -1;
    }
    ctl->mov = work->root_ctrl->mov;
    ctl->rot = work->root_ctrl->rot;
    GM_ConfigControlAttribute(ctl, 5);
    GM_ConfigControlInterp(ctl, 4);

    body = &work->body;
    gun = &work->gun;
    GM_InitObject(body, GV_StrCode("liquid"), 0x2D, GV_StrCode("lqd_19b"));
    GM_ConfigObjectJoint(body);
    GM_ConfigMotionControl(body, &work->m_ctrl, GV_StrCode("lqd_19b"), work->m_segs1, work->m_segs2, ctl,
                           work->rots);
    GM_ConfigObjectLight(body, &work->light[0]);
    GM_ConfigObjectAction(body, 0, 0, 0);
    GM_ConfigMotionAdjust(body, work->adjust);
    GM_InitObject(gun, GV_StrCode("famas"), 0x6D, 0);
    GM_ConfigObjectLight(gun, &work->light[0]);
    GM_ConfigObjectRoot(gun, body, 4);
    work->target = GM_AllocTarget();
    homing = GM_SetHomingTarget(&work->body.objs->objs[5].world, ctl);
    work->homing = homing;
    if (homing != NULL)
    {
        homing->flag = 1;
    }
    Takabe_JeepSystem.liq_body = body;
    ctl->r_sphere = -2;
    work->ai_off = 0;
    work->ai_mode = 0;
    work->ai_state = 0;
    return 0;
}
void s19b_spark2_m_800D8620(Work *work)
{
    GM_FreeTarget(work->target);
    GM_ResetHomingTarget(work->homing);
    GM_FreeObject(&work->gun);
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body);
}
extern void s19b_jeep_liq_800D8250(Work *work);
extern int  s19b_jeep_liq_800D8420(Work *work, int name);

GV_ACT *s19b_spark2_m_800D8670(CONTROL *root_ctrl, MATRIX *root_mat, int *hit)
{
    Work *work = GV_NewActor(GV_ACTOR_USER, sizeof(Work));

    if (work != NULL)
    {
        GV_SetNamedActor(work, s19b_jeep_liq_800D8250, s19b_spark2_m_800D8620,
                         "jeep_liq.c");
        work->root_ctrl = root_ctrl;
        work->root_mat = root_mat;
        work->hit = hit;
        if (s19b_jeep_liq_800D8420(work, GV_StrCode("liqiud")) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }
    return &work->actor;
}
