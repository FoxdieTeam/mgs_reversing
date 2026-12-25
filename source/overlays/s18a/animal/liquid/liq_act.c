#include "liquid.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "mts.h"

int s18a_dword_800C3314 = 0x01433201;

short ActionTable[40] = {
    0, 0, 1, 2, 37, 2, 36, 38,
    3, 4, 23, 7, 5, 6, 9, 8,
    11, 10, 29, 12, 13, 17, 18, 19,
    15, 16, 20, 21, 22, 27, 24, 25,
    26, 30, 31, 32, 33, 34, 35, 28,
};

int s18a_dword_800C3368 = 0x271009C4;
int s18a_dword_800C336C = 0x000001F4;
int s18a_dword_800C3370 = 0x00000000;
int s18a_dword_800C3374 = 0x0000FC18;
int s18a_dword_800C3378 = 0x00000000;
int s18a_dword_800C337C = 0x00000064;
int s18a_dword_800C3380 = 0x0000FC00;
int s18a_dword_800C3384 = 0x00000000;
int s18a_dword_800C3388 = 0x800CC4F0;
int s18a_dword_800C338C = 0x800CC56C;
int s18a_dword_800C3390 = 0x800CC574;
int s18a_dword_800C3394 = 0xFE0C0005;
int s18a_dword_800C3398 = 0x00000050;
int s18a_dword_800C339C = 0x2EE00C35;
int s18a_dword_800C33A0 = 0x000002EE;
int s18a_dword_800C33A4 = 0x2EE0FF83;
int s18a_dword_800C33A8 = 0x000001F4;
int s18a_dword_800C33AC = 0x2EE00C35;
int s18a_dword_800C33B0 = 0x0000FD12;
int s18a_dword_800C33B4 = 0x2EE0FF83;
int s18a_dword_800C33B8 = 0x0000FE0C;
int s18a_dword_800C33BC = 0x2EE00753;
int s18a_dword_800C33C0 = 0x000002EE;
int s18a_dword_800C33C4 = 0x2EE01405;
int s18a_dword_800C33C8 = 0x000001F4;
int s18a_dword_800C33CC = 0x2EE00753;
int s18a_dword_800C33D0 = 0x0000FD12;
int s18a_dword_800C33D4 = 0x2EE01405;
int s18a_dword_800C33D8 = 0x0000FE0C;
int s18a_dword_800C33DC = 0x2EE01405;
int s18a_dword_800C33E0 = 0x000000FA;
int s18a_dword_800C33E4 = 0x2EE00C35;
int s18a_dword_800C33E8 = 0x0000FC18;
int s18a_dword_800C33EC = 0x2EE01405;
int s18a_dword_800C33F0 = 0x0000FF06;
int s18a_dword_800C33F4 = 0x2EE00C35;
int s18a_dword_800C33F8 = 0x000003E8;
int s18a_dword_800C33FC = 0x2EE0FF83;
int s18a_dword_800C3400 = 0x000000FA;
int s18a_dword_800C3404 = 0x2EE00753;
int s18a_dword_800C3408 = 0x0000FC18;
int s18a_dword_800C340C = 0x2EE0FF83;
int s18a_dword_800C3410 = 0x0000FF06;
int s18a_dword_800C3414 = 0x2EE00753;
int s18a_dword_800C3418 = 0x000003E8;
int s18a_dword_800C341C = 0x2EE00EA6;
int s18a_dword_800C3420 = 0x000004E2;
int s18a_dword_800C3424 = 0x2EE01482;
int s18a_dword_800C3428 = 0x000003E8;
int s18a_dword_800C342C = 0x2EE00EA6;
int s18a_dword_800C3430 = 0x0000FD12;
int s18a_dword_800C3434 = 0x2EE01482;
int s18a_dword_800C3438 = 0x0000FC18;
int s18a_dword_800C343C = 0x2EE003E8;
int s18a_dword_800C3440 = 0x000004E2;
int s18a_dword_800C3444 = 0x2EE0FE0C;
int s18a_dword_800C3448 = 0x000003E8;
int s18a_dword_800C344C = 0x2EE003E8;
int s18a_dword_800C3450 = 0x0000FD12;
int s18a_dword_800C3454 = 0x2EE0FE0C;
int s18a_dword_800C3458 = 0x0000FC18;
int s18a_dword_800C345C = 0x00000000;
int s18a_dword_800C3460 = 0x00000000;
int s18a_dword_800C3464 = 0x00000000;
int s18a_dword_800C3468 = 0x0000000E;
int s18a_dword_800C346C = 0x0000000F;
int s18a_dword_800C3470 = 0x00000006;
int s18a_dword_800C3474 = 0x00000005;
int s18a_dword_800C3478 = 0x00000006;
int s18a_dword_800C347C = 0x00000002;
int s18a_dword_800C3480 = 0x00000000;
int s18a_dword_800C3484 = 0x00000000;
int s18a_dword_800C3488 = 0x00000000;
int s18a_dword_800C348C = 0x00000000;
int s18a_dword_800C3490 = 0x00000000;
int s18a_dword_800C3494 = 0x00000000;
int s18a_dword_800C3498 = 0x00000000;
int s18a_dword_800C349C = 0x00000000;

int SECTION(".bss") s18a_dword_800E3EF0;

extern void s18a_liq_act_800CD2D8(LiquidWork *work);
extern int  s18a_liq_act_800CD4AC(LiquidWork *work);
extern int  s18a_liq_act_800CD504(LiquidWork *work);
extern int  s18a_liq_act_800CD544(LiquidWork *work);
extern void s18a_liq_act_800CCF48(LiquidWork *work);
extern void s18a_liq_act_800CDAF8(LiquidWork *work);
extern void s18a_liq_act_800CDBB8(LiquidWork *work);
extern void s18a_liq_act_800CDC40(LiquidWork *work);
extern void s18a_liq_act_800CDCD4(LiquidWork *work);
extern void s18a_liq_act_800CDD28(LiquidWork *work);
extern void s18a_liq_act_800CDD68(LiquidWork *work);
extern void s18a_liq_act_800CDDE0(LiquidWork *work);
extern void s18a_liq_act_800CDEFC(LiquidWork *work);
extern void s18a_liq_act_800CDFCC(LiquidWork *work);
extern void s18a_liq_act_800CE0F8(LiquidWork *work);
extern void s18a_liq_act_800CE170(LiquidWork *work);
extern void s18a_liq_act_800CE314(LiquidWork *work);
extern void s18a_liq_act_800CE3F8(LiquidWork *work);
extern void s18a_liq_act_800CE4CC(LiquidWork *work);
extern void s18a_liq_act_800CE530(LiquidWork *work);
extern void s18a_liq_act_800CE584(LiquidWork *work);
extern void s18a_liq_act_800CE634(LiquidWork *work);
extern void s18a_liq_act_800CE674(LiquidWork *work);
extern void s18a_liq_act_800CE6B4(LiquidWork *work);
extern void s18a_liq_act_800CE710(LiquidWork *work);
extern void s18a_liq_act_800CE770(LiquidWork *work);
extern void s18a_liq_act_800CE858(LiquidWork *work);
extern void s18a_liq_act_800CE93C(LiquidWork *work);
extern void s18a_liq_act_800CE97C(LiquidWork *work);
extern void s18a_liq_act_800CEA0C(LiquidWork *work);
extern void s18a_liq_act_800CEAEC(LiquidWork *work);
extern void s18a_liq_act_800CEB78(LiquidWork *work);
extern void s18a_liq_act_800CEBC4(LiquidWork *work);
extern void s18a_liq_act_800CED40(LiquidWork *work);
extern void s18a_liq_act_800CED80(LiquidWork *work);
extern void s18a_liq_act_800CEDCC(LiquidWork *work);
extern void s18a_liq_act_800CEE0C(LiquidWork *work);
extern void s18a_liq_act_800CEE58(LiquidWork *work);
extern void s18a_liq_act_800CEEBC(LiquidWork *work);
extern void s18a_liq_act_800CEF30(LiquidWork *work);
extern void s18a_liq_act_800CEF70(LiquidWork *work);
extern void s18a_liq_act_800CEFE4(LiquidWork *work);
extern void s18a_liq_act_800CF090(LiquidWork *work);
extern void s18a_liq_act_800CF0EC(LiquidWork *work);
extern void s18a_liq_act_800CF138(LiquidWork *work);
extern void s18a_liq_act_800CF184(LiquidWork *work);
extern void s18a_liq_act_800CF1CC(LiquidWork *work);
extern void s18a_liq_act_800CF214(LiquidWork *work);
extern void s18a_liq_act_800CF338(LiquidWork *work);
extern void s18a_liq_act_800CF3B0(LiquidWork *work);
extern void s18a_liq_act_800CF470(LiquidWork *work);
extern void s18a_liq_act_800CF4BC(LiquidWork *work);
extern void s18a_liq_act_800CF508(LiquidWork *work);
extern void s18a_liq_act_800CF554(LiquidWork *work);
extern void s18a_liq_act_800CF5DC(LiquidWork *work);
extern void s18a_liq_act_800CF628(LiquidWork *work);
extern void s18a_liq_act_800CF684(LiquidWork *work);
extern void s18a_liq_act_800CF6E0(LiquidWork *work);
extern void s18a_liq_act_800CF72C(LiquidWork *work);
extern void s18a_liq_act_800CF778(LiquidWork *work);
extern void s18a_liq_act_800CF7E4(LiquidWork *work);
extern void s18a_liq_act_800CF838(LiquidWork *work);
extern void s18a_liq_act_800CF884(LiquidWork *work);
extern void s18a_liq_act_800CF8F0(LiquidWork *work);
extern void s18a_liq_act_800CF94C(LiquidWork *work);
extern void s18a_liq_act_800CF998(LiquidWork *work);
extern void s18a_liq_act_800CF9E4(LiquidWork *work);
extern void s18a_liq_act_800CFA50(LiquidWork *work);
extern void s18a_liq_act_800CFA90(LiquidWork *work);
extern void s18a_liq_act_800CFAEC(LiquidWork *work);
extern void s18a_liq_act_800CFB48(LiquidWork *work);
extern void s18a_liq_act_800CFB94(LiquidWork *work);
extern void s18a_liq_act_800CFBE0(LiquidWork *work);
extern void s18a_liq_act_800CFC24(LiquidWork *work);
extern void s18a_liq_act_800CFC70(LiquidWork *work);
extern void s18a_liq_act_800CFCB4(LiquidWork *work);
extern void s18a_liq_act_800CFD54(LiquidWork *work);
extern void s18a_liq_act_800CFDDC(LiquidWork *work);

#define TARGET_FLAG (TARGET_AVAIL | TARGET_CAPTURE | TARGET_POWER | TARGET_SEEK)

int s18a_liq_act_800C7684(LiquidWork *work);
void s18a_liq_act_800C839C(LiquidWork *work, int time);
void s18a_liq_act_800C84B8(LiquidWork *work, int time);
void s18a_liq_act_800C8558(LiquidWork *work, int time);
void s18a_liq_act_800C863C(LiquidWork *work, int time);
void s18a_liq_act_800C8754(LiquidWork *work, int time);
void s18a_liq_act_800C886C(LiquidWork *work, int time);
void s18a_liq_act_800C8990(LiquidWork *work, int time);
void s18a_liq_act_800C8A8C(LiquidWork *work, int time);
void s18a_liq_act_800C8BB0(LiquidWork *work, int time);
void s18a_liq_act_800C8CD4(LiquidWork *work, int time);
void s18a_liq_act_800C8DC4(LiquidWork *work, int time);
void s18a_liq_act_800C8EBC(LiquidWork *work, int time);
void s18a_liq_act_800C9044(LiquidWork *work, int time);
void s18a_liq_act_800C91D4(LiquidWork *work, int time);
void s18a_liq_act_800C9384(LiquidWork *work, int time);
void s18a_liq_act_800C9534(LiquidWork *work, int time);
void s18a_liq_act_800C966C(LiquidWork *work, int time);
void s18a_liq_act_800C97AC(LiquidWork *work, int time);
void s18a_liq_act_800C990C(LiquidWork *work, int time);
void s18a_liq_act_800C9A0C(LiquidWork *work, int time);
void s18a_liq_act_800C9B20(LiquidWork *work, int time);
void s18a_liq_act_800C9C2C(LiquidWork *work, int time);
void s18a_liq_act_800CA1A4(LiquidWork *work, int time);
void s18a_liq_act_800CA3B4(LiquidWork *work, int time);
void s18a_liq_act_800CA440(LiquidWork *work, int time);
void s18a_liq_act_800CA6E0(LiquidWork *work, int time);
void s18a_liq_act_800CA9FC(LiquidWork *work, int time);
void s18a_liq_act_800CAD88(LiquidWork *work, int time);
void s18a_liq_act_800CB114(LiquidWork *work, int time);
void s18a_liq_act_800CB310(LiquidWork *work, int time);
void s18a_liq_act_800CB418(LiquidWork *work, int time);
void s18a_liq_act_800CB56C(LiquidWork *work, int time);
void s18a_liq_act_800CB640(LiquidWork *work, int time);
void s18a_liq_act_800CB780(LiquidWork *work, int time);
void s18a_liq_act_800CB8AC(LiquidWork *work, int time);
void s18a_liq_act_800CB9D0(LiquidWork *work, int time);
void s18a_liq_act_800CC0F0(LiquidWork *work, int time);
void s18a_liq_act_800CC488(LiquidWork *work, int arg);

static inline void SetAction(LiquidWork *work, int action, int interp)
{
    work->field_93C = action;
    GM_ConfigObjectAction(&work->body, ActionTable[action], 0, interp);
}

static inline void SetAction2(LiquidWork *work, int action, int interp, u_long mask)
{
    GM_ConfigObjectOverride(&work->body, ActionTable[action], 0, interp, mask);
}

static inline void SetMode(LiquidWork *work, ACTION action)
{
    work->field_92C = action;
    work->field_934 = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
    GM_ConfigMotionAdjust(&work->body, NULL);
}

static inline void SetModeNoAdjust(LiquidWork *work, ACTION action)
{
    work->field_92C = action;
    work->field_934 = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
}

static inline void UnsetMode(LiquidWork *work)
{
    SetAction2(work, 0, 4, 0);
    work->field_930 = NULL;
    work->field_938 = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
}

int s18a_liq_act_800C722C(SVECTOR *pos, short *out)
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

int s18a_liq_act_800C736C(LiquidWork *work)
{
    if (work->field_950 == 0)
    {
        return 0;
    }

    switch (work->field_950)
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

int s18a_liq_act_800C7584(LiquidWork *work)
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

int s18a_liq_act_800C7878(LiquidWork *work)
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

int s18a_liq_act_800C7904(LiquidWork *work)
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

int s18a_liq_act_800C7A18(LiquidWork *work)
{
    if (s18a_liq_act_800C7584(work) == 0 && s18a_liq_act_800C7878(work) == 0)
    {
        return 0;
    }
    work->target->class = TARGET_AVAIL;
    return 1;
}

int s18a_liq_act_800C7A68(LiquidWork *work, int mode)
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

int s18a_liq_act_800C80B8(LiquidWork *work, int mode)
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

void s18a_liq_act_800C8210(LiquidWork *work)
{
    int trans;
    int near;

    trans = GM_PlayerBody->objs->objs[6].world.t[1] - work->body.objs->objs[6].world.t[1];
    trans = (ratan2(work->field_9B0, trans) & 0xFFF) - 0x400;

    if (trans > 0x200)
    {
        trans = 0x200;
    }
    else if (trans < -0x200)
    {
        trans = -0x200;
    }

    work->adjust[6].vx = trans;
    near = GV_DiffDirS(work->control.rot.vy, work->field_9AC);
    if ((near + 0x1FF) < 0x3FFu)
    {
        work->adjust[6].vy = near;
    }
}

void s18a_liq_act_800C82A4(LiquidWork *work, int time)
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

    if (work->field_954 >= 0)
    {
        SetModeNoAdjust(work, s18a_liq_act_800C839C);
    }

    work->target->class |= TARGET_FLAG;
}

void s18a_liq_act_800C839C(LiquidWork *work, int time)
{
    CONTROL *control = &work->control;
    int      dir = work->field_954;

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

void s18a_liq_act_800C84B8(LiquidWork *work, int time)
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
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C8990);
    }
    else
    {
        work->target2->class = TARGET_AVAIL;
    }
}

void s18a_liq_act_800C8558(LiquidWork *work, int time)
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

    if (work->field_950 != 2)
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

void s18a_liq_act_800C863C(LiquidWork *work, int time)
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

    if (work->field_954 >= 0)
    {
        work->control.turn.vy = work->field_954;
    }

    if (work->field_950 != 3)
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

void s18a_liq_act_800C8754(LiquidWork *work, int time)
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

    if (work->field_954 >= 0)
    {
        work->control.turn.vy = work->field_954;
    }

    if (work->field_950 != 4)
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

void s18a_liq_act_800C886C(LiquidWork *work, int time)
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

    if (GV_DiffDirAbs(work->control.rot.vy, work->field_9AC) >= 1024)
    {
        work->control.turn.vy = work->field_9AC;
    }

    if (work->field_950 != 5)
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

void s18a_liq_act_800C8990(LiquidWork *work, int time)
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

    work->control.turn.vy = work->field_9AC;

    if (work->field_950 != 6)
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

void s18a_liq_act_800C8A8C(LiquidWork *work, int time)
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

    if (GV_DiffDirAbs(work->control.rot.vy, work->field_9AC) >= 1024)
    {
        work->control.turn.vy = work->field_9AC;
    }

    if (work->field_950 != 7)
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

void s18a_liq_act_800C8BB0(LiquidWork *work, int time)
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

    if (GV_DiffDirAbs(work->control.rot.vy, work->field_9AC) >= 1024)
    {
        work->control.turn.vy = work->field_9AC;
    }

    if (work->field_950 != 8)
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

void s18a_liq_act_800C8CD4(LiquidWork *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        SetAction(work, 10, 4);
        control->turn.vy = work->field_954;
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (work->field_950 != 12 || time >= 11)
    {
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C8DC4(LiquidWork *work, int time)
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

    if (work->field_954 >= 0)
    {
        work->control.turn.vy = work->field_954;
    }

    if (work->body.is_end || work->field_950 != 13)
    {
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C8EBC(LiquidWork *work, int time)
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

    control->rot.vy = control->turn.vy = work->field_9AC;

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (time >= 29)
    {
        if (work->field_950 == 14)
        {
            work->field_940 = 1;
        }
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        if (work->m_ctrl.info1.frame < 8)
        {
            speed = 12;
            control->step.vx += (rsin(work->field_9AC) * speed) / 4096;
            control->step.vz += (rcos(work->field_9AC) * speed) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C9044(LiquidWork *work, int time)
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

    control->rot.vy = control->turn.vy = work->field_9AC;

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (time >= 29 || work->field_950 != 15)
    {
        if (work->field_950 == 15)
        {
            work->field_940 = 1;
        }
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        if (work->m_ctrl.info1.frame < 8)
        {
            speed = 12;
            control->step.vx += (rsin(work->field_9AC) * speed) / 4096;
            control->step.vz += (rcos(work->field_9AC) * speed) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C91D4(LiquidWork *work, int time)
{
    CONTROL *control = &work->control;
    int      dir;
    int      speed;

    if (time == 0)
    {
        SetAction(work, 12, 4);
    }

    control->rot.vy = control->turn.vy = work->field_9AC;

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work))
    {
        return;
    }

    if (work->field_950 != 10)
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
        control->step.vx += (rsin(work->field_9AC) * speed) / 4096;
        control->step.vz += (rcos(work->field_9AC) * speed) / 4096;

        dir = work->field_9AC - 1024;
        dir &= 0xFFF;
        speed = 48;
        control->step.vx += (rsin(dir) * speed) / 4096;
        control->step.vz += (rcos(dir) * speed) / 4096;
    }
}

void s18a_liq_act_800C9384(LiquidWork *work, int time)
{
    CONTROL *control = &work->control;
    int      dir;
    int      speed;

    if (time == 0)
    {
        SetAction(work, 13, 4);
    }

    control->rot.vy = control->turn.vy = work->field_9AC;

    s18a_liq_act_800C8210(work);

    if (s18a_liq_act_800C7684(work))
    {
        return;
    }

    if (work->field_950 != 11)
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
        control->step.vx += (rsin(work->field_9AC) * speed) / 4096;
        control->step.vz += (rcos(work->field_9AC) * speed) / 4096;

        dir = work->field_9AC + 1024;
        dir &= 0xFFF;
        speed = 48;
        control->step.vx += (rsin(dir) * speed) / 4096;
        control->step.vz += (rcos(dir) * speed) / 4096;
    }
}

void s18a_liq_act_800C9534(LiquidWork *work, int time)
{
    CONTROL *control = &work->control;
    int      speed;

    if (time == 0)
    {
        SetAction(work, 14, 4);
        work->control.turn.vy = work->field_954;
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
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        if (time < 4)
        {
            speed = 128;
            control->step.vx = (rsin(work->field_9AC) * speed) / 4096;
            control->step.vz = (rcos(work->field_9AC) * speed) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C966C(LiquidWork *work, int time)
{
    CONTROL *control = &work->control;
    int      speed;

    if (time == 0)
    {
        SetAction(work, 15, 4);
        work->control.turn.vy = work->field_954;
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
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        if (time < 8)
        {
            speed = 24;
            control->step.vx = (rsin(work->field_9AC) * speed) / 4096;
            control->step.vz = (rcos(work->field_9AC) * speed) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C97AC(LiquidWork *work, int time)
{
    int      hit;
    CONTROL *control;

    hit = 0;
    control = &work->control;

    if (time == 0)
    {
        control->turn.vy = work->field_9AC;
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
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C990C(LiquidWork *work, int time)
{
    int hit;

    hit = 0;

    if (time == 0)
    {
        SetAction(work, 16, 4);
        work->control.turn.vy = work->field_9AC;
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
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }

    work->target->class |= TARGET_FLAG;
}

void s18a_liq_act_800C9A0C(LiquidWork *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        SetAction(work, 17, 4);
        control->turn.vy = work->field_9AC;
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
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        control->step.vz = control->step.vx = 0;
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C9B20(LiquidWork *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 18, 4);
        work->control.turn.vy = work->field_954;
    }

    if (time == 12)
    {
        if (GM_PlayerStatus & 4)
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
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800C9C2C(LiquidWork *work, int time)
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
        control->turn.vy = work->field_9AC;
    }

    if (time == 3)
    {
        hit = s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&control->mov, 56);
    }

    if (time == 12)
    {
        SetAction(work, 15, 0);
        control->turn.vy = work->field_9AC;
    }

    if (time == 19)
    {
        hit = s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&control->mov, 56);
    }

    if (time == 30)
    {
        SetAction(work, 14, 0);
        control->turn.vy = work->field_9AC;
    }

    if (time == 33)
    {
        hit = s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&control->mov, 56);
    }

    if (time == 40)
    {
        SetAction(work, 17, 4);
        control->turn.vy = work->field_9AC;
    }

    if (time == 52)
    {
        hit = s18a_liq_act_800C7A68(work, 3);
        GM_SeSet(&control->mov, 57);
    }

    if (time == 65)
    {
        SetAction(work, 14, 0);
        control->turn.vy = work->field_9AC;
    }

    if (time == 68)
    {
        hit = s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&control->mov, 56);
    }

    if (time == 76)
    {
        SetAction(work, 16, 4);
        control->turn.vy = work->field_9AC;
    }

    if (time == 80)
    {
        hit = s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&work->control.mov, 57);
    }

    if (time == 86)
    {
        SetAction(work, 17, 4);
        control->turn.vy = work->field_9AC;
    }

    if (time == 98)
    {
        hit = s18a_liq_act_800C7A68(work, 3);
        GM_SeSet(&work->control.mov, 57);
    }

    if (time == 110)
    {
        SetAction(work, 16, 4);
        control->turn.vy = work->field_9AC;
    }

    if (time == 114)
    {
        hit = s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&work->control.mov, 57);
    }

    if (time == 120)
    {
        SetAction(work, 14, 4);
        control->turn.vy = work->field_9AC;
    }

    if (time == 123)
    {
        hit = s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&work->control.mov, 56);
    }

    if (time == 143)
    {
        SetAction(work, 17, 4);
        control->turn.vy = work->field_9AC;
    }

    if (time == 155)
    {
        hit = s18a_liq_act_800C7A68(work, 3);
        GM_SeSet(&work->control.mov, 57);
    }

    frame = work->m_ctrl.info1.frame;

    switch (work->field_93C)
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
        work->field_934 = 156;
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
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        control->step.vx = (speed * rsin(work->field_9AC)) / 4096;
        control->step.vz = (speed * rcos(work->field_9AC)) / 4096;
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CA1A4(LiquidWork *work, int time)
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
        GM_SeSetMode(&control->mov, 132, 1);
    }

    if (time < 15)
    {
        work->control.turn.vy = work->field_9AC;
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
        work->field_934 = base + 15;
    }

    if (time > base + 4 && time < base + 15)
    {
        for (i = 0; i < control->n_touches; i++)
        {
            if (GV_DiffDirAbs(control->rot.vy, GV_VecDir2(&control->vecs[i])) < 512)
            {
                work->field_934 = base + 15;
                break;
            }
        }
    }

    if (time > base + 61)
    {
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CA3B4(LiquidWork *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 32, 4);
        s18a_liq_act_800C80B8(work, 0);
    }

    if (!s18a_liq_act_800C7684(work) && work->body.is_end)
    {
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
}

void s18a_liq_act_800CA440(LiquidWork *work, int time)
{
    int      speed;
    int      frame;
    CONTROL *control;

    speed = 0;
    control = &work->control;

    if (time == 0)
    {
        SetAction(work, 15, 0);
        control->turn.vy = work->field_9AC;
    }

    if (time == 7)
    {
        s18a_liq_act_800C7A68(work, 1);
        GM_SeSet(&control->mov, 56);
    }

    if (time == 12)
    {
        SetAction(work, 14, 0);
        control->turn.vy = work->field_9AC;
    }

    if (time == 17)
    {
        s18a_liq_act_800C7A68(work, 0);
        GM_SeSet(&control->mov, 56);
    }

    if (time == 21)
    {
        SetAction(work, 16, 4);
        control->turn.vy = work->field_9AC;
    }

    if (time == 25)
    {
        s18a_liq_act_800C7A68(work, 2);
        GM_SeSet(&control->mov, 57);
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
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        control->step.vx = (speed * rsin(work->field_9AC)) / 4096;
        control->step.vz = (speed * rcos(work->field_9AC)) / 4096;
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CA6E0(LiquidWork *work, int time)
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
        control->turn.vy = work->field_9AC;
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
        control->rot.vy = work->field_9AC;
        control->turn.vy = work->field_9AC;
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
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        if (work->field_93C != 10)
        {
            control->step.vx = (speed * rsin(control->rot.vy)) / 4096;
            control->step.vz = (speed * rcos(control->rot.vy)) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CA9FC(LiquidWork *work, int time)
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
        control->rot.vy = control->turn.vy = work->field_9AC;
    }

    if (time == 28)
    {
        SetAction(work, 15, 0);
        control->turn.vy = work->field_9AC;
    }

    if (time == 46)
    {
        SetAction(work, base, 0);
        control->turn.vy = work->field_9AC;
    }

    if (time == 57)
    {
        SetAction(work, 16, 4);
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
        work->field_934 = 70;
    }

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (time == 75)
    {
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        if (time < 28)
        {
            control->step.vx += (speed * rsin(work->field_9AC)) / 4096;
            control->step.vz += (speed * rcos(work->field_9AC)) / 4096;

            dir = work->field_9AC - 1024;
            speed = 48;
            dir &= 0xFFF;
            control->step.vx += (rsin(dir) * speed) / 4096;
            control->step.vz += (rcos(dir) * speed) / 4096;
        }
        else
        {
            control->step.vx = (speed * rsin(work->field_9AC)) / 4096;
            control->step.vz = (speed * rcos(work->field_9AC)) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CAD88(LiquidWork *work, int time)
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
        control->rot.vy = control->turn.vy = work->field_9AC;
    }

    if (time == 28)
    {
        SetAction(work, 15, 0);
        control->turn.vy = work->field_9AC;
    }

    if (time == 46)
    {
        SetAction(work, base, 0);
        control->turn.vy = work->field_9AC;
    }

    if (time == 57)
    {
        SetAction(work, 16, 4);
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
        work->field_934 = 70;
    }

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7A18(work))
    {
        return;
    }

    if (time == 75)
    {
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        if (time < 28)
        {
            control->step.vx += (speed * rsin(work->field_9AC)) / 4096;
            control->step.vz += (speed * rcos(work->field_9AC)) / 4096;

            dir = work->field_9AC + 1024;
            speed = 48;
            dir &= 0xFFF;
            control->step.vx += (rsin(dir) * speed) / 4096;
            control->step.vz += (rcos(dir) * speed) / 4096;
        }
        else
        {
            control->step.vx = (speed * rsin(work->field_9AC)) / 4096;
            control->step.vz = (speed * rcos(work->field_9AC)) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CB114(LiquidWork *work, int time)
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

    control->rot.vy = control->turn.vy = work->field_9AC;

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
            control->step.vx += (rsin(work->field_9AC) * speed) / 4096;
            control->step.vz += (rcos(work->field_9AC) * speed) / 4096;

            if (work->field_93C == 12)
            {
                dir = work->field_9AC - 1024;
            }
            else
            {
                dir = work->field_9AC + 1024;
            }
            dir &= 0xFFF;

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

void s18a_liq_act_800CB310(LiquidWork *work, int time)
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
        GM_SeSetMode(&control->mov, 135, 1);
        s18a_liq_act_800CC488(work, 6);
    }

    if (s18a_liq_act_800C7684(work) || s18a_liq_act_800C7584(work))
    {
        return;
    }

    if (time >= 11)
    {
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
        work->field_948 = 30;
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CB418(LiquidWork *work, int time)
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
        GM_SeSetMode(&control->mov, 134, 1);
        s18a_liq_act_800CC488(work, 6);
    }

    if (time >= 11)
    {
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
        work->field_948 = 30;
    }
    else
    {
        if (time < 3)
        {
            speed = -256;
            control->step.vx = (rsin(work->field_9AC) * speed) / 4096;
            control->step.vz = (rcos(work->field_9AC) * speed) / 4096;
        }
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CB56C(LiquidWork *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        SetAction(work, 31, 1);
        GM_SeSet(&control->mov, 57);
    }

    work->field_90C = -1000;

    if (!s18a_liq_act_800C7684(work) && work->field_950 != 9)
    {
        work->field_940 = 1;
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

void s18a_liq_act_800CB640(LiquidWork *work, int time)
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
        GM_SeSetMode(&control->mov, 134, 1);
        control->rot.vy = control->turn.vy = work->field_9AC;
    }

    work->field_944 = 1;
    work->target2->class = TARGET_AVAIL;

    if (time == 10)
    {
        GM_SeSet(&work->control.mov, 177);
    }

    if (work->body.is_end)
    {
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800CB780);
    }
    else
    {
        control->step.vx /= 2;
        control->step.vz /= 2;
    }
}

void s18a_liq_act_800CB780(LiquidWork *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 22, 4);
        if (work->life > 30)
        {
            work->field_934 = 30;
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
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800CB8AC);
    }
}

void s18a_liq_act_800CB8AC(LiquidWork *work, int time)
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
        GM_SeSetMode(&control->mov, 161, 0);
    }

    if (time == 43)
    {
        GM_SeSetMode(&control->mov, 160, 0);
    }

    if (work->body.is_end)
    {
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else if (time < 32)
    {
        work->field_944 = 1;
    }
}

void s18a_liq_act_800CB9D0(LiquidWork *work, int time)
{
    CONTROL *control = &work->control;
    int      dir;

    if (time == 0)
    {
        SetAction(work, 24, 4);
        GM_SeSetMode(&control->mov, 134, 1);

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
        GM_SeSetMode(&work->control.mov, 135, 1);
    }

    if (time == 59)
    {
        dir = (control->rot.vy + 0x800) & 0xFFF;
        control->rot.vy = dir;
        control->turn.vy = dir;
        SetAction(work, 3, 0);
    }

    if (time >= 61)
    {
        work->field_940 = 1;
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
const int s18a_dword_800E302C = 0x800CC5B0;
const int s18a_dword_800E3030 = 0x800CC650;
const int s18a_dword_800E3034 = 0x800CC5C8;
const int s18a_dword_800E3038 = 0x800CC5DC;
const int s18a_dword_800E303C = 0x800CC61C;
const int s18a_dword_800E3040 = 0x800CC5FC;
const char s18a_aXdydzd_800E3044[] = ",x:%d y:%d z:%d \n";
const char s18a_dword_800E3058[] = {0x0, 0x0, 0x0, 0x0};
const int s18a_dword_800E305C = 0x800CCA4C;
const int s18a_dword_800E3060 = 0x800CCA58;
const int s18a_dword_800E3064 = 0x800CCA64;
const int s18a_dword_800E3068 = 0x800CCA6C;
const int s18a_dword_800E306C = 0x800CCA7C;
const char s18a_dword_800E3070[] = {0x0, 0x0, 0x0, 0x0};
const int s18a_dword_800E3074 = 0x800CCAB4;
const int s18a_dword_800E3078 = 0x800CCAC4;
const int s18a_dword_800E307C = 0x800CCAD4;
const int s18a_dword_800E3080 = 0x800CCACC;
const int s18a_dword_800E3084 = 0x800CCAD4;
const char s18a_dword_800E3088[] = {0x0, 0x0, 0x0, 0x0};
const int s18a_dword_800E308C = 0x800CCB0C;
const int s18a_dword_800E3090 = 0x800CCB14;
const int s18a_dword_800E3094 = 0x800CCB2C;
const int s18a_dword_800E3098 = 0x800CCB24;
const int s18a_dword_800E309C = 0x800CCB2C;
const char s18a_dword_800E30A0[] = {0x0, 0x0, 0x0, 0x0};
const int s18a_dword_800E30A4 = 0x800CCB84;
const int s18a_dword_800E30A8 = 0x800CCB64;
const int s18a_dword_800E30AC = 0x800CCB6C;
const int s18a_dword_800E30B0 = 0x800CCB7C;
const int s18a_dword_800E30B4 = 0x800CCB84;
const char s18a_dword_800E30B8[] = {0x0, 0x0, 0x0, 0x0};
const int s18a_dword_800E30BC = 0x800CCBDC;
const int s18a_dword_800E30C0 = 0x800CCBD4;
const int s18a_dword_800E30C4 = 0x800CCBBC;
const int s18a_dword_800E30C8 = 0x800CCBC4;
const int s18a_dword_800E30CC = 0x800CCBDC;
const char s18a_dword_800E30D0[] = {0x0, 0x0, 0x0, 0x0};
const int s18a_dword_800E30D4 = 0x800CCC68;
const int s18a_dword_800E30D8 = 0x800CCC7C;
const int s18a_dword_800E30DC = 0x800CCC90;
const int s18a_dword_800E30E0 = 0x800CCCA4;
const int s18a_dword_800E30E4 = 0x800CCCB8;
const char s18a_aVoxchouhatud_800E30E8[] = " vox chouhatu =%d \n";
const char s18a_aVoxsaiskud_800E30FC[] = " vox saisku  =%d \n";
const char s18a_aAcountd_800E3110[] = " a_count = %d \n";
const char s18a_aAread_800E3120[] = " area = %d\n";
const char s18a_aGotekken1_800E312C[] = "go tekken 1";
const char s18a_aPhase2lifed_800E3138[] = "phase2 life = %d \n";
const int s18a_dword_800E314C = 0x800CFE14;
const int s18a_dword_800E3150 = 0x800CFE24;
const int s18a_dword_800E3154 = 0x800CFE34;
const int s18a_dword_800E3158 = 0x800CFE44;
const int s18a_dword_800E315C = 0x800CFE54;
const int s18a_dword_800E3160 = 0x800CFE64;
const int s18a_dword_800E3164 = 0x800CFE74;
const int s18a_dword_800E3168 = 0x800CFE8C;
const int s18a_dword_800E316C = 0x800CFE8C;
const int s18a_dword_800E3170 = 0x800CFE8C;
const int s18a_dword_800E3174 = 0x800CFE8C;
const int s18a_dword_800E3178 = 0x800CFE8C;
const int s18a_dword_800E317C = 0x800CFE8C;
const int s18a_dword_800E3180 = 0x800CFE8C;
const int s18a_dword_800E3184 = 0x800CFE8C;
const int s18a_dword_800E3188 = 0x800CFE8C;
const int s18a_dword_800E318C = 0x800CFE8C;
const int s18a_dword_800E3190 = 0x800CFE8C;
const int s18a_dword_800E3194 = 0x800CFE84;

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CBB50.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CBF38.s")

void s18a_liq_act_800CC0F0(LiquidWork *work, int time)
{
    if (time == 0)
    {
        SetAction(work, 25, 4);
        work->control.turn = GM_PlayerControl->rot;
        s18a_liq_act_800C80B8(work, 1);
        GM_SeSetMode(&work->control.mov, 135, 1);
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
        work->field_940 = 1;
        SetModeNoAdjust(work, s18a_liq_act_800C82A4);
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }
}

void s18a_liq_act_800CC1F0(LiquidWork *work)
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

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC278.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC2A0.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC488.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC4F0.s")

void s18a_liq_act_800CC56C(void)
{
}

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC574.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC660.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC6A8.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC6DC.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC73C.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC76C.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC7BC.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC800.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC830.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC8B0.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC8F0.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC96C.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC9E4.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CCA20.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CCA88.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CCAE0.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CCB38.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CCB90.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CCBE8.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CCC0C.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CCCE0.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CCD5C.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CCDA8.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CCDEC.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CCE24.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CCF48.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CD2D8.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CD4AC.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CD504.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CD544.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CD59C.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CD62C.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CD6D0.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CD758.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CD7F4.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CD8B4.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CD98C.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CDA40.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CDAF8.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CDBB8.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CDC40.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CDCD4.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CDD28.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CDD68.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CDDE0.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CDEFC.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CDFCC.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CE0F8.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CE170.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CE314.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CE3F8.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CE4CC.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CE530.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CE584.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CE634.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CE674.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CE6B4.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CE710.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CE770.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CE858.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CE93C.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CE97C.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CEA0C.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CEAEC.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CEB78.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CEBC4.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CED40.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CED80.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CEDCC.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CEE0C.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CEE58.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CEEBC.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CEF30.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CEF70.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CEFE4.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF090.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF0EC.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF138.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF184.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF1CC.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF214.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF338.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF3B0.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF470.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF4BC.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF508.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF554.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF5DC.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF628.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF684.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF6E0.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF72C.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF778.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF7E4.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF838.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF884.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF8F0.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF94C.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF998.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CF9E4.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CFA50.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CFA90.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CFAEC.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CFB48.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CFB94.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CFBE0.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CFC24.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CFC70.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CFCB4.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CFD54.s")

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CFDDC.s")

void s18a_liq_act_800CFE9C(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 1:
        s18a_liq_act_800CDAF8(work);
        break;
    case 2:
        s18a_liq_act_800CDBB8(work);
        break;
    case 3:
        s18a_liq_act_800CDC40(work);
        break;
    }
}

void s18a_liq_act_800CFF18(LiquidWork *work)
{
    if (work->field_964 == 3)
    {
        s18a_liq_act_800CDCD4(work);
    }
}

void s18a_liq_act_800CFF48(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 2:
        s18a_liq_act_800CDD28(work);
        break;
    case 3:
        s18a_liq_act_800CDD68(work);
        break;
    }

    if (s18a_liq_act_800CD4AC(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

void s18a_liq_act_800CFFB8(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 3:
        s18a_liq_act_800CDDE0(work);
        break;
    case 7:
        s18a_liq_act_800CDEFC(work);
        break;
    }

    if (s18a_liq_act_800CD504(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

void s18a_liq_act_800D0028(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 3:
        s18a_liq_act_800CDFCC(work);
        break;
    case 2:
        s18a_liq_act_800CE0F8(work);
        break;
    case 16:
        s18a_liq_act_800CE530(work);
        break;
    }

    if (s18a_liq_act_800CD544(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

void s18a_liq_act_800D00C4(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 30:
        s18a_liq_act_800CE634(work);
        break;
    case 31:
        s18a_liq_act_800CE6B4(work);
        break;
    }
}

void s18a_liq_act_800D0114(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 30:
        s18a_liq_act_800CE674(work);
        break;
    case 31:
        s18a_liq_act_800CE6B4(work);
        break;
    }
}

void s18a_liq_act_800D0164(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 30:
        s18a_liq_act_800CE674(work);
        break;
    case 31:
        s18a_liq_act_800CE6B4(work);
        break;
    }
}

void s18a_liq_act_800D01B4(LiquidWork *work)
{
    if (work->field_964 == 13)
    {
        s18a_liq_act_800CE710(work);
    }
}

void s18a_liq_act_800D01E4(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 14:
        s18a_liq_act_800CE770(work);
        break;
    case 15:
        s18a_liq_act_800CFCB4(work);
        break;
    }

    if (s18a_liq_act_800CD4AC(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

void s18a_liq_act_800D0254(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 14:
        s18a_liq_act_800CE858(work);
        break;
    case 17:
        s18a_liq_act_800CE93C(work);
        break;
    }

    if (work->field_9B8 == 3 || work->field_9B8 == 36)
    {
        work->field_960 = 4;
        work->field_964 = 29;
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

void s18a_liq_act_800D02DC(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 14:
        s18a_liq_act_800CEA0C(work);
        break;
    case 17:
        s18a_liq_act_800CE97C(work);
        break;
    }

    if (s18a_liq_act_800CD544(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

void s18a_liq_act_800D034C(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 10:
        s18a_liq_act_800CEB78(work);
        break;
    case 8:
        s18a_liq_act_800CEE58(work);
        break;
    case 9:
        s18a_liq_act_800CF090(work);
        break;
    }
}

void s18a_liq_act_800D03C0(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 10:
        s18a_liq_act_800CEB78(work);
        break;
    case 8:
        s18a_liq_act_800CEEBC(work);
        break;
    case 9:
        s18a_liq_act_800CF0EC(work);
        break;
    }
}

void s18a_liq_act_800D0434(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 12:
        s18a_liq_act_800CEBC4(work);
        break;
    case 10:
        s18a_liq_act_800CED40(work);
        break;
    case 11:
        s18a_liq_act_800CEDCC(work);
        break;
    case 8:
        s18a_liq_act_800CEF30(work);
        break;
    case 9:
        s18a_liq_act_800CF138(work);
        break;
    }

    if (s18a_liq_act_800CD4AC(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

void s18a_liq_act_800D04E8(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 33:
        s18a_liq_act_800CEAEC(work);
        break;
    case 9:
        s18a_liq_act_800CF184(work);
        break;
    case 8:
        s18a_liq_act_800CEF70(work);
        break;
    case 10:
        s18a_liq_act_800CED80(work);
        break;
    case 11:
        s18a_liq_act_800CEE0C(work);
        break;
    }

    if (s18a_liq_act_800CD504(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

void s18a_liq_act_800D059C(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 8:
        s18a_liq_act_800CEFE4(work);
        break;
    case 9:
        s18a_liq_act_800CF1CC(work);
        break;
    }

    if (s18a_liq_act_800CD544(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

void s18a_liq_act_800D060C(LiquidWork *work)
{
    if (work->field_964 == 29)
    {
        s18a_liq_act_800CF214(work);
    }
}

void s18a_liq_act_800D063C(LiquidWork *work)
{
    if (work->field_964 == 29)
    {
        s18a_liq_act_800CF338(work);
    }
}

void s18a_liq_act_800D066C(LiquidWork *work)
{
    if (work->field_964 == 29)
    {
        s18a_liq_act_800CF3B0(work);
    }
}

void s18a_liq_act_800D069C(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 19:
        s18a_liq_act_800CF470(work);
        break;
    case 20:
        s18a_liq_act_800CF4BC(work);
        break;
    }
}

void s18a_liq_act_800D06EC(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 18:
        s18a_liq_act_800CE170(work);
        break;
    case 16:
        s18a_liq_act_800CE4CC(work);
        break;
    case 21:
        s18a_liq_act_800CF72C(work);
        break;
    case 23:
        s18a_liq_act_800CF628(work);
        break;
    case 24:
        s18a_liq_act_800CFA90(work);
        break;
    case 25:
        s18a_liq_act_800CF778(work);
        break;
    case 26:
        s18a_liq_act_800CF884(work);
        break;
    case 28:
        s18a_liq_act_800CF9E4(work);
        break;
    case 27:
        s18a_liq_act_800CFB94(work);
        break;
    case 20:
        s18a_liq_act_800CF5DC(work);
        break;
    }

    if (s18a_liq_act_800CD4AC(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

void s18a_liq_act_800D07F0(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 18:
        s18a_liq_act_800CE314(work);
        break;
    case 16:
        s18a_liq_act_800CE4CC(work);
        break;
    case 25:
        s18a_liq_act_800CF7E4(work);
        break;
    case 26:
        s18a_liq_act_800CF8F0(work);
        break;
    case 23:
        s18a_liq_act_800CF684(work);
        break;
    case 24:
        s18a_liq_act_800CFAEC(work);
        break;
    case 28:
        s18a_liq_act_800CF998(work);
        break;
    case 27:
        s18a_liq_act_800CFBE0(work);
        break;
    case 20:
        s18a_liq_act_800CF508(work);
        break;
    case 29:
        s18a_liq_act_800CFD54(work);
        break;
    }

    if (s18a_liq_act_800CD504(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

void s18a_liq_act_800D08F4(LiquidWork *work)
{
    switch (work->field_964)
    {
    case 18:
        s18a_liq_act_800CE3F8(work);
        break;
    case 21:
        s18a_liq_act_800CFA50(work);
        break;
    case 22:
        s18a_liq_act_800CE584(work);
        break;
    case 25:
        s18a_liq_act_800CF838(work);
        break;
    case 26:
        s18a_liq_act_800CF94C(work);
        break;
    case 23:
        s18a_liq_act_800CF6E0(work);
        break;
    case 24:
        s18a_liq_act_800CFB48(work);
        break;
    case 27:
        s18a_liq_act_800CFC24(work);
        break;
    case 32:
        s18a_liq_act_800CFC70(work);
        break;
    case 20:
        s18a_liq_act_800CF554(work);
        break;
    }

    if (s18a_liq_act_800CD544(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

void s18a_liq_act_800D09F8(LiquidWork *work)
{
    switch (work->field_960)
    {
    case 0:
        s18a_liq_act_800CFDDC(work);
        break;
    case 1:
        s18a_liq_act_800CFE9C(work);
        break;
    case 2:
        s18a_liq_act_800D034C(work);
        break;
    case 3:
        s18a_liq_act_800D01B4(work);
        break;
    }
}

void s18a_liq_act_800D0A8C(LiquidWork *work)
{
    switch (work->field_960)
    {
    case 0:
        s18a_liq_act_800CFDDC(work);
        break;
    case 1:
        s18a_liq_act_800CFF18(work);
        break;
    case 2:
        s18a_liq_act_800D03C0(work);
        break;
    case 3:
        s18a_liq_act_800D01B4(work);
        break;
    case 5:
        s18a_liq_act_800D069C(work);
        break;
    }
}

void s18a_liq_act_800D0B1C(LiquidWork *work)
{
    switch (work->field_960)
    {
    case 1:
        s18a_liq_act_800CFF48(work);
        break;
    case 3:
        s18a_liq_act_800D01E4(work);
        break;
    case 2:
        s18a_liq_act_800D0434(work);
        break;
    case 5:
        s18a_liq_act_800D06EC(work);
        break;
    case 4:
        s18a_liq_act_800D060C(work);
        break;
    case 6:
        s18a_liq_act_800D00C4(work);
        break;
    }

    s18a_liq_act_800CCF48(work);
}

void s18a_liq_act_800D0BD0(LiquidWork *work)
{
    switch (work->field_960)
    {
    case 1:
        s18a_liq_act_800CFFB8(work);
        break;
    case 2:
        s18a_liq_act_800D04E8(work);
        break;
    case 3:
        s18a_liq_act_800D0254(work);
        break;
    case 5:
        s18a_liq_act_800D07F0(work);
        break;
    case 4:
        s18a_liq_act_800D063C(work);
        break;
    case 6:
        s18a_liq_act_800D0114(work);
        break;
    }
}

void s18a_liq_act_800D0C74(LiquidWork *work)
{
    switch (work->field_960)
    {
    case 1:
        s18a_liq_act_800D0028(work);
        break;
    case 2:
        s18a_liq_act_800D059C(work);
        break;
    case 3:
        s18a_liq_act_800D02DC(work);
        break;
    case 5:
        s18a_liq_act_800D08F4(work);
        break;
    case 4:
        s18a_liq_act_800D066C(work);
        break;
    case 6:
        s18a_liq_act_800D0164(work);
        break;
    }

    s18a_liq_act_800CD2D8(work);
}

void s18a_liq_act_800D0D28(LiquidWork *work)
{
    work->field_954 = -1;
    work->field_950 = -1;

    if (work->field_9A8 != 0)
    {
        if ((unsigned int)(work->field_964 - 30) >= 2)
        {
            work->field_968 = 0;
        }

        work->field_960 = 6;
        if (work->life >= 3)
        {
            work->field_964 = 30;
        }
        else
        {
            work->field_964 = 31;
        }
        work->field_97C = 0;
    }

    if (!(GM_GameStatus & STATE_STUN))
    {
        switch (work->field_95C)
        {
        case 0:
            s18a_liq_act_800D09F8(work);
            break;
        case 1:
            s18a_liq_act_800D0A8C(work);
            break;
        case 2:
            s18a_liq_act_800D0B1C(work);
            break;
        case 3:
            s18a_liq_act_800D0BD0(work);
            break;
        case 4:
            s18a_liq_act_800D0C74(work);
            break;
        }
    }

    work->field_97C++;
}
