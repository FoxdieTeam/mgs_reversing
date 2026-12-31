#include "ninja.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "jimctrl.h"

#include "mts.h"

#include "chara/snake/sna_init.h"
#include "equip/equip.h"
#include "okajima/bullet.h"
#include "okajima/plasma.h"

/*---------------------------------------------------------------------------*/

extern void *NewWindCircle2(MATRIX *, int, int, int, int);

static void s08b_bunsin2_800C9B38(Work *work, int time);
static void s08b_bunsin2_800C9C74(Work *work, int time);
static void s08b_bunsin2_800C9F74(Work *work, int time);
static void s08b_bunsin2_800CA11C(Work *work, int time);
static void s08b_bunsin2_800CA298(Work *work, int time);
static void s08b_bunsin2_800CA414(Work *work, int time);
static void s08b_bunsin2_800CA5D8(Work *work, int time);
static void s08b_bunsin2_800CA858(Work *work, int time);
static void s08b_bunsin2_800CAA78(Work *work, int time);
static void s08b_bunsin2_800CAB50(Work *work, int time);
static void s08b_bunsin2_800CAC3C(Work *work, int time);
static void s08b_bunsin2_800CAD28(Work *work, int time);
static void s08b_bunsin2_800CAE14(Work *work, int time);
static void s08b_bunsin2_800CAF6C(Work *work, int time);
static void s08b_bunsin2_800CAFF8(Work *work, int time);
static void s08b_bunsin2_800CB0A8(Work *work, int time);
static void s08b_bunsin2_800CB158(Work *work, int time);
static void s08b_bunsin2_800CB210(Work *work, int time);
static void s08b_bunsin2_800CB2AC(Work *work, int time);
static void s08b_bunsin2_800CB38C(Work *work, int time);
static void s08b_bunsin2_800CB444(Work *work, int time);
static void s08b_bunsin2_800CB52C(Work *work, int time);
static void s08b_bunsin2_800CB7A0(Work *work, int time);
static void s08b_bunsin2_800CB914(Work *work, int time);
static void s08b_bunsin2_800CBAA4(Work *work, int time);
static void s08b_bunsin2_800CBCEC(Work *work, int time);
static void s08b_bunsin2_800CBE30(Work *work, int time);
static void s08b_bunsin2_800CC080(Work *work, int time);
static void s08b_bunsin2_800CC2F8(Work *work, int time);
static void s08b_bunsin2_800CC434(Work *work, int time);
static void s08b_bunsin2_800CC578(Work *work, int time);
static void s08b_bunsin2_800CC71C(Work *work, int time);
static void s08b_bunsin2_800CC7EC(Work *work, int time);
static void s08b_bunsin2_800CC90C(Work *work, int time);
static void s08b_bunsin2_800CCA4C(Work *work, int time);
static void s08b_bunsin2_800CCAF0(Work *work, int time);

short ActionTable[40] = {
    0, 2, 18, 10, 40, 3, 4, 5,
    1, 0, 11, 12, 19, 20, 21, 22,
    34, 30, 23, 24, 27, 28, 43, 13,
    14, 15, 25, 26, 35, 36, 37, 38,
    32, 33, 39, 25, 41, 42, 44, 45
};

static SVECTOR BulletPos = {0, 0, 0};

/*---------------------------------------------------------------------------*/

static void s08b_bunsin2_800C8F0C(Work *work)
{
    MATRIX world;

    world = DG_ZeroMatrix;
    world.t[0] = work->control.mov.vx;
    world.t[1] = 20;
    world.t[2] = work->control.mov.vz;

    switch (GM_GameLevel)
    {
    case GM_LEVEL_NORMAL:
        NewWindCircle2(&world, 200, 100, 300, 10);
        break;
    case GM_LEVEL_HARD:
    case GM_LEVEL_EXTREME:
        NewWindCircle2(&world, 200, 100, 400, 10);
        break;
    default:
        NewWindCircle2(&world, 200, 100, 200, 10);
        break;
    }
}

static void s08b_bunsin2_800C8FF8(Work *work)
{
    MATRIX world;

    world = DG_ZeroMatrix;
    world.t[0] = work->control.mov.vx;
    world.t[1] = 20;
    world.t[2] = work->control.mov.vz;
    NewWindCircle2(&world, 200, 100, 200, 10);
}

static void s08b_bunsin2_800C908C(Work *work)
{
    MATRIX world;

    world = DG_ZeroMatrix;
    world.t[0] = work->control.mov.vx;
    world.t[1] = 20;
    world.t[2] = work->control.mov.vz;
    NewWindCircle2(&world, 400, 400, 400, 10);
}

static int s08b_bunsin2_800C9120(Work *work)
{
    switch (work->command)
    {
    case 1:
        SetMode(work, s08b_bunsin2_800C9F74);
        return 1;
    case 2:
        SetMode(work, s08b_bunsin2_800CA11C);
        return 1;
    case 3:
        SetMode(work, s08b_bunsin2_800CA298);
        return 1;
    case 4:
        SetMode(work, s08b_bunsin2_800CA414);
        return 1;
    case 5:
        SetMode(work, s08b_bunsin2_800CA5D8);
        return 1;
    case 6:
        SetMode(work, s08b_bunsin2_800CA858);
        return 1;
    case 7:
        SetMode(work, s08b_bunsin2_800CAA78);
        return 1;
    case 8:
        SetMode(work, s08b_bunsin2_800CAB50);
        return 1;
    case 9:
        SetMode(work, s08b_bunsin2_800CAC3C);
        return 1;
    case 21:
        SetMode(work, s08b_bunsin2_800CAD28);
        return 1;
    case 10:
        SetMode(work, s08b_bunsin2_800CAE14);
        return 1;
    case 22:
        SetMode(work, s08b_bunsin2_800CAF6C);
        return 1;
    case 23:
        SetMode(work, s08b_bunsin2_800CAFF8);
        return 1;
    case 24:
        SetMode(work, s08b_bunsin2_800CB0A8);
        return 1;
    case 12:
        SetMode(work, s08b_bunsin2_800CB52C);
        return 1;
    case 13:
        SetMode(work, s08b_bunsin2_800CB7A0);
        return 1;
    case 14:
        SetMode(work, s08b_bunsin2_800CB914);
        return 1;
    case 15:
        SetMode(work, s08b_bunsin2_800CBAA4);
        return 1;
    case 16:
        SetMode(work, s08b_bunsin2_800CBCEC);
        return 1;
    case 17:
        SetMode(work, s08b_bunsin2_800CBE30);
        return 1;
    case 18:
        SetMode(work, s08b_bunsin2_800CC080);
        return 1;
    case 19:
        SetMode(work, s08b_bunsin2_800CC2F8);
        return 1;
    case 20:
        SetMode(work, s08b_bunsin2_800CC434);
        return 1;
    case 25:
        SetMode(work, s08b_bunsin2_800CCA4C);
        return 1;
    case 26:
        SetMode(work, s08b_bunsin2_800CB158);
        return 1;
    case 27:
        SetMode(work, s08b_bunsin2_800CB210);
        return 1;
    case 28:
        SetMode(work, s08b_bunsin2_800CB2AC);
        return 1;
    case 29:
        SetMode(work, s08b_bunsin2_800CB444);
        return 1;
    case 30:
        SetMode(work, s08b_bunsin2_800CB38C);
        return 1;
    }
    return 0;
}

static int s08b_bunsin2_800C933C(Work *work)
{
    TARGET *target = work->target;

    if (target->damaged & TARGET_POWER)
    {
        fprintf(1, "WEAPON=0x%x a_mode=0x%x \n", GM_Weapon, target->a_mode);
        switch (target->a_mode)
        {
        case 3:
            target->force = DG_ZeroVector;
            SetMode(work, s08b_bunsin2_800CC578);
            break;
        case 4:
            SetMode(work, s08b_bunsin2_800CC71C);
            break;
        case 1:
            target->force = DG_ZeroVector;
            if (work->field_1A08)
            {
                SetMode(work, s08b_bunsin2_800CC578);
            }
            else
            {
                SetMode(work, s08b_bunsin2_800CCAF0);
            }
            break;
        case 2:
            if (work->field_1A08)
            {
                SetMode(work, s08b_bunsin2_800CC71C);
            }
            else
            {
                work->field_19F0 = 30;
                SetMode(work, s08b_bunsin2_800C9B38);
            }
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
            if (work->field_1A08)
            {
                SetMode(work, s08b_bunsin2_800CC90C);
            }
            else
            {
                SetMode(work, s08b_bunsin2_800CC7EC);
            }
        }
        else
        {
            target->captured = 0;
        }
        target->damaged = 0;
        return 1;
    }
    return 0;
}

static int s08b_bunsin2_800C9514(Work *work)
{
    TARGET *target = work->target;

    if (target->damaged & TARGET_POWER)
    {
        target->damage = 0;
        target->damaged = 0;
        return target->a_mode;
    }

    return -1;
}

static int s08b_bunsin2_800C9548(Work *work)
{
    if (s08b_bunsin2_800C933C(work))
    {
        work->target->class = TARGET_AVAIL;
        return 1;
    }
    return 0;
}

static int s08b_bunsin2_800C9588(Work *work, int mode)
{
    SVECTOR vec;
    SVECTOR pos1 = {-200, 200, 200};
    SVECTOR pos2 = {-200, -500, 400};
    SVECTOR pos3 = {0, -500, 0};
    SVECTOR pos4 = {0, 0, 0};
    SVECTOR size1 = {500, 400, 800};
    SVECTOR size2 = {3000, 2000, 3000};
    SVECTOR size3 = {1000, 2000, 1000};
    SVECTOR size4 = {1500, 2000, 1500};
    SVECTOR size5 = {2000, 2000, 2000};
    SVECTOR force = {5, 0, 50};
    TARGET *target;

    if (work->index != 0)
    {
        return 0;
    }

    DG_SetPos2(&work->control.mov, &work->control.rot);

    target = &work->punch;
    if (mode == 5)
    {
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size2);
    }
    else if (mode == 6)
    {
        switch (GM_GameLevel)
        {
        case 1:
            GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size4);
            break;
        case 2:
        case 3:
            GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size5);
            break;
        default:
            GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size3);
            break;
        }
    }
    else
    {
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size1);
    }

    DG_RotVector(&force, &vec, 1);

    switch (mode)
    {
    case 0:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->damage[2], 1, &vec);
        DG_PutVector(&pos1, &vec, 1);
        break;
    case 1:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->damage[2], 1, &vec);
        DG_PutVector(&pos2, &vec, 1);
        break;
    case 2:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->damage[4], 1, &vec);
        DG_PutVector(&pos3, &vec, 1);
        break;
    case 3:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->damage[3], 1, &vec);
        DG_PutVector(&pos1, &vec, 1);
        break;
    case 4:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->damage[3], 1, &vec);
        DG_PutVector(&pos2, &vec, 1);
        break;
    case 5:
    case 6:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->damage[5], 1, &vec);
        DG_PutVector(&pos4, &vec, 1);
        break;
    default:
        GM_SetPowerTarget(target, POWER_ONCE, 2, 5, 1, &vec);
        DG_PutVector(&pos2, &vec, 1);
        break;
    }

    GM_MoveTarget(target, &vec);
    return GM_PowerTarget(target);
}

static int s08b_bunsin2_800C9978(OBJECT *body)
{
    if ((GV_Time & 7) == 0)
    {
        switch (GV_RandU(8))
        {
        case 0:
            NewPlasma(body, 3, 1, 4, 0, 1000);
            return 1;
        case 1:
            NewPlasma(body, 5, 6, 4, 0, 1000);
            return 1;
        case 2:
            NewPlasma(body, 7, 8, 4, 0, 1000);
            break;
        case 3:
            NewPlasma(body, 8, 9, 4, 0, 1000);
            break;
        case 4:
            NewPlasma(body, 0, 5, 4, 0, 1000);
            break;
        case 5:
        case 6:
        case 7:
            break;
        }
    }
    return 0;
}

int s08b_bunsin2_800C9A58(OBJECT *parent)
{
    if ((GV_Time & 3) == 0)
    {
        NewPlasma(parent, 6, 0, 4, 4, 1000);
        NewPlasma(parent, 1, 9, 4, 4, 1000);
        NewPlasma(parent, 5, 4, 4, 4, 1000);
        NewPlasma(parent, 0, 15, 4, 4, 1000);
        NewPlasma(parent, 10, 12, 4, 4, 1000);
        return 1;
    }

    return 0;
}

static void s08b_bunsin2_800C9B38(Work *work, int time)
{
    work->target->class |= TARGET_FLAG;

    if (time == 0)
    {
        SetAction(work, 0, 4);
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (s08b_bunsin2_800C9120(work) != 0)
        {
            UnsetMode(work);
        }
        else if (work->dir >= 0)
        {
            SetMode(work, s08b_bunsin2_800C9C74);
        }
    }
}

static int s08b_bunsin2_800C9BF8(SVECTOR *pos)
{
    if ((unsigned int)((unsigned short)pos->vx - 5001) < 749 && pos->vz >= -499 && pos->vz < 6000)
    {
        return 1;
    }

    if ((unsigned short)(pos->vx + 3249) < 5749)
    {
        if (pos->vz >= -249)
        {
            if (pos->vz < 250)
            {
                return 1;
            }
        }
    }

    return 0;
}

static void s08b_bunsin2_800C9C74(Work *work, int time)
{
    CONTROL *control;
    int      turn;

    if (work->field_19B8 != 3)
    {
        work->target->class |= TARGET_FLAG;
    }
    turn = work->dir;
    control = &work->control;
    if (time == 0)
    {
        switch (work->field_19B8)
        {
        case 1:
            if (work->force_melee == 1)
            {
                SetAction(work, 2, 4);
            }
            else
            {
                SetAction(work, 1, 4);
            }
            break;
        case 0:
            SetAction(work, 3, 4);
            break;
        case 2:
            SetAction(work, 8, 4);
            break;
        case 3:
            SetAction(work, 4, 4);
            break;
        }
    }
    switch (work->motion)
    {
    case 3:
        if (work->field_19B8 == 1)
        {
            if (work->force_melee == 1)
            {
                SetAction(work, 2, 4);
            }
            else
            {
                SetAction(work, 1, 4);
            }
        }
        else if (work->field_19B8 == 2)
        {
            SetAction(work, 8, 4);
        }
        break;
    case 1:
    case 2:
        if (work->field_19B8 == 0)
        {
            SetAction(work, 3, 4);
        }
        else if (work->field_19B8 == 2)
        {
            SetAction(work, 8, 4);
        }
        break;
    case 8:
        if (work->field_19B8 == 0)
        {
            SetAction(work, 3, 4);
        }
        else if (work->field_19B8 == 1)
        {
            SetAction(work, 1, 4);
        }
        break;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (s08b_bunsin2_800C9120(work) != 0)
        {
            UnsetMode(work);
        }
        else if (turn < 0)
        {
            SetMode(work, s08b_bunsin2_800C9B38);

            UnsetMode(work);
        }
        else
        {
            if (work->body.objs->bound_mode == 0)
            {
                control->rot.vy = turn;
            }
            control->turn.vy = turn;
            turn = 1;
            if (s08b_bunsin2_800C9BF8(&control->mov) == 0)
            {
                work->sphere_mode = turn;
            }
        }
    }
}

static void s08b_bunsin2_800C9F74(Work *work, int time)
{
    CONTROL *control;
    int      frame;
    int      v;

    control = &work->control;
    v = work->dir;
    frame = work->m_ctrl.info1.frame;

    if (time == 0)
    {
        SetAction(work, 5, 4);
        work->pos = work->control.mov;
        control->turn.vy = v;
        printf(" jumpf ctrl turn vy =%d \n", control->turn.vy);
    }
    v = 26;
    if (time == v)
    {
        GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
        s08b_bunsin2_800C8FF8(work);
    }
    if (time == 13)
    {
        GM_SeSetMode(&control->mov, SE_P_SWING1, GM_SEMODE_BOMB);
    }
    if (time >= 8)
    {
        work->bunsin_state = 1;
    }
    if (work->body.is_end)
    {
        SetMode(work, s08b_bunsin2_800C9B38);
        work->actend = 1;
        return;
    }
    if (frame >= 7 && frame < 26)
    {
        control->step.vx = (work->target_pos.vx - work->pos.vx) / 18;
        control->step.vz = (work->target_pos.vz - work->pos.vz) / 18;
        control->mov.vy = work->body.height;
        control->seg_flag = 4;
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
        control->mov.vy = work->body.height;
        control->seg_flag = 4;
    }
}

static void s08b_bunsin2_800CA11C(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      frame = work->m_ctrl.info1.frame;

    work->bunsin_state = 1;

    if (time == 0)
    {
        SetAction(work, 7, 4);
        work->pos = control->mov;
    }

    if (time == 18)
    {
        GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
        s08b_bunsin2_800C8FF8(work);
    }

    if (time == 8)
    {
        GM_SeSetMode(&control->mov, SE_P_SWING1, GM_SEMODE_BOMB);
    }

    if (work->body.is_end != 0)
    {
        SetMode(work, s08b_bunsin2_800C9B38);
        work->actend = 1;
        return;
    }

    if ((unsigned int)(frame - 7) < 19)
    {
        control->step.vx = (work->target_pos.vx - work->pos.vx) / 18;
        control->step.vz = (work->target_pos.vz - work->pos.vz) / 18;
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
    }

    control->mov.vy = work->body.height;
    control->seg_flag = 4;
}

static void s08b_bunsin2_800CA298(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      frame = work->m_ctrl.info1.frame;

    work->bunsin_state = 1;

    if (time == 0)
    {
        SetAction(work, 6, 4);
        work->pos = control->mov;
    }

    if (time == 18)
    {
        GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
        s08b_bunsin2_800C8FF8(work);
    }

    if (time == 8)
    {
        GM_SeSetMode(&control->mov, SE_P_SWING1, GM_SEMODE_BOMB);
    }

    if (work->body.is_end != 0)
    {
        SetMode(work, s08b_bunsin2_800C9B38);
        work->actend = 1;
        return;
    }

    if ((unsigned int)(frame - 7) < 19)
    {
        control->step.vx = (work->target_pos.vx - work->pos.vx) / 18;
        control->step.vz = (work->target_pos.vz - work->pos.vz) / 18;
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
    }

    control->mov.vy = work->body.height;
    control->seg_flag = 4;
}

static void s08b_bunsin2_800CA414(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      frame = work->m_ctrl.info1.frame;

    work->bunsin_state = 1;

    if (time == 0)
    {
        SetAction(work, 20, 4);
        work->pos = control->mov;
    }

    if (time == 17)
    {
        GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
        s08b_bunsin2_800C8FF8(work);
    }

    if (time == 40)
    {
        GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
        s08b_bunsin2_800C8FF8(work);
    }

    if (time == 17)
    {
        GM_SeSetMode(&control->mov, 182, GM_SEMODE_BOMB);
    }

    if (time == 8)
    {
        GM_SeSetMode(&control->mov, SE_P_SWING1, GM_SEMODE_BOMB);
    }
    else if (time == 28)
    {
        GM_SeSetMode(&control->mov, SE_P_SWING1, GM_SEMODE_BOMB);
    }

    if (work->body.is_end != 0)
    {
        SetMode(work, s08b_bunsin2_800C9B38);
        work->actend = 1;
        return;
    }

    if (frame >= 7 && frame < 26)
    {
        control->step.vx = (work->target_pos.vx - work->pos.vx) / 18;
        control->step.vz = (work->target_pos.vz - work->pos.vz) / 18;
        control->mov.vy = work->body.height;
        control->seg_flag = 4;
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
        control->mov.vy = work->body.height;
        control->seg_flag = 4;
    }
}

static void s08b_bunsin2_800CA5D8(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      angle = work->dir;

    if (time == 0)
    {
        SetAction(work, 5, 4);
        work->pos = control->mov;
        control->turn.vy = angle;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (time == 7)
        {
            GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
        }

        if (time == 70)
        {
            GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
            s08b_bunsin2_800C8FF8(work);
        }

        if (time == 13 || time == 60)
        {
            GM_SeSetMode(&control->mov, 187, GM_SEMODE_BOMB);
        }

        if (time == 79)
        {
            SetMode(work, s08b_bunsin2_800C9B38);
            work->actend = 1;
            return;
        }

        if (work->body.is_end != 0)
        {
            work->body.is_end = 0;
        }

        if ((unsigned int)(time - 7) < 62)
        {
            work->katana_state = 0;
            work->flag |= NINJA_FLAG_CLOAK;

            if (time == 9)
            {
                work->body.objs->flag |= DG_FLAG_INVISIBLE;
                work->shadow_prim->type |= DG_PRIM_INVISIBLE;
            }

            if (time == 65)
            {
                work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
                work->shadow_prim->type &= ~DG_PRIM_INVISIBLE;
            }
        }

        if (time == 39)
        {
            control->mov.vx = work->target_pos.vx;
            control->mov.vz = work->target_pos.vz;
        }

        if ((unsigned int)(time - 7) < 9 || (unsigned int)(time - 56) < 10)
        {
            control->mov.vy = control->levels[0] + work->body.height * 2;
        }
        else if ((unsigned int)(time - 16) < 40)
        {
            control->mov.vy = 6000;
            control->step.vy = 0;
        }
        else
        {
            control->mov.vy = work->body.height + control->levels[0];
        }

        if (time >= 67)
        {
            work->target->class |= TARGET_FLAG;
        }

        control->step.vx = 0;
        control->step.vz = 0;
    }
}

static void s08b_bunsin2_800CA858(Work *work, int time)
{
    CONTROL *control = &work->control;

    work->bunsin_state = 1;

    if (time == 0)
    {
        SetAction(work, 5, 4);
        work->pos = work->control.mov;
    }

    if (time == 7)
    {
        GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
    }

    if (time == 26)
    {
        GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
        s08b_bunsin2_800C8FF8(work);
    }

    if (time == 13)
    {
        GM_SeSetMode(&control->mov, 187, GM_SEMODE_BOMB);
    }

    if (time == 39)
    {
        work->actend = 1;
        SetMode(work, s08b_bunsin2_800C9B38);
        return;
    }

    if (work->body.is_end != 0)
    {
        work->body.is_end = 0;
    }

    if ((unsigned int)(time - 7) < 22)
    {
        work->flag |= NINJA_FLAG_CLOAK;

        if (time == 9)
        {
            work->body.objs->flag |= DG_FLAG_INVISIBLE;
            work->shadow_prim->type |= DG_PRIM_INVISIBLE;
        }

        if (time == 25)
        {
            work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
            work->shadow_prim->type &= ~DG_PRIM_INVISIBLE;
        }
    }

    if (time == 15)
    {
        control->mov.vx = work->target_pos.vx;
        control->mov.vz = work->target_pos.vz;
    }

    if ((unsigned int)(time - 9) < 17)
    {
        control->mov.vy = control->levels[0] + work->body.height * 2;
    }
    else
    {
        control->mov.vy = work->body.height + control->levels[0];
    }

    control->step.vx = 0;
    control->step.vz = 0;
}

static void s08b_bunsin2_800CAA78(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      damage;

    if (time == 0)
    {
        SetAction(work, 8, 4);
    }

    if (work->dir >= 0)
    {
        control->turn.vy = work->dir;
    }

    damage = s08b_bunsin2_800C9514(work);
    if (damage > 0)
    {
        if (damage < 5)
        {
            if (damage >= 3)
            {
                GM_SeSetMode(&control->mov, 189, GM_SEMODE_BOMB);
            }
        }
    }

    if (work->command != 7)
    {
        SetMode(work, s08b_bunsin2_800C9B38);
    }

    work->target->class |= TARGET_FLAG;
}

static void s08b_bunsin2_800CAB50(Work *work, int time)
{
    CONTROL *control = &work->control;

    work->target->class |= TARGET_FLAG;

    if (time == 0)
    {
        SetAction(work, 9, 4);
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (work->dir >= 0)
        {
            control->turn.vy = work->dir;
        }

        if (work->command != 8)
        {
            if (s08b_bunsin2_800C9120(work) != 0)
            {
                UnsetMode(work);
            }
            else
            {
                SetMode(work, s08b_bunsin2_800C9B38);
            }
        }
    }
}

static void s08b_bunsin2_800CAC3C(Work *work, int time)
{
    CONTROL *control = &work->control;

    work->target->class |= TARGET_FLAG;

    if (time == 0)
    {
        SetAction(work, 8, 4);
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (work->dir >= 0)
        {
            control->turn.vy = work->dir;
        }

        if (work->command != 9)
        {
            if (s08b_bunsin2_800C9120(work) != 0)
            {
                UnsetMode(work);
            }
            else
            {
                SetMode(work, s08b_bunsin2_800C9B38);
            }
        }
    }
}

static void s08b_bunsin2_800CAD28(Work *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 31, 4);
    }

    work->katana_state = 2;

    if ((unsigned int)(time - 1) < 6 || (unsigned int)(time - 20) < 16 || (unsigned int)(time - 101) < 5)
    {
        work->bunsin_state = 1;
    }

    if (time == 22 || time == 30 || time == 100)
    {
        GM_SeSet2(0, 63, 180);
    }

    if (s08b_bunsin2_800C9120(work) == 0 && work->body.is_end != 0)
    {
        SetMode(work, s08b_bunsin2_800C9B38);
    }
}

static void s08b_bunsin2_800CAE14(Work *work, int time)
{
    CONTROL *control = &work->control;

    work->bunsin_state = 1;

    if (time == 0)
    {
        SetAction(work, 30, 4);
        GM_SeSet2(0, 63, 180);
    }

    if (time == 90)
    {
        SetAction(work, 0, 15);
    }

    if (work->dir >= 0)
    {
        control->turn.vy = work->dir;
    }

    if ((unsigned int)(time - 21) < 13 || (unsigned int)(time - 57) < 13)
    {
        work->bunsin_state = 1;
    }

    if (time == 20)
    {
        GM_SeSet2(0, 63, 180);
    }

    if (time == 33)
    {
        GM_SeSet2(0, 63, 179);
        work->force_melee = 1;
    }

    if (time < 33)
    {
        work->katana_state = 2;
    }

    if (s08b_bunsin2_800C9120(work) == 0 && time == 104)
    {
        SetMode(work, s08b_bunsin2_800C9B38);
    }
}

static void s08b_bunsin2_800CAF6C(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        SetAction(work, 27, 4);
    }

    if (work->command == 22)
    {
        control->step.vx = 0;
        control->step.vz = 0;
    }
    else if (s08b_bunsin2_800C9120(work) == 0)
    {
        SetMode(work, s08b_bunsin2_800C9B38);
        control->step.vx = 0;
        control->step.vz = 0;
    }
}

static void s08b_bunsin2_800CAFF8(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        SetAction(work, 28, 4);
    }

    work->field_1A00 = 1;

    if (work->command != 23)
    {
        if (s08b_bunsin2_800C9120(work) == 0)
        {
            SetMode(work, s08b_bunsin2_800C9B38);
        }
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
        work->target->class |= TARGET_FLAG;
    }
}

static void s08b_bunsin2_800CB0A8(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        SetAction(work, 29, 4);
    }

    work->field_1A00 = 1;

    if (work->command != 24)
    {
        if (s08b_bunsin2_800C9120(work) == 0)
        {
            SetMode(work, s08b_bunsin2_800C9B38);
        }
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
        work->target->class |= TARGET_FLAG;
    }
}

static void s08b_bunsin2_800CB158(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        SetAction(work, 32, 4);
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        work->field_1A00 = 1;

        if (work->command == 26)
        {
            control->step.vx = 0;
            control->step.vz = 0;
            work->target->class |= TARGET_FLAG;
        }
        else if (s08b_bunsin2_800C9120(work) == 0)
        {
            SetMode(work, s08b_bunsin2_800C9B38);
            control->step.vx = 0;
            control->step.vz = 0;
            work->target->class |= TARGET_FLAG;
        }
    }
}

static void s08b_bunsin2_800CB210(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        SetAction(work, 27, 4);
    }

    work->field_1A00 = 1;

    if (work->command == 27)
    {
        control->step.vx = 0;
        control->step.vz = 0;
    }
    else if (s08b_bunsin2_800C9120(work) == 0)
    {
        work->field_19F0 = 30;
        SetMode(work, s08b_bunsin2_800C9B38);
        control->step.vx = 0;
        control->step.vz = 0;
    }
}

static void s08b_bunsin2_800CB2AC(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        SetAction(work, 34, 4);
        s08b_bunsin2_800C9588(work, 5);
        s08b_bunsin2_800C908C(work);
    }

    if ((time & 3) == 0)
    {
        GM_SeSetMode(&control->mov, 183, GM_SEMODE_BOMB);
        s08b_bunsin2_800C8F0C(work);
    }

    work->field_1A00 = 2;

    if (work->command != 28)
    {
        if (s08b_bunsin2_800C9120(work) != 0)
        {
            return;
        }

        SetMode(work, s08b_bunsin2_800C9B38);
    }

    s08b_bunsin2_800C9588(work, 6);
    control->step.vx = 0;
    control->step.vz = 0;
}

static void s08b_bunsin2_800CB38C(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        SetAction(work, 35, 4);
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        work->field_1A00 = 1;

        if (work->command == 30)
        {
            control->step.vx = 0;
            control->step.vz = 0;
            work->target->class |= TARGET_FLAG;
        }
        else if (s08b_bunsin2_800C9120(work) == 0)
        {
            SetMode(work, s08b_bunsin2_800C9B38);
            control->step.vx = 0;
            control->step.vz = 0;
            work->target->class |= TARGET_FLAG;
        }
    }
}

static void s08b_bunsin2_800CB444(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        SetAction(work, 34, 4);
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if ((time & 3) == 0)
        {
            GM_SeSetMode(&control->mov, 183, GM_SEMODE_BOMB);
            s08b_bunsin2_800C8F0C(work);
        }

        if (work->command != 29)
        {
            if (s08b_bunsin2_800C9120(work) != 0)
            {
                return;
            }

            SetMode(work, s08b_bunsin2_800C9B38);
        }

        s08b_bunsin2_800C9588(work, 6);
        control->step.vx = 0;
        control->step.vz = 0;
        work->target->class |= TARGET_FLAG;
    }
}

static void s08b_bunsin2_800CB52C(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      result = 0;

    work->katana_state = 2;

    if (time == 0)
    {
        SetAction(work, 10, 4);
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
        work->field_1B26 = 1;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (time == 3)
        {
            GM_SeSetMode(&control->mov, SE_HIZA01, GM_SEMODE_BOMB);
        }

        if (time == 5)
        {
            GM_SeSetMode(&control->mov, 180, GM_SEMODE_BOMB);
        }

        if (time == 16)
        {
            GM_SeSetMode(&control->mov, SE_HIZA01, GM_SEMODE_BOMB);
        }

        if ((unsigned int)(time - 5) < 15)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 0);
        }

        if (result != 0 && work->field_1B26 != 0)
        {
            GM_SeSetMode(&control->mov, 177, GM_SEMODE_BOMB);
            work->field_1B26 = 0;
        }

        if (work->body.is_end != 0)
        {
            if (work->force_melee == 1)
            {
                GM_SeSet2(0, 63, 179);
            }

            SetMode(work, s08b_bunsin2_800C9B38);
            work->actend = 1;
            return;
        }

        work->target->class |= TARGET_FLAG;

        switch (GM_GameLevel)
        {
        case GM_LEVEL_NORMAL:
            control->step.vx *= 2;
            control->step.vz *= 2;
            break;

        case GM_LEVEL_HARD:
            control->step.vx = control->step.vx * 3 / 2;
            control->step.vz = control->step.vz * 3 / 2;
            if ((time & 3) == 0)
            {
                control->turn.vy = work->player_dir;
            }
            break;

        case GM_LEVEL_EXTREME:
            control->step.vx *= 2;
            control->step.vz *= 2;
            control->turn.vy = work->player_dir;
            break;
        }
    }
}

static void s08b_bunsin2_800CB7A0(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      result = 0;

    work->katana_state = 2;

    if (time == 0)
    {
        SetAction(work, 11, 4);
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
        work->field_1B26 = 1;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (time == 6 || time == 17)
        {
            GM_SeSetMode(&control->mov, 180, GM_SEMODE_BOMB);
        }

        if ((unsigned int)(time - 7) < 23)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 0);
        }

        if (result != 0 && work->field_1B26 != 0)
        {
            GM_SeSetMode(&work->control.mov, 177, GM_SEMODE_BOMB);
            work->field_1B26 = 0;
        }

        if (work->body.is_end != 0)
        {
            if (work->force_melee == 1)
            {
                GM_SeSet2(0, 63, 179);
            }

            SetMode(work, s08b_bunsin2_800C9B38);
            work->actend = 1;
        }
        else
        {
            work->target->class |= TARGET_FLAG;
        }
    }
}

static void s08b_bunsin2_800CB914(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      result = 0;

    work->target->class |= TARGET_FLAG;

    if (time == 0)
    {
        SetAction(work, 12, 4);
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
        work->field_1B26 = 1;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (time == 12 || time == 38 || time == 56)
        {
            GM_SeSetMode(&work->control.mov, SE_P_SWING1, GM_SEMODE_BOMB);
        }

        if ((unsigned int)(time - 13) < 5)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 3);
        }

        if ((unsigned int)(time - 39) < 3)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 3);
        }

        if ((unsigned int)(time - 57) < 3)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 4);
        }

        if (result != 0 && work->field_1B26 != 0)
        {
            GM_SeSetMode(&work->control.mov, SE_PUNCHIT1, GM_SEMODE_BOMB);
            work->field_1B26 = 0;
        }

        if (work->body.is_end != 0)
        {
            SetMode(work, s08b_bunsin2_800C9B38);
            work->actend = 1;
        }
    }
}

static void s08b_bunsin2_800CBAA4(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      result = 0;

    if (time == 0)
    {
        SetAction(work, 13, 4);
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
        work->field_1B26 = 1;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (time == 13 || time == 21 || time == 34)
        {
            GM_SeSetMode(&work->control.mov, SE_P_SWING1, GM_SEMODE_BOMB);
        }

        if ((unsigned int)(time - 14) < 5)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 3);
        }

        if ((unsigned int)(time - 22) < 18)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 3);
        }

        if (result != 0 && work->field_1B26 != 0)
        {
            GM_SeSetMode(&work->control.mov, SE_PUNCHIT1, GM_SEMODE_BOMB);
            work->field_1B26 = 0;
        }

        if (work->body.is_end != 0)
        {
            SetMode(work, s08b_bunsin2_800C9B38);
            work->actend = 1;
            return;
        }

        work->target->class |= TARGET_FLAG;

        switch (GM_GameLevel)
        {
        case GM_LEVEL_NORMAL:
            control->step.vx *= 2;
            control->step.vz *= 2;
            break;

        case GM_LEVEL_HARD:
            control->step.vx = control->step.vx * 3 / 2;
            control->step.vz = control->step.vz * 3 / 2;
            if ((time & 3) == 0)
            {
                control->turn.vy = work->player_dir;
            }
            break;

        case GM_LEVEL_EXTREME:
            control->step.vx *= 2;
            control->step.vz *= 2;
            control->turn.vy = work->player_dir;
            break;
        }
    }
}

static void s08b_bunsin2_800CBCEC(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      result = 0;

    if (time == 0)
    {
        SetAction(work, 14, 4);
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
        work->field_1B26 = 1;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (time == 13)
        {
            GM_SeSetMode(&control->mov, SE_P_SWING1, GM_SEMODE_BOMB);
        }

        if ((unsigned int)(time - 14) < 7)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 0);
        }

        if (result != 0 && work->field_1B26 != 0)
        {
            GM_SeSetMode(&control->mov, SE_PUNCHIT1, GM_SEMODE_BOMB);
            work->field_1B26 = 0;
        }

        if (work->body.is_end != 0)
        {
            SetMode(work, s08b_bunsin2_800C9B38);
            work->actend = 1;
            return;
        }

        work->target->class |= TARGET_FLAG;
    }
}

static void s08b_bunsin2_800CBE30(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      result = 0;

    if (time == 0)
    {
        SetAction(work, 15, 4);
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
        work->field_1B26 = 1;
    }

    if (time == 6)
    {
        GM_SeSetMode(&control->mov, 182, GM_SEMODE_BOMB);
    }

    if (time == 10)
    {
        GM_SeSetMode(&control->mov, SE_K_SWING1, GM_SEMODE_BOMB);
    }

    if (time == 24)
    {
        GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
    }

    if ((unsigned int)(time - 11) < 17)
    {
        result = s08b_bunsin2_800C9588(work, 0);
        work->bunsin_state = 1;
    }

    if (result != 0 && work->field_1B26 != 0)
    {
        GM_SeSetMode(&control->mov, SE_PUNCHIT1, GM_SEMODE_BOMB);
        work->field_1B26 = 0;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (work->body.is_end != 0)
        {
            SetMode(work, s08b_bunsin2_800C9B38);
            work->actend = 1;
            return;
        }

        work->target->class |= TARGET_FLAG;

        switch (GM_GameLevel)
        {
        case GM_LEVEL_NORMAL:
            control->step.vx *= 2;
            control->step.vz *= 2;
            break;

        case GM_LEVEL_HARD:
            control->step.vx = control->step.vx * 3 / 2;
            control->step.vz = control->step.vz * 3 / 2;
            if ((time & 3) == 0)
            {
                control->turn.vy = work->player_dir;
            }
            break;

        case GM_LEVEL_EXTREME:
            control->step.vx *= 2;
            control->step.vz *= 2;
            control->turn.vy = work->player_dir;
            break;
        }
    }
}

static void s08b_bunsin2_800CC080(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      result = 0;
    int      frame = work->m_ctrl.info1.frame;
    int      limit;
    unsigned short angle;

    if (time == 0)
    {
        SetAction(work, 16, 4);
        work->pos = control->mov;
        angle = work->player_dir;
        control->rot.vy = angle;
        control->turn.vy = angle;
        work->field_1B26 = 1;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        limit = 60;
        if (GM_GameLevel != GM_LEVEL_NORMAL)
        {
            limit = 100;
            if (GM_GameLevel > GM_LEVEL_EASY)
            {
                if (GM_GameLevel < GM_LEVEL_EXTREME + 1)
                {
                    limit = 50;
                }
            }
        }

        if (work->body.is_end != 0 || limit < time)
        {
            work->actend = 1;
            SetMode(work, s08b_bunsin2_800C9B38);
            return;
        }

        if (time == 10)
        {
            GM_SeSetMode(&work->control.mov, 187, GM_SEMODE_BOMB);
        }

        if (time == 39)
        {
            GM_SeSetMode(&work->control.mov, SE_K_SWING1, GM_SEMODE_BOMB);
        }

        if (time == 41)
        {
            GM_SeSetMode(&work->control.mov, 188, GM_SEMODE_BOMB);
            s08b_bunsin2_800C908C(work);
        }

        if ((unsigned int)(time - 21) < 22)
        {
            work->bunsin_state = 1;
        }

        if ((unsigned int)(time - 31) < 12)
        {
            result = s08b_bunsin2_800C9588(work, 2);
        }

        if (result != 0)
        {
            if (work->field_1B26 != 0)
            {
                GM_SeSetMode(&work->control.mov, SE_KICKHIT1, GM_SEMODE_BOMB);
                work->field_1B26 = 0;
            }
        }

        if ((unsigned int)(frame - 7) < 19)
        {
            control->step.vx = (GM_PlayerPosition.vx - work->pos.vx) / 18;
            control->step.vz = (GM_PlayerPosition.vz - work->pos.vz) / 18;
        }
        else
        {
            if (frame != 26)
            {
                work->target->class |= TARGET_FLAG;
            }

            control->step.vx = 0;
            control->step.vz = 0;
        }

        control->mov.vy = work->body.height;
    }
}

static void s08b_bunsin2_800CC2F8(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      result;

    if (time == 0)
    {
        SetAction(work, 17, 4);
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
        work->field_1B26 = 1;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (time == 16)
        {
            GM_SeSetMode(&control->mov, SE_P_SWING1, GM_SEMODE_BOMB);
        }

        result = 0;
        if ((unsigned int)(time - 18) < 5)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 0);
        }

        if (result != 0 && work->field_1B26 != 0)
        {
            GM_SeSetMode(&control->mov, SE_PUNCHIT1, GM_SEMODE_BOMB);
            work->field_1B26 = 0;
        }

        if (work->body.is_end != 0)
        {
            SetMode(work, s08b_bunsin2_800C9B38);
            work->actend = 1;
            return;
        }

        work->target->class |= TARGET_FLAG;
    }
}

static void s08b_bunsin2_800CC434(Work *work, int time)
{
    CONTROL *control = &work->control;
    MATRIX   mat;

    if (time == 0)
    {
        SetAction(work, 33, 4);
    }

    work->bunsin_state = 1;

    if (time < 150)
    {
        DG_SetPos(&work->body.objs->objs[4].world);
        DG_RotatePos(&BulletPos);
        ReadRotMatrix(&mat);
        NewBullet2(&mat, 2, 1, 0, 50, 3, 10000, 750);
        GM_SeSetMode(&control->mov, SE_SHOT_M02, GM_SEMODE_BOMB);
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (time >= 181)
        {
            SetMode(work, s08b_bunsin2_800C9B38);
            work->actend = 1;
            return;
        }

        work->target->class |= TARGET_FLAG;
        control->step.vx = 0;
        control->step.vz = 0;
        control->rot.vy += 128;
        control->turn.vy += 128;
    }
}

static void s08b_bunsin2_800CC578(Work *work, int time)
{
    CONTROL *control = &work->control;
    TARGET  *target;
    OBJECT  *body;
    int      rnd;
    int      arg2;

    work->bunsin_state = 1;

    if (s08b_bunsin2_800C9548(work) != 0)
    {
        work->combo++;
        return;
    }

    target = work->target;

    if (time == 0)
    {
        work->life -= work->damage[0];
        fprintf(1, "Punch Damage life = %d combo %d\n", work->life, work->combo);

        body = &work->body;
        work->motion = 18;
        GM_ConfigObjectAction(body, ActionTable[18], 0, 4);
        GM_SeSetMode(&control->mov, SE_V_ENE_UNUSED10, GM_SEMODE_BOMB);

        if (target->a_mode != 1)
        {
            GM_SeSetMode(&control->mov, SE_PUNCHIT1, GM_SEMODE_BOMB);
        }

        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;

        rnd = GV_RandU(16);
        arg2 = rnd + 2;
        if (arg2 >= 16)
        {
            arg2 = rnd - 14;
        }

        NewPlasma(body, rnd, arg2, 4, 0, 0);
    }

    if (work->body.is_end != 0)
    {
        work->actend = 1;
        work->field_19F0 = 30;
        work->combo = 0;
        SetMode(work, s08b_bunsin2_800C9B38);
    }

    if (work->combo < 2)
    {
        if (time < 10)
        {
            work->target->class |= TARGET_FLAG;
        }
    }
}

static void s08b_bunsin2_800CC71C(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        work->motion = 19;
        work->life -= work->damage[1];
        GM_ConfigObjectAction(&work->body, ActionTable[19], 0, 4);
        GM_SeSetMode(&control->mov, SE_V_ENE_FOOTPRINTS, GM_SEMODE_BOMB);
        GM_SeSetMode(&control->mov, SE_PUNCHIT1, GM_SEMODE_BOMB);
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
    }

    if (work->body.is_end != 0)
    {
        work->actend = 1;
        work->field_19F0 = 30;
        work->combo = 0;
        SetMode(work, s08b_bunsin2_800C9B38);
    }
}

static void s08b_bunsin2_800CC7EC(Work *work, int time)
{
    TARGET *target = work->target;

    if (time == 0)
    {
        SetAction(work, 21, 4);
    }

    work->bunsin_state = 1;

    if (time == 30)
    {
        GM_SeSetMode(&work->control.mov, 181, GM_SEMODE_BOMB);
    }

    if (time == 36)
    {
        GM_SeSetMode(&work->control.mov, 182, GM_SEMODE_BOMB);
    }

    if (time == 60)
    {
        GM_SeSetMode(&work->control.mov, 188, GM_SEMODE_BOMB);
        s08b_bunsin2_800C8FF8(work);
    }

    if (work->body.is_end != 0)
    {
        SetMode(work, s08b_bunsin2_800C9B38);
        work->actend = 1;
    }

    if (time < 24)
    {
        work->control.turn = *target->field_1C;
    }
}

static void s08b_bunsin2_800CC90C(Work *work, int time)
{
    TARGET *target = work->target;

    if (time == 0)
    {
        SetAction(work, 22, 4);
    }

    if (time == 24)
    {
        GM_SeSetMode(&work->control.mov, SE_DOWN0002, GM_SEMODE_BOMB);
    }

    if (time == 30)
    {
        SetAction(work, 38, 4);
    }

    if (time == 60)
    {
        SetAction(work, 39, 4);
    }

    if (time >= 61)
    {
        if (work->body.is_end != 0)
        {
            SetMode(work, s08b_bunsin2_800C9B38);
            work->actend = 1;
        }
    }

    if (time < 24)
    {
        work->control.turn = *target->field_1C;
    }
}

static void s08b_bunsin2_800CCA4C(Work *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 26, 4);
    }

    if (time == 60)
    {
        GM_SeSetMode(&work->control.mov, SE_DOWN0002, GM_SEMODE_BOMB);
    }

    if (s08b_bunsin2_800C9120(work) == 0 && work->body.is_end != 0)
    {
        work->actend = 1;
        SetMode(work, s08b_bunsin2_800C9B38);
    }
}

static void s08b_bunsin2_800CCAF0(Work *work, int time)
{
    CONTROL *control = &work->control;
    TARGET  *target;
    int      state;

    work->target->class |= TARGET_FLAG;
    work->bunsin_state = 1;
    work->katana_state = 2;

    target = work->target;
    work->flag &= ~NINJA_FLAG_CLOAK;

    if (time == 0)
    {
        GM_SeSetMode(&control->mov, 189, GM_SEMODE_BOMB);
        NINJA_PutSpark(work, 4);

        target->damage = 0;
        target->damaged = 0;
        target->vital = 30;

        if (GV_Time & 1)
        {
            SetAction(work, 23, 0);
        }
        else
        {
            SetAction(work, 24, 0);
        }
    }

    state = work->motion;

    if (target->damaged & TARGET_POWER)
    {
        target->force = DG_ZeroVector;
        target->vital = 30;
        target->damage = 0;
        target->damaged = 0;

        if (target->a_mode == 1)
        {
            GM_SeSetMode(&work->control.mov, 189, GM_SEMODE_BOMB);
        }
        else
        {
            GM_SeSetMode(&work->control.mov, 180, GM_SEMODE_BOMB);
        }

        NINJA_PutSpark(work, 4);

        if (state == 23)
        {
            SetAction(work, 24, 0);
        }
        else if (state == 24)
        {
            SetAction(work, 25, 0);
        }
        else
        {
            SetAction(work, 23, 0);
        }
    }

    if (work->body.is_end != 0)
    {
        work->actend = 1;
        NINJA_SetPutChar(work, 3);
        SetMode(work, s08b_bunsin2_800C9B38);
        GM_SeSetMode(&work->control.mov, SE_NINJA02, GM_SEMODE_BOMB);
    }

    control->rot.vy = work->player_dir;
    control->turn.vy = work->player_dir;
}

static void s08b_bunsin2_800CCD18(Work *work)
{
    sna_act_helper2_helper2_80033054(work->control.name, &work->adjust[6]);
}

static void s08b_bunsin2_800CCD40(Work *work)
{
    work->tenmetu_force = 0;
    work->tenmetu_force = jimctrl_helper_80037F68(work->control.name) & 0xFF;
}

static void s08b_bunsin2_800CCD74(Work *work)
{
    if (work->katana_state == 0)
    {
        DG_InvisibleObjs(work->weapon.objs);
    }
    else
    {
        DG_VisibleObjs(work->weapon.objs);
    }
}

static void s08b_bunsin2_800CCDBC(Work *work)
{
    if (work->field_19F0 > 0)
    {
        if (work->field_19F0 & 2)
        {
            work->body.objs->flag |= DG_FLAG_INVISIBLE;
        }
        else
        {
            work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
        }
        work->target->class = TARGET_AVAIL;
        work->field_19F0 = work->field_19F0 - 1;
    }
    else
    {
        work->field_19F0 = 0;
    }
}

static void s08b_bunsin2_800CCE34(Work *work)
{
    if (work->flag & NINJA_FLAG_CLOAK)
    {
        if (GM_GameStatus & STATE_THERMG)
        {
            if (work->kogaku != NULL)
            {
                GM_SeSetMode(&work->control.mov, SE_NINJA01, GM_SEMODE_BOMB);
                GV_DestroyActorQuick(work->kogaku);
                work->kogaku = NULL;
                work->hom->flag = 1;
                work->shadow_prim->type &= ~DG_PRIM_INVISIBLE;
            }
        }
        else if (work->kogaku == NULL)
        {
            GM_SeSetMode(&work->control.mov, SE_NINJA01, GM_SEMODE_BOMB);
            work->kogaku = NewKogaku2(&work->control, &work->body, 0);
            work->hom->flag = 0;
            work->shadow_prim->type |= DG_PRIM_INVISIBLE;
        }

        work->tenmetu_force = -1;
        return;
    }

    if (work->kogaku != NULL)
    {
        GM_SeSetMode(&work->control.mov, SE_NINJA01, GM_SEMODE_BOMB);
        GV_DestroyActorQuick(work->kogaku);
        work->kogaku = NULL;
        work->hom->flag = 1;
        work->shadow_prim->type &= ~DG_PRIM_INVISIBLE;
    }
}

static void s08b_bunsin2_800CCF8C(Work *work)
{
    if (work->field_1A00 == 1)
    {
        if (s08b_bunsin2_800C9978(&work->body))
        {
            GM_SeSetMode(&work->control.mov, 178, GM_SEMODE_BOMB);
        }
    }
    else if (work->field_1A00 != 2 && work->life < 90)
    {
        work->field_1A00 = 1;
    }
}

/*---------------------------------------------------------------------------*/

void NINJA_Action(Work *work)
{
    CONTROL *control;
    OBJECT  *body;
    ACTION   action;
    int      time;
    int      height;

    work->target->class = TARGET_AVAIL;
    work->actend = 0;
    work->bunsin_state = 0;
    work->field_1A00 = 0;
    work->sphere_mode = 0;

    if (work->force_melee == 1)
    {
        work->katana_state = 0;
    }
    else
    {
        work->katana_state = 1;
    }

    control = &work->control;
    action = work->action;
    control->seg_flag = 2;

    time = work->time;
    body = &work->body;
    work->time = time + 1;

    if (action == NULL)
    {
        action = s08b_bunsin2_800C9B38;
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

    if (work->field_1A14 != 0)
    {
        work->target->class &= ~TARGET_CAPTURE;
        work->bunsin_state = 0;
    }

    s08b_bunsin2_800CCD18(work);
    s08b_bunsin2_800CCD40(work);
    s08b_bunsin2_800CCD74(work);
    s08b_bunsin2_800CCDBC(work);
    s08b_bunsin2_800CCE34(work);
    s08b_bunsin2_800CCF8C(work);

    if (GM_GameStatus & STATE_THERMG)
    {
        work->bunsin_state = 0;
    }

    if (work->flag & NINJA_FLAG_CLONES)
    {
        if ((work->index == 0 && work->clone1 == NULL && work->clone2 == NULL) ||
            work->index == GV_Time % 3)
        {
            work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
        }
        else
        {
            work->body.objs->flag |= DG_FLAG_INVISIBLE;
        }
    }

    control->height = body->height;

    if (control->mov.vy >= 3801)
    {
        work->sphere_mode = 2;
    }

    switch (work->sphere_mode)
    {
    case 1:
        height = -1;
        break;

    case 2:
        height = -2;
        break;

    default:
        height = GV_NearExp2(control->r_sphere, 450);
        break;
    }

    control->r_sphere = height;

    if (work->gravity < 0 && control->grounded != 0)
    {
        work->gravity = 0;
    }

    work->gravity -= 16;
    control->step.vy = work->gravity;
    work->target->captured = 0;
}
