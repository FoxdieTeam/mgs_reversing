#include "liquid.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "takabe/cineutil.h"    // for OpenCinemaScreen, CloseCinemaScreen

/*---------------------------------------------------------------------------*/

extern void *NewCountdown(int time, int proc);
extern void SetCountdownTime(int time);

static ROUTE s18a_dword_800C339C[4] = {
    {{{3125, 12000, 750}, {-125, 12000, 500}}},
    {{{3125, 12000, -750}, {-125, 12000, -500}}},
    {{{1875, 12000, 750}, {5125, 12000, 500}}},
    {{{1875, 12000, -750}, {5125, 12000, -500}}},
};
static ROUTE s18a_dword_800C33DC[4] = {
    {{{5125, 12000, 250}, {3125, 12000, -1000}}},
    {{{5125, 12000, -250}, {3125, 12000, 1000}}},
    {{{-125, 12000, 250}, {1875, 12000, -1000}}},
    {{{-125, 12000, -250}, {1875, 12000, 1000}}},
};
static ROUTE s18a_dword_800C341C[4] = {
    {{{3750, 12000, 1250}, {5250, 12000, 1000}}},
    {{{3750, 12000, -750}, {5250, 12000, -1000}}},
    {{{1000, 12000, 1250}, {-500, 12000, 1000}}},
    {{{1000, 12000, -750}, {-500, 12000, -1000}}},
};
static int s18a_dword_800C345C = 0;
static int s18a_dword_800C3460 = 0;
static int s18a_dword_800C3464 = 0;
static int s18a_dword_800C3468[4] = {14, 15, 6, 5};
static int s18a_dword_800C3478[2] = {6, 2};
static int s18a_dword_800C3480 = 0;
static int s18a_dword_800C3484 = 0;
static int s18a_dword_800C3488 = 0;
static int s18a_dword_800C348C = 0;
static int s18a_dword_800C3490 = 0;
static int s18a_dword_800C3494 = 0;
static int s18a_dword_800C3498 = 0;
static int s18a_dword_800C349C = 0;

/*---------------------------------------------------------------------------*/

static void s18a_liq_act_800CC800(Work *work)
{
    work->target_pos = GM_PlayerPosition;
}

static void s18a_liq_act_800CC830(Work *work)
{
    work->target_pos.vx = work->route->points[work->route_point].vx;
    work->target_pos.vy = work->route->points[work->route_point].vy;
    work->target_pos.vz = work->route->points[work->route_point].vz;
    printf(",x:%d y:%d z:%d \n", work->target_pos.vx, work->target_pos.vy, work->target_pos.vz);
}

static void s18a_liq_act_800CC8B0(Work *work, int a, int b)
{
    work->target_pos = s18a_dword_800C341C[a].points[b];
}

static int s18a_liq_act_800CC8F0(Work *work, int range)
{
    SVECTOR vec;
    int     dx, dz;

    dx = work->target_pos.vx - work->control.mov.vx;
    vec.vx = dx;
    dz = work->target_pos.vz - work->control.mov.vz;
    vec.vz = dz;

    if (dx > -range && dx < range && dz > -range && dz < range)
    {
        return 1;
    }

    work->dir = GV_VecDir2(&vec);
    return 0;
}

static int s18a_liq_act_800CC96C(SVECTOR *pos)
{
    int ret;

    if (pos->vx >= 376 && pos->vx < 4375 && pos->vz > 1000 && pos->vz < -1000)
    {
        return -1;
    }

    if (pos->vx >= 2251)
    {
        ret = pos->vz < 1;
    }
    else
    {
        ret = 3;
        if (pos->vz > 0)
        {
            ret = 2;
        }
    }

    return ret;
}

static int s18a_liq_act_800CC9E4(SVECTOR *pos)
{
    int z;
    int ret;

    z = pos->vz;
    ret = 4;
    if (z < 2251)
    {
        ret = z < 1;
        if (pos->vx < 2251)
        {
            ret = 3;
            if (z > 0)
            {
                ret = 2;
            }
        }
    }

    return ret;
}

static int s18a_liq_act_800CCA20(int area, int dir)
{
    int ret;

    ret = 0;
    switch (area)
    {
    case 0:
        if (dir > 512 && dir < 2560)
        {
            ret = 1;
        }
        else
        {
            ret = 0;
        }
        break;
    case 1:
        if (dir > 1536 && dir < 3584)
        {
            ret = 1;
        }
        else
        {
            ret = 0;
        }
        break;
    case 2:
        if (dir > 1536 && dir < 3584)
        {
            ret = 0;
        }
        else
        {
            ret = 1;
        }
        break;
    case 3:
        if (dir > 512 && dir < 2560)
        {
            ret = 0;
        }
        else
        {
            ret = 1;
        }
        break;
    case 4:
        if (dir < 2048)
        {
            ret = 1;
        }
        else
        {
            ret = 0;
        }
        break;
    }

    return ret;
}

static int s18a_liq_act_800CCA88(int area, int dir)
{
    int ret;

    ret = 2;
    switch (area)
    {
    case 0:
        if (!(dir > 512 && dir < 2560))
        {
            ret = 1;
            break;
        }
    case 1:
        ret = 2;
        break;
    case 3:
        ret = 0;
        break;
    case 2:
    case 4:
        ret = 1;
        break;
    }

    return ret;
}

static int s18a_liq_act_800CCAE0(int area, int dir)
{
    int ret;

    ret = 3;
    switch (area)
    {
    case 0:
        ret = 3;
        break;
    case 1:
        if (!(dir > 1536 && dir < 3584))
        {
            ret = 3;
            break;
        }
    case 3:
        ret = 0;
        break;
    case 2:
    case 4:
        ret = 1;
        break;
    }

    return ret;
}

static int s18a_liq_act_800CCB38(int area, int dir)
{
    int ret;

    ret = 3;
    switch (area)
    {
    case 1:
        ret = 2;
        break;
    case 2:
        if (!(dir > 1536 && dir < 3584))
        {
            ret = 3;
            break;
        }
    case 3:
        ret = 0;
        break;
    case 0:
    case 4:
        ret = 3;
        break;
    }

    return ret;
}

static int s18a_liq_act_800CCB90(int area, int dir)
{
    int ret;

    ret = 3;
    switch (area)
    {
    case 2:
        ret = 1;
        break;
    case 3:
        if (!(dir > 512 && dir < 2560))
        {
            ret = 1;
            break;
        }
    case 1:
        ret = 2;
        break;
    case 0:
    case 4:
        ret = 3;
        break;
    }

    return ret;
}

static int s18a_liq_act_800CCBE8(int area, int dir)
{
    int ret;

    ret = 3;
    if (GV_Time & 1)
    {
        ret = 1;
    }

    return ret;
}

static int s18a_liq_act_800CCC0C(Work *work)
{
    int liquid_area;
    int player_area;
    int ret;

    liquid_area = s18a_liq_act_800CC9E4(&work->control.mov);
    player_area = s18a_liq_act_800CC9E4(&GM_PlayerPosition);

    ret = player_area;
    switch (liquid_area)
    {
    case 0:
        ret = s18a_liq_act_800CCA88(player_area, work->player_dir);
        break;
    case 1:
        ret = s18a_liq_act_800CCAE0(player_area, work->player_dir);
        break;
    case 2:
        ret = s18a_liq_act_800CCB38(player_area, work->player_dir);
        break;
    case 3:
        ret = s18a_liq_act_800CCB90(player_area, work->player_dir);
        break;
    case 4:
        ret = s18a_liq_act_800CCBE8(player_area, work->player_dir);
        break;
    }

    return ret;
}

static ROUTE *s18a_liq_act_800CCCE0(int index, SVECTOR *pos)
{
    ROUTE *a;
    ROUTE *b;
    int    dist;

    a = &s18a_dword_800C339C[index];
    dist = GV_DiffVec3(a->points, pos);
    b = &s18a_dword_800C33DC[index];

    if (dist < GV_DiffVec3(b->points, pos))
    {
        return a;
    }

    return b;
}

static int s18a_liq_act_800CCD5C(SVECTOR *pos)
{
    int xmax, zmax;

    xmax = 5000;
    zmax = 1250;

    if (pos->vx < -500)
    {
        return 1;
    }
    if (pos->vx > xmax)
    {
        return 1;
    }
    if (pos->vz < -750)
    {
        return 1;
    }
    return pos->vz > zmax;
}

static void s18a_liq_act_800CCDA8(void)
{
    s18a_dword_800C345C = 0;
    s18a_dword_800C3460 = 0;
    s18a_dword_800C3464 = 0;
    s18a_dword_800C3480 = 0;
    s18a_dword_800C3484 = 0;
    s18a_dword_800C3488 = 0;
    s18a_dword_800C348C = 0;
    s18a_dword_800C3490 = 0;
}

static void s18a_liq_act_800CCDEC(int vox)
{
    if (GM_StreamStatus() == -1)
    {
        GM_VoxStream(vox, 0);
    }
}

static void s18a_liq_act_800CCE24(Work *work, int type)
{
    switch (type)
    {
    case 0:
        printf(" vox chouhatu =%d \n", s18a_dword_800C345C);
        if (work->field_9BC == 0)
        {
            s18a_liq_act_800CCDEC(work->vox[s18a_dword_800C3468[s18a_dword_800C345C]]);
        }
        s18a_dword_800C345C++;
        if (s18a_dword_800C345C > 3)
        {
            s18a_dword_800C345C = 0;
        }
        break;
    case 1:
        printf(" vox saisku  =%d \n", s18a_dword_800C3460);
        if (work->field_9BC == 0)
        {
            s18a_liq_act_800CCDEC(work->vox[s18a_dword_800C3478[s18a_dword_800C3460]]);
        }
        s18a_dword_800C3460++;
        if (s18a_dword_800C3460 > 1)
        {
            s18a_dword_800C3460 = 0;
        }
        break;
    case 2:
        break;
    }
}

static void s18a_liq_act_800CCF48(Work *work)
{
    int time;
    int rnd;

    time = s18a_dword_800C3480;
    if (time == 0)
    {
        s18a_dword_800C3484 = 0;
        s18a_dword_800C3488 = 0;
        s18a_dword_800C348C = 0;
        s18a_dword_800C3490 = 0;
    }

    if (s18a_dword_800C3484 == 0 && time > 30 && GM_StreamStatus() == -1)
    {
        if (work->field_9BC == 0)
        {
            GM_VoxStream(work->vox[13], 0);
        }
        s18a_dword_800C3484++;
    }

    switch (s18a_dword_800C3488)
    {
    case 0:
        if (GM_PlayerStatus & PLAYER_ACT_ONLY)
        {
            s18a_dword_800C3488 = 1;
        }
        break;

    case 1:
        if (GM_StreamStatus() == -1)
        {
            rnd = work->control.mov.vy % 2;
            if (rnd == 0 && work->field_9BC == 0)
            {
                GM_VoxStream(work->vox[1], 0);
            }
            s18a_dword_800C3488 = 2;
        }
        else
        {
            s18a_dword_800C3488 = 2;
        }
        break;

    case 2:
        if (!(GM_PlayerStatus & PLAYER_ACT_ONLY))
        {
            s18a_dword_800C3488 = 0;
        }
        break;
    }

    switch (s18a_dword_800C348C)
    {
    case 0:
        if (GM_PlayerStatus & (PLAYER_DAMAGED | PLAYER_DOWNED))
        {
            s18a_dword_800C348C = 1;
        }
        break;

    case 1:
        if (GM_StreamStatus() == -1)
        {
            rnd = work->control.mov.vy % 4;
            if (work->field_9BC == 0)
            {
                switch (rnd)
                {
                case 0:
                    GM_VoxStream(work->vox[6], 0);
                    break;
                case 1:
                    GM_VoxStream(work->vox[2], 0);
                    break;
                }
            }
            s18a_dword_800C348C = 2;
        }
        else
        {
            s18a_dword_800C348C = 2;
        }
        break;

    case 2:
        if (!(GM_PlayerStatus & (PLAYER_DAMAGED | PLAYER_DOWNED)))
        {
            s18a_dword_800C348C = 0;
        }
        break;
    }

    if (GM_StreamStatus() == -1)
    {
        rnd = s18a_dword_800C3490 % 12;
        if (work->field_9BC == 0)
        {
            switch (rnd)
            {
            case 1:
                GM_VoxStream(work->vox[5], 0);
                s18a_dword_800C3490++;
                break;
            case 4:
                GM_VoxStream(work->vox[15], 0);
                s18a_dword_800C3490++;
                break;
            case 7:
                GM_VoxStream(work->vox[14], 0);
                s18a_dword_800C3490++;
                break;
            case 10:
                GM_VoxStream(work->vox[2], 0);
                s18a_dword_800C3490++;
                break;
            }
        }
    }

    s18a_dword_800C3480++;
}

static void s18a_liq_act_800CD2D8(Work *work)
{
    int time;
    int rnd;

    time = s18a_dword_800C3480;
    if (time == 0)
    {
        s18a_dword_800C3484 = 0;
        s18a_dword_800C3488 = 0;
        s18a_dword_800C348C = 0;
        s18a_dword_800C3490 = 0;
    }

    if (s18a_dword_800C3484 == 0 && time > 30 && GM_StreamStatus() == -1)
    {
        if (work->field_9BC == 0)
        {
            GM_VoxStream(work->vox[13], 0);
        }
        s18a_dword_800C3484++;
    }

    switch (s18a_dword_800C3488)
    {
    case 0:
        if (GM_PlayerStatus & (PLAYER_ACT_ONLY | PLAYER_DOWNED))
        {
            s18a_dword_800C3488 = 1;
        }
        break;

    case 1:
        if (GM_StreamStatus() == -1)
        {
            rnd = work->control.mov.vy % 2;
            if (work->field_9BC == 0)
            {
                switch (rnd)
                {
                case 0:
                    GM_VoxStream(work->vox[4], 0);
                    break;
                case 1:
                    GM_VoxStream(work->vox[7], 0);
                    break;
                }
            }
            s18a_dword_800C3488 = 2;
        }
        else
        {
            s18a_dword_800C3488 = 2;
        }
        break;

    case 2:
        if (!(GM_PlayerStatus & (PLAYER_ACT_ONLY | PLAYER_DOWNED)))
        {
            s18a_dword_800C3488 = 0;
        }
        break;
    }

    s18a_dword_800C3480++;
}

static int s18a_liq_act_800CD4AC(Work *work)
{
    int mode;

    mode = work->damage_mode;
    if (mode == 3 || mode == 4 || mode == 36)
    {
        if (mode == 4)
        {
            work->field_99C = 0;
        }
        else
        {
            work->field_99C = 1;
        }

        work->think2 = 4;
        work->think3 = 29;
        return 1;
    }

    return 0;
}

static int s18a_liq_act_800CD504(Work *work)
{
    if (work->damage_mode == 3 || work->damage_mode == 4 || work->damage_mode == 36)
    {
        work->think2 = 4;
        work->think3 = 29;
        return 1;
    }

    return 0;
}

static int s18a_liq_act_800CD544(Work *work)
{
    int mode;

    mode = work->damage_mode;
    if (mode == 3 || mode == 4 || mode == 36)
    {
        if (mode == 4)
        {
            work->field_99C = 0;
        }
        else
        {
            work->field_99C = 1;
        }

        work->think2 = 4;
        work->think3 = 29;
        return 1;
    }

    return 0;
}

static void s18a_liq_act_800CD59C(Work *work)
{
    s18a_liq_act_800CCDA8();

    if (work->field_9BE != 0)
    {
        NewCountdown(5400, -1);
        GM_AlertModeSet(4);
        LIQUID_SetCameraMode(4);
        work->think3 = 18;

        if (work->proc_s >= 0)
        {
            GCL_ExecProc(work->proc_s, NULL);
        }

        DG_InvisibleObjs(work->weapon.objs);
    }
    else
    {
        work->think3 = 1;
    }

    work->think_time = 0;
    work->count3 = 0;
}

static void s18a_liq_act_800CD62C(Work *work)
{
    work->command = 6;
    GM_GameStatus |= STATE_PADRELEASE;
    work->dir = work->player_dir;

    if (work->count3 == 0)
    {
        OpenCinemaScreen(1, 60000);
        GM_VoxStream(work->vox[16], 0x40000000);
        NewCountdown(5400, -1);
    }

    SetCountdownTime(5400);

    if (work->count3 >= 31)
    {
        work->think3 = 2;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CD6D0(Work *work)
{
    if (work->count3 == 0)
    {
        work->command = 1;
    }

    if (work->count3 < 54)
    {
        SetCountdownTime(5400);
    }

    if (work->count3 >= 71)
    {
        work->command = 6;
        work->think3 = 3;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CD758(Work *work)
{
    work->command = 6;
    work->dir = work->player_dir;

    if (work->count3 > 0 && GM_StreamStatus() == 1)
    {
        GM_StreamPlayStart();
    }

    if (work->count3 > 100 && GM_StreamStatus() == -1)
    {
        work->think3 = 4;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CD7F4(Work *work)
{
    work->command = 6;
    work->dir = work->player_dir;

    if (work->count3 == 0)
    {
        if (GM_StreamStatus() == -1)
        {
            GM_VoxStream(work->vox[17], 0x40000000);
        }
        LIQUID_SetCameraMode(1);
    }

    if (work->count3 == 60)
    {
        GM_StreamPlayStart();
    }

    if (work->count3 > 200 && GM_StreamStatus() == -1)
    {
        work->think3 = 5;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CD8B4(Work *work)
{
    work->dir = work->player_dir;

    if (work->count3 == 0)
    {
        if (GM_StreamStatus() == -1)
        {
            GM_VoxStream(work->vox[18], 0x40000000);
        }
        LIQUID_SetCameraMode(2);
    }

    if (work->count3 == 30)
    {
        GM_StreamPlayStart();
    }

    if (work->count3 < 30)
    {
        work->command = 6;
    }
    else
    {
        work->command = 2;
    }

    if (work->count3 > 300 && GM_StreamStatus() == -1)
    {
        work->think3 = 6;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CD98C(Work *work)
{
    work->command = 6;
    work->dir = work->player_dir;

    if (work->count3 == 0)
    {
        LIQUID_SetCameraMode(3);
        GM_VoxStream(work->vox[0], 0x40000000);
    }

    if (work->count3 > 160 && GM_StreamStatus() == 1)
    {
        DG_InvisibleObjs(work->weapon.objs);
        work->think2 = 1;
        work->think3 = 1;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CDA40(Work *work)
{
    work->command = 3;
    GM_GameStatus |= STATE_PADRELEASE;
    work->dir = work->player_dir;

    if (work->count3 == 0)
    {
        GM_VoxStream(work->vox[0], 0x40000000);
    }

    if (work->count3 > 60 && GM_StreamStatus() == 1)
    {
        GM_StreamPlayStart();
        work->think2 = 1;
        work->think3 = 2;
        work->think_time = 0;
        work->count3 = 0;
    }

    work->count3++;
}

static void s18a_liq_act_800CDAF8(Work *work)
{
    work->command = 3;
    work->dir = work->player_dir;

    if (work->count3 == 0)
    {
        GM_StreamPlayStart();
        if (work->proc_s >= 0)
        {
            GCL_ExecProc(work->proc_s, NULL);
        }
    }

    if (work->count3 == 30)
    {
        GM_AlertModeSet(4);
    }

    if (work->count3 > 30 && GM_StreamStatus() == -1)
    {
        CloseCinemaScreen();
        work->think3 = 2;
        work->think_time = 0;
        work->count3 = 0;
    }

    work->count3++;
}

static void s18a_liq_act_800CDBB8(Work *work)
{
    GM_GameStatus |= STATE_PADRELEASE;

    if (work->count3 >= 16)
    {
        GM_GameStatus &= ~STATE_PADRELEASE;
        LIQUID_SetCameraMode(6);
        work->think1 = 3;
        work->think2 = 1;
        work->think3 = 3;
        work->think_time = 0;
        work->count3 = 0;
        work->alert_time = 5400;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CDC40(Work *work)
{
    int dist;

    work->command = 5;
    work->dir = work->player_dir;
    dist = work->player_dist;

    if (dist > 8000)
    {
        work->think2 = 3;
        work->think3 = 13;
        work->think_time = 0;
        work->count3 = 0;
    }
    else if (dist > 3000)
    {
        work->think2 = 2;
        work->think3 = 8;
        work->think_time = 0;
        work->count3 = 0;
    }
    else if (dist < 1500)
    {
        work->think2 = 2;
        work->think3 = 9;
        work->think_time = 0;
        work->count3 = 0;
    }
    else if (work->count3 >= 6)
    {
        work->think2 = 2;
        work->think3 = 10;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CDCD4(Work *work)
{
    work->command = 5;
    work->dir = work->player_dir;

    if (!(GM_PlayerStatus & PLAYER_DOWNED))
    {
        work->think2 = 2;
        work->think3 = 8;
        work->think_time = 0;
        work->count3 = 0;
        return;
    }

    work->count3++;
}

static void s18a_liq_act_800CDD28(Work *work)
{
    work->command = 5;
    work->dir = work->player_dir;

    if (work->count3 >= 181)
    {
        work->think3 = 3;
        work->field_980 = 0;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CDD68(Work *work)
{
    work->command = 5;
    work->dir = work->player_dir;

    if (GM_PlayerStatus & PLAYER_ACT_ONLY)
    {
        work->count3 = 0;
    }

    if (work->count3 >= 181 || work->player_dist < 3000)
    {
        work->think2 = 2;
        work->think3 = 8;
        work->field_980 = 0;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CDDE0(Work *work)
{
    work->command = 3;
    work->dir = work->player_dir;

    if (work->player_dist < 2000)
    {
        if (work->field_99C != 0)
        {
            work->think3 = 7;
            work->count3 = 0;
            work->field_96C = 0;
            work->field_980++;
            return;
        }
        work->field_96C++;
    }
    else
    {
        work->field_96C = 0;
    }

    if (work->field_96C >= 16 || work->player_dist < 500)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->count3 = 0;
        work->field_96C = 0;
        work->field_980++;
    }
    else if (work->count3 > 300)
    {
        work->think2 = 2;
        work->think3 = 8;
        work->count3 = 0;
        work->field_96C = 0;
        work->field_980++;
    }
    else
    {
        if (work->count3 > 150)
        {
            if (work->count3 == 160)
            {
                s18a_liq_act_800CCE24(work, 1);
            }
            work->command = 4;
        }
        work->count3++;
    }
}

static void s18a_liq_act_800CDEFC(Work *work)
{
    work->command = 8;
    work->dir = work->player_dir;

    if (work->player_dist < 1000)
    {
        work->think2 = 2;
        if (s18a_liq_act_800CCA20(work->field_9A0, work->player_dir))
        {
            work->think3 = 11;
        }
        else
        {
            work->think3 = 10;
        }
        work->count3 = 0;
    }
    else if (GM_PlayerStatus & PLAYER_ATTACK)
    {
        work->think2 = 2;
        work->think3 = 33;
        work->count3 = 0;
        work->think_time = 0;
        work->field_958 = 0;
    }
    else if (work->count3 > 90)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CDFCC(Work *work)
{
    int limit;

    limit = 15;
    if ((GM_PlayerStatus & PLAYER_ACT_ONLY) && GM_Vitality > 40)
    {
        work->think2 = 3;
        work->think3 = 17;
        work->think_time = 0;
        work->count3 = 0;
        work->field_958 = 0;
        return;
    }

    work->command = 5;
    printf(" a_count = %d \n", work->field_980);

    if (work->think_time > limit)
    {
        if (work->field_980 & 1)
        {
            work->think2 = 2;
            work->think3 = 8;
        }
        else
        {
            work->think2 = 5;
            work->think3 = 20;
        }
        work->think_time = 0;
        work->count3 = 0;
        work->field_958 = 0;
        work->field_980++;
    }
    else if (work->player_dist < 500)
    {
        work->think2 = 5;
        work->think3 = 22;
        work->think_time = 0;
        work->count3 = 0;
        work->field_958 = 0;
        work->field_980++;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CE0F8(Work *work)
{
    work->command = 3;
    work->dir = work->player_dir;

    if (GM_PlayerAction == 2 || GM_PlayerAction == 5 || GM_PlayerAction == 8 || !(GM_PlayerStatus & PLAYER_ACT_ONLY))
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CE170(Work *work)
{
    int time;

    work->command = 5;
    work->dir = work->player_dir;

    switch (GM_GameLevel)
    {
    case GM_LEVEL_NORMAL:
        time = 8;
        break;
    case GM_LEVEL_HARD:
    case GM_LEVEL_EXTREME:
        time = 2;
        break;
    default:
        time = 10;
        break;
    }

    if (work->count3 == time)
    {
        if (GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND))
        {
            s18a_dword_800C3494 = 1;
        }
        else
        {
            s18a_dword_800C3494 = 0;
        }
    }

    switch (GM_GameLevel)
    {
    case GM_LEVEL_NORMAL:
        time = 12;
        break;
    case GM_LEVEL_HARD:
    case GM_LEVEL_EXTREME:
        time = 5;
        break;
    default:
        time = 15;
        break;
    }

    if (work->count3 > time)
    {
        if (work->player_dist < 2000)
        {
            if (GM_PlayerStatus & PLAYER_GROUND)
            {
                work->think3 = 27;
            }
            else if (s18a_dword_800C3494 != 0)
            {
                work->think3 = 26;
            }
            else if (work->player_dist > 1000 || (work->control.mov.vy & 1))
            {
                work->think3 = 25;
            }
            else
            {
                work->think3 = 28;
            }
        }
        else if (!(GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND)))
        {
            work->think3 = 20;
        }
        else
        {
            work->think2 = 2;
            work->think3 = 8;
        }

        work->think_time = 0;
        work->count3 = 0;
        work->field_980 = 0;
    }
    else if (work->field_980 >= 2 && (GM_PlayerStatus & PLAYER_ATTACK))
    {
        work->think3 = 16;
        work->count3 = 0;
        work->think_time = 0;
        work->field_958 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CE314(Work *work)
{
    work->command = 5;
    work->dir = work->player_dir;

    if (work->count3 == 10)
    {
        if (GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND))
        {
            s18a_dword_800C3498 = 1;
        }
        else
        {
            s18a_dword_800C3498 = 0;
        }
    }

    if (work->count3 >= 16)
    {
        if (GM_PlayerStatus & PLAYER_GROUND)
        {
            work->think3 = 27;
        }
        else if (s18a_dword_800C3498 != 0)
        {
            work->think3 = 26;
        }
        else if (work->player_dist > 1000)
        {
            work->think3 = 25;
        }
        else
        {
            work->think3 = 28;
        }

        work->think_time = 0;
        work->count3 = 0;
    }
    else if (GM_PlayerStatus & PLAYER_ATTACK)
    {
        work->think3 = 16;
        work->count3 = 0;
        work->think_time = 0;
        work->field_958 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CE3F8(Work *work)
{
    work->command = 5;
    work->dir = work->player_dir;

    if (work->count3 == 3)
    {
        if (GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND))
        {
            s18a_dword_800C349C = 1;
        }
        else
        {
            s18a_dword_800C349C = 0;
        }
    }

    if (work->count3 >= 9)
    {
        if (work->player_dist < 2000)
        {
            if (GM_PlayerStatus & PLAYER_GROUND)
            {
                work->think3 = 27;
            }
            else if (s18a_dword_800C349C != 0)
            {
                work->think3 = 26;
            }
            else
            {
                work->think3 = 22;
            }
        }
        else if (!(GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND)))
        {
            work->think3 = 20;
        }

        work->think_time = 0;
        work->count3 = 0;
        work->field_980 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CE4CC(Work *work)
{
    work->command = 8;

    if (!(GM_PlayerStatus & PLAYER_ATTACK))
    {
        work->count3++;
    }

    if (work->count3 > 4)
    {
        if (work->player_dist > 1000)
        {
            work->think3 = 25;
        }
        else
        {
            work->think3 = 28;
        }
        work->count3 = 0;
    }
}

static void s18a_liq_act_800CE530(Work *work)
{
    work->command = 8;

    if (!(GM_PlayerStatus & PLAYER_ATTACK))
    {
        work->count3++;
    }

    if (work->count3 > 4)
    {
        work->think2 = 5;
        work->think3 = 18;
        work->count3 = 0;
    }
}

static void s18a_liq_act_800CE584(Work *work)
{
    if (work->count3 == 0)
    {
        work->command = 25;
        work->control.rot.vy = work->player_dir;
        work->count3++;
    }
    else if (work->actend != 0 && work->count3 >= 11)
    {
        if ((GM_PlayerStatus & PLAYER_ACT_ONLY) && GM_Vitality >= 41)
        {
            work->think2 = 3;
            work->think3 = 17;
        }
        else
        {
            work->think2 = 3;
            work->think3 = 14;
        }

        work->think_time = 0;
        work->count3 = 0;
        work->field_958 = 0;
    }
    else
    {
        work->command = 25;
        work->count3++;
    }
}

static void s18a_liq_act_800CE634(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 28;
        work->count3++;
    }
}

static void s18a_liq_act_800CE674(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 1;
        work->think3 = 3;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 28;
        work->count3++;
    }
}

static void s18a_liq_act_800CE6B4(Work *work)
{
    if (work->count3 == 0 && work->proc_e >= 0)
    {
        GCL_ExecProc(work->proc_e, NULL);
    }

    work->command = 29;
    work->count3++;
}

static void s18a_liq_act_800CE710(Work *work)
{
    s18a_liq_act_800CC800(work);

    if (s18a_liq_act_800CC8F0(work, 2000))
    {
        work->think2 = 1;
        work->think3 = 3;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CE770(Work *work)
{
    int area;
    SVECTOR *mov;

    mov = &work->control.mov;

    if (work->count3 == 0)
    {
        area = s18a_liq_act_800CC96C(mov);
        if (area < 0)
        {
            work->think2 = 1;
            work->think3 = 3;
            work->think_time = 0;
            work->count3 = 0;
            return;
        }

        if (GM_PlayerPosition.vx & 1)
        {
            work->route = &s18a_dword_800C339C[area];
        }
        else
        {
            work->route = &s18a_dword_800C33DC[area];
        }

        work->route_point = 0;
        s18a_liq_act_800CC830(work);
    }

    if (s18a_liq_act_800CC8F0(work, 300))
    {
        if (work->route_point == 0)
        {
            work->route_point = 1;
            s18a_liq_act_800CC830(work);
        }
        else
        {
            work->think2 = 1;
            work->think3 = 3;
            work->think_time = 0;
            work->count3 = 0;
            return;
        }
    }

    work->count3++;
}

static void s18a_liq_act_800CE858(Work *work)
{
    int area;

    if (work->count3 == 0)
    {
        area = s18a_liq_act_800CCC0C(work);

        if (work->field_980 % 3 != 0)
        {
            work->field_99C = 0;
        }
        else
        {
            work->field_99C = 1;
        }

        s18a_liq_act_800CC8B0(work, area, work->field_99C);
        work->field_9A0 = area;
    }

    if (work->control.mov.vz >= 2251)
    {
        work->dir = 2048;
    }
    else if (s18a_liq_act_800CC8F0(work, 300))
    {
        work->think2 = 1;
        work->think3 = 3;
        work->count3 = 0;
        return;
    }

    work->count3++;
}

static void s18a_liq_act_800CE93C(Work *work)
{
    work->dir = work->player_dir;

    if (work->player_dist < 1000)
    {
        work->think2 = 5;
        work->think3 = 27;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CE97C(Work *work)
{
    if (GM_PlayerAction == 2 || GM_PlayerAction == 5 || GM_PlayerAction == 8 || !(GM_PlayerStatus & PLAYER_ACT_ONLY))
    {
        work->think2 = 1;
        work->think3 = 3;
        work->think_time = 0;
        work->count3 = 0;
        return;
    }

    work->dir = work->player_dir;

    if (work->player_dist < 1300)
    {
        work->think2 = 5;
        work->think3 = 27;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CEA0C(Work *work)
{
    int      area;
    SVECTOR *mov;

    mov = &work->control.mov;

    if (work->count3 == 0)
    {
        area = s18a_liq_act_800CC96C(mov);
        printf(" area = %d\n", area);
        if (area < 0)
        {
            work->think2 = 2;
            work->think3 = 9;
            work->count3 = 0;
            return;
        }

        work->route = s18a_liq_act_800CCCE0(area, mov);
        work->route_point = 0;
        s18a_liq_act_800CC830(work);
    }

    if (s18a_liq_act_800CC8F0(work, 300))
    {
        if (work->route_point == 0)
        {
            work->route_point = 1;
            s18a_liq_act_800CC830(work);
        }
        else
        {
            work->think2 = 2;
            work->think3 = 9;
            work->count3 = 0;
            return;
        }
    }

    work->count3++;
}

static void s18a_liq_act_800CEAEC(Work *work)
{
    if (work->count3 >= 7 || !(GM_PlayerStatus & PLAYER_ATTACK))
    {
        work->think2 = 2;
        if (s18a_liq_act_800CCA20(work->field_9A0, work->player_dir))
        {
            work->think3 = 11;
        }
        else
        {
            work->think3 = 10;
        }
        work->count3 = 0;
    }
    else
    {
        work->command = 9;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CEB78(Work *work)
{
    work->command = 14;
    work->dir = work->player_dir;

    if (work->actend != 0)
    {
        work->think2 = 1;
        work->think3 = 3;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CEBC4(Work *work)
{
    int n;
    int limit;

    switch (GM_GameLevel)
    {
    case GM_LEVEL_HARD:
    case GM_LEVEL_EXTREME:
        work->command = 7;
        break;
    default:
        work->command = 5;
        break;
    }

    work->dir = work->player_dir;

    if (GM_PlayerStatus & PLAYER_ACT_ONLY)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
        return;
    }

    if (work->count3 == 0)
    {
        switch (GM_GameLevel)
        {
        case GM_LEVEL_NORMAL:
        case GM_LEVEL_HARD:
        case GM_LEVEL_EXTREME:
            n = work->field_980 + 2;
            break;
        default:
            n = work->field_980 + 1;
            break;
        }

        if (work->control.mov.vy % n > 0 || n > 2)
        {
            work->think2 = 5;
            work->think3 = 18;
            work->think_time = 0;
            work->count3 = 0;
            return;
        }
    }

    switch (GM_GameLevel)
    {
    case GM_LEVEL_NORMAL:
        limit = 3;
        break;
    case GM_LEVEL_HARD:
    case GM_LEVEL_EXTREME:
        limit = 1;
        break;
    default:
        limit = 5;
        break;
    }

    if (work->count3 > limit)
    {
        if (GM_PlayerPosition.vy & 1)
        {
            work->think3 = 10;
        }
        else
        {
            work->think3 = 11;
        }
        work->count3 = 0;
        work->field_980++;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CED40(Work *work)
{
    if (work->actend != 0)
    {
        work->think3 = 12;
        work->count3 = 0;
    }
    else
    {
        work->command = 14;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CED80(Work *work)
{
    if (work->count3 >= 11)
    {
        work->think2 = 5;
        work->think3 = 25;
        work->count3 = 0;
    }
    else
    {
        work->command = 10;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CEDCC(Work *work)
{
    if (work->actend != 0)
    {
        work->think3 = 12;
        work->count3 = 0;
    }
    else
    {
        work->command = 15;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CEE0C(Work *work)
{
    if (work->count3 >= 11)
    {
        work->think2 = 5;
        work->think3 = 25;
        work->count3 = 0;
    }
    else
    {
        work->command = 11;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CEE58(Work *work)
{
    work->command = 12;
    work->dir = work->player_dir;

    if (work->player_dist < 3000)
    {
        work->think2 = 1;
        work->think3 = 3;
        work->think_time = 0;
        work->count3 = 0;
    }
    else if (work->player_dist > 8000)
    {
        work->think2 = 3;
        work->think3 = 13;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CEEBC(Work *work)
{
    work->command = 12;
    work->dir = work->player_dir;

    if (work->player_dist < 2000)
    {
        printf("go tekken 1");
        work->think2 = 5;
        work->think3 = 19;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CEF30(Work *work)
{
    work->command = 12;
    work->dir = work->player_dir;

    if (work->player_dist < 2000)
    {
        work->think3 = 12;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CEF70(Work *work)
{
    work->command = 12;
    work->dir = work->player_dir;

    if (work->player_dist < 1500)
    {
        if (GV_Time & 1)
        {
            work->think2 = 3;
            work->think3 = 14;
        }
        else
        {
            work->think2 = 5;
            work->think3 = 18;
        }
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CEFE4(Work *work)
{
    work->dir = work->player_dir;

    if (work->player_dist < 6000)
    {
        work->command = 12;
    }

    if (GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND))
    {
        if (work->player_dist < 1500)
        {
            work->think2 = 5;
            work->think3 = 27;
            work->think_time = 0;
            work->count3 = 0;
            return;
        }
    }
    else if (work->player_dist < 1500)
    {
        work->think2 = 5;
        work->think3 = 21;
        work->think_time = 0;
        work->count3 = 0;
        return;
    }

    if (work->count3 > 600)
    {
        work->think2 = 1;
        work->think3 = 3;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CF090(Work *work)
{
    work->command = 13;
    work->dir = work->player_dir;

    if (work->actend != 0 && work->player_dist > 3000)
    {
        work->think2 = 1;
        work->think3 = 3;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CF0EC(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 5;
        work->think3 = 20;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 13;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF138(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 1;
        work->think3 = 3;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 13;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF184(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 1;
        work->think3 = 3;
        work->count3 = 0;
    }
    else
    {
        work->command = 13;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF1CC(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 1;
        work->think3 = 3;
        work->count3 = 0;
    }
    else
    {
        work->command = 13;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF214(Work *work)
{
    int hard;

    if (work->actend != 0 || work->count3 >= 61)
    {
        printf("phase2 life = %d \n", work->life);
        if (work->life < 64)
        {
            work->think1 = 4;
            work->think2 = 1;
            work->think3 = 3;
        }
        else
        {
            switch (GM_GameLevel)
            {
            case GM_LEVEL_HARD:
            case GM_LEVEL_EXTREME:
                hard = 1;
                break;
            default:
                hard = 0;
                break;
            }

            if (work->field_99C == 1 || hard)
            {
                work->think2 = 5;
                work->think3 = 28;
            }
            else if (s18a_liq_act_800CCD5C(&work->control.mov))
            {
                work->think2 = 3;
                work->think3 = 14;
            }
            else
            {
                work->think2 = 2;
                work->think3 = 9;
            }
        }
        work->field_99C = 0;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        if (work->damage_mode == 4)
        {
            work->field_99C = 0;
        }
        work->count3++;
    }
}

static void s18a_liq_act_800CF338(Work *work)
{
    if (work->actend != 0 || work->count3 >= 61)
    {
        s18a_dword_800C3490++;
        if (work->life < 180)
        {
            s18a_dword_800C3480 = 0;
            work->think1 = 2;
        }
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CF3B0(Work *work)
{
    if (work->actend != 0 || work->count3 >= 61)
    {
        if (work->field_99C == 1)
        {
            work->think2 = 5;
            work->think3 = 22;
        }
        else if (s18a_liq_act_800CCD5C(&work->control.mov))
        {
            work->think2 = 3;
            work->think3 = 14;
        }
        else
        {
            work->think2 = 2;
            work->think3 = 9;
        }
        work->field_99C = 0;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        if (work->damage_mode == 4)
        {
            work->field_99C = 0;
        }
        work->count3++;
    }
}

static void s18a_liq_act_800CF470(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 3;
        work->think3 = 13;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 22;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF4BC(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 23;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF508(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 23;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF554(Work *work)
{
    if (work->actend != 0)
    {
        if ((GM_PlayerStatus & PLAYER_ACT_ONLY) && GM_Vitality >= 41)
        {
            work->think2 = 3;
            work->think3 = 17;
        }
        else
        {
            work->think2 = 3;
            work->think3 = 14;
        }
        work->think_time = 0;
        work->count3 = 0;
        work->field_958 = 0;
    }
    else
    {
        work->command = 23;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF5DC(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 23;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF628(Work *work)
{
    if (work->count3 > 0 && work->actend != 0)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 26;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF684(Work *work)
{
    if (work->count3 > 0 && work->actend != 0)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 26;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF6E0(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 26;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF72C(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 3;
        work->think3 = 15;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 24;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF778(Work *work)
{
    if (work->actend != 0)
    {
        if (work->player_dist < 1000)
        {
            work->think2 = 2;
            work->think3 = 9;
        }
        else
        {
            work->think2 = 3;
            work->think3 = 15;
        }
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 20;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF7E4(Work *work)
{
    if (work->count3 > 0 && work->actend != 0)
    {
        work->think3 = 29;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 20;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF838(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 1;
        work->think3 = 3;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 20;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF884(Work *work)
{
    if (work->actend != 0)
    {
        if (work->player_dist < 1000)
        {
            work->think2 = 2;
            work->think3 = 9;
        }
        else
        {
            work->think2 = 3;
            work->think3 = 15;
        }
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 19;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF8F0(Work *work)
{
    if (work->count3 > 0 && work->actend != 0)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 19;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF94C(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 1;
        work->think3 = 3;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 19;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF998(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 18;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CF9E4(Work *work)
{
    if (work->actend != 0)
    {
        if (work->player_dist < 1000)
        {
            work->think2 = 2;
            work->think3 = 9;
        }
        else
        {
            work->think2 = 3;
            work->think3 = 15;
        }
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 18;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CFA50(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 20;
        work->count3++;
    }
}

static void s18a_liq_act_800CFA90(Work *work)
{
    if (work->count3 > 0 && work->actend != 0)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 27;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CFAEC(Work *work)
{
    if (work->count3 > 0 && work->actend != 0)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 27;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CFB48(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 27;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CFB94(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 21;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CFBE0(Work *work)
{
    if (work->actend != 0)
    {
        work->think3 = 29;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 21;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CFC24(Work *work)
{
    if (work->actend != 0)
    {
        work->think2 = 1;
        work->think3 = 2;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 21;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CFC70(Work *work)
{
    if (work->actend != 0)
    {
        work->think1 = 3;
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 30;
        work->count3++;
    }
}

static void s18a_liq_act_800CFCB4(Work *work)
{
    int time;

    work->command = 5;
    work->dir = work->player_dir;

    switch (GM_GameLevel)
    {
    case GM_LEVEL_NORMAL:
        time = 10;
        break;
    case GM_LEVEL_HARD:
        time = 5;
        break;
    case GM_LEVEL_EXTREME:
        work->command = 7;
        time = 2;
        break;
    default:
        time = 15;
        break;
    }

    if (work->count3 > time)
    {
        work->think2 = 2;
        work->think3 = 8;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

static void s18a_liq_act_800CFD54(Work *work)
{
    if (work->count3 >= 4)
    {
        if (GM_PlayerStatus & (PLAYER_ACT_ONLY | PLAYER_DAMAGED))
        {
            s18a_liq_act_800CCE24(work, 0);
        }
        work->think2 = 3;
        work->think3 = 14;
        work->think_time = 0;
        work->count3 = 0;
    }
    else
    {
        work->command = 3;
        work->dir = work->player_dir;
        work->count3++;
    }
}

static void s18a_liq_act_800CFDDC(Work *work)
{
    switch (work->think3)
    {
    case 0:
        s18a_liq_act_800CD59C(work);
        break;
    case 1:
        s18a_liq_act_800CD62C(work);
        break;
    case 2:
        s18a_liq_act_800CD6D0(work);
        break;
    case 3:
        s18a_liq_act_800CD758(work);
        break;
    case 4:
        s18a_liq_act_800CD7F4(work);
        break;
    case 5:
        s18a_liq_act_800CD8B4(work);
        break;
    case 6:
        s18a_liq_act_800CD98C(work);
        break;
    case 18:
        s18a_liq_act_800CDA40(work);
        break;
    }
}

static void s18a_liq_act_800CFE9C(Work *work)
{
    switch (work->think3)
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

static void s18a_liq_act_800CFF18(Work *work)
{
    if (work->think3 == 3)
    {
        s18a_liq_act_800CDCD4(work);
    }
}

static void s18a_liq_act_800CFF48(Work *work)
{
    switch (work->think3)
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
        work->think_time = 0;
        work->count3 = 0;
    }
}

static void s18a_liq_act_800CFFB8(Work *work)
{
    switch (work->think3)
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
        work->think_time = 0;
        work->count3 = 0;
    }
}

static void s18a_liq_act_800D0028(Work *work)
{
    switch (work->think3)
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
        work->think_time = 0;
        work->count3 = 0;
    }
}

static void s18a_liq_act_800D00C4(Work *work)
{
    switch (work->think3)
    {
    case 30:
        s18a_liq_act_800CE634(work);
        break;
    case 31:
        s18a_liq_act_800CE6B4(work);
        break;
    }
}

static void s18a_liq_act_800D0114(Work *work)
{
    switch (work->think3)
    {
    case 30:
        s18a_liq_act_800CE674(work);
        break;
    case 31:
        s18a_liq_act_800CE6B4(work);
        break;
    }
}

static void s18a_liq_act_800D0164(Work *work)
{
    switch (work->think3)
    {
    case 30:
        s18a_liq_act_800CE674(work);
        break;
    case 31:
        s18a_liq_act_800CE6B4(work);
        break;
    }
}

static void s18a_liq_act_800D01B4(Work *work)
{
    if (work->think3 == 13)
    {
        s18a_liq_act_800CE710(work);
    }
}

static void s18a_liq_act_800D01E4(Work *work)
{
    switch (work->think3)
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
        work->think_time = 0;
        work->count3 = 0;
    }
}

static void s18a_liq_act_800D0254(Work *work)
{
    switch (work->think3)
    {
    case 14:
        s18a_liq_act_800CE858(work);
        break;
    case 17:
        s18a_liq_act_800CE93C(work);
        break;
    }

    if (work->damage_mode == 3 || work->damage_mode == 36)
    {
        work->think2 = 4;
        work->think3 = 29;
        work->think_time = 0;
        work->count3 = 0;
    }
}

static void s18a_liq_act_800D02DC(Work *work)
{
    switch (work->think3)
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
        work->think_time = 0;
        work->count3 = 0;
    }
}

static void s18a_liq_act_800D034C(Work *work)
{
    switch (work->think3)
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

static void s18a_liq_act_800D03C0(Work *work)
{
    switch (work->think3)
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

static void s18a_liq_act_800D0434(Work *work)
{
    switch (work->think3)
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
        work->think_time = 0;
        work->count3 = 0;
    }
}

static void s18a_liq_act_800D04E8(Work *work)
{
    switch (work->think3)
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
        work->think_time = 0;
        work->count3 = 0;
    }
}

static void s18a_liq_act_800D059C(Work *work)
{
    switch (work->think3)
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
        work->think_time = 0;
        work->count3 = 0;
    }
}

static void s18a_liq_act_800D060C(Work *work)
{
    if (work->think3 == 29)
    {
        s18a_liq_act_800CF214(work);
    }
}

static void s18a_liq_act_800D063C(Work *work)
{
    if (work->think3 == 29)
    {
        s18a_liq_act_800CF338(work);
    }
}

static void s18a_liq_act_800D066C(Work *work)
{
    if (work->think3 == 29)
    {
        s18a_liq_act_800CF3B0(work);
    }
}

static void s18a_liq_act_800D069C(Work *work)
{
    switch (work->think3)
    {
    case 19:
        s18a_liq_act_800CF470(work);
        break;
    case 20:
        s18a_liq_act_800CF4BC(work);
        break;
    }
}

static void s18a_liq_act_800D06EC(Work *work)
{
    switch (work->think3)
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
        work->think_time = 0;
        work->count3 = 0;
    }
}

static void s18a_liq_act_800D07F0(Work *work)
{
    switch (work->think3)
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
        work->think_time = 0;
        work->count3 = 0;
    }
}

static void s18a_liq_act_800D08F4(Work *work)
{
    switch (work->think3)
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
        work->think_time = 0;
        work->count3 = 0;
    }
}

static void s18a_liq_act_800D09F8(Work *work)
{
    switch (work->think2)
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

static void s18a_liq_act_800D0A8C(Work *work)
{
    switch (work->think2)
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

static void s18a_liq_act_800D0B1C(Work *work)
{
    switch (work->think2)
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

static void s18a_liq_act_800D0BD0(Work *work)
{
    switch (work->think2)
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

static void s18a_liq_act_800D0C74(Work *work)
{
    switch (work->think2)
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

void LiquidThink(Work *work)
{
    work->dir = -1;
    work->command = -1;

    if (work->field_9A8 != 0)
    {
        if ((u_int)(work->think3 - 30) >= 2)
        {
            work->count3 = 0;
        }

        work->think2 = 6;
        if (work->life >= 3)
        {
            work->think3 = 30;
        }
        else
        {
            work->think3 = 31;
        }
        work->think_time = 0;
    }

    if (!(GM_GameStatus & STATE_STUN))
    {
        switch (work->think1)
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

    work->think_time++;
}
