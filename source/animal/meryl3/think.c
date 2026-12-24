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

static int Homing(Work *work, int shake)
{
    CONTROL *control;
    int      dir;

    control = &work->control;
    dir = GetDir(&control->mov, &aimpos);

    GM_GetHomingTarget2(&work->body.objs->objs[6].world, dir, &work->trg_dir,
                        &work->trg_pitch, control->map->index, 6000, 4096);

    if (work->trg_dir < 0)
    {
        work->trg_dir = dir + GV_RandS(shake);
        return 0;
    }
    else
    {
        work->trg_dir += GV_RandS(shake);
        return 1;
    }
}

static void Think3_Run(Work *work)
{
    work->pad.press |= SP_RUN;
    work->trg_dir = work->sn_dir;

    if (ZAKO_GameFlag == 0 || ZAKO_GameFlag == 4)
    {
        SETTHINK3( TH3_READYGUN );
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void Think3_ReadyGun(Work *work)
{
    if (ZAKO_GameFlag == 2)
    {
        SETTHINK3( TH3_RUN );
        work->count3 = 0;
    }
    else if (ZAKO_GameFlag == 6)
    {
        Homing(work, 2);
        work->shot_t = 90;
        SETTHINK3( TH3_FIRSTSHOOT );
        work->count3 = 0;
    }
    else
    {
        if (work->m_count < 300)
        {
            if (Homing(work, 256))
            {
                work->pad.press |= SP_READYGUN;
            }
            else
            {
                work->pad.press |= SP_RUN;
            }
        }

        work->count3++;
    }
}

static void Think3_ReadyGun2(Work *work)
{
    if (ZAKO_GameFlag == 14)
    {
        SETTHINK3( TH3_AIM );
        work->count3 = 0;
        return;
    }

    if (Homing(work, 8))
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

    if ( !(work->count3 % 10) ) {
		if ( Homing( work, 8 ) ) {
			GV_DiffDirAbs( work->trg_dir, work->sn_dir ) ;
		}
	}

    if ( !(work->count3 % 3) )
    {
        work->pad.press |= SP_SHOOT;
    }

    work->count3++;
}

static void Think3_Reload(Work *work)
{
    if (work->count3 < 4)
    {
        work->pad.press |= SP_RELOAD;
    }

    if (ZAKO_GameFlag == 8)
    {
        SETTHINK3( TH3_READYGUN2 );
    }

    work->count3++;
}

static void Think3_Aim(Work *work)
{
    SVECTOR dir;

    GV_SubVec3(&aimpos2, &work->control.mov, &dir);
    dir.vy = 0;

    work->pad.dir = GV_VecDir2(&dir);
    if (GV_VecLen3(&dir) < 500)
    {
        SETTHINK3( TH3_STOP );
        work->count3 = 0;
        return;
    }

    work->count3++;
}

static void Think2_Phase0(Work *work)
{
    switch (work->think3)
    {
    case TH3_RUN:
        Think3_Run(work);
        break;
    case TH3_READYGUN:
        Think3_ReadyGun(work);
        break;
    case TH3_READYGUN2:
        Think3_ReadyGun2(work);
        break;
    case TH3_SHOOT:
        Think3_Shoot(work);
        break;
    case TH3_FIRSTSHOOT:
        Think3_FirstShoot(work);
        break;
    case TH3_RELOAD:
        Think3_Reload(work);
        break;
    case TH3_AIM:
        Think3_Aim(work);
        break;
    case TH3_STOP:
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
