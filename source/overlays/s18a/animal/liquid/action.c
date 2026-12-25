#include "liquid.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "mts.h"                    // for fprintf
#include "chara/snake/sna_init.h"   // for sna_act_helper2_helper2_80033054

/*---------------------------------------------------------------------------*/

int s18a_liq_act_800C7684(Work *work);
void s18a_liq_act_800C839C(Work *work, int time);
void s18a_liq_act_800C84B8(Work *work, int time);
void s18a_liq_act_800C8558(Work *work, int time);
void s18a_liq_act_800C863C(Work *work, int time);
void s18a_liq_act_800C8754(Work *work, int time);
void s18a_liq_act_800C886C(Work *work, int time);
void s18a_liq_act_800C8990(Work *work, int time);
void s18a_liq_act_800C8A8C(Work *work, int time);
void s18a_liq_act_800C8BB0(Work *work, int time);
void s18a_liq_act_800C8CD4(Work *work, int time);
void s18a_liq_act_800C8DC4(Work *work, int time);
void s18a_liq_act_800C8EBC(Work *work, int time);
void s18a_liq_act_800C9044(Work *work, int time);
void s18a_liq_act_800C91D4(Work *work, int time);
void s18a_liq_act_800C9384(Work *work, int time);
void s18a_liq_act_800C9534(Work *work, int time);
void s18a_liq_act_800C966C(Work *work, int time);
void s18a_liq_act_800C97AC(Work *work, int time);
void s18a_liq_act_800C990C(Work *work, int time);
void s18a_liq_act_800C9A0C(Work *work, int time);
void s18a_liq_act_800C9B20(Work *work, int time);
void s18a_liq_act_800C9C2C(Work *work, int time);
void s18a_liq_act_800CA1A4(Work *work, int time);
void s18a_liq_act_800CA3B4(Work *work, int time);
void s18a_liq_act_800CA440(Work *work, int time);
void s18a_liq_act_800CA6E0(Work *work, int time);
void s18a_liq_act_800CA9FC(Work *work, int time);
void s18a_liq_act_800CAD88(Work *work, int time);
void s18a_liq_act_800CB114(Work *work, int time);
void s18a_liq_act_800CB310(Work *work, int time);
void s18a_liq_act_800CB418(Work *work, int time);
void s18a_liq_act_800CB56C(Work *work, int time);
void s18a_liq_act_800CB640(Work *work, int time);
void s18a_liq_act_800CB780(Work *work, int time);
void s18a_liq_act_800CB8AC(Work *work, int time);
void s18a_liq_act_800CB9D0(Work *work, int time);
void s18a_liq_act_800CC0F0(Work *work, int time);

short ActionTable[40] = {
    0, 0, 1, 2, 37, 2, 36, 38,
    3, 4, 23, 7, 5, 6, 9, 8,
    11, 10, 29, 12, 13, 17, 18, 19,
    15, 16, 20, 21, 22, 27, 24, 25,
    26, 30, 31, 32, 33, 34, 35, 28,
};

SVECTOR s18a_dword_800C3368 = {2500, 10000, 500};
SVECTOR s18a_dword_800C3370 = {0, 0, -1000};

int SECTION(".bss") s18a_dword_800E3EF0;

/*---------------------------------------------------------------------------*/

int s18a_liq_act_800C722C(SVECTOR *pos, short *out)
{
    int vz = pos->vz;
    int vx = pos->vx;

    if (vz >= 4751)
    {
        printf("climb area  0 \n");
        *out = 2048;
        return 0;
    }
    if (vz < -1250)
    {
        printf("climb area  4 \n");
        *out = 4072;
        return 4;
    }
    if (vx < -750)
    {
        printf("climb area  3 \n");
        *out = 1024;
        return 3;
    }
    if (vx < 1250)
    {
        printf("climb area  2 \n");
        *out = 1746;
        return 2;
    }
    if (vx < 2500)
    {
        printf("climb area  1 \n");
        *out = 1152;
        return 1;
    }
    if (vx < 3250)
    {
        printf("climb area  7 \n");
        *out = 2882;
        return 7;
    }
    else if (vx < 5500)
    {
        printf("climb area  6 \n");
        *out = 2321;
        return 6;
    }
    else
    {
        printf("climb area  5 \n");
        *out = 3048;
        return 5;
    }
}

int s18a_liq_act_800C736C(Work *work)
{
    if (work->command == 0)
    {
        return 0;
    }

    switch (work->command)
    {
    case 1:
        SetModeNoAdjust(work, s18a_liq_act_800C84B8);
        return 1;
    case 2:
        SetModeNoAdjust(work, s18a_liq_act_800C8558);
        return 1;
    case 3:
        SetModeNoAdjust(work, s18a_liq_act_800C863C);
        return 1;
    case 4:
        SetModeNoAdjust(work, s18a_liq_act_800C8754);
        return 1;
    case 5:
        SetModeNoAdjust(work, s18a_liq_act_800C886C);
        return 1;
    case 6:
        SetModeNoAdjust(work, s18a_liq_act_800C8990);
        return 1;
    case 7:
        SetModeNoAdjust(work, s18a_liq_act_800C8A8C);
        return 1;
    case 8:
        SetModeNoAdjust(work, s18a_liq_act_800C8BB0);
        return 1;
    case 9:
        SetModeNoAdjust(work, s18a_liq_act_800CB56C);
        return 1;
    case 10:
        SetModeNoAdjust(work, s18a_liq_act_800C91D4);
        return 1;
    case 11:
        SetModeNoAdjust(work, s18a_liq_act_800C9384);
        return 1;
    case 12:
        SetModeNoAdjust(work, s18a_liq_act_800C8CD4);
        return 1;
    case 13:
        SetModeNoAdjust(work, s18a_liq_act_800C8DC4);
        return 1;
    case 14:
        SetModeNoAdjust(work, s18a_liq_act_800C8EBC);
        return 1;
    case 15:
        SetModeNoAdjust(work, s18a_liq_act_800C9044);
        return 1;
    case 16:
        SetModeNoAdjust(work, s18a_liq_act_800C9534);
        return 1;
    case 17:
        SetModeNoAdjust(work, s18a_liq_act_800C966C);
        return 1;
    case 18:
        SetModeNoAdjust(work, s18a_liq_act_800C97AC);
        return 1;
    case 19:
        SetModeNoAdjust(work, s18a_liq_act_800C990C);
        return 1;
    case 20:
        SetModeNoAdjust(work, s18a_liq_act_800C9A0C);
        return 1;
    case 21:
        SetModeNoAdjust(work, s18a_liq_act_800C9B20);
        return 1;
    case 22:
        SetModeNoAdjust(work, s18a_liq_act_800C9C2C);
        return 1;
    case 23:
        SetModeNoAdjust(work, s18a_liq_act_800CA1A4);
        return 1;
    case 30:
        SetModeNoAdjust(work, s18a_liq_act_800CA3B4);
        return 1;
    case 24:
        SetModeNoAdjust(work, s18a_liq_act_800CA440);
        return 1;
    case 25:
        SetModeNoAdjust(work, s18a_liq_act_800CA6E0);
        return 1;
    case 26:
        SetModeNoAdjust(work, s18a_liq_act_800CA9FC);
        return 1;
    case 27:
        SetModeNoAdjust(work, s18a_liq_act_800CAD88);
        return 1;
    }

    return 0;
}

int s18a_liq_act_800C7584(Work *work)
{
    TARGET *target = work->target;

    if (target->damaged & TARGET_POWER)
    {
        fprintf(1, "WEAPON=0x%x a_mode=0x%x p_faint=%d\n", GM_Weapon, target->a_mode, target->faint);

        switch (target->a_mode)
        {
        case 3:
            target->force = DG_ZeroVector;
            SetModeNoAdjust(work, s18a_liq_act_800CB310);
            break;
        case 4:
            if (work->life < 64)
            {
                SetModeNoAdjust(work, s18a_liq_act_800CB640);
            }
            else
            {
                SetModeNoAdjust(work, s18a_liq_act_800CB418);
            }
            break;
        }

        target->damage = 0;
        target->damaged = 0;
        return 1;
    }

    return 0;
}

const char s18a_aPosddd_800E2EA0[] = "pos%d %d %d \n";

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800C7684.s")

int s18a_liq_act_800C7878(Work *work)
{
    TARGET *target = work->target;

    if (target->damaged & TARGET_CAPTURE)
    {
        if (target->a_mode == 36)
        {
            SetMode(work, s18a_liq_act_800CB9D0);
        }
        else
        {
            SetMode(work, s18a_liq_act_800CC0F0);
        }
        target->damaged = 0;
        return 1;
    }
    return 0;
}

int s18a_liq_act_800C7904(Work *work)
{
    TARGET *target = work->target;

    if (target->damaged & TARGET_POWER)
    {
        switch (target->a_mode)
        {
        case 3:
            target->force = DG_ZeroVector;
            SetModeNoAdjust(work, s18a_liq_act_800CB56C);
            break;
        case 4:
            SetModeNoAdjust(work, s18a_liq_act_800CB114);
            break;
        }

        target->damage = 0;
        target->damaged = 0;
        return 1;
    }

    if (target->damaged & TARGET_CAPTURE)
    {
        if (target->a_mode == 36)
        {
            SetMode(work, s18a_liq_act_800CB9D0);
        }
        else
        {
            SetMode(work, s18a_liq_act_800CC0F0);
        }
        target->damaged = 0;
        return 1;
    }

    return 0;
}

int s18a_liq_act_800C7A18(Work *work)
{
    if (s18a_liq_act_800C7584(work) == 0 && s18a_liq_act_800C7878(work) == 0)
    {
        return 0;
    }
    work->target->class = TARGET_AVAIL;
    return 1;
}

int s18a_liq_act_800C7A68(Work *work, int mode)
{
    SVECTOR  vec;
    SVECTOR  pos1 = {-200, 1000, 600};
    SVECTOR  pos2 = {200, 1000, 600};
    SVECTOR  pos3 = {0, 1000, 900};
    SVECTOR  pos4 = {0, 0, 900};
    SVECTOR  pos5 = {0, 1000, 900};
    SVECTOR  pos6 = {0, 1000, 900};
    SVECTOR  pos7 = {0, -1000, 500};
    SVECTOR  pos8 = {0, -3000, 1000};
    SVECTOR  pos9 = {0, 1000, 500};
    SVECTOR  pos10 = {0, 1000, 0};
    SVECTOR  size1 = {200, 400, 500};
    SVECTOR  size2 = {200, 400, 300};
    SVECTOR  size3 = {200, 500, 700};
    SVECTOR  size4 = {400, 500, 700};
    SVECTOR  force1 = {0, 0, 50};
    SVECTOR  force2 = {0, 0, 0};
    SVECTOR  force3 = {5, 200, 100};
    TARGET  *target;

    target = &work->punch;
    DG_SetPos2(&work->control.mov, &work->control.rot);

    switch (mode)
    {
    case 0:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size1);
        DG_RotVector(&force1, &vec, 1);
        GM_SetPowerTarget(target, 0, 3, work->damage[3], 1, &vec);
        DG_PutVector(&pos1, &target->center, 1);
        break;
    case 1:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size1);
        DG_RotVector(&force1, &vec, 1);
        GM_SetPowerTarget(target, 0, 3, work->damage[3], 1, &vec);
        DG_PutVector(&pos2, &target->center, 1);
        break;
    case 2:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size3);
        DG_RotVector(&force1, &vec, 1);
        GM_SetPowerTarget(target, 0, 2, work->damage[4], 1, &vec);
        DG_PutVector(&pos3, &target->center, 1);
        break;
    case 3:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size3);
        DG_RotVector(&force1, &vec, 1);
        GM_SetPowerTarget(target, 0, 2, work->damage[4], 1, &vec);
        DG_PutVector(&pos5, &target->center, 1);
        break;
    case 4:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size1);
        DG_RotVector(&force3, &vec, 1);
        GM_SetPowerTarget(target, 0, 2, work->damage[5], 1, &vec);
        DG_PutVector(&pos6, &target->center, 1);
        break;
    case 5:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size4);
        DG_RotVector(&force2, &vec, 1);
        GM_SetPowerTarget(target, 0, 3, work->damage[6], 1, &vec);
        DG_PutVector(&pos7, &target->center, 1);
        break;
    case 6:
        switch (GM_GameLevel)
        {
        case GM_LEVEL_NORMAL:
        case GM_LEVEL_HARD:
        case GM_LEVEL_EXTREME:
            GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size2);
            break;
        default:
            GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size1);
            break;
        }
        DG_RotVector(&force1, &vec, 1);
        GM_SetPowerTarget(target, 0, 2, work->damage[7], 1, &vec);
        DG_PutVector(&pos9, &target->center, 1);
        break;
    case 7:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size1);
        DG_RotVector(&force1, &vec, 1);
        GM_SetPowerTarget(target, 0, 2, 100, 1, &vec);
        DG_PutVector(&pos10, &target->center, 1);
        break;
    case 8:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size4);
        DG_RotVector(&force2, &vec, 1);
        GM_SetPowerTarget(target, 0, 3, work->damage[6], 1, &vec);
        DG_PutVector(&pos8, &target->center, 1);
        break;
    case 9:
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size3);
        DG_RotVector(&force1, &vec, 1);
        GM_SetPowerTarget(target, 0, 2, work->damage[4], 1, &vec);
        DG_PutVector(&pos4, &target->center, 1);
        break;
    }

    return GM_PowerTarget(target);
}

int s18a_liq_act_800C80B8(Work *work, int mode)
{
    SVECTOR size1 = {400, 200, 400};
    SVECTOR pos1 = {0, 1000, 500};
    SVECTOR size2 = {1000, 200, 1000};
    SVECTOR pos2 = {0, 1000, -500};
    TARGET *target;
    SVECTOR *size;
    SVECTOR *pos;

    target = &work->punch;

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

void s18a_liq_act_800C8210(Work *work)
{
    int trans;
    int near;

    trans = GM_PlayerBody->objs->objs[6].world.t[1] - work->body.objs->objs[6].world.t[1];
    trans = (ratan2(work->player_dist, trans) & 4095) - 1024;

    if (trans > 512)
    {
        trans = 512;
    }
    else if (trans < -512)
    {
        trans = -512;
    }

    work->adjust[6].vx = trans;
    near = GV_DiffDirS(work->control.rot.vy, work->player_dir);
    if ((near + 511) < 1023u)
    {
        work->adjust[6].vy = near;
    }
}

void s18a_liq_act_800C82A4(Work *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 0, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    if (s18a_liq_act_800C7684(work))
    {
        return;
    }

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (s18a_liq_act_800C736C(work))
    {
        UnsetMode(work);
        return;
    }

    if (work->dir >= 0)
    {
        SetModeNoAdjust(work, s18a_liq_act_800C839C);
    }

    work->target->class |= TARGET_FLAG;
}

void s18a_liq_act_800C839C(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      dir = work->dir;

    if (time == 0)
    {
        SetAction(work, 8, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (s18a_liq_act_800C736C(work))
    {
        UnsetMode(work);
    }
    else if (dir < 0)
    {
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
        UnsetMode(work);
    }
    else
    {
        control->turn.vy = dir;
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C84B8(Work *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 6, 4);
    }

    if (time == 53)
    {
        GM_SeSet(&work->control.mov, 50);
    }

    if (work->body.is_end)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C8990);
    }
    else
    {
        work->target2->class = TARGET_AVAIL;
    }
}

void s18a_liq_act_800C8558(Work *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 7, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    if (work->body.is_end)
    {
        SetAction(work, 4, 4);
    }

    if (work->command != 2)
    {
        if (s18a_liq_act_800C736C(work))
        {
            UnsetMode(work);
        }
        else
        {
            SetModeNoAdjust(work, s18a_liq_act_800C82A4);
        }
    }
}

void s18a_liq_act_800C863C(Work *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 1, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (work->dir >= 0)
    {
        work->control.turn.vy = work->dir;
    }

    if (work->command != 3)
    {
        if (s18a_liq_act_800C736C(work))
        {
            UnsetMode(work);
        }
        else
        {
            SetModeNoAdjust(work, s18a_liq_act_800C82A4);
        }
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C8754(Work *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 2, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (work->dir >= 0)
    {
        work->control.turn.vy = work->dir;
    }

    if (work->command != 4)
    {
        if (s18a_liq_act_800C736C(work))
        {
            UnsetMode(work);
        }
        else
        {
            SetModeNoAdjust(work, s18a_liq_act_800C82A4);
        }
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C886C(Work *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 3, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (GV_DiffDirAbs(work->control.rot.vy, work->player_dir) >= 1024)
    {
        work->control.turn.vy = work->player_dir;
    }

    if (work->command != 5)
    {
        if (s18a_liq_act_800C736C(work))
        {
            UnsetMode(work);
        }
        else
        {
            SetModeNoAdjust(work, s18a_liq_act_800C82A4);
        }
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C8990(Work *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 4, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7904(work))
    {
        return;
    }

    work->control.turn.vy = work->player_dir;

    if (work->command != 6)
    {
        if (s18a_liq_act_800C736C(work))
        {
            UnsetMode(work);
        }
        else
        {
            SetModeNoAdjust(work, s18a_liq_act_800C82A4);
        }
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C8A8C(Work *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 3, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (GV_DiffDirAbs(work->control.rot.vy, work->player_dir) >= 1024)
    {
        work->control.turn.vy = work->player_dir;
    }

    if (work->command != 7)
    {
        if (s18a_liq_act_800C736C(work))
        {
            UnsetMode(work);
        }
        else
        {
            SetModeNoAdjust(work, s18a_liq_act_800C82A4);
        }
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C8BB0(Work *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 5, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7904(work))
    {
        return;
    }

    if (GV_DiffDirAbs(work->control.rot.vy, work->player_dir) >= 1024)
    {
        work->control.turn.vy = work->player_dir;
    }

    if (work->command != 8)
    {
        if (s18a_liq_act_800C736C(work))
        {
            UnsetMode(work);
        }
        else
        {
            SetModeNoAdjust(work, s18a_liq_act_800C82A4);
        }
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C8CD4(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        SetAction(work, 10, 4);
        control->turn.vy = work->dir;
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (work->command != 12 || time >= 11)
    {
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C8DC4(Work *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 11, 4);
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (work->dir >= 0)
    {
        work->control.turn.vy = work->dir;
    }

    if (work->body.is_end || work->command != 13)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C8EBC(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      speed;

    if (time == 0)
    {
        SetAction(work, 12, 4);
    }

    if (time == 14)
    {
        SetAction(work, 12, 4);
    }

    control->rot.vy = control->turn.vy = work->player_dir;

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (time >= 29)
    {
        if (work->command == 14)
        {
            work->actend = 1;
        }
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        if (work->m_ctrl.info1.frame < 8)
        {
            speed = 12;
            control->step.vx += (rsin(work->player_dir) * speed) / 4096;
            control->step.vz += (rcos(work->player_dir) * speed) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C9044(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      speed;

    if (time == 0)
    {
        SetAction(work, 13, 4);
    }

    if (time == 14)
    {
        SetAction(work, 13, 4);
    }

    control->rot.vy = control->turn.vy = work->player_dir;

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (time >= 29 || work->command != 15)
    {
        if (work->command == 15)
        {
            work->actend = 1;
        }
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        if (work->m_ctrl.info1.frame < 8)
        {
            speed = 12;
            control->step.vx += (rsin(work->player_dir) * speed) / 4096;
            control->step.vz += (rcos(work->player_dir) * speed) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C91D4(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      dir;
    int      speed;

    if (time == 0)
    {
        SetAction(work, 12, 4);
    }

    control->rot.vy = control->turn.vy = work->player_dir;

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work))
    {
        return;
    }

    if (work->command != 10)
    {
        if (s18a_liq_act_800C736C(work))
        {
            UnsetMode(work);
        }
        else
        {
            SetModeNoAdjust(work, s18a_liq_act_800C82A4);
        }
    }
    else if (work->m_ctrl.info1.frame < 8)
    {
        speed = 64;
        control->step.vx += (rsin(work->player_dir) * speed) / 4096;
        control->step.vz += (rcos(work->player_dir) * speed) / 4096;

        dir = work->player_dir - 1024;
        dir &= 4095;
        speed = 48;
        control->step.vx += (rsin(dir) * speed) / 4096;
        control->step.vz += (rcos(dir) * speed) / 4096;
    }
}

void s18a_liq_act_800C9384(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      dir;
    int      speed;

    if (time == 0)
    {
        SetAction(work, 13, 4);
    }

    control->rot.vy = control->turn.vy = work->player_dir;

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work))
    {
        return;
    }

    if (work->command != 11)
    {
        if (s18a_liq_act_800C736C(work))
        {
            UnsetMode(work);
        }
        else
        {
            SetModeNoAdjust(work, s18a_liq_act_800C82A4);
        }
    }
    else if (work->m_ctrl.info1.frame < 8)
    {
        speed = 64;
        control->step.vx += (rsin(work->player_dir) * speed) / 4096;
        control->step.vz += (rcos(work->player_dir) * speed) / 4096;

        dir = work->player_dir + 1024;
        dir &= 4095;
        speed = 48;
        control->step.vx += (rsin(dir) * speed) / 4096;
        control->step.vz += (rcos(dir) * speed) / 4096;
    }
}

void s18a_liq_act_800C9534(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      speed;

    if (time == 0)
    {
        SetAction(work, 14, 4);
        work->control.turn.vy = work->dir;
    }

    if (time == 3)
    {
        s18a_liq_act_800C7A68(work, 0);
    }

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (work->body.is_end)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        if (time < 4)
        {
            speed = 128;
            control->step.vx = (rsin(work->player_dir) * speed) / 4096;
            control->step.vz = (rcos(work->player_dir) * speed) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C966C(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      speed;

    if (time == 0)
    {
        SetAction(work, 15, 4);
        work->control.turn.vy = work->dir;
    }

    if (time == 7)
    {
        s18a_liq_act_800C7A68(work, 1);
    }

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (work->body.is_end)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        if (time < 8)
        {
            speed = 24;
            control->step.vx = (rsin(work->player_dir) * speed) / 4096;
            control->step.vz = (rcos(work->player_dir) * speed) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C97AC(Work *work, int time)
{
    int      hit;
    CONTROL *control;

    hit = 0;
    control = &work->control;

    if (time == 0)
    {
        control->turn.vy = work->player_dir;
        SetAction(work, 15, 0);
    }

    if (time == 6)
    {
        hit = s18a_liq_act_800C7A68(work, 1);
        GM_SeSet(&control->mov, 56);
    }

    if (time == 11)
    {
        SetAction(work, 14, 0);
    }

    if (time == 15)
    {
        hit = s18a_liq_act_800C7A68(work, 0);
        GM_SeSet(&control->mov, 56);
    }

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (hit)
    {
        GM_SeSet(&control->mov, 52);
    }

    if (work->body.is_end)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C990C(Work *work, int time)
{
    int hit;

    hit = 0;

    if (time == 0)
    {
        SetAction(work, 16, 4);
        work->control.turn.vy = work->player_dir;
    }

    if (time == 4)
    {
        hit = s18a_liq_act_800C7A68(work, 9);
        GM_SeSet(&work->control.mov, 57);
    }

    if (hit)
    {
        GM_SeSet(&work->control.mov, 52);
    }

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (work->body.is_end)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }

    work->target->class |= TARGET_FLAG;
}

void s18a_liq_act_800C9A0C(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        SetAction(work, 17, 4);
        control->turn.vy = work->player_dir;
    }

    if (time == 10)
    {
        GM_SeSet(&control->mov, 57);
    }

    if (time == 12 && s18a_liq_act_800C7A68(work, 3))
    {
        GM_SeSet(&control->mov, 53);
    }

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (work->body.is_end)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        control->step.vz = control->step.vx = 0;
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C9B20(Work *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 18, 4);
        work->control.turn.vy = work->dir;
    }

    if (time == 12)
    {
        if (GM_PlayerStatus & PLAYER_ACT_ONLY)
        {
            s18a_liq_act_800C7A68(work, 8);
        }
        else
        {
            s18a_liq_act_800C7A68(work, 5);
        }
        GM_SeSet(&work->control.mov, 180);
    }

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (work->body.is_end)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C9C2C(Work *work, int time)
{
    int      speed;
    int      hit;
    CONTROL *control;
    int      frame;

    speed = 0;
    hit = 0;
    control = &work->control;

    if (time == 0)
    {
        SetAction(work, 14, 4);
        control->turn.vy = work->player_dir;
    }

    if (time == 3)
    {
        hit = s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&control->mov, 56);
    }

    if (time == 12)
    {
        SetAction(work, 15, 0);
        control->turn.vy = work->player_dir;
    }

    if (time == 19)
    {
        hit = s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&control->mov, 56);
    }

    if (time == 30)
    {
        SetAction(work, 14, 0);
        control->turn.vy = work->player_dir;
    }

    if (time == 33)
    {
        hit = s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&control->mov, 56);
    }

    if (time == 40)
    {
        SetAction(work, 17, 4);
        control->turn.vy = work->player_dir;
    }

    if (time == 52)
    {
        hit = s18a_liq_act_800C7A68(work, 3);
        GM_SeSet(&control->mov, 57);
    }

    if (time == 65)
    {
        SetAction(work, 14, 0);
        control->turn.vy = work->player_dir;
    }

    if (time == 68)
    {
        hit = s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&control->mov, 56);
    }

    if (time == 76)
    {
        SetAction(work, 16, 4);
        control->turn.vy = work->player_dir;
    }

    if (time == 80)
    {
        hit = s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&work->control.mov, 57);
    }

    if (time == 86)
    {
        SetAction(work, 17, 4);
        control->turn.vy = work->player_dir;
    }

    if (time == 98)
    {
        hit = s18a_liq_act_800C7A68(work, 3);
        GM_SeSet(&work->control.mov, 57);
    }

    if (time == 110)
    {
        SetAction(work, 16, 4);
        control->turn.vy = work->player_dir;
    }

    if (time == 114)
    {
        hit = s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&work->control.mov, 57);
    }

    if (time == 120)
    {
        SetAction(work, 14, 4);
        control->turn.vy = work->player_dir;
    }

    if (time == 123)
    {
        hit = s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&work->control.mov, 56);
    }

    if (time == 143)
    {
        SetAction(work, 17, 4);
        control->turn.vy = work->player_dir;
    }

    if (time == 155)
    {
        hit = s18a_liq_act_800C7A68(work, 3);
        GM_SeSet(&work->control.mov, 57);
    }

    frame = work->m_ctrl.info1.frame;

    switch (work->motion)
    {
    case 14:
        if (frame < 4)
        {
            speed = 128;
        }
        break;
    case 15:
        if (frame < 8)
        {
            speed = 24;
        }
        break;
    case 16:
        if (frame < 1)
        {
            speed = 128;
        }
        break;
    case 17:
        if (frame < 4)
        {
            speed = 48;
        }
        break;
    }

    if (hit)
    {
        work->time = 156;
    }

    if (work->body.is_end)
    {
        SetAction(work, 1, 15);
    }

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (time == 190)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        control->step.vx = (speed * rsin(work->player_dir)) / 4096;
        control->step.vz = (speed * rcos(work->player_dir)) / 4096;
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CA1A4(Work *work, int time)
{
    CONTROL *control;
    int      hit;
    int      base;
    int      start;
    int      i;

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    hit = 0;
    control = &work->control;
    if (time == 0)
    {
        SetAction(work, 29, 8);
        GM_SeSetMode(&control->mov, 132, GM_SEMODE_BOMB);
    }

    if (time < 15)
    {
        work->control.turn.vy = work->player_dir;
    }

    base = 15;

    if (time == base)
    {
        SetAction(work, 30, 4);
    }

    start = 17;

    if (time == start)
    {
        GM_SeSet(&control->mov, 57);
    }

    if (time == 31)
    {
        SetAction(work, 0, 15);
    }

    if (time > start && time < 43)
    {
        hit = s18a_liq_act_800C7A68(work, 6);
    }

    if (hit > 0)
    {
        GM_SeSet(&work->control.mov, 181);
        work->time = base + 15;
    }

    if (time > base + 4 && time < base + 15)
    {
        for (i = 0; i < control->n_touches; i++)
        {
            if (GV_DiffDirAbs(control->rot.vy, GV_VecDir2(&control->vecs[i])) < 512)
            {
                work->time = base + 15;
                break;
            }
        }
    }

    if (time > base + 61)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CA3B4(Work *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 32, 4);
        s18a_liq_act_800C80B8(work, 0);
    }

    if (!s18a_liq_act_800C7684(work) && work->body.is_end)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
}

void s18a_liq_act_800CA440(Work *work, int time)
{
    int      speed;
    int      frame;
    CONTROL *control;

    speed = 0;
    control = &work->control;

    if (time == 0)
    {
        SetAction(work, 15, 0);
        control->turn.vy = work->player_dir;
    }

    if (time == 7)
    {
        s18a_liq_act_800C7A68(work, 1);
        GM_SeSet(&control->mov, 56);
    }

    if (time == 12)
    {
        SetAction(work, 14, 0);
        control->turn.vy = work->player_dir;
    }

    if (time == 17)
    {
        s18a_liq_act_800C7A68(work, 0);
        GM_SeSet(&control->mov, 56);
    }

    if (time == 21)
    {
        SetAction(work, 16, 4);
        control->turn.vy = work->player_dir;
    }

    if (time == 25)
    {
        s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&control->mov, 57);
    }

    frame = work->m_ctrl.info1.frame;

    switch (work->motion)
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
        if (frame < 1)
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

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (time == 40)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        control->step.vx = (speed * rsin(work->player_dir)) / 4096;
        control->step.vz = (speed * rcos(work->player_dir)) / 4096;
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CA6E0(Work *work, int time)
{
    int      speed;
    int      hit;
    CONTROL *control;
    int      frame;
    int      base;

    speed = 0;
    hit = 0;
    control = &work->control;

    if (time == 0)
    {
        control->turn.vy = work->player_dir;
        SetAction(work, 15, 0);
    }

    if (time == 6)
    {
        hit = s18a_liq_act_800C7A68(work, 1);
        GM_SeSet(&control->mov, 56);
    }

    if (time == 11)
    {
        SetAction(work, 14, 0);
    }

    base = 15;

    if (time == base)
    {
        hit = s18a_liq_act_800C7A68(work, 0);
        GM_SeSet(&control->mov, 56);
    }

    if (time == 19)
    {
        SetAction(work, 16, 4);
    }

    if (time == 23)
    {
        hit = s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&control->mov, 57);
    }

    if (time == 35)
    {
        SetAction(work, 0, 10);
    }

    if (hit)
    {
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
        if (time <= base)
        {
            GM_SeSet(&control->mov, 52);
        }
        else
        {
            GM_SeSet(&control->mov, 53);
        }
    }

    frame = work->m_ctrl.info1.frame;

    switch (work->motion)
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
        if (frame < 1)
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

    speed /= 2;

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (time == 36)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        if (work->motion != 10)
        {
            control->step.vx = (speed * rsin(control->rot.vy)) / 4096;
            control->step.vz = (speed * rcos(control->rot.vy)) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CA9FC(Work *work, int time)
{
    int      speed;
    CONTROL *control;
    int      hit;
    int      base;
    int      frame;
    int      dir;

    speed = 0;
    control = &work->control;
    hit = 0;

    if (time == 0)
    {
        SetAction(work, 12, 4);
    }

    base = 14;

    if (time == base)
    {
        SetAction(work, 12, 4);
    }

    if (time < 28)
    {
        speed = 24;
        control->rot.vy = control->turn.vy = work->player_dir;
    }

    if (time == 28)
    {
        SetAction(work, 15, 0);
        control->turn.vy = work->player_dir;
    }

    if (time == 46)
    {
        SetAction(work, base, 0);
        control->turn.vy = work->player_dir;
    }

    if (time == 57)
    {
        SetAction(work, 16, 4);
        control->turn.vy = work->player_dir;
    }

    frame = work->m_ctrl.info1.frame;

    switch (work->motion)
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
        if (frame < 1)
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

    if (hit)
    {
        work->time = 70;
    }

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (time == 75)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        if (time < 28)
        {
            control->step.vx += (speed * rsin(work->player_dir)) / 4096;
            control->step.vz += (speed * rcos(work->player_dir)) / 4096;

            dir = work->player_dir - 1024;
            speed = 48;
            dir &= 4095;
            control->step.vx += (rsin(dir) * speed) / 4096;
            control->step.vz += (rcos(dir) * speed) / 4096;
        }
        else
        {
            control->step.vx = (speed * rsin(work->player_dir)) / 4096;
            control->step.vz = (speed * rcos(work->player_dir)) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CAD88(Work *work, int time)
{
    int      speed;
    CONTROL *control;
    int      hit;
    int      base;
    int      frame;
    int      dir;

    speed = 0;
    control = &work->control;
    hit = 0;

    if (time == 0)
    {
        SetAction(work, 13, 4);
    }

    base = 14;

    if (time == base)
    {
        SetAction(work, 13, 4);
    }

    if (time < 28)
    {
        speed = 24;
        control->rot.vy = control->turn.vy = work->player_dir;
    }

    if (time == 28)
    {
        SetAction(work, 15, 0);
        control->turn.vy = work->player_dir;
    }

    if (time == 46)
    {
        SetAction(work, base, 0);
        control->turn.vy = work->player_dir;
    }

    if (time == 57)
    {
        SetAction(work, 16, 4);
        control->turn.vy = work->player_dir;
    }

    frame = work->m_ctrl.info1.frame;

    switch (work->motion)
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
        if (frame < 1)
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

    if (hit)
    {
        work->time = 70;
    }

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (time == 75)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        if (time < 28)
        {
            control->step.vx += (speed * rsin(work->player_dir)) / 4096;
            control->step.vz += (speed * rcos(work->player_dir)) / 4096;

            dir = work->player_dir + 1024;
            speed = 48;
            dir &= 4095;
            control->step.vx += (rsin(dir) * speed) / 4096;
            control->step.vz += (rcos(dir) * speed) / 4096;
        }
        else
        {
            control->step.vx = (speed * rsin(work->player_dir)) / 4096;
            control->step.vz = (speed * rcos(work->player_dir)) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CB114(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      dir;
    int      speed;

    if (time == 0)
    {
        if (GV_Time & 1)
        {
            SetAction(work, 12, 4);
        }
        else
        {
            SetAction(work, 13, 4);
        }
    }

    control->rot.vy = control->turn.vy = work->player_dir;

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work))
    {
        return;
    }

    if (time >= 15)
    {
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        if (work->m_ctrl.info1.frame < 8)
        {
            speed = 24;
            control->step.vx += (rsin(work->player_dir) * speed) / 4096;
            control->step.vz += (rcos(work->player_dir) * speed) / 4096;

            if (work->motion == 12)
            {
                dir = work->player_dir - 1024;
            }
            else
            {
                dir = work->player_dir + 1024;
            }
            dir &= 4095;

            speed = 64;
            if (work->m_ctrl.info1.frame < 2)
            {
                speed = 128;
            }

            control->step.vx += (speed * rsin(dir)) / 4096;
            control->step.vz += (speed * rcos(dir)) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CB310(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        SetAction(work, 19, 4);

        work->life -= work->damage[0];
        if (work->life < 0)
        {
            work->life = 0;
        }

        GM_SeSet(&control->mov, 52);
        GM_SeSetMode(&control->mov, 135, GM_SEMODE_BOMB);
        LIQUID_PutBlood(work, 6);
    }

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7584(work))
    {
        return;
    }

    if (time >= 11)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
        work->field_948 = 30;
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CB418(Work *work, int time)
{
    CONTROL *control;
    int      speed;

    if (s18a_liq_act_800C7684(work))
    {
        return;
    }

    control = &work->control;

    if (time == 0)
    {
        SetAction(work, 20, 4);

        work->life -= work->damage[1];
        if (work->life < 0)
        {
            work->life = 0;
        }

        GM_SeSet(&control->mov, 53);
        GM_SeSetMode(&control->mov, 134, GM_SEMODE_BOMB);
        LIQUID_PutBlood(work, 6);
    }

    if (time >= 11)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
        work->field_948 = 30;
    }
    else
    {
        if (time < 3)
        {
            speed = -256;
            control->step.vx = (rsin(work->player_dir) * speed) / 4096;
            control->step.vz = (rcos(work->player_dir) * speed) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CB56C(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        SetAction(work, 31, 1);
        GM_SeSet(&control->mov, 57);
    }

    work->gravity = -1000;

    if (!s18a_liq_act_800C7684(work) && work->command != 9)
    {
        work->actend = 1;
        if (s18a_liq_act_800C736C(work))
        {
            UnsetMode(work);
        }
        else
        {
            SetModeNoAdjust(work, s18a_liq_act_800C82A4);
        }
    }
}

void s18a_liq_act_800CB640(Work *work, int time)
{
    CONTROL *control;

    if (s18a_liq_act_800C7684(work))
    {
        return;
    }

    control = &work->control;

    if (time == 0)
    {
        SetAction(work, 21, 4);

        work->life -= work->damage[1];
        if (work->life < 0)
        {
            work->life = 0;
        }

        GM_SeSet(&control->mov, 53);
        GM_SeSetMode(&control->mov, 134, GM_SEMODE_BOMB);
        control->rot.vy = control->turn.vy = work->player_dir;
    }

    work->field_944 = 1;
    work->target2->class = TARGET_AVAIL;

    if (time == 10)
    {
        GM_SeSet(&work->control.mov, 177);
    }

    if (work->body.is_end)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800CB780);
    }
    else
    {
        control->step.vx /= 2;
        control->step.vz /= 2;
    }
}

void s18a_liq_act_800CB780(Work *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 22, 4);
        if (work->life > 30)
        {
            work->time = 30;
        }
    }

    if (s18a_liq_act_800C7684(work))
    {
        return;
    }

    if (work->life < 30)
    {
        switch (GM_GameLevel)
        {
        case GM_LEVEL_HARD:
        case GM_LEVEL_EXTREME:
            if ((time & 7) == 0)
            {
                work->life++;
            }
            break;
        default:
            if ((time & 1) == 0)
            {
                work->life++;
            }
            break;
        }
    }

    work->field_944 = 1;

    if ((255 - work->life) / 25 < time)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800CB8AC);
    }
}

void s18a_liq_act_800CB8AC(Work *work, int time)
{
    CONTROL *control;
    int      hit;

    if (s18a_liq_act_800C7684(work))
    {
        return;
    }

    hit = 0;
    control = &work->control;

    if (time == 0)
    {
        SetAction(work, 23, 4);
    }

    if (time == 12)
    {
        GM_SeSet(&control->mov, 182);
    }

    if (time == 32)
    {
        hit = s18a_liq_act_800C7A68(work, 4);
    }

    if (hit)
    {
        GM_SeSet(&control->mov, 53);
    }

    if (time == 41)
    {
        GM_SeSetMode(&control->mov, 161, GM_SEMODE_NORMAL);
    }

    if (time == 43)
    {
        GM_SeSetMode(&control->mov, 160, GM_SEMODE_NORMAL);
    }

    if (work->body.is_end)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else if (time < 32)
    {
        work->field_944 = 1;
    }
}

void s18a_liq_act_800CB9D0(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      dir;

    if (time == 0)
    {
        SetAction(work, 24, 4);
        GM_SeSetMode(&control->mov, 134, GM_SEMODE_BOMB);

        work->life -= work->damage[2];
        if (work->life < 0)
        {
            work->life = 0;
        }
    }

    if (s18a_liq_act_800C7684(work))
    {
        return;
    }

    if (time == 21)
    {
        GM_SeSet(&work->control.mov, 177);
        GM_SeSetMode(&work->control.mov, 135, GM_SEMODE_BOMB);
    }

    if (time == 59)
    {
        dir = (control->rot.vy + 2048) & 4095;
        control->rot.vy = dir;
        control->turn.vy = dir;
        SetAction(work, 3, 0);
    }

    if (time >= 61)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        if (time < 24)
        {
            control->turn = *work->target->field_1C;
        }
        work->field_944 = 1;
        work->target2->class = TARGET_AVAIL;
    }
}

const char s18a_aPos0ddd_800E2F64[] = "pos0 %d %d %d \n";
const char s18a_aClimbtyped_800E2F74[] = " climb type = %d \n";
const char s18a_aErrErrErrLiquidNearErr_800E2F88[] = " Err Err Err Liquid Near Err !! \n";
const int s18a_dword_800E2FAC = 0x800CBC1C;
const int s18a_dword_800E2FB0 = 0x800CBC1C;
const int s18a_dword_800E2FB4 = 0x800CBC00;
const int s18a_dword_800E2FB8 = 0x800CBC1C;
const int s18a_dword_800E2FBC = 0x800CBC38;
const int s18a_dword_800E2FC0 = 0x800CBC00;
const int s18a_dword_800E2FC4 = 0x800CBC00;
const int s18a_dword_800E2FC8 = 0x800CBC00;
const int s18a_dword_800E2FCC = 0x800CBD60;
const int s18a_dword_800E2FD0 = 0x800CBD60;
const int s18a_dword_800E2FD4 = 0x800CBD44;
const int s18a_dword_800E2FD8 = 0x800CBD60;
const int s18a_dword_800E2FDC = 0x800CBD7C;
const int s18a_dword_800E2FE0 = 0x800CBD44;
const int s18a_dword_800E2FE4 = 0x800CBD44;
const int s18a_dword_800E2FE8 = 0x800CBD44;
const int s18a_dword_800E2FEC = 0x800CBDFC;
const int s18a_dword_800E2FF0 = 0x800CBDFC;
const int s18a_dword_800E2FF4 = 0x800CBDE0;
const int s18a_dword_800E2FF8 = 0x800CBDFC;
const int s18a_dword_800E2FFC = 0x800CBE18;
const int s18a_dword_800E3000 = 0x800CBDE0;
const int s18a_dword_800E3004 = 0x800CBDE0;
const int s18a_dword_800E3008 = 0x800CBDE0;
const char s18a_aErrErrErrLiquidErr_800E300C[] = " Err Err Err Liquid Err !! \n";

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CBB50.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CBF38.s")

void s18a_liq_act_800CC0F0(Work *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 25, 4);
        work->control.turn = GM_PlayerControl->rot;
        s18a_liq_act_800C80B8(work, 1);
        GM_SeSetMode(&work->control.mov, 135, GM_SEMODE_BOMB);
    }

    if (s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (time == 35)
    {
        GM_SeSet(&work->control.mov, 187);
    }

    if (work->body.is_end)
    {
        work->actend = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CC1F0(Work *work)
{
    if (work->field_948 > 0)
    {
        if (work->field_948 & 2)
        {
            DG_InvisibleObjs(work->body.objs);
        }
        else
        {
            DG_VisibleObjs(work->body.objs);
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

void s18a_liq_act_800CC278(Work *work)
{
    sna_act_helper2_helper2_80033054(work->control.name, &work->adjust[5]);
}

void LIQUID_Action(Work *work)
{
    CONTROL *control;
    OBJECT  *body;
    ACTION   action;
    int      time;

    work->target->class = TARGET_AVAIL;

    if (!(GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND)))
    {
        work->target2->class = TARGET_AVAIL | TARGET_PUSH;
    }
    else
    {
        work->target2->class = TARGET_AVAIL;
    }

    control = &work->control;
    action = work->action;
    time = work->time;
    body = &work->body;

    work->actend = 0;
    work->field_944 = 0;
    work->field_9A8 = 0;

    work->time = time + 1;

    if (action == NULL)
    {
        action = s18a_liq_act_800C82A4;
        work->action = action;
    }

    action(work, time);

    action = work->action2;
    if (action != NULL)
    {
        time = work->time2;
        work->time2 = time + 1;
        action(work, time);
    }

    work->target->damaged = 0;

    s18a_liq_act_800CC1F0(work);
    s18a_liq_act_800CC278(work);

    control->height = body->height;

    if (work->field_9A4 == 1)
    {
        control->r_sphere = -2;
        control->mov.vy = work->field_910 + body->height;
    }
    else if (work->field_9A4 == 2)
    {
        control->r_sphere = -2;
        work->gravity -= 4;
        control->step.vy = work->gravity;
        control->mov.vy += control->step.vy;
    }
    else if (work->field_9A4 == 3)
    {
        control->r_sphere = -2;
        work->gravity -= 1;
        control->step.vy = work->gravity;
        control->mov.vy += control->step.vy;
    }
    else if (work->field_944 != 0)
    {
        control->r_sphere = -1;
    }
    else
    {
        control->r_sphere = GV_NearExp2(control->r_sphere, 450);
    }

    if (work->field_9A4 == 0)
    {
        if (work->gravity < 0 && control->grounded != 0)
        {
            work->gravity = 0;
        }

        work->gravity -= 16;
        control->step.vy = work->gravity;
    }
}
