#include "mel10.h"

#include "okajima/blood.h"      // for NewBlood
#include "okajima/d_blood.h"    // for NewKetchap_s

/*---------------------------------------------------------------------------*/

SVECTOR SECTION(".bss") ML10_Position;

static SVECTOR BloodPos = {0, 0, 100};
static SVECTOR BloodRot = {-1024, 0, 0};

/*---------------------------------------------------------------------------*/

static void PlayVoice(Work *work, int index)
{
    if (work->voices[0] != -1 && GM_StreamStatus() == -1)
    {
        GM_VoxStream(work->voices[index], 0);
    }
}

static void ClearAdjust(Work *work, int count)
{
    SVECTOR *adjust;
    int i;

    adjust = work->adjust;
    for (i = 0; i < count; i++)
    {
        *adjust++ = DG_ZeroVector;
    }
}

static void PutBlood(Work *work, int unit, int count)
{
    MATRIX world;
    SVECTOR pos;

    DG_SetPos(&work->body.objs->objs[unit].world);
    DG_MovePos(&BloodPos);

    BloodRot.vx += GV_RandS(128);
    BloodRot.vy += GV_RandS(128);
    BloodRot.vz += GV_RandS(512);
    DG_RotatePos(&BloodRot);

    ReadRotMatrix(&world);
    NewBlood(&world, count);

    pos.vx = world.t[0];
    pos.vy = -30000;
    pos.vz = world.t[2];
    NewKetchap_s(&pos, 0, GV_RandU(256) + 256, 60);
}

static void SetAction(Work *work, int action)
{
    work->action = action;
    GM_ConfigObjectAction(&work->body, action, 0, 4);
}

static void SetAction2(Work *work, int action, int arg2)
{
    if (work->action != action)
    {
        work->action = action;
        GM_ConfigObjectAction(&work->body, action, 0, 4);
        return;
    }

    if (work->body.is_end == 1)
    {
        work->f690 = arg2;
    }
}

static void ExecProc(Work *work)
{
    GCL_ARGS args;
    long data[1];
    int proc_id;

    proc_id = work->f784;
    data[0] = 0;

    if (proc_id >= 0)
    {
        data[0] = work->life_ratio;

        args.argc = 1;
        args.argv = data;

        GCL_ForceExecProc(work->f784, &args);
    }
}

/*---------------------------------------------------------------------------*/

void ML10_Think(Work *work)
{
    TARGET *target;

    target = work->target;

    ML10_Position = work->control.mov;

    switch(work->f690)
    {
    case 0:
        SetAction2(work, 0, 0);
        break;
    case 2:
        SetAction2(work, 1, 0);
        break;
    case 3:
        SetAction2(work, 2, 1);
        break;
    case 4:
        SetAction2(work, 3, 1);
        break;
    case 1:
        if (work->f6B0 == 0)
        {
            switch (work->f770)
            {
            case 0:
                PlayVoice(work, 0);
                break;
            case 1:
                PlayVoice(work, 1);
                break;
            case 2:
                PlayVoice(work, 2);
                break;
            case 3:
                PlayVoice(work, 3);
                break;
            }

            if (++work->f770 > 3)
            {
                work->f770 = 0;
            }
        }
        else
        {
            switch (work->f774)
            {
            case 0:
                PlayVoice(work, 4);
                break;
            case 1:
                PlayVoice(work, 5);
                break;
            case 2:
                PlayVoice(work, 6);
                break;
            }

            if (++work->f774 > 2)
            {
                work->f774 = 0;
            }
        }

        work->f690 = 0;
        break;
    case 5:
        SetAction2(work, 4, 6);
        work->f6A0 = 90;
        return;
    case 6:
        if (--work->f6A0 > 0)
        {
            SetAction2(work, 5, 6);
        }
        else
        {
            work->state = 1;
            work->f690 = 7;
        }
        return;
    case 7:
        SetAction2(work, 5, 7);
        break;
    }

    if (work->f6AC == 0)
    {
        if ((target->damaged & TARGET_POWER) && target->a_mode != 2)
        {
            work->life_ratio -= work->target->damage / 4;

            ExecProc(work);
            work->f6B0 = 0;
            ClearAdjust(work, 16);
            work->f6A8 = 0;
            work->f6A4 = 0;

            PutBlood(work, GV_RandU(8), 2);

            if (work->life_ratio < 1)
            {
                work->f690 = 5;

                if (work->f770 != -1)
                {
                    GM_SeSet2(0, 63, 134);
                    work->f770 = -1;
                }

                if (work->f78C != -1)
                {
                    GCL_ForceExecProc(work->f78C, NULL);
                }

                GM_GameOver();
            }
            else
            {
                work->f6AC = 1;

                GM_SeSet2(0, 63, 133);

                switch (GV_RandU(4))
                {
                case 0:
                case 1:
                    work->f690 = 3;
                    break;
                case 2:
                case 3:
                    work->f690 = 4;
                    break;
                }
            }
        }
        else if ((work->target2->damaged & TARGET_POWER) || target->a_mode == 2)
        {
            work->f6B0 = 1;

            if (target->a_mode == 2)
            {
                work->life_ratio -= work->target->damage / 4;
            }
            else
            {
                work->life_ratio -= work->target2->damage / 8;
            }

            ExecProc(work);
            PutBlood(work, GV_RandU(8), 2);

            if (work->life_ratio < 1)
            {
                work->f690 = 5;

                if (work->f770 != -1)
                {
                    GM_SeSet2(0, 63, 134);
                    work->f770 = -1;
                }

                if (work->f78C != -1)
                {
                    GCL_ForceExecProc(work->f78C, NULL);
                }

                GM_GameOver();
            }
            else
            {
                work->f6AC = 1;
                GM_SeSet2(0, 63, 133);

                switch (GV_RandU(4))
                {
                case 0:
                case 1:
                    work->f690 = 3;
                    break;
                case 2:
                case 3:
                    work->f690 = 4;
                    break;
                }
            }
        }
    }

    work->target->damaged &= ~TARGET_POWER;
    work->target->damage = 0;
    work->target->vital = 1024;
    work->target->a_mode = 0;

    work->target2->damaged &= ~TARGET_POWER;
    work->target2->damage = 0;
    work->target2->vital = 1024;
    work->target2->a_mode = 0;

    if (work->f6AC == 1 && GM_StreamStatus() == 2)
    {
        work->f6AC = 2;
    }
    else if (work->f6AC == 2 && GM_StreamStatus() == -1)
    {
        work->f6AC = 0;

        work->target->damaged &= ~TARGET_POWER;
        work->target2->damaged &= ~TARGET_POWER;

        if (work->f6B0 == 1 && work->f788 != -1)
        {
            GCL_ForceExecProc(work->f788, NULL);
        }
    }
}

void ML10_Reset(Work *work)
{
    work->f6A4 = 0;
    work->f6A0 = 0;
    work->f6A8 = 0;
    work->fade = 0;
    work->f6AC = 0;
    work->f690 = 0;
    work->action = 6;

    GM_ConfigMotionAdjust(&work->body, work->adjust);

    ClearAdjust(work, 16);
    SetAction(work, 0);

    work->state = 0;
}
