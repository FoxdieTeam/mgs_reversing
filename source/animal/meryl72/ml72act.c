#include "meryl72.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "mts.h"        // for fprintf

#define SEGMENT_ATR ( HZD_SEG_NO_PLAYER )

void ML72_ExecPutChar_800CB600(Meryl72Work *);
void s07c_meryl72_unk1_800CABA0(Meryl72Work *);

void Meryl72Think_800CEA04(Meryl72Work *);
void Meryl9Think_800D0154(Meryl72Work *);

void s07c_meryl72_unk1_800CB660(Meryl72Work *work)
{
    RADAR_SIGHT_PARAM *r_param;

    r_param = &work->control.radar_param;
    r_param->dir = work->vision.facedir;
    r_param->dis = work->vision.length;
    r_param->range = 1024;
    r_param->r = 0;
}

void s07c_meryl72_unk1_800CB688(Meryl72Work *work)
{
    if (work->modetime[7] & 0x4)
    {
        if (work->target->damaged & (TARGET_POWER | TARGET_CAPTURE))
        {
            work->modetime[6] |= 0x4;
        }

        if (work->target2.damaged & TARGET_TOUCH)
        {
            work->vision.field_06 = 2;
        }
    }
}

int s07c_meryl72_unk1_800CB6E8(HZD_HDL *hzd, SVECTOR *from, SVECTOR *to)
{
    int to_addr, from_addr;

    from_addr = HZD_GetAddress(hzd, from, -1);
    to_addr = HZD_GetAddress(hzd, to, -1);

    from_addr &= 0xFF;
    to_addr &= 0xFF;

    return HZD_ZoneDistance(hzd, from_addr, to_addr);
}

void s07c_meryl72_unk1_800CB748(Meryl72Work* work)
{
    CONTROL *control;
    int      dist;

    control = &work->control;

    if (!(work->modetime[7] & 1))
    {
        return;
    }

    if (!(control->map->index & GM_PlayerMap))
    {
        return;
    }

    if (GM_NoisePower == 0)
    {
        return;
    }

    switch (GM_NoisePower)
    {
    case 5:
        if (GV_DiffVec3(&GM_NoisePosition, &control->mov) < 500)
        {
            work->modetime[6] |= 0x1;
        }
        break;

    case 200:
        if (GV_DiffVec3(&GM_NoisePosition, &control->mov) < 4000)
        {
            work->modetime[6] |= 0x1;
        }
        break;

    case 100:
        dist = GV_DiffVec3(&GM_NoisePosition, &control->mov);
        fprintf(1, "noise dis  =%d,\n", dist);

        if (dist < 4000)
        {
            dist = s07c_meryl72_unk1_800CB6E8(control->map->hzd, &control->mov, &GM_NoisePosition);

            if (dist < 300)
            {
                work->modetime[6] |= 0x1;
                GM_NoiseLength = 0;
                GM_NoisePower = 0;
            }
        }
        break;

    case 255:
        work->modetime[6] |= 0x1;
        break;
    }
}

void s07c_meryl72_unk1_800CB8D4(Meryl72Work *work)
{
}

void s07c_meryl72_unk1_800CB8DC(Meryl72Work *work)
{
    work->modetime[6] = 0;

    s07c_meryl72_unk1_800CB748(work);

    if (GM_AlertMode != ALERT_ACTIVE)
    {
        s07c_meryl72_unk1_800CB688(work);
        s07c_meryl72_unk1_800CB8D4(work);
    }
}

void s07c_meryl72_unk1_800CB928(Meryl72Work *work)
{
    switch (work->vision.field_06)
    {
    case 0:
        if (work->fB18 != 255 || !(GM_PlayerStatus & PLAYER_INTRUDE))
        {
            work->fB18 -= 4;
        }
        break;

    case 1:
        work->fB18--;
        break;

    case 2:
        work->fB18++;
        break;
    }

    if (work->fB18 < 0)
    {
        work->fB18 = 0;
    }
    else if (work->fB18 > 255)
    {
        work->fB18 = 255;
    }
}

void s07c_meryl72_unk1_800CB9DC(Meryl72Work *work)
{
    switch (work->vision.field_06)
    {
    case 0:
    case 1:
        work->fC0A -= 4;
        break;

    case 2:
        if (GM_PlayerStatus & PLAYER_WATCH)
        {
            if (GV_DiffDirAbs(work->sn_dir, GM_PlayerControl->rot.vy) > 1800)
            {
                work->fC0A++;
            }
            else
            {
                work->fC0A -= 2;
            }
        }
        else
        {
            work->fC0A -= 4;
        }
        break;
    }

    if (work->fC0A < 0)
    {
        work->fC0A = 0;
    }
    else if (work->fC0A > 1000)
    {
        work->fC0A = 1000;
    }
}

void s07c_meryl72_unk1_800CBA9C(Meryl72Work* work)
{
    SVECTOR  sn_diff;
    SVECTOR *mov;
    short   *pad;
    int      sn_dir, sn_dis;
    int      height;
    MAP     *map;

    pad = &work->vision.field_06;

    mov = &work->control.mov;
    GV_SubVec3(&GM_PlayerPosition, mov, &sn_diff);
    sn_diff.vy = 0;

    sn_dir = GV_VecDir2(&sn_diff);
    work->sn_dir = sn_dir;

    sn_dis = GV_VecLen3(&sn_diff);
    work->sn_dis = sn_dis;

    height = ABS(GM_PlayerPosition.vy - work->control.mov.vy);

    if (!(work->control.map->index & GM_PlayerMap) || (GM_PlayerStatus & PLAYER_INTRUDE))
    {
        work->vision.field_06 = 0;
        return;
    }

    if ((GV_Time % 3) != work->param.fAF8)
    {
        return;
    }

    if ((sn_dis > 6000) || (height > 2000) || (GV_DiffDirAbs(work->vision.facedir, sn_dir) > work->vision.angle))
    {
        *pad = 0;
        return;
    }

    map = work->control.map;
    if (HZD_OnlineHazardCheck(map->hzd, &GM_PlayerPosition, mov, HZD_CHK_ALL, SEGMENT_ATR) ||
        GM_OnlineTargetCheckAny(mov, &GM_PlayerPosition, map->index, &sn_diff))
    {
        work->vision.field_06 = 0;
    }
    else if (work->vision.length < sn_dis)
    {
        work->vision.field_06 = 1;
    }
    else
    {
        work->vision.field_06 = 2;
    }
}

void Meryl72ActionMain_800CBC44(Meryl72Work *work)
{
    if (work->f8BC.field_18 < 54)
    {
        s07c_meryl72_unk1_800CB660(work);
        s07c_meryl72_unk1_800CBA9C(work);
        s07c_meryl72_unk1_800CB8DC(work);
        s07c_meryl72_unk1_800CB928(work);
        s07c_meryl72_unk1_800CB9DC(work);

        if (work->stage == 0)
        {
            Meryl72Think_800CEA04(work);
        }
        else
        {
            Meryl9Think_800D0154(work);
        }

        ML72_ExecPutChar_800CB600(work);
    }

    s07c_meryl72_unk1_800CABA0(work);
}

void s07c_meryl72_unk1_800CBCD8(Meryl72Work *work)
{
    int      ang;
    TARGET  *target;
    int      f18;
    CONTROL *control;

    ang = 0;

    target = work->target;
    if (!(target->damaged & TARGET_PUSH))
    {
        return;
    }

    GV_AddVec3(&target->offset, &work->control.step, &work->control.step);
    target->damaged &= ~TARGET_PUSH;

    f18 = work->f8BC.field_18;
    if (f18 != 1 && f18 != 2)
    {
        return;
    }

    if (target->offset.pad != 0)
    {
        if (GV_Time & 256)
        {
            ang = target->offset.pad * 1024;
            if (!(work->param.fAF8 & 0x1))
            {
                ang = (target->offset.pad + 2) * 1024;
            }
        }
        else if (work->param.fAF8 & 1)
        {
            ang = (target->offset.pad + 2) * 1024;
        }
        else
        {
            ang = target->offset.pad * 1024;
        }

        ang &= 0xFFF;
    }

    control = &work->control;
    control->turn.vy = ang;
    control->r_sphere = GV_NearExp2(control->r_sphere, work->f8BC.field_1A);
}
