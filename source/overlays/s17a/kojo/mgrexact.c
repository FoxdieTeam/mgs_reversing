#include <string.h>
#include "mgrex.h"
#include "psxdefs.h"
#include "strcode.h"
#include "libgcl/libgcl.h"
#include "takabe/thing.h"
#include "takabe/fadeio.h"

extern MGREXACT s17a_800C36D4;
extern int s17a_800E5E30;
extern int s17a_800E5E34;
extern int s17a_800DEBB4(LPMGREXACT work, int action, int arg);
extern void s17a_800E37D4(LPMGREXACT work, HZD_SEG *segs);
extern void s17a_800E3B00(LPMGREXACT work, HZD_SEG *segs);

SVECTOR s17a_800C51D4[6] = {
    {  6000, 0,  6000 }, { -6000, 0,  6000 },
    { -5000, 0,     0 }, {     0, 0, -5000 },
    { -2000, 0, -5000 }, {  2000, 0, -5000 },
};
extern void s17a_800DA9DC(LPMGREXACT work);
extern void s17a_800DB210(LPMGREXACT work);
extern void s17a_800DB268(LPMGREXACT work);
extern void s17a_800DB478(LPMGREXACT work);
extern void s17a_800DB63C(LPMGREXACT work);
extern void s17a_800DB728(LPMGREXACT work);
extern void s17a_800DB854(LPMGREXACT work);
extern void s17a_800DB85C(LPMGREXACT work);
extern void s17a_800DBC24(LPMGREXACT work);
extern void s17a_800DECE4(LPMGREXACT work);
extern void s17a_800E32B4(LPMGREXACT work);
extern void s17a_800E44C0(LPMGREXACT work);
SVECTOR s17a_800C5204 = { 1500, 1500, 1500 };
SVECTOR s17a_800C520C = { 400, 600, 400 };
SVECTOR s17a_800C5214 = { 750, 70, 2932 };
SVECTOR s17a_800C521C = { 750, 70, 3432 };
SVECTOR s17a_800C5224 = { 0, -500, 1000 };
extern void s17a_800E3C7C(LPMGREXACT work);
extern void s17a_800DD910(LPMGREXACT work);
extern void s17a_800DF3E8(LPMGREXACT work);
extern void s17a_800E0328(LPMGREXACT work);
extern void s17a_800DFAE8(LPMGREXACT work);
extern void s17a_800DFF74(LPMGREXACT work);
extern void s17a_800DF720(LPMGREXACT work);
extern void s17a_800E3BA8(LPMGREXACT work, int arg);
extern void *NewMGSmoke1Offset(MATRIX *mat, SVECTOR *offset, int flag, int time);
int     s17a_800C522C = 0;
SVECTOR s17a_800C5230 = { 0, -2990, 500 };
SVECTOR s17a_800C5238 = { 0, -600, 300 };
SVECTOR s17a_800C5240 = { 0, -2459, 907 };
SVECTOR s17a_800C5248[ 14 ] = {
    { -320, 0, -780, 113 },
    { -780, 0, -1490, 227 },
    { -1360, 0, -1970, 341 },
    { -2040, 0, -1960, 455 },
    { -2100, 0, -1550, 568 },
    { -1910, 0, -1200, 682 },
    { 320, 0, -860, -113 },
    { 790, 0, -1530, -227 },
    { 1380, 0, -1970, -341 },
    { 2050, 0, -1960, -455 },
    { 1620, 0, -1610, -568 },
    { 2430, 0, -1460, -682 },
    { 0, 0, 5000, 0 },
    { 0, 0, -5000, 0 },
};
int s17a_800C52B8 = 0;
int SECTION(".bss") s17a_800E5E58;
int SECTION(".bss") s17a_800E5E5C;          /* unreferenced */
extern void *NewMGSmoke2(MATRIX *mat, SVECTOR *offset, SVECTOR *vec, int time);
extern void *NewSpark2Laser(MATRIX *world);

void MGRexAct(LPMGREXACT work)
{
    SVECTOR  vec;
    GV_MSG   msg;
    MATRIX  *mat;
    SVECTOR *p;
    int      i;
    int      dist;
    int      minx;
    int      minz;
    int      maxx;
    int      maxz;
    int      angle;

    work->field_1964++;
    work->rots0[0].vy = *(u_short *)&work->field_176C;
    memset(&work->field_0B74, 0, 8);

    GM_ActMotion(&work->body[0]);
    GM_ActMotion(&work->body[1]);
    GM_ActMotion(&work->body[2]);

    work->rots2[0] = DG_ZeroVector;
    work->rots1[0] = work->rots2[0];

    work->control.step.vx = work->field_0B74 * 10;
    work->control.step.vy = 0;
    work->control.step.vz = work->field_0B78 * 10;
    work->control.mov.vy = work->body[0].height * 10;
    GM_ActControl(&work->control);

    GM_ActObject(&work->body[0]);
    DG_GetLightMatrix(&work->control.mov, &work->light);
    DG_GetLightMatrix2(&work->control.mov, &work->light2);

    if (!(GM_GameStatus & STATE_THERMG))
    {
        work->light2.t[0] = work->light.t[0];
        work->light2.t[1] = work->light.t[1];
        work->light2.t[2] = work->light.t[2];
    }

    work->rots0[7].vx = 0;
    work->rots0[7].vy = 0;
    work->rots0[7].vz = 0;
    work->rots0[8] = work->field_19A4;

    if (work->field_196C >= 3)
    {
        work->rots0[3].vx = 0xAA;
        work->rots0[3].vy = 0;
        work->rots0[3].vz = 0;
    }

    work->field_1A3C = ratan2(work->body[0].objs->objs[4].world.m[0][2],
                              work->body[0].objs->objs[4].world.m[2][2]) & 0xFFF;

    switch (work->field_196C)
    {
    case 0:
        s17a_800DB63C(work);
        break;
    case 1:
        s17a_800DA9DC(work);
        break;
    case 2:
        s17a_800DB268(work);
        break;
    case 3:
        s17a_800DB210(work);
        break;
    case 4:
        s17a_800DB478(work);
        break;
    case 5:
        s17a_800DB728(work);
        break;
    case 6:
        s17a_800DB854(work);
        break;
    case 7:
        break;
    }

    s17a_800DECE4(work);
    s17a_800E44C0(work);
    s17a_800DBC24(work);

    work->field_0390 = 0;
    if (work->field_1AC4 == work->field_1AC0)
    {
        work->field_1AC8 = 10;
    }
    else if (--work->field_1AC8 < 0)
    {
        work->field_1AC0 = GV_NearSpeed(work->field_1AC0, work->field_1AC4, 0x40);
    }

    mat = &work->body[1].objs->objs[8].world;
    vec.vx = *(u_short *)&mat->t[0];
    vec.vy = *(u_short *)&mat->t[1];
    vec.vz = *(u_short *)&mat->t[2];
    GM_MoveTarget(work->field_1948, &vec);
    GM_PushTarget(work->field_1948);

    mat = &work->body[2].objs->objs[8].world;
    vec.vx = *(u_short *)&mat->t[0];
    vec.vy = *(u_short *)&mat->t[1];
    vec.vz = *(u_short *)&mat->t[2];
    GM_MoveTarget(work->field_194C, &vec);
    GM_PushTarget(work->field_194C);

    s17a_800DB85C(work);
    s17a_800E37D4(work, work->field_1AA0);
    s17a_800E3B00(work, work->field_1AA4);
    s17a_800E32B4(work);

    dist = SquareRoot0((GM_SnakeCamera.position.vx - work->control.mov.vx) * (GM_SnakeCamera.position.vx - work->control.mov.vx) + (GM_SnakeCamera.position.vz - work->control.mov.vz) * (GM_SnakeCamera.position.vz - work->control.mov.vz));

    if (work->field_1AD0 == 0)
    {
        if (dist < 0x2710 || GM_SnakeCamera.position.vz < work->control.mov.vz || s17a_800E5E30 != 0)
        {
            msg.address = 0xC356;
            msg._len = 2;
            msg.message[0] = 1;
            msg.message[1] = HASH_ENTER;
            GV_SendMessage(&msg);
            work->field_1AD0 = 1;
        }
    }
    else if (dist >= 0x2EE1 && work->control.mov.vz + 0x7D0 < GM_SnakeCamera.position.vz && s17a_800E5E30 == 0)
    {
        msg.address = 0xC356;
        msg._len = 2;
        msg.message[0] = 1;
        msg.message[1] = HASH_LEAVE;
        GV_SendMessage(&msg);
        work->field_1AD0 = 0;
    }

    if (s17a_800E5E30 != 0)
    {
        s17a_800E5E30--;
    }

    angle = work->rots0[0].vy;
    work->field_176C = angle;
    RotMatrixY(angle, &work->body[0].objs->world);
    p = (SVECTOR *)SCRPAD_ADDR;
    work->rots0[0].vy = 0;
    DG_SetPos(&work->body[0].objs->world);
    DG_PutVector(s17a_800C51D4, p, 6);

    minz = 0x7D00;
    minx = 0x7D00;
    for (i = 6; i > 0; i--)
    {
        int vx;
        int vz;

        vx = p->vx;
        if (minx < vx)
        {
            vx = minx;
        }
        minx = vx;
        vz = p->vz;
        if (minz < vz)
        {
            vz = minz;
        }
        minz = vz;
        p++;
    }

    p = (SVECTOR *)SCRPAD_ADDR;
    maxz = -0x7D00;
    maxx = -0x7D00;
    for (i = 6; i > 0; i--)
    {
        int vx;
        int vz;

        vx = p->vx;
        if (vx < maxx)
        {
            vx = maxx;
        }
        maxx = vx;
        vz = p->vz;
        if (vz < maxz)
        {
            vz = maxz;
        }
        maxz = vz;
        p++;
    }

    if (minx < -0x32C8)
    {
        work->control.mov.vx -= 0x32C8;
        work->control.mov.vx -= minx;
    }
    if (minz < -0x61A8)
    {
        work->control.mov.vz -= 0x61A8;
        work->control.mov.vz -= minz;
    }
    if (maxx > 0x32C8)
    {
        work->control.mov.vx += 0x32C8;
        work->control.mov.vx -= maxx;
    }
    if (maxz > 0x61A8)
    {
        work->control.mov.vz += 0x61A8;
        work->control.mov.vz -= maxz;
    }
}

void MGRexDie(LPMGREXACT work)
{
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body[0]);
    GM_FreeObject(&work->body[1]);
    GM_FreeObject(&work->body[2]);
    GM_FreeControl(&work->control2);
    GM_FreeObject((OBJECT *)&work->pit_t);
    GM_FreeObject((OBJECT *)&work->pit_u);
    GM_FreeObject((OBJECT *)&work->pit_liq);
    GM_FreeObject((OBJECT *)&work->radar);
    GM_FreeObject((OBJECT *)&work->l_hatch);
    GM_FreeObject((OBJECT *)&work->r_hatch);

    work->body[0].objs->objs[3].model->ty = work->field_1A9C;
    GM_FreeTarget(work->field_1948);
    GM_FreeTarget(work->field_194C);

    if (work->field_1AA0 != NULL) {
        int i;

        for (i = 0; i < 0x2D; i++) {
            HZD_DequeueDynamicSegment(work->control.map->hzd, &work->field_1AA0[i]);
        }
        GV_Free(work->field_1AA0);
        work->field_1AA0 = NULL;
    }
    s17a_800C36D4 = *work;
}

void s17a_800DA9DC(LPMGREXACT work)
{
    SVECTOR pos;

    work->field_0758--;
    if (work->field_0758 < 0)
    {
        work->field_0758 = 0;
    }
    work->field_075C--;
    if (work->field_075C < 0)
    {
        work->field_075C = 0;
    }
    work->field_0760--;
    if (work->field_0760 < 0)
    {
        work->field_0760 = 0;
    }
    work->field_0764--;
    if (work->field_0764 < 0)
    {
        work->field_0764 = 0;
    }
    work->field_0768--;
    if (work->field_0768 < 0)
    {
        work->field_0768 = 0;
    }
    work->field_076C--;
    if (work->field_076C < 0)
    {
        work->field_076C = 0;
    }
    work->field_0770--;
    if (work->field_0770 < 0)
    {
        work->field_0770 = 0;
    }
    work->field_0774--;
    if (work->field_0774 < 0)
    {
        work->field_0774 = 0;
    }

    s17a_800E3C7C(work);

    switch (work->field_1980)
    {
    case 0:
        work->field_06FC = 1;
        s17a_800DD910(work);
        break;

    case 1:
        if (work->field_1988 == 0 || GM_GameLevel <= 0)
        {
            work->field_06FC = 1;
            s17a_800DD910(work);
        }
        else
        {
            s17a_800DF3E8(work);
            switch (work->field_06FC)
            {
            case 2:
                s17a_800DD910(work);
                break;
            case 3:
                s17a_800E0328(work);
                break;
            case 4:
                s17a_800DFAE8(work);
                break;
            case 5:
                s17a_800DFF74(work);
                break;
            case 6:
                s17a_800DF720(work);
                break;
            case 7:
                break;
            default:
                work->field_06FC = 2;
                break;
            }
        }
        break;

    case 2:
        s17a_800DF3E8(work);
        switch (work->field_06FC)
        {
        case 2:
            s17a_800DD910(work);
            break;
        case 3:
            s17a_800E0328(work);
            break;
        case 4:
            s17a_800DFAE8(work);
            break;
        case 5:
            s17a_800DFF74(work);
            break;
        case 6:
            s17a_800DF720(work);
            break;
        case 7:
            break;
        default:
            work->field_06FC = 2;
            break;
        }
        break;
    }

    if (work->field_0720 == 0 && work->field_05BC > 0 && work->sub_target0 == NULL)
    {
        work->sub_target0 = GM_AllocTarget();
        GM_SetTarget(work->sub_target0, TARGET_POWER | TARGET_SEEK | TARGET_TOUCH, ENEMY_SIDE, &s17a_800C5204);
        GM_SetPowerTarget(work->sub_target0, POWER_DECREASE, -1, work->field_05BC, 0,
                          &DG_ZeroVector);
        GM_InitControl(&work->sub_ctrl0, work->field_0388, work->field_038C);
        GM_ConfigControlAttribute(&work->sub_ctrl0, 1);
    }
    if (work->field_0720 == 0 && work->field_05BC <= 0 && work->sub_target0 == NULL &&
        work->field_05C4 > 0 && work->sub_target1 == NULL)
    {
        work->sub_target1 = GM_AllocTarget();
        GM_SetTarget(work->sub_target1, TARGET_POWER | TARGET_SEEK | TARGET_TOUCH, ENEMY_SIDE, &s17a_800C520C);
        GM_SetPowerTarget(work->sub_target1, POWER_DECREASE, -1, work->field_05C4, 0,
                          &DG_ZeroVector);
        GM_InitControl(&work->sub_ctrl1, work->field_0388, work->field_038C);
        GM_ConfigControlAttribute(&work->sub_ctrl1, 1);
    }

    if (work->sub_target0 != NULL)
    {
        DG_SetPos(&work->body[0].objs->objs[6].world);
        DG_PutVector(&s17a_800C5214, &pos, 1);
        GM_MoveTarget(work->sub_target0, &pos);
        work->sub_ctrl0.mov = pos;

        if (work->sub_target0->damaged)
        {
            work->sub_target0->damaged = 0;
            work->field_076C = work->field_05C0;
            s17a_800E3BA8(work, 2);
            work->field_1A2C = GM_PlayerControl->mov;
            GM_SeSetPan(&pos, 0xB0, 0x3F);
            work->field_1968 = 0x3C;
            NewMGSmoke1Offset(&work->body[0].objs->objs[6].world,
                              &s17a_800C521C, 1, 0x5A);
        }

        work->field_05BC = work->sub_target0->vital;
        work->field_1AC4 = work->field_05BC;
        if (work->field_1AC4 < 0)
        {
            work->field_1AC4 = 0;
        }

        if (work->field_05BC <= 0)
        {
            GM_FreeControl(&work->sub_ctrl0);
            GM_FreeTarget(work->sub_target0);
            work->sub_target0 = NULL;
            GM_FreeObject((OBJECT *)&work->radar);
            GM_InitObjectNoRots(&work->radar, GV_StrCode("radar_f2"),
                                0x15D, 0);
            GM_ConfigObjectLight((OBJECT *)&work->radar, &work->light);
            GM_ConfigObjectRoot((OBJECT *)&work->radar, &work->body[0], 6);
            if (work->sub_target2 != NULL)
            {
                GM_FreeControl(&work->sub_ctrl2);
                GM_FreeTarget(work->sub_target2);
                work->sub_target2 = NULL;
            }
            work->field_0720 = 2;
        }
        else
        {
            if (work->field_1968 != 0)
            {
                work->sub_target0->class = TARGET_AVAIL;
                work->field_1968--;
            }
            else
            {
                work->sub_target0->class = TARGET_POWER | TARGET_SEEK;
            }
        }
    }

    if (work->sub_target1 != NULL)
    {
        pos.vx = *(u_short *)&work->pit_liq.objs->objs[1].world.t[0];
        pos.vy = *(u_short *)&work->pit_liq.objs->objs[1].world.t[1];
        pos.vz = *(u_short *)&work->pit_liq.objs->objs[1].world.t[2];
        GM_MoveTarget(work->sub_target1, &pos);
        work->sub_ctrl1.mov = pos;

        if (work->sub_target1->damaged)
        {
            work->sub_target1->damaged = 0;
            work->field_0770 = work->field_05C8;
            s17a_800E3BA8(work, 2);
            work->field_1A2C = GM_PlayerControl->mov;
            GM_SeSetMode(&pos, 0xBE, GM_SEMODE_BOMB);
            GM_SeSetMode(&pos, 0x82, GM_SEMODE_BOMB);
            work->field_1968 = 0x3C;
            NewMGSmoke1Offset(&work->pit_liq.objs->objs[1].world, &s17a_800C5224, 1,
                              0x5A);
        }

        work->field_05C4 = work->sub_target1->vital;
        work->field_1AC4 = work->field_05C4;
        if (work->field_1AC4 < 0)
        {
            work->field_1AC4 = 0;
        }

        if (work->field_05C4 <= 0)
        {
            GM_FreeControl(&work->sub_ctrl1);
            GM_FreeTarget(work->sub_target1);
            work->sub_target1 = NULL;
            if (work->sub_target2 != NULL)
            {
                GM_FreeControl(&work->sub_ctrl2);
                GM_FreeTarget(work->sub_target2);
                work->sub_target2 = NULL;
            }
            work->field_0720 = 1;
        }
        else
        {
            if (work->field_1968 != 0)
            {
                work->sub_target1->class = TARGET_AVAIL;
                work->field_1968--;
            }
            else
            {
                work->sub_target1->class = TARGET_POWER | TARGET_SEEK;
            }
        }
    }

    MENU_DrawBar2(0x1C, 1500 * work->field_1AC0 / work->field_1ABC,
                  1500 * work->field_1AC4 / work->field_1ABC, 0x5DC,
                  &work->bar);

    if ((u_int)(work->field_0720 - 1) < 2)
    {
        work->field_0724 = 0;
        work->field_1AA8 = 0;
        work->field_196C = work->field_196C + 1;
        GM_ConfigControlAttribute(&work->control2, 1);
        THING_Msg_SendMessage(0x3B49, HASH_STOP);
        NewFadeInOut(2, 0x1E);
    }
}

void s17a_800DB210(LPMGREXACT work)
{
    if (work->field_1964 < 5) {
        work->field_1A2C = GM_PlayerPosition;
    }
    s17a_800DA9DC(work);
}

void s17a_800DB268(LPMGREXACT work)
{
    work->field_0724 = -1;
    if (work->field_1960 != 0) {
        s17a_800DEBB4(work, 2, 0);
    }
    work->field_198C.vx = GV_NearExp8(work->field_198C.vx, GV_RandS(0x80));
    work->field_198C.vy = GV_NearExp8(work->field_198C.vy, GV_RandS(0x80));
    MENU_DrawBar2(28, work->field_1AC0 * 0x5DC / work->field_1ABC,
                  work->field_1AC4 * 0x5DC / work->field_1ABC, 0x5DC,
                  (MENU_BAR_CONF *)&work->bar);
    GM_GameStatus |= STATE_JAMMING;
    work->field_1AA8++;
    if (work->field_1AA8 < 0x21) {
        return;
    }
    if (GM_GameOverTimer != 0) {
        s17a_800DEBB4(work, 0, 0);
        return;
    }
    THING_Msg_SendMessage(0x62FE, 0x71F1);
    THING_Msg_SendMessage(0x7169, HASH_KILL);
    work->field_0720 = 0;
    s17a_800C36D4 = *work;
    GV_DestroyActor(&work->actor);
    GM_GameStatus &= ~STATE_JAMMING;
    GM_GameStatus &= ~STATE_SHOW_LIFEBAR;
    GCL_ExecProc(work->field_1764, NULL);
}

void s17a_800DB478(LPMGREXACT work)
{
    work->field_0724 = -1;
    if (work->field_1960 != 0)
    {
        s17a_800DEBB4(work, 0xB, 0);
    }

    MENU_DrawBar2(0x1C, 1500 * work->field_1AC0 / work->field_1ABC,
                  1500 * work->field_1AC4 / work->field_1ABC, 0x5DC,
                  &work->bar);

    if (++work->field_1AA8 < 0x28)
    {
        return;
    }
    if (GM_GameOverTimer != 0)
    {
        s17a_800DEBB4(work, 0, 0);
        return;
    }

    THING_Msg_SendMessage(0x62FE, 0x71F1);
    THING_Msg_SendMessage(0x7169, HASH_KILL);
    work->field_0720 = 0;

    s17a_800C36D4 = *work;

    GV_DestroyActor(&work->actor);
    GM_GameStatus &= ~STATE_SHOW_LIFEBAR;
    GCL_ExecProc(work->field_1768, NULL);
}

void s17a_800DB63C(LPMGREXACT work)
{
    SVECTOR vec;

    if (work->field_1964 >= 0x12D)
    {
        work->field_1A2C = GM_PlayerPosition;
        work->field_196C = 1;
    }

    if (work->field_1964 == 0xB4)
    {
        s17a_800DEBB4(work, 0, 0);
    }
    else if (work->field_1964 == 0x10E)
    {
        vec.vx = *(u_short *)&work->body[0].objs->objs[3].world.t[0];
        vec.vy = *(u_short *)&work->body[0].objs->objs[3].world.t[1];
        vec.vz = *(u_short *)&work->body[0].objs->objs[3].world.t[2];
        GM_SeSetPan(&vec, 0xB1, 0x3F);
    }

    if (work->field_1964 == 0x78)
    {
        GM_SeSetMode(&work->control.mov, 0xB3, GM_SEMODE_BOMB);
    }
}

void s17a_800DB728(LPMGREXACT work)
{
    SVECTOR  vec;
    GV_MSG  *msg;
    int      count;

    if (work->sub_target1 == NULL)
    {
        work->sub_target1 = GM_AllocTarget();
        vec.vx = 0x190;
        vec.vy = 0x258;
        vec.vz = 0x190;
        GM_SetTarget(work->sub_target1, TARGET_POWER | TARGET_SEEK | TARGET_TOUCH, ENEMY_SIDE, &vec);
        GM_SetPowerTarget(work->sub_target1, POWER_DECREASE, -1, work->field_05C4, 0,
                          &DG_ZeroVector);
    }

    vec.vx = *(u_short *)&work->pit_liq.objs->objs[1].world.t[0];
    vec.vy = *(u_short *)&work->pit_liq.objs->objs[1].world.t[1];
    vec.vz = *(u_short *)&work->pit_liq.objs->objs[1].world.t[2];
    GM_MoveTarget(work->sub_target1, &vec);

    count = GV_ReceiveMessage(work->field_0388, &msg);
    if (count > 0)
    {
        do
        {
            if (msg->message[0] == HASH_KILL)
            {
                GM_FreeTarget(work->sub_target1);
                GV_DestroyActor(&work->actor);
                break;
            }
            msg++;
            count--;
        } while (count > 0);
    }
}

void s17a_800DB854(LPMGREXACT work)
{
}

void s17a_800DB85C(LPMGREXACT work)
{
    SVECTOR  vec;
    SVECTOR  vec2;
    MATRIX  *mat;
    DG_OBJ  *pos;
    int      flags;
    int      se;
    int      snd;

    flags = work->field_1ACC;
    mat = &work->body[1].objs->objs[8].world;

    if (flags & 1)
    {
        if (mat->t[1] >= 0x2EF)
        {
            work->field_1ACC &= ~1;
        }
    }
    else if (mat->t[1] < 0x2EF)
    {
        work->field_1ACC |= 1;
        vec.vx = *(u_short *)&mat->t[0];
        vec.vy = *(u_short *)&mat->t[1];
        vec.vz = *(u_short *)&mat->t[2];
        if (work->field_1950 == 7 || work->field_1950 == 9)
        {
            se = 0xC0;
        }
        else
        {
            se = 0xB8;
        }
        GM_SeSetMode(&vec, se, GM_SEMODE_BOMB);
        vec.vy = -0x7D00;
        GM_SetNoise(0xFF, 0x10, &vec);
    }

    mat = &work->body[2].objs->objs[8].world;
    if (flags & 2)
    {
        if (mat->t[1] >= 0x2EF)
        {
            work->field_1ACC &= ~2;
        }
    }
    else if (mat->t[1] < 0x2EF)
    {
        work->field_1ACC |= 2;
        vec2.vx = *(u_short *)&mat->t[0];
        vec2.vy = *(u_short *)&mat->t[1];
        vec2.vz = *(u_short *)&mat->t[2];
        if (work->field_1950 == 8 || work->field_1950 == 9)
        {
            se = 0xC0;
        }
        else
        {
            se = 0xB8;
        }
        GM_SeSetMode(&vec2, se, GM_SEMODE_BOMB);
        vec2.vy = -0x7D00;
        GM_SetNoise(0xFF, 0x10, &vec2);
    }

    pos = NULL;
    snd = 0;
    if (work->body[1].action2 == 0x2D)
    {
        if (work->body[1].m_ctrl->info2.frame == 0)
        {
            snd = 1;
            pos = &work->body[1].objs->objs[12];
        }
        if (work->body[1].m_ctrl->info2.frame == 5)
        {
            snd = 1;
            pos = &work->body[1].objs->objs[10];
        }
    }
    if (work->body[2].action2 == 0x2E)
    {
        if (work->body[2].m_ctrl->info2.frame == 0)
        {
            snd = 1;
            pos = &work->body[2].objs->objs[12];
        }
        if (work->body[2].m_ctrl->info2.frame == 5)
        {
            snd = 1;
            pos = &work->body[2].objs->objs[10];
        }
    }
    if (snd)
    {
        vec.vx = *(u_short *)&pos->world.t[0];
        vec.vy = *(u_short *)&pos->world.t[1];
        vec.vz = *(u_short *)&pos->world.t[2];
        GM_SeSetMode(&vec, 0xC6, GM_SEMODE_BOMB);
    }

    if (work->field_196C < 3)
    {
        if ((work->field_1ACC & 4) && work->field_1980 != 2)
        {
            work->field_1ACC &= ~4;
            s17a_800C522C += GV_PassageTime;
            if (s17a_800C522C >= 6)
            {
                vec.vx = *(u_short *)&work->body[0].objs->objs[6].world.t[0];
                vec.vy = *(u_short *)&work->body[0].objs->objs[6].world.t[1];
                vec.vz = *(u_short *)&work->body[0].objs->objs[6].world.t[2];
                s17a_800C522C = 0;
                GM_SeSetMode(&vec, 0xC7, GM_SEMODE_BOMB);
            }
        }
    }
}

void s17a_800DBC24(LPMGREXACT work)
{
    MATRIX mtx;
    MATRIX mat;

    if (work->body[0].action == 0x30)
    {
        if (work->body[0].m_ctrl->info1.frame == 0x3B)
        {
            NewMGSmoke2(&work->body[1].objs->objs[7].world,
                        &s17a_800C5230, &s17a_800C5238, 0x1E);
            NewMGSmoke2(&work->body[2].objs->objs[7].world,
                        &s17a_800C5230, &s17a_800C5238, 0x1E);
        }
    }
    if (work->body[0].action == 0xC)
    {
        if (work->body[0].m_ctrl->info1.frame == 0x12)
        {
            NewMGSmoke2(&work->body[1].objs->objs[7].world,
                        &s17a_800C5230, &s17a_800C5238, 8);
            NewMGSmoke2(&work->body[2].objs->objs[7].world,
                        &s17a_800C5230, &s17a_800C5238, 8);
        }
    }
    if (work->body[0].action == 9)
    {
        if (work->body[0].m_ctrl->info1.frame == 0x18)
        {
            NewMGSmoke2(&work->body[1].objs->objs[7].world,
                        &s17a_800C5230, &s17a_800C5238, 0xA);
            NewMGSmoke2(&work->body[2].objs->objs[7].world,
                        &s17a_800C5230, &s17a_800C5238, 0xA);
        }
    }

    if (work->body[1].action == 0xD)
    {
        if (work->body[1].m_ctrl->info1.frame >= 0x19)
        {
            s17a_800E5E58 = (s17a_800E5E58 + 1) & 1;
            if (s17a_800E5E58 == 1)
            {
                DG_SetPos(&work->body[1].objs->objs[10].world);
            }
            else
            {
                DG_SetPos(&work->body[1].objs->objs[12].world);
            }
            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&mtx);
            mat = DG_ZeroMatrix;
            RotMatrixX(-0xC8, &mat);
            MulMatrix(&mtx, &mat);
            NewSpark2Laser(&mtx);
        }
        if (work->field_1A64 == 0x19)
        {
            DG_SetPos(&work->body[1].objs->objs[10].world);
            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&mtx);
            mat = DG_ZeroMatrix;
            RotMatrixX(-0x320, &mat);
            MulMatrix(&mtx, &mat);
            NewSpark2Laser(&mtx);

            DG_SetPos(&work->body[1].objs->objs[12].world);
            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&mtx);
            mat = DG_ZeroMatrix;
            RotMatrixX(-0x320, &mat);
            MulMatrix(&mtx, &mat);
            NewSpark2Laser(&mtx);
        }
    }

    if (work->body[2].action == 0xE)
    {
        if (work->body[2].m_ctrl->info1.frame >= 0x19)
        {
            s17a_800E5E58 = (s17a_800E5E58 + 1) & 1;
            if (s17a_800E5E58 != 0)
            {
                DG_SetPos(&work->body[2].objs->objs[10].world);
            }
            else
            {
                DG_SetPos(&work->body[2].objs->objs[12].world);
            }
            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&mtx);
            mat = DG_ZeroMatrix;
            RotMatrixX(-0xC8, &mat);
            MulMatrix(&mtx, &mat);
            NewSpark2Laser(&mtx);
        }
        if (work->field_1A64 == 0x19)
        {
            DG_SetPos(&work->body[2].objs->objs[10].world);
            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&mtx);
            mat = DG_ZeroMatrix;
            RotMatrixX(-0x320, &mat);
            MulMatrix(&mtx, &mat);
            NewSpark2Laser(&mtx);

            DG_SetPos(&work->body[2].objs->objs[12].world);
            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&mtx);
            mat = DG_ZeroMatrix;
            RotMatrixX(-0x320, &mat);
            MulMatrix(&mtx, &mat);
            NewSpark2Laser(&mtx);
        }
    }
}
