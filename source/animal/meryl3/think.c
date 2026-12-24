#include "meryl3.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

static SVECTOR aimpos = {4000, 0, 500};
static SVECTOR aimpos2 = {5000, 0, 500};

/*---------------------------------------------------------------------------*/

extern int ZAKO_GameFlag;

/*---------------------------------------------------------------------------*/

static int GetDir(SVECTOR *from, SVECTOR *to)
{
    SVECTOR vec;

    GV_SubVec3(to, from, &vec);
    vec.vy = 0;

    return GV_VecDir2(&vec);
}

static int LockOn(Work *work, int shake)
{
    CONTROL *control;
    int      dir;

    control = &work->control;
    dir = GetDir(&control->mov, &aimpos);

    GM_GetHomingTarget2(&work->body.objs->objs[6].world, dir, &work->trg_yaw,
                        &work->trg_pitch, control->map->index, 6000, 4096);

    if (work->trg_yaw < 0)
    {
        work->trg_yaw = dir + GV_RandS(shake);
        return 0;
    }
    else
    {
        work->trg_yaw += GV_RandS(shake);
        return 1;
    }
}

static void Think3_Phase0(Work *work)
{
    work->pad.press |= PAD_L1;
    work->trg_yaw = work->player_dir;

    if (ZAKO_GameFlag == 0 || ZAKO_GameFlag == 4)
    {
        work->think3 = 1;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void Think3_Phase1(Work *work)
{
    if (ZAKO_GameFlag == 2)
    {
        work->think3 = 0;
        work->count3 = 0;
    }
    else if (ZAKO_GameFlag == 6)
    {
        LockOn(work, 2);
        work->shot_t = 90;
        work->think3 = 4;
        work->count3 = 0;
    }
    else
    {
        if (work->m_count < 300)
        {
            if (LockOn(work, 256))
            {
                work->pad.press |= PAD_L2;
            }
            else
            {
                work->pad.press |= PAD_L1;
            }
        }

        work->count3++;
    }
}

#define SP_READYGUN 1
#define SP_SHOOT    2

#define TH3_READYGUN2 2
#define TH3_SHOOT     3
#define TH3_RELOAD    5

#define SETTHINK3( think ) work->think3 = think

static void Think3_Phase2(Work *work)
{
    if (ZAKO_GameFlag == 14)
    {
        work->think3 = 6;
        work->count3 = 0;
        return;
    }

    if (LockOn(work, 8))
    {
        work->pad.press |= SP_READYGUN;

        if ( !(work->m_count % 64) )
        {
            work->shot_t = GV_RandU(8) + 14;
            SETTHINK3( TH3_SHOOT );
            work->count3 = 0;
            return;
        }
    }
    else
    {
        work->pad.press |= SP_READYGUN;
    }

    work->count3++;
}

static void Think3_Shoot(Work *work)
{
    work->pad.press |= SP_READYGUN;

    if ( work->count3 > work->shot_t )
    {
        SETTHINK3( TH3_READYGUN2 );
        work->count3 = 0;
        return;
    }

    if ( !(work->count3 % 3) )
    {
        work->pad.press |= SP_SHOOT;
    }

    work->count3++;
}

static void Think3_FirstShoot(Work *work)
{
	work->pad.press |= SP_READYGUN;

	if ( work->count3 > work->shot_t ) {
		SETTHINK3( TH3_RELOAD ) ;
		work->count3 = 0 ;
		return ;
	}

    if ((work->count3 % 10) == 0 && LockOn(work, 8))
    {
        GV_DiffDirAbs(work->trg_yaw, work->player_dir);
    }

    if ( !(work->count3 % 3) )
    {
        work->pad.press |= SP_SHOOT;
    }

    work->count3++;
}

static void Think3_Phase5(Work *work)
{
    if (work->count3 < 4)
    {
        work->pad.press |= PAD_R1;
    }

    if (ZAKO_GameFlag == 8)
    {
        work->think3 = 2;
    }

    work->count3++;
}

static void Think3_Phase6(Work *work)
{
    SVECTOR dir;

    GV_SubVec3(&aimpos2, &work->control.mov, &dir);
    dir.vy = 0;

    work->pad.dir = GV_VecDir2(&dir);
    if (GV_VecLen3(&dir) < 500)
    {
        work->think3 = 7;
        work->count3 = 0;
        return;
    }

    work->count3++;
}

static void Think2_Phase0(Work *work)
{
    switch (work->think3)
    {
    case 0:
        Think3_Phase0(work);
        break;
    case 1:
        Think3_Phase1(work);
        break;
    case 2:
        Think3_Phase2(work);
        break;
    case 3:
        Think3_Shoot(work);
        break;
    case 4:
        Think3_FirstShoot(work);
        break;
    case 5:
        Think3_Phase5(work);
        break;
    case 6:
        Think3_Phase6(work);
        break;
    case 7:
        break;
    }
}

static void Think1_Phase0(Work *work)
{
    switch (work->think2)
    {
    case 0:
        Think2_Phase0(work);
        break;
    }
}

/*---------------------------------------------------------------------------*/

void Meryl3Think(Work *work)
{
    work->pad.dir = -1;
    work->pad.press = 0;

    switch (work->think1)
    {
    case 0:
        Think1_Phase0(work);
        break;
    }

    work->count1++;
}
