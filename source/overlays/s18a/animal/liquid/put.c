#include "liquid.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "anime/animconv/anime.h"
#include "okajima/blood.h"

/*---------------------------------------------------------------------------*/

void s18a_liq_act_800CC4F0(LiquidWork *work);
void s18a_liq_act_800CC56C(LiquidWork *work);
void s18a_liq_act_800CC574(LiquidWork *work);
int s18a_liq_act_800CC6A8(LiquidWork *work, PUTCHAR putchar);

SVECTOR s18a_dword_800C3378 = {0, 0, 100};
SVECTOR s18a_dword_800C3380 = {-1024, 0, 0};
PUTCHAR s18a_dword_800C3388[3] = {
    s18a_liq_act_800CC4F0,
    s18a_liq_act_800CC56C,
    s18a_liq_act_800CC574,
};
SVECTOR s18a_dword_800C3394 = {5, -500, 80};

/*---------------------------------------------------------------------------*/

void s18a_liq_act_800CC488(LiquidWork *work, int unit)
{
    MATRIX world;

    DG_SetPos(&work->body.objs->objs[unit].world);
    DG_MovePos(&s18a_dword_800C3378);
    DG_RotatePos(&s18a_dword_800C3380);
    ReadRotMatrix(&world);
    NewBlood(&world, 0);
}

void s18a_liq_act_800CC4F0(LiquidWork *work)
{
    MATRIX  local;
    MATRIX *world;

    world = &work->body.objs->objs[4].world;
    DG_SetPos(world);
    DG_MovePos(&s18a_dword_800C3394);
    ReadRotMatrix(&local);
    GM_SeSet(&work->control.mov, SE_SHOT_M02);
    AN_SocomFlash(world, &local, 0);
    s18a_liq_act_800CC6A8(work, s18a_liq_act_800CC4F0);
}

void s18a_liq_act_800CC56C(LiquidWork *work)
{
}

void s18a_liq_act_800CC574(LiquidWork *work)
{
    int frame;

    frame = work->m_ctrl.info1.frame;

    switch (work->field_93C)
    {
    case 8:
        if (frame == 16)
        {
            GM_SeSetMode(&work->control.mov, 161, GM_SEMODE_NORMAL);
        }
        else if (frame == 8)
        {
            GM_SeSetMode(&work->control.mov, 160, GM_SEMODE_NORMAL);
        }
        break;
    case 10:
        if (frame == 4)
        {
            GM_SeSetMode(&work->control.mov, 161, GM_SEMODE_NORMAL);
        }
        break;
    case 11:
        if (frame == 8 || frame == 13)
        {
            GM_SeSetMode(&work->control.mov, 161, GM_SEMODE_NORMAL);
        }
        else if (frame == 15)
        {
            GM_SeSetMode(&work->control.mov, 160, GM_SEMODE_NORMAL);
        }
        break;
    case 13:
        if (frame == 6 || frame == 14)
        {
            GM_SeSetMode(&work->control.mov, 161, GM_SEMODE_NORMAL);
        }
        else if (frame == 15)
        {
            GM_SeSetMode(&work->control.mov, 160, GM_SEMODE_NORMAL);
        }
        break;
    case 12:
        if (frame == 6 || frame == 14)
        {
            GM_SeSetMode(&work->control.mov, 161, GM_SEMODE_NORMAL);
        }
        else if (frame == 15)
        {
            GM_SeSetMode(&work->control.mov, 160, GM_SEMODE_NORMAL);
        }
        break;
    }
}

int s18a_liq_act_800CC660(LiquidWork *work, int index)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->field_9C0[i] == NULL)
        {
            work->field_9C0[i] = s18a_dword_800C3388[index];
            return 1;
        }
    }

    return 0;
}

int s18a_liq_act_800CC6A8(LiquidWork *work, PUTCHAR putchar)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->field_9C0[i] == putchar)
        {
            work->field_9C0[i] = NULL;
            return 1;
        }
    }

    return 0;
}

void s18a_liq_act_800CC6DC(LiquidWork *work)
{
    int     i;
    PUTCHAR f;

    for (i = 0; i < 8; i++)
    {
        f = work->field_9C0[i];
        if (f != NULL)
        {
            f(work);
        }
    }
}
