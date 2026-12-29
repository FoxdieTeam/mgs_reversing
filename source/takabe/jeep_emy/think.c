#include "jeep_emy.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

void s19b_jbullet_800C63DC(Work *work)
{
    if (work->sn_dis < 6000)
    {
        work->think3 = 1;
    }
    else
    {
        work->dir = work->control.rot.vy;
    }
}

void s19b_jbullet_800C6404(Work *work)
{
    work->press = 256;
    work->think3 = 2;
    work->think2 = 1;
    work->dir = work->sn_dir;
}

void s19b_jbullet_800C6428(Work *work)
{
    work->think3 = 3;
    work->count3 = GV_RandU(32);
}

void s19b_jbullet_800C645C(Work *work)
{
    work->press |= 1;

    if (work->count3 > 15)
    {
        work->think3 = 3;
        work->count3 = 0;
    }
    else
    {
        work->dir = work->sn_dir;
        work->count3++;
    }
}

void s19b_jbullet_800C649C(Work *work)
{
    if ((work->count3 > 30) && (GV_RandU(8) == 0))
    {
        work->count3 = 0;
    }

    if (work->count3 == 6)
    {
        work->press |= 2;
    }

    work->press |= 1;
    work->dir = work->sn_dir;
    work->count3++;
}

void s19b_jbullet_800C6524(Work *work)
{
    switch (work->think3)
    {
    case 0:
        s19b_jbullet_800C63DC(work);
        break;
    case 1:
        s19b_jbullet_800C6404(work);
        break;
    }

    if (Takabe_JeepSystem.field_7C != 0)
    {
        work->think2 = 1;
        work->think3 = 2;
    }

    work->count3 = GV_RandU(32);
}

void s19b_jbullet_800C65A8(Work *work)
{
    SVECTOR diff;
    int     dir;

    switch (work->think3)
    {
    case 0:
        s19b_jbullet_800C6428(work);
        break;
    case 2:
        s19b_jbullet_800C645C(work);
        break;
    case 3:
        s19b_jbullet_800C649C(work);
        break;
    }

    GV_SubVec3(&work->next, &work->control.mov, &diff);
    diff.vy = 0;
    dir = GV_VecDir2(&diff);
    if (GV_VecLen3(&diff) > 250)
    {
        work->press = 4;
        work->dir = dir;
    }
}

void s19b_jbullet_800C666C(Work *work)
{
    switch (work->think2)
    {
    case 0:
        s19b_jbullet_800C6524(work);
        break;
    case 1:
        s19b_jbullet_800C65A8(work);
        break;
    }
}

/*---------------------------------------------------------------------------*/

void JeepEnemyThink( Work *work )
{
    work->dir = -1;
    work->press = 0;

    if ( work->think1 == 0 )
    {
        s19b_jbullet_800C666C( work );
    }

    work->count1++;
    work->press |= GV_PadData[ 1 ].press;

    if ( GV_PadData[ 1 ].dir >= 0 )
    {
        work->dir = GV_PadData[ 1 ].dir;
    }
}
