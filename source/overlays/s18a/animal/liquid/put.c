#include "liquid.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "anime/animconv/anime.h"   // for AN_SocomFlash
#include "okajima/blood.h"          // for NewBlood

/*---------------------------------------------------------------------------*/

static void GunShoot(Work *work);
static void PutDummy(Work *work);
static void PutFootNoise(Work *work);
static int UnsetPutChar(Work *work, PUTCHAR putchar);

static SVECTOR BloodPos = {0, 0, 100};
static SVECTOR BloodRot = {-1024, 0, 0};
static PUTCHAR PutChars[3] = {
    GunShoot,
    PutDummy,
    PutFootNoise,
};
static SVECTOR GunShootPos = {5, -500, 80};

/*---------------------------------------------------------------------------*/

void LIQUID_PutBlood(Work *work, int unit)
{
    MATRIX world;

    DG_SetPos(&work->body.objs->objs[unit].world);
    DG_MovePos(&BloodPos);
    DG_RotatePos(&BloodRot);
    ReadRotMatrix(&world);
    NewBlood(&world, 0);
}

static void GunShoot(Work *work)
{
    MATRIX  local;
    MATRIX *world;

    world = &work->body.objs->objs[4].world;
    DG_SetPos(world);
    DG_MovePos(&GunShootPos);
    ReadRotMatrix(&local);
    GM_SeSet(&work->control.mov, SE_SHOT_M02);
    AN_SocomFlash(world, &local, 0);
    UnsetPutChar(work, GunShoot);
}

static void PutDummy(Work *work)
{
}

static void PutFootNoise(Work *work)
{
    int frame;

    frame = work->m_ctrl.info1.frame;

    switch (work->motion)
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

int LIQUID_SetPutChar(Work *work, int index)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->putchars[i] == NULL)
        {
            work->putchars[i] = PutChars[index];
            return 1;
        }
    }

    return 0;
}

static int UnsetPutChar(Work *work, PUTCHAR putchar)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->putchars[i] == putchar)
        {
            work->putchars[i] = NULL;
            return 1;
        }
    }

    return 0;
}

void LIQUID_ExecPutChars(Work *work)
{
    int     i;
    PUTCHAR f;

    for (i = 0; i < 8; i++)
    {
        f = work->putchars[i];
        if (f != NULL)
        {
            f(work);
        }
    }
}
