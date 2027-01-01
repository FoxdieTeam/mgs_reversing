#include <stdio.h>
#include "liquid.h"
#include "linkvar.h"
#include "mts.h"
#include "libdg.h"
#include "libhzd.h"
#include "anime/animconv/anime.h"
#include "chara/snake/sna_init.h"
#include "okajima/blood.h"

static void s18a_l_action_800CC4F0(Work *work);
static void s18a_l_action_800CC56C(Work *work);
static void s18a_l_action_800CC574(Work *work);

short   s18a_dword_800C3318[40] = {0, 0, 1, 2, 37, 2, 36, 38, 3, 4, 23, 7, 5, 6, 9, 8, 11, 10, 29, 12, 13, 17, 18, 19, 15, 16, 20, 21, 22, 27, 24, 25, 26, 30, 31, 32, 33, 34, 35, 28};
SVECTOR s18a_svec_800C3368 = {2500, 10000, 500, 0};
SVECTOR s18a_svec_800C3370 = {0, 0, -1000, 0};
SVECTOR s18a_svec_800C3378 = {0, 0, 100, 0};
SVECTOR s18a_svec_800C3380 = {-1024, 0, 0, 0};
LiquidThinkFunc s18a_dword_800C3388[3] = {s18a_l_action_800CC4F0, s18a_l_action_800CC56C, s18a_l_action_800CC574};
SVECTOR s18a_svec_800C3394 = {5, -500, 80, 0};

int SECTION(".bss") s18a_dword_800E3EF0;

static inline void SetMode(Work *work, LiquidActionFunc func)
{
    work->field_92C = func;
    work->field_934 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

static inline int GetSin(int dir, int len)
{
    return rsin(dir) * len / 4096;
}

static inline int GetCos(int dir, int len)
{
    return rcos(dir) * len / 4096;
}

static int s18a_l_action_800C722C(SVECTOR *pos, short *out);
static int s18a_l_action_800C736C(Work *work);
static int s18a_l_action_800C7584(Work *work);
static int s18a_l_action_800C7684(Work *work);
static int s18a_l_action_800C7878(Work *work);
static int s18a_l_action_800C7904(Work *work);
static int s18a_l_action_800C7A18(Work *work);
static int s18a_l_action_800C7A68(Work *work, int mode);
static int s18a_l_action_800C80B8(Work *work, int mode);
static void s18a_l_action_800C8210(Work *work);
static void s18a_l_action_800C82A4(Work *work, int time);
static void s18a_l_action_800C839C(Work *work, int time);
static void s18a_l_action_800C84B8(Work *work, int time);
static void s18a_l_action_800C8558(Work *work, int time);
static void s18a_l_action_800C863C(Work *work, int time);
static void s18a_l_action_800C8754(Work *work, int time);
static void s18a_l_action_800C886C(Work *work, int time);
static void s18a_l_action_800C8990(Work *work, int time);
static void s18a_l_action_800C8A8C(Work *work, int time);
static void s18a_l_action_800C8BB0(Work *work, int time);
static void s18a_l_action_800C8CD4(Work *work, int time);
static void s18a_l_action_800C8DC4(Work *work, int time);
static void s18a_l_action_800C8EBC(Work *work, int time);
static void s18a_l_action_800C9044(Work *work, int time);
static void s18a_l_action_800C91D4(Work *work, int time);
static void s18a_l_action_800C9384(Work *work, int time);
static void s18a_l_action_800C9534(Work *work, int time);
static void s18a_l_action_800C966C(Work *work, int time);
static void s18a_l_action_800C97AC(Work *work, int time);
static void s18a_l_action_800C990C(Work *work, int time);
static void s18a_l_action_800C9A0C(Work *work, int time);
static void s18a_l_action_800C9B20(Work *work, int time);
static void s18a_l_action_800C9C2C(Work *work, int time);
static void s18a_l_action_800CA1A4(Work *work, int time);
static void s18a_l_action_800CA3B4(Work *work, int time);
static void s18a_l_action_800CA440(Work *work, int time);
static void s18a_l_action_800CA6E0(Work *work, int time);
static void s18a_l_action_800CA9FC(Work *work, int time);
static void s18a_l_action_800CAD88(Work *work, int time);
static void s18a_l_action_800CB114(Work *work, int time);
static void s18a_l_action_800CB310(Work *work, int time);
static void s18a_l_action_800CB418(Work *work, int time);
static void s18a_l_action_800CB56C(Work *work, int time);
static void s18a_l_action_800CB640(Work *work, int time);
static void s18a_l_action_800CB780(Work *work, int time);
static void s18a_l_action_800CB8AC(Work *work, int time);
static void s18a_l_action_800CB9D0(Work *work, int time);
static void s18a_l_action_800CBB50(Work *work, int time);
static void s18a_l_action_800CBF38(Work *work, int time);
static void s18a_l_action_800CC0F0(Work *work, int time);
static void s18a_l_action_800CC1F0(Work *work);
static void s18a_l_action_800CC278(Work *work);
static void s18a_l_action_800CC488(Work *work, int index);
static void s18a_l_action_800CC4F0(Work *work);
static void s18a_l_action_800CC56C(Work *work);
static void s18a_l_action_800CC574(Work *work);

static int s18a_l_action_800C722C(SVECTOR *pos, short *out)
{
    int vz = pos->vz;
    int vx = pos->vx;

    if (vz >= 0x128F)
    {
        printf("climb area  0 \n");
        *out = 0x800;
        return 0;
    }
    if (vz < -0x4E2)
    {
        printf("climb area  4 \n");
        *out = 0xFE8;
        return 4;
    }
    if (vx < -0x2EE)
    {
        printf("climb area  3 \n");
        *out = 0x400;
        return 3;
    }
    if (vx < 0x4E2)
    {
        printf("climb area  2 \n");
        *out = 0x6D2;
        return 2;
    }
    if (vx < 0x9C4)
    {
        printf("climb area  1 \n");
        *out = 0x480;
        return 1;
    }
    if (vx < 0xCB2)
    {
        printf("climb area  7 \n");
        *out = 0xB42;
        return 7;
    }
    else if (vx < 0x157C)
    {
        printf("climb area  6 \n");
        *out = 0x911;
        return 6;
    }
    else
    {
        printf("climb area  5 \n");
        *out = 0xBE8;
        return 5;
    }
}

static int s18a_l_action_800C736C(Work *work)
{
    if (work->field_950 == 0)
    {
        return 0;
    }

    switch (work->field_950)
    {
    case 1:
        SetMode(work, s18a_l_action_800C84B8);
        return 1;
    case 2:
        SetMode(work, s18a_l_action_800C8558);
        return 1;
    case 3:
        SetMode(work, s18a_l_action_800C863C);
        return 1;
    case 4:
        SetMode(work, s18a_l_action_800C8754);
        return 1;
    case 5:
        SetMode(work, s18a_l_action_800C886C);
        return 1;
    case 6:
        SetMode(work, s18a_l_action_800C8990);
        return 1;
    case 7:
        SetMode(work, s18a_l_action_800C8A8C);
        return 1;
    case 8:
        SetMode(work, s18a_l_action_800C8BB0);
        return 1;
    case 9:
        SetMode(work, s18a_l_action_800CB56C);
        return 1;
    case 10:
        SetMode(work, s18a_l_action_800C91D4);
        return 1;
    case 11:
        SetMode(work, s18a_l_action_800C9384);
        return 1;
    case 12:
        SetMode(work, s18a_l_action_800C8CD4);
        return 1;
    case 13:
        SetMode(work, s18a_l_action_800C8DC4);
        return 1;
    case 14:
        SetMode(work, s18a_l_action_800C8EBC);
        return 1;
    case 15:
        SetMode(work, s18a_l_action_800C9044);
        return 1;
    case 16:
        SetMode(work, s18a_l_action_800C9534);
        return 1;
    case 17:
        SetMode(work, s18a_l_action_800C966C);
        return 1;
    case 18:
        SetMode(work, s18a_l_action_800C97AC);
        return 1;
    case 19:
        SetMode(work, s18a_l_action_800C990C);
        return 1;
    case 20:
        SetMode(work, s18a_l_action_800C9A0C);
        return 1;
    case 21:
        SetMode(work, s18a_l_action_800C9B20);
        return 1;
    case 22:
        SetMode(work, s18a_l_action_800C9C2C);
        return 1;
    case 23:
        SetMode(work, s18a_l_action_800CA1A4);
        return 1;
    case 30:
        SetMode(work, s18a_l_action_800CA3B4);
        return 1;
    case 24:
        SetMode(work, s18a_l_action_800CA440);
        return 1;
    case 25:
        SetMode(work, s18a_l_action_800CA6E0);
        return 1;
    case 26:
        SetMode(work, s18a_l_action_800CA9FC);
        return 1;
    case 27:
        SetMode(work, s18a_l_action_800CAD88);
        return 1;
    }
    return 0;
}

static int s18a_l_action_800C7584(Work *work)
{
    TARGET *target;

    target = work->target;
    if (target->damaged & TARGET_POWER)
    {
        fprintf(1, "WEAPON=0x%x a_mode=0x%x p_faint=%d\n", GM_Weapon, target->a_mode, target->faint);
        switch (target->a_mode)
        {
        case 3:
            target->force = DG_ZeroVector;
            SetMode(work, s18a_l_action_800CB310);
            break;
        case 4:
            if (work->field_988 < 64)
            {
                SetMode(work, s18a_l_action_800CB640);
            }
            else
            {
                SetMode(work, s18a_l_action_800CB418);
            }
            break;
        }
        target->damage = 0;
        target->damaged = 0;
        return 1;
    }
    return 0;
}

static int s18a_l_action_800C7684(Work *work)
{
    SVECTOR near;
    int     pad;

    if (work->control.mov.vy < 5000 || work->control.levels[0] < 5000)
    {
        work->control.mov.vx = 2000;
        work->control.mov.vy = 12100;
        work->control.mov.vz = 500;
        work->field_90C = 0;
        return 0;
    }

    pad = work->control.vecs[0].pad;
    if (pad == 1)
    {
        printf("pos%d %d %d \n", work->control.mov.vx, work->control.mov.vy, work->control.mov.vz);
        if (work->field_988 >= 3)
        {
            SetMode(work, s18a_l_action_800CBB50);
        }
        else
        {
            SetMode(work, s18a_l_action_800CBF38);
            GM_ConfigMotionAdjust(&work->body, NULL);
        }
        work->field_9A8 = pad;
    }
    else
    {
        if (HZD_OnlineHazardCheck(work->control.map->hzd, &s18a_svec_800C3368, &work->control.mov, HZD_CHK_F_SEGMENT, 4) == 0)
        {
            return 0;
        }

        HZD_GetOnlineVector(&near);
        if (near.vx == 0 && near.vz == 0)
        {
            return 0;
        }

        if (work->field_988 >= 3)
        {
            SetMode(work, s18a_l_action_800CBB50);
            work->field_9A8 = 1;
        }
        else
        {
            SetMode(work, s18a_l_action_800CBF38);
            GM_ConfigMotionAdjust(&work->body, NULL);
            work->field_9A8 = 1;
        }
    }

    if (work->target->damaged & 4)
    {
        work->target->damage = 0;
        work->target->damaged = 0;
        work->control.step.vx = 0;
        work->control.step.vy = 0;
        work->control.step.vz = 0;
        work->field_A44 = work->control.mov;
    }
    else
    {
        work->control.step.vx = 0;
        work->control.step.vy = 0;
        work->control.step.vz = 0;
        work->field_A44 = work->control.mov;
    }
    return 1;
}

static int s18a_l_action_800C7878(Work *work)
{
    TARGET *target;

    target = work->target;
    if (target->damaged & TARGET_CAPTURE)
    {
        if (target->a_mode == 0x24)
        {
            SetMode(work, s18a_l_action_800CB9D0);
            GM_ConfigMotionAdjust(&work->body, NULL);
        }
        else
        {
            SetMode(work, s18a_l_action_800CC0F0);
            GM_ConfigMotionAdjust(&work->body, NULL);
        }
        target->damaged = 0;
        return 1;
    }
    return 0;
}

static int s18a_l_action_800C7904(Work *work)
{
    TARGET *target;

    target = work->target;
    if (target->damaged & TARGET_POWER)
    {
        switch (target->a_mode)
        {
        case 3:
            target->force = DG_ZeroVector;
            SetMode(work, s18a_l_action_800CB56C);
            break;
        case 4:
            SetMode(work, s18a_l_action_800CB114);
            break;
        }
        target->damage = 0;
        target->damaged = 0;
        return 1;
    }
    else if (target->damaged & TARGET_CAPTURE)
    {
        if (target->a_mode == 0x24)
        {
            SetMode(work, s18a_l_action_800CB9D0);
            GM_ConfigMotionAdjust(&work->body, NULL);
        }
        else
        {
            SetMode(work, s18a_l_action_800CC0F0);
            GM_ConfigMotionAdjust(&work->body, NULL);
        }
        target->damaged = 0;
        return 1;
    }
    return 0;
}

static int s18a_l_action_800C7A18(Work *work)
{
    if (s18a_l_action_800C7584(work))
    {
        work->target->class = TARGET_AVAIL;
        return 1;
    }
    if (s18a_l_action_800C7878(work))
    {
        work->target->class = TARGET_AVAIL;
        return 1;
    }
    return 0;
}

static int s18a_l_action_800C7A68(Work *work, int mode)
{
    SVECTOR force;
    SVECTOR punch1 = {-200, 1000, 600};
    SVECTOR punch2 = {200, 1000, 600};
    SVECTOR kick1 = {0, 1000, 900};
    SVECTOR kick4 = {0, 0, 900};
    SVECTOR kick2 = {0, 1000, 900};
    SVECTOR okiagari = {0, 1000, 900};
    SVECTOR fumituke1 = {0, -1000, 500};
    SVECTOR fumituke2 = {0, -3000, 1000};
    SVECTOR tackle = {0, 1000, 500};
    SVECTOR other = {0, 1000, 0};
    SVECTOR size1 = {200, 400, 500};
    SVECTOR size2 = {200, 400, 300};
    SVECTOR size3 = {200, 500, 700};
    SVECTOR size4 = {400, 500, 700};
    SVECTOR dir1 = {0, 0, 50};
    SVECTOR dir2 = {0, 0, 0};
    SVECTOR dir3 = {5, 200, 100};
    TARGET *target;

    target = &work->field_8C4;
    DG_SetPos2(&work->control.mov, &work->control.rot);

    switch (mode)
    {
    case 0:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size1);
        DG_RotVector(&dir1, &force, 1);
        GM_SetPowerTarget(target, POWER_ONCE, 3, work->dmg_z[0], 1, &force);
        DG_PutVector(&punch1, &target->center, 1);
        break;
    case 1:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size1);
        DG_RotVector(&dir1, &force, 1);
        GM_SetPowerTarget(target, POWER_ONCE, 3, work->dmg_z[0], 1, &force);
        DG_PutVector(&punch2, &target->center, 1);
        break;
    case 2:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size3);
        DG_RotVector(&dir1, &force, 1);
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->dmg_z[1], 1, &force);
        DG_PutVector(&kick1, &target->center, 1);
        break;
    case 3:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size3);
        DG_RotVector(&dir1, &force, 1);
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->dmg_z[1], 1, &force);
        DG_PutVector(&kick2, &target->center, 1);
        break;
    case 4:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size1);
        DG_RotVector(&dir3, &force, 1);
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->dmg_z[2], 1, &force);
        DG_PutVector(&okiagari, &target->center, 1);
        break;
    case 5:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size4);
        DG_RotVector(&dir2, &force, 1);
        GM_SetPowerTarget(target, POWER_ONCE, 3, work->dmg_z[3], 1, &force);
        DG_PutVector(&fumituke1, &target->center, 1);
        break;
    case 6:
        if (GM_GameLevel < 4)
        {
            if (GM_GameLevel > 0)
            {
                GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size2);
            }
            else
            {
                GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size1);
            }
        }
        else
        {
            GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size1);
        }
        DG_RotVector(&dir1, &force, 1);
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->dmg_z[4], 1, &force);
        DG_PutVector(&tackle, &target->center, 1);
        break;
    case 7:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size1);
        DG_RotVector(&dir1, &force, 1);
        GM_SetPowerTarget(target, POWER_ONCE, 2, 100, 1, &force);
        DG_PutVector(&other, &target->center, 1);
        break;
    case 8:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size4);
        DG_RotVector(&dir2, &force, 1);
        GM_SetPowerTarget(target, POWER_ONCE, 3, work->dmg_z[3], 1, &force);
        DG_PutVector(&fumituke2, &target->center, 1);
        break;
    case 9:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size3);
        DG_RotVector(&dir1, &force, 1);
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->dmg_z[1], 1, &force);
        DG_PutVector(&kick4, &target->center, 1);
        break;
    }

    return GM_PowerTarget(target);
}

static int s18a_l_action_800C80B8(Work *work, int mode)
{
    SVECTOR size1 = {400, 200, 400};
    SVECTOR pos1 = {0, 1000, 500};
    SVECTOR size2 = {1000, 200, 1000};
    SVECTOR pos2 = {0, 1000, -500};
    SVECTOR *size;
    SVECTOR *pos;
    TARGET  *target;

    target = &work->field_8C4;
    if (mode == 1)
    {
        size = &size2;
        pos = &pos2;
    }
    else
    {
        size = &size1;
        pos = &pos1;
    }

    GM_SetTarget(target, TARGET_CAPTURE, ENEMY_SIDE, size);
    GM_SetCaptureTarget(target, 0, 0, &work->field_918, &work->field_920);
    DG_SetPos2(&work->control.mov, &work->control.rot);
    DG_PutVector(pos, &target->center, 1);
    work->field_928 = GM_CaptureTarget(target);
    return work->field_928 != NULL;
}

static void s18a_l_action_800C8210(Work *work)
{
    int dir;

    dir = (ratan2(work->field_9B0, GM_PlayerBody->objs->objs[6].world.t[1] - work->body.objs->objs[6].world.t[1]) & 0xFFF) - 0x400;
    if (dir > 0x200)
    {
        dir = 0x200;
    }
    else if (dir < -0x200)
    {
        dir = -0x200;
    }
    work->adjust[6].vx = dir;

    dir = GV_DiffDirS(work->control.rot.vy, work->field_9AC);
    if (dir > -0x200 && dir < 0x200)
    {
        work->adjust[6].vy = dir;
    }
}

static void s18a_l_action_800C82A4(Work *work, int time)
{
    if (time == 0)
    {
        work->field_93C = 0;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0], 0, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    s18a_l_action_800C8210(work);

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (s18a_l_action_800C736C(work))
    {
        GM_ConfigObjectOverride(&work->body, s18a_dword_800C3318[0], 0, 4, 0);
        work->field_930 = 0;
        work->field_938 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (work->field_954 >= 0)
    {
        SetMode(work, s18a_l_action_800C839C);
    }

    work->target->class |= 0x17;
}

static void s18a_l_action_800C839C(Work *work, int time)
{
    CONTROL *control;
    int      dir;

    dir = work->field_954;
    control = &work->control;

    if (time == 0)
    {
        work->field_93C = 8;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[8], 0, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_l_action_800C8210(work);

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (s18a_l_action_800C736C(work))
    {
        GM_ConfigObjectOverride(&work->body, s18a_dword_800C3318[0], 0, 4, 0);
        work->field_930 = 0;
        work->field_938 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (dir < 0)
    {
        SetMode(work, s18a_l_action_800C82A4);
        GM_ConfigObjectOverride(&work->body, s18a_dword_800C3318[0], 0, 4, 0);
        work->field_930 = 0;
        work->field_938 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    control->turn.vy = dir;
    work->target->class |= 0x17;
}

static void s18a_l_action_800C84B8(Work *work, int time)
{
    if (time == 0)
    {
        work->field_93C = 6;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[6], 0, 4);
    }

    if (time == 0x35)
    {
        GM_SeSet(&work->control.mov, SE_C4_SWITCH);
    }

    if (work->body.is_end)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C8990);
        return;
    }

    work->target2->class = 1;
}

static void s18a_l_action_800C8558(Work *work, int time)
{
    if (time == 0)
    {
        work->field_93C = 7;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[7], 0, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    if (work->body.is_end)
    {
        work->field_93C = 4;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[4], 0, 4);
    }

    if (work->field_950 != 2)
    {
        if (s18a_l_action_800C736C(work))
        {
            GM_ConfigObjectOverride(&work->body, s18a_dword_800C3318[0], 0, 4, 0);
            work->field_930 = 0;
            work->field_938 = 0;
        }
        else
        {
            work->field_92C = s18a_l_action_800C82A4;
            work->field_934 = 0;
        }
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

static void s18a_l_action_800C863C(Work *work, int time)
{
    if (time == 0)
    {
        work->field_93C = 1;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[1], 0, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_l_action_800C8210(work);

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (work->field_954 >= 0)
    {
        work->control.turn.vy = work->field_954;
    }

    if (work->field_950 != 3)
    {
        if (s18a_l_action_800C736C(work))
        {
            GM_ConfigObjectOverride(&work->body, s18a_dword_800C3318[0], 0, 4, 0);
            work->field_930 = 0;
            work->field_938 = 0;
        }
        else
        {
            work->field_92C = s18a_l_action_800C82A4;
            work->field_934 = 0;
        }
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    work->target->class |= 0x17;
}

static void s18a_l_action_800C8754(Work *work, int time)
{
    if (time == 0)
    {
        work->field_93C = 2;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[2], 0, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_l_action_800C8210(work);

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (work->field_954 >= 0)
    {
        work->control.turn.vy = work->field_954;
    }

    if (work->field_950 != 4)
    {
        if (s18a_l_action_800C736C(work))
        {
            GM_ConfigObjectOverride(&work->body, s18a_dword_800C3318[0], 0, 4, 0);
            work->field_930 = 0;
            work->field_938 = 0;
        }
        else
        {
            work->field_92C = s18a_l_action_800C82A4;
            work->field_934 = 0;
        }
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    work->target->class |= 0x17;
}

static void s18a_l_action_800C886C(Work *work, int time)
{
    if (time == 0)
    {
        work->field_93C = 3;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[3], 0, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_l_action_800C8210(work);

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (GV_DiffDirAbs(work->control.rot.vy, work->field_9AC) >= 0x400)
    {
        work->control.turn.vy = work->field_9AC;
    }

    if (work->field_950 != 5)
    {
        if (s18a_l_action_800C736C(work))
        {
            GM_ConfigObjectOverride(&work->body, s18a_dword_800C3318[0], 0, 4, 0);
            work->field_930 = 0;
            work->field_938 = 0;
        }
        else
        {
            work->field_92C = s18a_l_action_800C82A4;
            work->field_934 = 0;
        }
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    work->target->class |= 0x17;
}

static void s18a_l_action_800C8990(Work *work, int time)
{
    if (time == 0)
    {
        work->field_93C = 4;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[4], 0, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7904(work))
    {
        return;
    }

    work->control.turn.vy = work->field_9AC;

    if (work->field_950 != 6)
    {
        if (s18a_l_action_800C736C(work))
        {
            GM_ConfigObjectOverride(&work->body, s18a_dword_800C3318[0], 0, 4, 0);
            work->field_930 = 0;
            work->field_938 = 0;
        }
        else
        {
            work->field_92C = s18a_l_action_800C82A4;
            work->field_934 = 0;
        }
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    work->target->class |= 0x17;
}

static void s18a_l_action_800C8A8C(Work *work, int time)
{
    if (time == 0)
    {
        work->field_93C = 3;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[3], 0, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_l_action_800C8210(work);

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (GV_DiffDirAbs(work->control.rot.vy, work->field_9AC) >= 0x400)
    {
        work->control.turn.vy = work->field_9AC;
    }

    if (work->field_950 != 7)
    {
        if (s18a_l_action_800C736C(work))
        {
            GM_ConfigObjectOverride(&work->body, s18a_dword_800C3318[0], 0, 4, 0);
            work->field_930 = 0;
            work->field_938 = 0;
        }
        else
        {
            work->field_92C = s18a_l_action_800C82A4;
            work->field_934 = 0;
        }
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    work->target->class |= 0x17;
}

static void s18a_l_action_800C8BB0(Work *work, int time)
{
    if (time == 0)
    {
        work->field_93C = 5;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[5], 0, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_l_action_800C8210(work);

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7904(work))
    {
        return;
    }

    if (GV_DiffDirAbs(work->control.rot.vy, work->field_9AC) >= 0x400)
    {
        work->control.turn.vy = work->field_9AC;
    }

    if (work->field_950 != 8)
    {
        if (s18a_l_action_800C736C(work))
        {
            GM_ConfigObjectOverride(&work->body, s18a_dword_800C3318[0], 0, 4, 0);
            work->field_930 = 0;
            work->field_938 = 0;
        }
        else
        {
            work->field_92C = s18a_l_action_800C82A4;
            work->field_934 = 0;
        }
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    work->target->class |= 0x17;
}

static void s18a_l_action_800C8CD4(Work *work, int time)
{
    CONTROL *control;

    control = &work->control;
    if (time == 0)
    {
        work->field_93C = 10;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[10], 0, 4);
        control->turn.vy = work->field_954;
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_l_action_800C8210(work);

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (work->field_950 != 12 || time > 10)
    {
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    work->target->class |= TARGET_SEEK | TARGET_POWER | TARGET_CAPTURE | TARGET_AVAIL;
}

static void s18a_l_action_800C8DC4(Work *work, int time)
{
    if (time == 0)
    {
        work->field_93C = 11;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[11], 0, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_l_action_800C8210(work);

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (work->field_954 >= 0)
    {
        work->control.turn.vy = work->field_954;
    }

    if (work->body.is_end != 0 || work->field_950 != 13)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    work->target->class |= TARGET_SEEK | TARGET_POWER | TARGET_CAPTURE | TARGET_AVAIL;
}

static void s18a_l_action_800C8EBC(Work *work, int time)
{
    CONTROL *control;

    control = &work->control;
    if (time == 0)
    {
        work->field_93C = 12;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[12], 0, 4);
    }

    if (time == 14)
    {
        work->field_93C = 12;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[12], 0, 4);
    }

    control->rot.vy = control->turn.vy = work->field_9AC;

    s18a_l_action_800C8210(work);

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (time > 28)
    {
        if (work->field_950 == 14)
        {
            work->field_940 = 1;
        }
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    if (work->m_ctrl.info1.frame < 8)
    {
        control->step.vx += GetSin(work->field_9AC, 12);
        control->step.vz += GetCos(work->field_9AC, 12);
    }

    work->target->class |= TARGET_SEEK | TARGET_POWER | TARGET_CAPTURE | TARGET_AVAIL;
}

static void s18a_l_action_800C9044(Work *work, int time)
{
    CONTROL *control;

    control = &work->control;
    if (time == 0)
    {
        work->field_93C = 13;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[13], 0, 4);
    }

    if (time == 14)
    {
        work->field_93C = 13;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[13], 0, 4);
    }

    control->rot.vy = control->turn.vy = work->field_9AC;

    s18a_l_action_800C8210(work);

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (time > 28 || work->field_950 != 15)
    {
        if (work->field_950 == 15)
        {
            work->field_940 = 1;
        }
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    if (work->m_ctrl.info1.frame < 8)
    {
        control->step.vx += GetSin(work->field_9AC, 12);
        control->step.vz += GetCos(work->field_9AC, 12);
    }

    work->target->class |= TARGET_SEEK | TARGET_POWER | TARGET_CAPTURE | TARGET_AVAIL;
}

static void s18a_l_action_800C91D4(Work *work, int time)
{
    CONTROL *control;
    int      dir;

    control = &work->control;
    if (time == 0)
    {
        work->field_93C = 12;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[12], 0, 4);
    }

    control->rot.vy = control->turn.vy = work->field_9AC;

    s18a_l_action_800C8210(work);

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (work->field_950 != 10)
    {
        if (s18a_l_action_800C736C(work))
        {
            GM_ConfigObjectOverride(&work->body, s18a_dword_800C3318[0], 0, 4, 0);
            work->field_930 = 0;
            work->field_938 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            return;
        }
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    if (work->m_ctrl.info1.frame < 8)
    {
        control->step.vx += GetSin(work->field_9AC, 64);
        control->step.vz += GetCos(work->field_9AC, 64);

        dir = work->field_9AC - 0x400;
        dir &= 0xFFF;
        control->step.vx += GetSin(dir, 48);
        control->step.vz += GetCos(dir, 48);
    }
}

static void s18a_l_action_800C9384(Work *work, int time)
{
    CONTROL *control;
    int      dir;

    control = &work->control;
    if (time == 0)
    {
        work->field_93C = 13;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[13], 0, 4);
    }

    control->rot.vy = control->turn.vy = work->field_9AC;

    s18a_l_action_800C8210(work);

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (work->field_950 != 11)
    {
        if (s18a_l_action_800C736C(work))
        {
            GM_ConfigObjectOverride(&work->body, s18a_dword_800C3318[0], 0, 4, 0);
            work->field_930 = 0;
            work->field_938 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            return;
        }
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    if (work->m_ctrl.info1.frame < 8)
    {
        control->step.vx += GetSin(work->field_9AC, 64);
        control->step.vz += GetCos(work->field_9AC, 64);

        dir = work->field_9AC + 0x400;
        dir &= 0xFFF;
        control->step.vx += GetSin(dir, 48);
        control->step.vz += GetCos(dir, 48);
    }
}

static void s18a_l_action_800C9534(Work *work, int time)
{
    CONTROL *control;

    control = &work->control;
    if (time == 0)
    {
        work->field_93C = 14;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[14], 0, 4);
        work->control.turn.vy = work->field_954;
    }

    if (time == 3)
    {
        s18a_l_action_800C7A68(work, 0);
    }

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (work->body.is_end != 0)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    if (time < 4)
    {
        control->step.vx = GetSin(work->field_9AC, 128);
        control->step.vz = GetCos(work->field_9AC, 128);
    }

    work->target->class |= TARGET_SEEK | TARGET_POWER | TARGET_CAPTURE | TARGET_AVAIL;
}

static void s18a_l_action_800C966C(Work *work, int time)
{
    CONTROL *control;

    control = &work->control;
    if (time == 0)
    {
        work->field_93C = 15;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[15], 0, 4);
        work->control.turn.vy = work->field_954;
    }

    if (time == 7)
    {
        s18a_l_action_800C7A68(work, 1);
    }

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (work->body.is_end != 0)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    if (time < 8)
    {
        control->step.vx = GetSin(work->field_9AC, 24);
        control->step.vz = GetCos(work->field_9AC, 24);
    }

    work->target->class |= TARGET_SEEK | TARGET_POWER | TARGET_CAPTURE | TARGET_AVAIL;
}

static void s18a_l_action_800C97AC(Work *work, int time)
{
    CONTROL *control;
    int      se;

    se = 0;
    control = &work->control;
    if (time == 0)
    {
        control->turn.vy = work->field_9AC;
        work->field_93C = 15;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[15], 0, 0);
    }

    if (time == 6)
    {
        se = s18a_l_action_800C7A68(work, 1);
        GM_SeSet(&control->mov, SE_PUNCH_SWING);
    }

    if (time == 11)
    {
        work->field_93C = 14;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[14], 0, 0);
    }

    if (time == 15)
    {
        se = s18a_l_action_800C7A68(work, 0);
        GM_SeSet(&control->mov, SE_PUNCH_SWING);
    }

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (se)
    {
        GM_SeSet(&control->mov, SE_PUNCH_HIT);
    }

    if (work->body.is_end != 0)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    work->target->class |= TARGET_SEEK | TARGET_POWER | TARGET_CAPTURE | TARGET_AVAIL;
}

static void s18a_l_action_800C990C(Work *work, int time)
{
    int se;

    se = 0;
    if (time == 0)
    {
        work->field_93C = 16;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[16], 0, 4);
        work->control.turn.vy = work->field_9AC;
    }

    if (time == 4)
    {
        se = s18a_l_action_800C7A68(work, 9);
        GM_SeSet(&work->control.mov, SE_KICK_SWING);
    }

    if (se)
    {
        GM_SeSet(&work->control.mov, SE_PUNCH_HIT);
    }

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (work->body.is_end != 0)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
    }

    work->target->class |= TARGET_SEEK | TARGET_POWER | TARGET_CAPTURE | TARGET_AVAIL;
}

static void s18a_l_action_800C9A0C(Work *work, int time)
{
    CONTROL *control;

    control = &work->control;
    if (time == 0)
    {
        work->field_93C = 17;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[17], 0, 4);
        control->turn.vy = work->field_9AC;
    }

    if (time == 10)
    {
        GM_SeSet(&control->mov, SE_KICK_SWING);
    }

    if (time == 12 && s18a_l_action_800C7A68(work, 3))
    {
        GM_SeSet(&control->mov, SE_KICK_HIT);
    }

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (work->body.is_end)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    control->step.vx = 0;
    control->step.vz = 0;
    work->target->class |= 0x17;
}

static void s18a_l_action_800C9B20(Work *work, int time)
{
    if (time == 0)
    {
        work->field_93C = 18;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[18], 0, 4);
        work->control.turn.vy = work->field_954;
    }

    if (time == 12)
    {
        if (GM_PlayerStatus & PLAYER_ACT_ONLY)
        {
            s18a_l_action_800C7A68(work, 8);
        }
        else
        {
            s18a_l_action_800C7A68(work, 5);
        }
        GM_SeSet(&work->control.mov, 0xB4);
    }

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (work->body.is_end)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    work->target->class |= 0x17;
}

static void s18a_l_action_800C9C2C(Work *work, int time)
{
    CONTROL *control;
    int      speed;
    int      hit;
    int      frame;

    speed = 0;
    hit = 0;
    control = &work->control;

    if (time == 0)
    {
        work->field_93C = 14;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[14], 0, 4);
        control->turn.vy = work->field_9AC;
    }
    if (time == 3)
    {
        hit = s18a_l_action_800C7A68(work, 2);
        GM_SeSet(&control->mov, SE_PUNCH_SWING);
    }
    if (time == 12)
    {
        work->field_93C = 15;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[15], 0, 0);
        control->turn.vy = work->field_9AC;
    }
    if (time == 19)
    {
        hit = s18a_l_action_800C7A68(work, 2);
        GM_SeSet(&control->mov, SE_PUNCH_SWING);
    }
    if (time == 30)
    {
        work->field_93C = 14;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[14], 0, 0);
        control->turn.vy = work->field_9AC;
    }
    if (time == 33)
    {
        hit = s18a_l_action_800C7A68(work, 2);
        GM_SeSet(&control->mov, SE_PUNCH_SWING);
    }
    if (time == 40)
    {
        work->field_93C = 17;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[17], 0, 4);
        control->turn.vy = work->field_9AC;
    }
    if (time == 52)
    {
        hit = s18a_l_action_800C7A68(work, 3);
        GM_SeSet(&control->mov, SE_KICK_SWING);
    }
    if (time == 65)
    {
        work->field_93C = 14;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[14], 0, 0);
        control->turn.vy = work->field_9AC;
    }
    if (time == 68)
    {
        hit = s18a_l_action_800C7A68(work, 2);
        GM_SeSet(&control->mov, SE_PUNCH_SWING);
    }
    if (time == 76)
    {
        work->field_93C = 16;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[16], 0, 4);
        control->turn.vy = work->field_9AC;
    }
    if (time == 80)
    {
        hit = s18a_l_action_800C7A68(work, 2);
        GM_SeSet(&work->control.mov, SE_KICK_SWING);
    }
    if (time == 86)
    {
        work->field_93C = 17;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[17], 0, 4);
        control->turn.vy = work->field_9AC;
    }
    if (time == 98)
    {
        hit = s18a_l_action_800C7A68(work, 3);
        GM_SeSet(&work->control.mov, SE_KICK_SWING);
    }
    if (time == 110)
    {
        work->field_93C = 16;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[16], 0, 4);
        control->turn.vy = work->field_9AC;
    }
    if (time == 114)
    {
        hit = s18a_l_action_800C7A68(work, 2);
        GM_SeSet(&work->control.mov, SE_KICK_SWING);
    }
    if (time == 120)
    {
        work->field_93C = 14;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[14], 0, 4);
        control->turn.vy = work->field_9AC;
    }
    if (time == 123)
    {
        hit = s18a_l_action_800C7A68(work, 2);
        GM_SeSet(&work->control.mov, SE_PUNCH_SWING);
    }
    if (time == 143)
    {
        work->field_93C = 17;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[17], 0, 4);
        control->turn.vy = work->field_9AC;
    }
    if (time == 155)
    {
        hit = s18a_l_action_800C7A68(work, 3);
        GM_SeSet(&work->control.mov, SE_KICK_SWING);
    }

    frame = work->m_ctrl.info1.frame;
    switch (work->field_93C)
    {
    case 14:
        if (frame < 4)
        {
            speed = 0x80;
        }
        break;
    case 15:
        if (frame < 8)
        {
            speed = 0x18;
        }
        break;
    case 16:
        if (frame < 1)
        {
            speed = 0x80;
        }
        break;
    case 17:
        if (frame < 4)
        {
            speed = 0x30;
        }
        break;
    }

    if (hit)
    {
        work->field_934 = 156;
    }

    if (work->body.is_end)
    {
        work->field_93C = 1;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[1], 0, 15);
    }

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (time == 190)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    control->step.vx = (speed * rsin(work->field_9AC)) / 4096;
    control->step.vz = (speed * rcos(work->field_9AC)) / 4096;
    work->target->class |= 0x17;
}

static void s18a_l_action_800CA1A4(Work *work, int time)
{
    CONTROL *control;
    int      hit;
    int      i;
    int      t1;
    int      t2;

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    hit = 0;
    control = &work->control;

    if (time == 0)
    {
        work->field_93C = 29;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[29], 0, 8);
        GM_SeSetMode(&control->mov, 0x84, GM_SEMODE_BOMB);
    }

    if (time < 15)
    {
        work->control.turn.vy = work->field_9AC;
    }

    t1 = 15;

    if (time == t1)
    {
        work->field_93C = 30;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[30], 0, 4);
    }

    t2 = 17;
    if (time == t2)
    {
        GM_SeSet(&control->mov, SE_KICK_SWING);
    }

    if (time == 31)
    {
        work->field_93C = 0;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0], 0, 15);
    }

    if (time > t2 && time < 43)
    {
        hit = s18a_l_action_800C7A68(work, 6);
    }

    if (hit > 0)
    {
        GM_SeSet(&work->control.mov, 0xB5);
        work->field_934 = t1 + 15;
    }

    if (time > t1 + 4 && time < t1 + 15)
    {
        for (i = 0; i < control->n_touches; i++)
        {
            if (GV_DiffDirAbs(control->rot.vy, GV_VecDir2(&control->vecs[i])) < 0x200)
            {
                work->field_934 = t1 + 15;
                break;
            }
        }
    }

    if (time > t1 + 61)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    work->target->class |= 0x17;
}

static void s18a_l_action_800CA3B4(Work *work, int time)
{
    if (time == 0)
    {
        work->field_93C = 32;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[32], 0, 4);
        s18a_l_action_800C80B8(work, 0);
    }

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (work->body.is_end)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
    }
}

static void s18a_l_action_800CA440(Work *work, int time)
{
    CONTROL *control;
    int      speed;
    int      frame;

    speed = 0;
    control = &work->control;
    if (time == 0)
    {
        work->field_93C = 15;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[15], 0, 0);
        control->turn.vy = work->field_9AC;
    }
    if (time == 7)
    {
        s18a_l_action_800C7A68(work, 1);
        GM_SeSet(&control->mov, SE_PUNCH_SWING);
    }
    if (time == 12)
    {
        work->field_93C = 14;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[14], 0, 0);
        control->turn.vy = work->field_9AC;
    }
    if (time == 17)
    {
        s18a_l_action_800C7A68(work, 0);
        GM_SeSet(&control->mov, SE_PUNCH_SWING);
    }
    if (time == 21)
    {
        work->field_93C = 16;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[16], 0, 4);
        control->turn.vy = work->field_9AC;
    }
    if (time == 25)
    {
        s18a_l_action_800C7A68(work, 2);
        GM_SeSet(&control->mov, SE_KICK_SWING);
    }

    frame = work->m_ctrl.info1.frame;
    switch (work->field_93C)
    {
    case 14:
        speed = 4;
        if (frame < speed)
        {
            speed = 128;
        }
        break;
    case 15:
        if (frame < 8)
        {
            speed = 24;
        }
        else
        {
            speed = 4;
        }
        break;
    case 16:
        if (frame <= 0)
        {
            speed = 128;
        }
        else
        {
            speed = 4;
        }
        break;
    case 17:
        speed = 4;
        if (frame < speed)
        {
            speed = 48;
        }
        break;
    }

    if (s18a_l_action_800C7684(work))
    {
        return;
    }
    if (s18a_l_action_800C7A18(work))
    {
        return;
    }
    if (time == 40)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }
    control->step.vx = speed * rsin(work->field_9AC) / 4096;
    control->step.vz = speed * rcos(work->field_9AC) / 4096;
    work->target->class |= 0x17;
}

static void s18a_l_action_800CA6E0(Work *work, int time)
{
    CONTROL *control;
    int      speed;
    int      result;
    int      frame;
    int      swing_time;

    speed = 0;
    result = speed;
    control = &work->control;
    if (time == 0)
    {
        control->turn.vy = work->field_9AC;
        work->field_93C = 15;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[15], 0, 0);
    }
    if (time == 6)
    {
        result = s18a_l_action_800C7A68(work, 1);
        GM_SeSet(&control->mov, SE_PUNCH_SWING);
    }
    if (time == 11)
    {
        work->field_93C = 14;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[14], 0, 0);
    }
    swing_time = 15;
    if (time == swing_time)
    {
        result = s18a_l_action_800C7A68(work, 0);
        GM_SeSet(&control->mov, SE_PUNCH_SWING);
    }
    if (time == 19)
    {
        work->field_93C = 16;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[16], 0, 4);
    }
    if (time == 23)
    {
        result = s18a_l_action_800C7A68(work, 2);
        GM_SeSet(&control->mov, SE_KICK_SWING);
    }
    if (time == 35)
    {
        work->field_93C = 0;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0], 0, 10);
    }
    if (result)
    {
        control->rot.vy = work->field_9AC;
        control->turn.vy = work->field_9AC;
        if (time <= swing_time)
        {
            GM_SeSet(&control->mov, SE_PUNCH_HIT);
        }
        else
        {
            GM_SeSet(&control->mov, SE_KICK_HIT);
        }
    }

    frame = work->m_ctrl.info1.frame;
    switch (work->field_93C)
    {
    case 14:
        speed = 4;
        if (frame < speed)
        {
            speed = 128;
        }
        break;
    case 15:
        if (frame < 8)
        {
            speed = 24;
        }
        else
        {
            speed = 4;
        }
        break;
    case 16:
        if (frame <= 0)
        {
            speed = 128;
        }
        else
        {
            speed = 4;
        }
        break;
    case 17:
        speed = 4;
        if (frame < speed)
        {
            speed = 48;
        }
        break;
    }
    speed /= 2;

    if (s18a_l_action_800C7684(work))
    {
        return;
    }
    if (s18a_l_action_800C7A18(work))
    {
        return;
    }
    if (time == 36)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }
    if (work->field_93C != 10)
    {
        control->step.vx = speed * rsin(control->rot.vy) / 4096;
        control->step.vz = speed * rcos(control->rot.vy) / 4096;
    }
    work->target->class |= 0x17;
}

static void s18a_l_action_800CA9FC(Work *work, int time)
{
    CONTROL *control;
    int      speed;
    int      flag;
    int      frame;
    int      dir;

    speed = 0;
    control = &work->control;
    flag = speed;

    if (time == 0)
    {
        work->field_93C = 12;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[12], 0, 4);
    }

    if (time == 14)
    {
        work->field_93C = 12;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[12], 0, 4);
    }

    if (time < 28)
    {
        control->rot.vy = control->turn.vy = work->field_9AC;
        speed = 24;
    }

    if (time == 28)
    {
        work->field_93C = 15;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[15], 0, 0);
        control->turn.vy = work->field_9AC;
    }

    if (time == 46)
    {
        work->field_93C = 14;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[14], 0, 0);
        control->turn.vy = work->field_9AC;
    }

    if (time == 57)
    {
        work->field_93C = 16;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[16], 0, 4);
        control->turn.vy = work->field_9AC;
    }

    frame = work->m_ctrl.info1.frame;
    switch (work->field_93C)
    {
    case 14:
        speed = 4;
        if (frame < 4)
        {
            speed = 128;
        }
        break;
    case 15:
        speed = 4;
        if (frame < 8)
        {
            speed = 24;
        }
        break;
    case 16:
        speed = 4;
        if (frame <= 0)
        {
            speed = 128;
        }
        break;
    case 17:
        speed = 4;
        if (frame < 4)
        {
            speed = 48;
        }
        break;
    }

    if (flag)
    {
        work->field_934 = 70;
    }

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (time == 75)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    if (time < 28)
    {
        control->step.vx += speed * rsin(work->field_9AC) / 4096;
        control->step.vz += speed * rcos(work->field_9AC) / 4096;
        dir = work->field_9AC - 0x400;
        dir &= 0xFFF;
        speed = 48;
        control->step.vx += rsin(dir) * speed / 4096;
        control->step.vz += rcos(dir) * speed / 4096;
    }
    else
    {
        control->step.vx = speed * rsin(work->field_9AC) / 4096;
        control->step.vz = speed * rcos(work->field_9AC) / 4096;
    }

    work->target->class |= 0x17;
}

static void s18a_l_action_800CAD88(Work *work, int time)
{
    CONTROL *control;
    int      speed;
    int      flag;
    int      frame;
    int      dir;

    speed = 0;
    control = &work->control;
    flag = speed;

    if (time == 0)
    {
        work->field_93C = 13;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[13], 0, 4);
    }

    if (time == 14)
    {
        work->field_93C = 13;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[13], 0, 4);
    }

    if (time < 28)
    {
        control->rot.vy = control->turn.vy = work->field_9AC;
        speed = 24;
    }

    if (time == 28)
    {
        work->field_93C = 15;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[15], 0, 0);
        control->turn.vy = work->field_9AC;
    }

    if (time == 46)
    {
        work->field_93C = 14;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[14], 0, 0);
        control->turn.vy = work->field_9AC;
    }

    if (time == 57)
    {
        work->field_93C = 16;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[16], 0, 4);
        control->turn.vy = work->field_9AC;
    }

    frame = work->m_ctrl.info1.frame;
    switch (work->field_93C)
    {
    case 14:
        speed = 4;
        if (frame < 4)
        {
            speed = 128;
        }
        break;
    case 15:
        speed = 4;
        if (frame < 8)
        {
            speed = 24;
        }
        break;
    case 16:
        speed = 4;
        if (frame <= 0)
        {
            speed = 128;
        }
        break;
    case 17:
        speed = 4;
        if (frame < 4)
        {
            speed = 48;
        }
        break;
    }

    if (flag)
    {
        work->field_934 = 70;
    }

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (time == 75)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    if (time < 28)
    {
        control->step.vx += speed * rsin(work->field_9AC) / 4096;
        control->step.vz += speed * rcos(work->field_9AC) / 4096;
        dir = work->field_9AC + 0x400;
        dir &= 0xFFF;
        speed = 48;
        control->step.vx += rsin(dir) * speed / 4096;
        control->step.vz += rcos(dir) * speed / 4096;
    }
    else
    {
        control->step.vx = speed * rsin(work->field_9AC) / 4096;
        control->step.vz = speed * rcos(work->field_9AC) / 4096;
    }

    work->target->class |= 0x17;
}

static void s18a_l_action_800CB114(Work *work, int time)
{
    CONTROL *control;
    int      dir;
    int      speed;

    control = &work->control;

    if (time == 0)
    {
        if (GV_Time & 1)
        {
            work->field_93C = 12;
            GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[12], 0, 4);
        }
        else
        {
            work->field_93C = 13;
            GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[13], 0, 4);
        }
    }

    control->rot.vy = control->turn.vy = work->field_9AC;
    s18a_l_action_800C8210(work);

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (time >= 15)
    {
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    if (work->m_ctrl.info1.frame < 8)
    {
        speed = 24;
        control->step.vx += rsin(work->field_9AC) * speed / 4096;
        control->step.vz += rcos(work->field_9AC) * speed / 4096;

        if (work->field_93C == 12)
        {
            dir = work->field_9AC - 0x400;
        }
        else
        {
            dir = work->field_9AC + 0x400;
        }
        dir &= 0xFFF;

        speed = 64;
        if (work->m_ctrl.info1.frame < 2)
        {
            speed = 128;
        }

        control->step.vx += speed * rsin(dir) / 4096;
        control->step.vz += speed * rcos(dir) / 4096;
    }

    work->target->class |= 0x17;
}

static void s18a_l_action_800CB310(Work *work, int time)
{
    CONTROL *control;

    control = &work->control;

    if (time == 0)
    {
        work->field_93C = 19;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[19], 0, 4);
        work->field_988 -= work->dmg_y[0];
        if (work->field_988 < 0)
        {
            work->field_988 = 0;
        }
        GM_SeSet(&control->mov, SE_PUNCH_HIT);
        GM_SeSetMode(&control->mov, 0x87, GM_SEMODE_BOMB);
        s18a_l_action_800CC488(work, 6);
    }

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (s18a_l_action_800C7584(work))
    {
        return;
    }

    if (time > 10)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
        work->field_948 = 30;
        return;
    }

    work->target->class |= 0x17;
}

static void s18a_l_action_800CB418(Work *work, int time)
{
    CONTROL *control;
    int      speed;

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    control = &work->control;

    if (time == 0)
    {
        work->field_93C = 20;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[20], 0, 4);
        work->field_988 -= work->dmg_y[1];
        if (work->field_988 < 0)
        {
            work->field_988 = 0;
        }
        GM_SeSet(&control->mov, SE_KICK_HIT);
        GM_SeSetMode(&control->mov, 0x86, GM_SEMODE_BOMB);
        s18a_l_action_800CC488(work, 6);
    }

    if (time > 10)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
        work->field_948 = 30;
        return;
    }

    if (time < 3)
    {
        speed = -256;
        control->step.vx = rsin(work->field_9AC) * speed / 4096;
        control->step.vz = rcos(work->field_9AC) * speed / 4096;
    }

    work->target->class |= 0x17;
}

static void s18a_l_action_800CB56C(Work *work, int time)
{
    CONTROL *control;

    control = &work->control;

    if (time == 0)
    {
        work->field_93C = 31;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[31], 0, 1);
        GM_SeSet(&control->mov, SE_KICK_SWING);
    }

    work->field_90C = -1000;

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (work->field_950 == 9)
    {
        return;
    }

    work->field_940 = 1;

    if (s18a_l_action_800C736C(work))
    {
        GM_ConfigObjectOverride(&work->body, s18a_dword_800C3318[0], 0, 4, 0);
        work->field_930 = 0;
        work->field_938 = 0;
    }
    else
    {
        work->field_92C = s18a_l_action_800C82A4;
        work->field_934 = 0;
    }

    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

static void s18a_l_action_800CB640(Work *work, int time)
{
    CONTROL *control;

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    control = &work->control;
    if (time == 0)
    {
        work->field_93C = 0x15;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0x15], 0, 4);
        work->field_988 -= work->dmg_y[1];
        if (work->field_988 < 0)
        {
            work->field_988 = 0;
        }
        GM_SeSet(&control->mov, SE_KICK_HIT);
        GM_SeSetMode(&control->mov, 0x86, GM_SEMODE_BOMB);
        control->rot.vy = control->turn.vy = work->field_9AC;
    }

    work->field_944 = 1;
    work->target2->class = 1;

    if (time == 10)
    {
        GM_SeSet(&work->control.mov, 0xB1);
    }

    if (work->body.is_end)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800CB780);
        return;
    }

    control->step.vx /= 2;
    control->step.vz /= 2;
}

static void s18a_l_action_800CB780(Work *work, int time)
{
    if (time == 0)
    {
        work->field_93C = 0x16;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0x16], 0, 4);
        if (work->field_988 > 30)
        {
            work->field_934 = 30;
        }
    }

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (work->field_988 < 30)
    {
        switch (GM_GameLevel)
        {
        case 2:
        case 3:
            if (!(time & 7))
            {
                work->field_988++;
            }
            break;
        default:
            if (!(time & 1))
            {
                work->field_988++;
            }
            break;
        }
    }

    work->field_944 = 1;
    if ((255 - work->field_988) / 25 < time)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800CB8AC);
    }
}

static void s18a_l_action_800CB8AC(Work *work, int time)
{
    CONTROL *control;
    int      flag;

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    flag = 0;

    control = &work->control;
    if (time == 0)
    {
        work->field_93C = 0x17;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0x17], 0, 4);
    }

    if (time == 12)
    {
        GM_SeSet(&control->mov, 0xB6);
    }

    if (time == 32)
    {
        flag = s18a_l_action_800C7A68(work, 4);
    }

    if (flag)
    {
        GM_SeSet(&control->mov, SE_KICK_HIT);
    }

    if (time == 41)
    {
        GM_SeSetMode(&control->mov, 0xA1, GM_SEMODE_NORMAL);
    }

    if (time == 43)
    {
        GM_SeSetMode(&control->mov, 0xA0, GM_SEMODE_NORMAL);
    }

    if (work->body.is_end)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    if (time < 32)
    {
        work->field_944 = 1;
    }
}

static void s18a_l_action_800CB9D0(Work *work, int time)
{
    CONTROL *control;
    int      dir;

    control = &work->control;
    if (time == 0)
    {
        work->field_93C = 0x18;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0x18], 0, 4);
        GM_SeSetMode(&control->mov, 0x86, GM_SEMODE_BOMB);
        work->field_988 -= work->dmg_y[2];
        if (work->field_988 < 0)
        {
            work->field_988 = 0;
        }
    }

    if (s18a_l_action_800C7684(work))
    {
        return;
    }

    if (time == 21)
    {
        GM_SeSet(&work->control.mov, 0xB1);
        GM_SeSetMode(&work->control.mov, 0x87, GM_SEMODE_BOMB);
    }

    if (time == 59)
    {
        dir = (control->rot.vy + 0x800) & 0xFFF;
        control->rot.vy = dir;
        control->turn.vy = dir;
        work->field_93C = 3;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[3], 0, 0);
    }

    if (time >= 61)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    if (time < 24)
    {
        control->turn = *work->target->field_1C;
    }

    work->field_944 = 1;
    work->target2->class = 1;
}

static void s18a_l_action_800CBB50(Work *work, int time)
{
    SVECTOR  vec[2];
    CONTROL *control;
    int      flag;
    int      base;

    control = &work->control;
    if (time == 0)
    {
        control->mov = work->field_A44;
        printf("pos0 %d %d %d \n", work->control.mov.vx, control->mov.vy, control->mov.vz);
        work->field_914 = s18a_l_action_800C722C(&control->mov, &control->turn.vy);
        printf(" climb type = %d \n", work->field_914);

        switch (work->field_914)
        {
        case 2:
        case 5:
        case 6:
        case 7:
            work->field_93C = 0x1A;
            GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0x1A], 0, 4);
            break;
        case 0:
        case 1:
        case 3:
            work->field_93C = 0x21;
            GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0x21], 0, 4);
            break;
        case 4:
            work->field_93C = 0x24;
            GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0x24], 0, 4);
            break;
        }

        work->field_9A4 = 1;
        work->field_910 = control->levels[0];

        flag = 16;
        if (work->field_914 & 1)
        {
            flag = 32;
        }

        if (HZD_NearHazardCheck(control->map->hzd, &work->control.mov, 5000, 4, flag) == 0)
        {
            printf(" Err Err Err Liquid Near Err !! \n");
        }
        else
        {
            HZD_GetNearVector(vec);
        }

        control->mov.vx += vec[0].vx;
        control->mov.vy += vec[0].vy;
        control->mov.vz += vec[0].vz;
        control->step.vx = 0;
        control->step.vz = 0;
        GM_SeSet(&control->mov, 0xB2);
        return;
    }

    base = 30;
    if (time == 26)
    {
        switch (work->field_914)
        {
        case 2:
        case 5:
        case 6:
        case 7:
            work->field_93C = 0x1B;
            GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0x1B], 0, 4);
            break;
        case 0:
        case 1:
        case 3:
            work->field_93C = 0x22;
            GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0x22], 0, 4);
            break;
        case 4:
            work->field_93C = 0x25;
            GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0x25], 0, 4);
            break;
        }
    }
    else if (time == 58)
    {
        switch (work->field_914)
        {
        case 2:
        case 5:
        case 6:
        case 7:
            work->field_93C = 0x1C;
            GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0x1C], 0, 4);
            break;
        case 0:
        case 1:
        case 3:
            work->field_93C = 0x23;
            GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0x23], 0, 4);
            break;
        case 4:
            work->field_93C = 0x26;
            GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0x26], 0, 4);
            break;
        }
        GM_SeSet(&control->mov, 0xB3);
    }

    if (time > base + 30 && work->body.is_end)
    {
        work->control.height = work->body.height = 1100;
        work->field_93C = 0;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0], 0, 0);
        work->field_940 = 1;
        work->field_948 = 30;
        work->field_9A4 = 0;
        SetMode(work, s18a_l_action_800C82A4);
        return;
    }

    if (time > 26 && time < base + 28)
    {
        control->step.vx = 0;
        control->step.vz = 0;
    }

    if ((work->field_914 == 2 || work->field_914 == 6) && time > base + 30 && time < base + 50)
    {
        work->field_910 += 16;
    }
}

static void s18a_l_action_800CBF38(Work *work, int time)
{
    SVECTOR  vec1;
    SVECTOR  vec2;
    SVECTOR  pos;
    SVECTOR  rot;
    MATRIX   mat;
    CONTROL *control;
    HZD_SEG *seg;
    int      dir;
    int      dir1;
    int      dir2;
    int      diff;

    control = &work->control;
    if (time != 0)
    {
        return;
    }

    work->field_93C = 0x27;
    GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[0x27], 0, 4);
    work->field_9A4 = 2;
    work->field_910 = control->levels[0];

    if (HZD_OnlineHazardCheck(control->map->hzd, &s18a_svec_800C3368, &control->mov, 4, 4))
    {
        vec1.vx = s18a_svec_800C3368.vx - work->control.mov.vx;
        vec1.vy = 0;
        vec1.vz = s18a_svec_800C3368.vz - control->mov.vz;
        dir = GV_VecDir2(&vec1);

        seg = HZD_GetOnlineHazard();
        vec2.vx = seg->p2.x - seg->p1.x;
        vec2.vy = 0;
        vec2.vz = seg->p2.z - seg->p1.z;
        dir1 = GV_VecDir2(&vec2) + 0x400;
        dir1 &= 0xFFF;
        diff = GV_DiffDirAbs(dir1, dir);
        dir2 = dir1 + 0x7E8;
        dir2 &= 0xFFF;

        if (diff < GV_DiffDirAbs(dir2, dir))
        {
            control->turn.vy = dir1;
        }
        else
        {
            control->turn.vy = dir2;
        }

        HZD_GetOnlinePoint(&pos);
        rot.vx = 0;
        rot.vy = control->turn.vy;
        rot.vz = 0;
        DG_SetPos2(&pos, &rot);
        DG_MovePos(&s18a_svec_800C3370);
        ReadRotMatrix(&mat);
        control->mov.vx = mat.t[0];
        control->mov.vy = mat.t[1];
        control->mov.vz = mat.t[2];
    }
    else
    {
        printf(" Err Err Err Liquid Err !! \n");
    }

    s18a_dword_800E3EF0 = control->mov.vy;
}

static void s18a_l_action_800CC0F0(Work *work, int time)
{
    if (time == 0)
    {
        work->field_93C = 25;
        GM_ConfigObjectAction(&work->body, s18a_dword_800C3318[25], 0, 4);
        work->control.turn = GM_PlayerControl->rot;
        s18a_l_action_800C80B8(work, 1);
        GM_SeSetMode(&work->control.mov, 0x87, GM_SEMODE_BOMB);
    }

    if (s18a_l_action_800C7A18(work))
    {
        return;
    }

    if (time == 35)
    {
        GM_SeSet(&work->control.mov, 0xBB);
    }

    if (work->body.is_end)
    {
        work->field_940 = 1;
        SetMode(work, s18a_l_action_800C82A4);
    }
    else
    {
        work->target->class |= 0x17;
    }
}

static void s18a_l_action_800CC1F0(Work *work)
{
    if (work->field_948 > 0)
    {
        if (work->field_948 & 2)
        {
            work->body.objs->flag |= 0x80;
        }
        else
        {
            work->body.objs->flag &= ~0x80;
        }
        work->target->class = TARGET_AVAIL;
        work->target->captured = 0;
        work->field_948--;
        work->target2->class = TARGET_AVAIL;
    }
    else
    {
        work->field_948 = 0;
    }
}

static void s18a_l_action_800CC278(Work *work)
{
    sna_act_helper2_helper2_80033054(work->control.name, &work->adjust[5]);
}

void s18a_l_action_800CC2A0(Work *work)
{
    CONTROL         *control;
    OBJECT          *body;
    LiquidActionFunc func;
    int              time;

    work->target->class = TARGET_AVAIL;
    if (!(GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND)))
    {
        work->target2->class = 9;
    }
    else
    {
        work->target2->class = TARGET_AVAIL;
    }

    control = &work->control;
    func = work->field_92C;
    body = &work->body;
    work->field_940 = 0;
    work->field_944 = 0;
    work->field_9A8 = 0;
    time = work->field_934++;
    if (func == NULL)
    {
        func = s18a_l_action_800C82A4;
        work->field_92C = func;
    }
    func(work, time);

    func = work->field_930;
    if (func != NULL)
    {
        time = work->field_938++;
        func(work, time);
    }

    work->target->damaged = 0;
    s18a_l_action_800CC1F0(work);
    s18a_l_action_800CC278(work);

    control->height = body->height;
    if (work->field_9A4 == 1)
    {
        control->r_sphere = -2;
        control->mov.vy = work->field_910 + body->height;
    }
    else if (work->field_9A4 == 2)
    {
        control->r_sphere = -2;
        work->field_90C -= 4;
        control->mov.vy += (control->step.vy = work->field_90C);
    }
    else if (work->field_9A4 == 3)
    {
        control->r_sphere = -2;
        work->field_90C -= 1;
        control->mov.vy += (control->step.vy = work->field_90C);
    }
    else
    {
        if (work->field_944 != 0)
        {
            control->r_sphere = -1;
        }
        else
        {
            control->r_sphere = GV_NearExp2(control->r_sphere, 450);
        }
    }

    if (work->field_9A4 == 0)
    {
        if (work->field_90C < 0 && control->grounded)
        {
            work->field_90C = 0;
        }
        work->field_90C -= 16;
        control->step.vy = work->field_90C;
    }
}

static void s18a_l_action_800CC488(Work *work, int index)
{
    MATRIX world;

    DG_SetPos(&work->body.objs->objs[index].world);
    DG_MovePos(&s18a_svec_800C3378);
    DG_RotatePos(&s18a_svec_800C3380);
    ReadRotMatrix(&world);
    NewBlood(&world, 0);
}

static void s18a_l_action_800CC4F0(Work *work)
{
    MATRIX *object;
    MATRIX  world;

    object = &work->body.objs->objs[4].world;
    DG_SetPos(object);
    DG_MovePos(&s18a_svec_800C3394);
    ReadRotMatrix(&world);
    GM_SeSet(&work->control.mov, SE_SOCOM_SHOT2);
    AN_SocomFlash(object, &world, 0);
    s18a_l_think_800CC6A8(work, s18a_l_action_800CC4F0);
}

static void s18a_l_action_800CC56C(Work *work)
{
}

static void s18a_l_action_800CC574(Work *work)
{
    int frame;

    frame = work->m_ctrl.info1.frame;
    switch (work->field_93C)
    {
    case 8:
        if (frame == 16)
        {
            GM_SeSetMode(&work->control.mov, 0xA1, GM_SEMODE_NORMAL);
        }
        else if (frame == 8)
        {
            GM_SeSetMode(&work->control.mov, 0xA0, GM_SEMODE_NORMAL);
        }
        break;
    case 10:
        if (frame == 4)
        {
            GM_SeSetMode(&work->control.mov, 0xA1, GM_SEMODE_NORMAL);
        }
        break;
    case 11:
        if (frame == 8 || frame == 13)
        {
            GM_SeSetMode(&work->control.mov, 0xA1, GM_SEMODE_NORMAL);
        }
        else if (frame == 15)
        {
            GM_SeSetMode(&work->control.mov, 0xA0, GM_SEMODE_NORMAL);
        }
        break;
    case 13:
        if (frame == 6 || frame == 14)
        {
            GM_SeSetMode(&work->control.mov, 0xA1, GM_SEMODE_NORMAL);
        }
        else if (frame == 15)
        {
            GM_SeSetMode(&work->control.mov, 0xA0, GM_SEMODE_NORMAL);
        }
        break;
    case 12:
        if (frame == 6 || frame == 14)
        {
            GM_SeSetMode(&work->control.mov, 0xA1, GM_SEMODE_NORMAL);
        }
        else if (frame == 15)
        {
            GM_SeSetMode(&work->control.mov, 0xA0, GM_SEMODE_NORMAL);
        }
        break;
    }
}
