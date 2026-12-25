#include "liquid.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "mts.h"
#include "takabe/cineutil.h"

/*---------------------------------------------------------------------------*/

void s18a_liq_act_800CC830(LiquidWork *work);
int s18a_liq_act_800CCA20(int area, int dir);
void s18a_liq_act_800CCE24(LiquidWork *work, int type);

SVECTOR s18a_dword_800C339C[4][2] = {
    {{3125, 12000, 750}, {-125, 12000, 500}},
    {{3125, 12000, -750}, {-125, 12000, -500}},
    {{1875, 12000, 750}, {5125, 12000, 500}},
    {{1875, 12000, -750}, {5125, 12000, -500}},
};
SVECTOR s18a_dword_800C33DC[4][2] = {
    {{5125, 12000, 250}, {3125, 12000, -1000}},
    {{5125, 12000, -250}, {3125, 12000, 1000}},
    {{-125, 12000, 250}, {1875, 12000, -1000}},
    {{-125, 12000, -250}, {1875, 12000, 1000}},
};
SVECTOR s18a_dword_800C341C[4][2] = {
    {{3750, 12000, 1250}, {5250, 12000, 1000}},
    {{3750, 12000, -750}, {5250, 12000, -1000}},
    {{1000, 12000, 1250}, {-500, 12000, 1000}},
    {{1000, 12000, -750}, {-500, 12000, -1000}},
};
int s18a_dword_800C345C = 0;
int s18a_dword_800C3460 = 0;
int s18a_dword_800C3464 = 0;
int s18a_dword_800C3468[4] = {14, 15, 6, 5};
int s18a_dword_800C3478[2] = {6, 2};
int s18a_dword_800C3480 = 0;
int s18a_dword_800C3484 = 0;
int s18a_dword_800C3488 = 0;
int s18a_dword_800C348C = 0;
int s18a_dword_800C3490 = 0;
int s18a_dword_800C3494 = 0;
int s18a_dword_800C3498 = 0;
int s18a_dword_800C349C = 0;

/*---------------------------------------------------------------------------*/

void s18a_liq_act_800CC800(LiquidWork *work)
{
    work->field_970 = GM_PlayerPosition;
}

const char s18a_aXdydzd_800E3044[] = ",x:%d y:%d z:%d \n";

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CC830.s")

void s18a_liq_act_800CC8B0(LiquidWork *work, int a, int b)
{
    work->field_970 = s18a_dword_800C341C[a][b];
}

int s18a_liq_act_800CC8F0(LiquidWork *work, int range)
{
    SVECTOR vec;
    int     dx, dz;

    dx = work->field_970.vx - work->control.mov.vx;
    vec.vx = dx;
    dz = work->field_970.vz - work->control.mov.vz;
    vec.vz = dz;

    if (dx > -range && dx < range && dz > -range && dz < range)
    {
        return 1;
    }

    work->field_954 = GV_VecDir2(&vec);
    return 0;
}

int s18a_liq_act_800CC96C(SVECTOR *pos)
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

int s18a_liq_act_800CC9E4(SVECTOR *pos)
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

const char s18a_dword_800E3058[] = {0x0, 0x0, 0x0, 0x0};
const int s18a_dword_800E305C = 0x800CCA4C;
const int s18a_dword_800E3060 = 0x800CCA58;
const int s18a_dword_800E3064 = 0x800CCA64;
const int s18a_dword_800E3068 = 0x800CCA6C;
const int s18a_dword_800E306C = 0x800CCA7C;

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CCA20.s")

int s18a_liq_act_800CCA88(int area, int dir)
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

int s18a_liq_act_800CCAE0(int area, int dir)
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

int s18a_liq_act_800CCB38(int area, int dir)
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

int s18a_liq_act_800CCB90(int area, int dir)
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

int s18a_liq_act_800CCBE8(int area, int dir)
{
    int ret;

    ret = 3;
    if (GV_Time & 1)
    {
        ret = 1;
    }

    return ret;
}

int s18a_liq_act_800CCC0C(LiquidWork *work)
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
        ret = s18a_liq_act_800CCA88(player_area, work->field_9AC);
        break;
    case 1:
        ret = s18a_liq_act_800CCAE0(player_area, work->field_9AC);
        break;
    case 2:
        ret = s18a_liq_act_800CCB38(player_area, work->field_9AC);
        break;
    case 3:
        ret = s18a_liq_act_800CCB90(player_area, work->field_9AC);
        break;
    case 4:
        ret = s18a_liq_act_800CCBE8(player_area, work->field_9AC);
        break;
    }

    return ret;
}

SVECTOR *s18a_liq_act_800CCCE0(int index, SVECTOR *pos)
{
    SVECTOR *a;
    SVECTOR *b;
    int      dist;

    a = s18a_dword_800C339C[index];
    dist = GV_DiffVec3(a, pos);
    b = s18a_dword_800C33DC[index];

    if (dist < GV_DiffVec3(b, pos))
    {
        return a;
    }

    return b;
}

int s18a_liq_act_800CCD5C(SVECTOR *pos)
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

void s18a_liq_act_800CCDA8(void)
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

void s18a_liq_act_800CCDEC(int vox)
{
    if (GM_StreamStatus() == -1)
    {
        GM_VoxStream(vox, 0);
    }
}

const char s18a_aVoxchouhatud_800E30E8[] = " vox chouhatu =%d \n";
const char s18a_aVoxsaiskud_800E30FC[] = " vox saisku  =%d \n";

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liq_act_800CCE24.s")

void s18a_liq_act_800CCF48(LiquidWork *work)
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

void s18a_liq_act_800CD2D8(LiquidWork *work)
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

int s18a_liq_act_800CD4AC(LiquidWork *work)
{
    int mode;

    mode = work->field_9B8;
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

        work->field_960 = 4;
        work->field_964 = 29;
        return 1;
    }

    return 0;
}

int s18a_liq_act_800CD504(LiquidWork *work)
{
    if (work->field_9B8 == 3 || work->field_9B8 == 4 || work->field_9B8 == 36)
    {
        work->field_960 = 4;
        work->field_964 = 29;
        return 1;
    }

    return 0;
}

int s18a_liq_act_800CD544(LiquidWork *work)
{
    int mode;

    mode = work->field_9B8;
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

        work->field_960 = 4;
        work->field_964 = 29;
        return 1;
    }

    return 0;
}

void s18a_liq_act_800CD59C(LiquidWork *work)
{
    s18a_liq_act_800CCDA8();

    if (work->field_9BE != 0)
    {
        NewCountdown(5400, -1);
        GM_AlertModeSet(4);
        LIQUID_SetCameraMode(4);
        work->field_964 = 18;

        if (work->proc_s >= 0)
        {
            GCL_ExecProc(work->proc_s, NULL);
        }

        work->weapon.objs->flag |= DG_FLAG_INVISIBLE;
    }
    else
    {
        work->field_964 = 1;
    }

    work->field_97C = 0;
    work->field_968 = 0;
}

void s18a_liq_act_800CD62C(LiquidWork *work)
{
    work->field_950 = 6;
    GM_GameStatus |= STATE_PADRELEASE;
    work->field_954 = work->field_9AC;

    if (work->field_968 == 0)
    {
        OpenCinemaScreen(1, 60000);
        GM_VoxStream(work->vox[16], 0x40000000);
        NewCountdown(5400, -1);
    }

    SetCountdownTime(5400);

    if (work->field_968 >= 31)
    {
        work->field_964 = 2;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CD6D0(LiquidWork *work)
{
    if (work->field_968 == 0)
    {
        work->field_950 = 1;
    }

    if (work->field_968 < 54)
    {
        SetCountdownTime(5400);
    }

    if (work->field_968 >= 71)
    {
        work->field_950 = 6;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CD758(LiquidWork *work)
{
    work->field_950 = 6;
    work->field_954 = work->field_9AC;

    if (work->field_968 > 0 && GM_StreamStatus() == 1)
    {
        GM_StreamPlayStart();
    }

    if (work->field_968 > 100 && GM_StreamStatus() == -1)
    {
        work->field_964 = 4;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CD7F4(LiquidWork *work)
{
    work->field_950 = 6;
    work->field_954 = work->field_9AC;

    if (work->field_968 == 0)
    {
        if (GM_StreamStatus() == -1)
        {
            GM_VoxStream(work->vox[17], 0x40000000);
        }
        LIQUID_SetCameraMode(1);
    }

    if (work->field_968 == 60)
    {
        GM_StreamPlayStart();
    }

    if (work->field_968 > 200 && GM_StreamStatus() == -1)
    {
        work->field_964 = 5;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CD8B4(LiquidWork *work)
{
    work->field_954 = work->field_9AC;

    if (work->field_968 == 0)
    {
        if (GM_StreamStatus() == -1)
        {
            GM_VoxStream(work->vox[18], 0x40000000);
        }
        LIQUID_SetCameraMode(2);
    }

    if (work->field_968 == 30)
    {
        GM_StreamPlayStart();
    }

    if (work->field_968 < 30)
    {
        work->field_950 = 6;
    }
    else
    {
        work->field_950 = 2;
    }

    if (work->field_968 > 300 && GM_StreamStatus() == -1)
    {
        work->field_964 = 6;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CD98C(LiquidWork *work)
{
    work->field_950 = 6;
    work->field_954 = work->field_9AC;

    if (work->field_968 == 0)
    {
        LIQUID_SetCameraMode(3);
        GM_VoxStream(work->vox[0], 0x40000000);
    }

    if (work->field_968 > 160 && GM_StreamStatus() == 1)
    {
        work->weapon.objs->flag |= DG_FLAG_INVISIBLE;
        work->field_960 = 1;
        work->field_964 = 1;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CDA40(LiquidWork *work)
{
    work->field_950 = 3;
    GM_GameStatus |= STATE_PADRELEASE;
    work->field_954 = work->field_9AC;

    if (work->field_968 == 0)
    {
        GM_VoxStream(work->vox[0], 0x40000000);
    }

    if (work->field_968 > 60 && GM_StreamStatus() == 1)
    {
        GM_StreamPlayStart();
        work->field_960 = 1;
        work->field_964 = 2;
        work->field_97C = 0;
        work->field_968 = 0;
    }

    work->field_968++;
}

void s18a_liq_act_800CDAF8(LiquidWork *work)
{
    work->field_950 = 3;
    work->field_954 = work->field_9AC;

    if (work->field_968 == 0)
    {
        GM_StreamPlayStart();
        if (work->proc_s >= 0)
        {
            GCL_ExecProc(work->proc_s, NULL);
        }
    }

    if (work->field_968 == 30)
    {
        GM_AlertModeSet(4);
    }

    if (work->field_968 > 30 && GM_StreamStatus() == -1)
    {
        CloseCinemaScreen();
        work->field_964 = 2;
        work->field_97C = 0;
        work->field_968 = 0;
    }

    work->field_968++;
}

void s18a_liq_act_800CDBB8(LiquidWork *work)
{
    GM_GameStatus |= STATE_PADRELEASE;

    if (work->field_968 >= 16)
    {
        GM_GameStatus &= ~STATE_PADRELEASE;
        LIQUID_SetCameraMode(6);
        work->field_95C = 3;
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
        work->field_978 = 5400;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CDC40(LiquidWork *work)
{
    int dist;

    work->field_950 = 5;
    work->field_954 = work->field_9AC;
    dist = work->field_9B0;

    if (dist > 8000)
    {
        work->field_960 = 3;
        work->field_964 = 13;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else if (dist > 3000)
    {
        work->field_960 = 2;
        work->field_964 = 8;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else if (dist < 1500)
    {
        work->field_960 = 2;
        work->field_964 = 9;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else if (work->field_968 >= 6)
    {
        work->field_960 = 2;
        work->field_964 = 10;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CDCD4(LiquidWork *work)
{
    work->field_950 = 5;
    work->field_954 = work->field_9AC;

    if (!(GM_PlayerStatus & PLAYER_DOWNED))
    {
        work->field_960 = 2;
        work->field_964 = 8;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }

    work->field_968++;
}

void s18a_liq_act_800CDD28(LiquidWork *work)
{
    work->field_950 = 5;
    work->field_954 = work->field_9AC;

    if (work->field_968 >= 181)
    {
        work->field_964 = 3;
        work->field_980 = 0;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CDD68(LiquidWork *work)
{
    work->field_950 = 5;
    work->field_954 = work->field_9AC;

    if (GM_PlayerStatus & PLAYER_ACT_ONLY)
    {
        work->field_968 = 0;
    }

    if (work->field_968 >= 181 || work->field_9B0 < 3000)
    {
        work->field_960 = 2;
        work->field_964 = 8;
        work->field_980 = 0;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CDDE0(LiquidWork *work)
{
    work->field_950 = 3;
    work->field_954 = work->field_9AC;

    if (work->field_9B0 < 2000)
    {
        if (work->field_99C != 0)
        {
            work->field_964 = 7;
            work->field_968 = 0;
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

    if (work->field_96C >= 16 || work->field_9B0 < 500)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_968 = 0;
        work->field_96C = 0;
        work->field_980++;
    }
    else if (work->field_968 > 300)
    {
        work->field_960 = 2;
        work->field_964 = 8;
        work->field_968 = 0;
        work->field_96C = 0;
        work->field_980++;
    }
    else
    {
        if (work->field_968 > 150)
        {
            if (work->field_968 == 160)
            {
                s18a_liq_act_800CCE24(work, 1);
            }
            work->field_950 = 4;
        }
        work->field_968++;
    }
}

void s18a_liq_act_800CDEFC(LiquidWork *work)
{
    work->field_950 = 8;
    work->field_954 = work->field_9AC;

    if (work->field_9B0 < 1000)
    {
        work->field_960 = 2;
        if (s18a_liq_act_800CCA20(work->field_9A0, work->field_9AC))
        {
            work->field_964 = 11;
        }
        else
        {
            work->field_964 = 10;
        }
        work->field_968 = 0;
    }
    else if (GM_PlayerStatus & PLAYER_ATTACK)
    {
        work->field_960 = 2;
        work->field_964 = 33;
        work->field_968 = 0;
        work->field_97C = 0;
        work->field_958 = 0;
    }
    else if (work->field_968 > 90)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CDFCC(LiquidWork *work)
{
    int limit;

    limit = 15;
    if ((GM_PlayerStatus & PLAYER_ACT_ONLY) && GM_Vitality > 40)
    {
        work->field_960 = 3;
        work->field_964 = 17;
        work->field_97C = 0;
        work->field_968 = 0;
        work->field_958 = 0;
        return;
    }

    work->field_950 = 5;
    printf(" a_count = %d \n", work->field_980);

    if (work->field_97C > limit)
    {
        if (work->field_980 & 1)
        {
            work->field_960 = 2;
            work->field_964 = 8;
        }
        else
        {
            work->field_960 = 5;
            work->field_964 = 20;
        }
        work->field_97C = 0;
        work->field_968 = 0;
        work->field_958 = 0;
        work->field_980++;
    }
    else if (work->field_9B0 < 500)
    {
        work->field_960 = 5;
        work->field_964 = 22;
        work->field_97C = 0;
        work->field_968 = 0;
        work->field_958 = 0;
        work->field_980++;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CE0F8(LiquidWork *work)
{
    work->field_950 = 3;
    work->field_954 = work->field_9AC;

    if (GM_PlayerAction == 2 || GM_PlayerAction == 5 || GM_PlayerAction == 8 || !(GM_PlayerStatus & PLAYER_ACT_ONLY))
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CE170(LiquidWork *work)
{
    int time;

    work->field_950 = 5;
    work->field_954 = work->field_9AC;

    switch (GM_GameLevel)
    {
    case 1:
        time = 8;
        break;
    case 2:
    case 3:
        time = 2;
        break;
    default:
        time = 10;
        break;
    }

    if (work->field_968 == time)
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
    case 1:
        time = 12;
        break;
    case 2:
    case 3:
        time = 5;
        break;
    default:
        time = 15;
        break;
    }

    if (work->field_968 > time)
    {
        if (work->field_9B0 < 2000)
        {
            if (GM_PlayerStatus & PLAYER_GROUND)
            {
                work->field_964 = 27;
            }
            else if (s18a_dword_800C3494 != 0)
            {
                work->field_964 = 26;
            }
            else if (work->field_9B0 > 1000 || (work->control.mov.vy & 1))
            {
                work->field_964 = 25;
            }
            else
            {
                work->field_964 = 28;
            }
        }
        else if (!(GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND)))
        {
            work->field_964 = 20;
        }
        else
        {
            work->field_960 = 2;
            work->field_964 = 8;
        }

        work->field_97C = 0;
        work->field_968 = 0;
        work->field_980 = 0;
    }
    else if (work->field_980 >= 2 && (GM_PlayerStatus & PLAYER_ATTACK))
    {
        work->field_964 = 16;
        work->field_968 = 0;
        work->field_97C = 0;
        work->field_958 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CE314(LiquidWork *work)
{
    work->field_950 = 5;
    work->field_954 = work->field_9AC;

    if (work->field_968 == 10)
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

    if (work->field_968 >= 16)
    {
        if (GM_PlayerStatus & PLAYER_GROUND)
        {
            work->field_964 = 27;
        }
        else if (s18a_dword_800C3498 != 0)
        {
            work->field_964 = 26;
        }
        else if (work->field_9B0 > 1000)
        {
            work->field_964 = 25;
        }
        else
        {
            work->field_964 = 28;
        }

        work->field_97C = 0;
        work->field_968 = 0;
    }
    else if (GM_PlayerStatus & PLAYER_ATTACK)
    {
        work->field_964 = 16;
        work->field_968 = 0;
        work->field_97C = 0;
        work->field_958 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CE3F8(LiquidWork *work)
{
    work->field_950 = 5;
    work->field_954 = work->field_9AC;

    if (work->field_968 == 3)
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

    if (work->field_968 >= 9)
    {
        if (work->field_9B0 < 2000)
        {
            if (GM_PlayerStatus & PLAYER_GROUND)
            {
                work->field_964 = 27;
            }
            else if (s18a_dword_800C349C != 0)
            {
                work->field_964 = 26;
            }
            else
            {
                work->field_964 = 22;
            }
        }
        else if (!(GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND)))
        {
            work->field_964 = 20;
        }

        work->field_97C = 0;
        work->field_968 = 0;
        work->field_980 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CE4CC(LiquidWork *work)
{
    work->field_950 = 8;

    if (!(GM_PlayerStatus & PLAYER_ATTACK))
    {
        work->field_968++;
    }

    if (work->field_968 > 4)
    {
        if (work->field_9B0 > 1000)
        {
            work->field_964 = 25;
        }
        else
        {
            work->field_964 = 28;
        }
        work->field_968 = 0;
    }
}

void s18a_liq_act_800CE530(LiquidWork *work)
{
    work->field_950 = 8;

    if (!(GM_PlayerStatus & PLAYER_ATTACK))
    {
        work->field_968++;
    }

    if (work->field_968 > 4)
    {
        work->field_960 = 5;
        work->field_964 = 18;
        work->field_968 = 0;
    }
}

void s18a_liq_act_800CE584(LiquidWork *work)
{
    if (work->field_968 == 0)
    {
        work->field_950 = 25;
        work->control.rot.vy = work->field_9AC;
        work->field_968++;
    }
    else if (work->field_940 != 0 && work->field_968 >= 11)
    {
        if ((GM_PlayerStatus & PLAYER_ACT_ONLY) && GM_Vitality >= 41)
        {
            work->field_960 = 3;
            work->field_964 = 17;
        }
        else
        {
            work->field_960 = 3;
            work->field_964 = 14;
        }

        work->field_97C = 0;
        work->field_968 = 0;
        work->field_958 = 0;
    }
    else
    {
        work->field_950 = 25;
        work->field_968++;
    }
}

void s18a_liq_act_800CE634(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 28;
        work->field_968++;
    }
}

void s18a_liq_act_800CE674(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 28;
        work->field_968++;
    }
}

void s18a_liq_act_800CE6B4(LiquidWork *work)
{
    if (work->field_968 == 0 && work->proc_e >= 0)
    {
        GCL_ExecProc(work->proc_e, NULL);
    }

    work->field_950 = 29;
    work->field_968++;
}

void s18a_liq_act_800CE710(LiquidWork *work)
{
    s18a_liq_act_800CC800(work);

    if (s18a_liq_act_800CC8F0(work, 2000))
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CE770(LiquidWork *work)
{
    int area;
    SVECTOR *mov;

    mov = &work->control.mov;

    if (work->field_968 == 0)
    {
        area = s18a_liq_act_800CC96C(mov);
        if (area < 0)
        {
            work->field_960 = 1;
            work->field_964 = 3;
            work->field_97C = 0;
            work->field_968 = 0;
            return;
        }

        if (GM_PlayerPosition.vx & 1)
        {
            work->field_990 = s18a_dword_800C339C[area];
        }
        else
        {
            work->field_990 = s18a_dword_800C33DC[area];
        }

        work->field_994 = 0;
        s18a_liq_act_800CC830(work);
    }

    if (s18a_liq_act_800CC8F0(work, 300))
    {
        if (work->field_994 == 0)
        {
            work->field_994 = 1;
            s18a_liq_act_800CC830(work);
        }
        else
        {
            work->field_960 = 1;
            work->field_964 = 3;
            work->field_97C = 0;
            work->field_968 = 0;
            return;
        }
    }

    work->field_968++;
}

void s18a_liq_act_800CE858(LiquidWork *work)
{
    int area;

    if (work->field_968 == 0)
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
        work->field_954 = 2048;
    }
    else if (s18a_liq_act_800CC8F0(work, 300))
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_968 = 0;
        return;
    }

    work->field_968++;
}

void s18a_liq_act_800CE93C(LiquidWork *work)
{
    work->field_954 = work->field_9AC;

    if (work->field_9B0 < 1000)
    {
        work->field_960 = 5;
        work->field_964 = 27;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CE97C(LiquidWork *work)
{
    if (GM_PlayerAction == 2 || GM_PlayerAction == 5 || GM_PlayerAction == 8 || !(GM_PlayerStatus & PLAYER_ACT_ONLY))
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }

    work->field_954 = work->field_9AC;

    if (work->field_9B0 < 1300)
    {
        work->field_960 = 5;
        work->field_964 = 27;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CEA0C(LiquidWork *work)
{
    int      area;
    SVECTOR *mov;

    mov = &work->control.mov;

    if (work->field_968 == 0)
    {
        area = s18a_liq_act_800CC96C(mov);
        printf(" area = %d\n", area);
        if (area < 0)
        {
            work->field_960 = 2;
            work->field_964 = 9;
            work->field_968 = 0;
            return;
        }

        work->field_990 = s18a_liq_act_800CCCE0(area, mov);
        work->field_994 = 0;
        s18a_liq_act_800CC830(work);
    }

    if (s18a_liq_act_800CC8F0(work, 300))
    {
        if (work->field_994 == 0)
        {
            work->field_994 = 1;
            s18a_liq_act_800CC830(work);
        }
        else
        {
            work->field_960 = 2;
            work->field_964 = 9;
            work->field_968 = 0;
            return;
        }
    }

    work->field_968++;
}

void s18a_liq_act_800CEAEC(LiquidWork *work)
{
    if (work->field_968 >= 7 || !(GM_PlayerStatus & PLAYER_ATTACK))
    {
        work->field_960 = 2;
        if (s18a_liq_act_800CCA20(work->field_9A0, work->field_9AC))
        {
            work->field_964 = 11;
        }
        else
        {
            work->field_964 = 10;
        }
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 9;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CEB78(LiquidWork *work)
{
    work->field_950 = 14;
    work->field_954 = work->field_9AC;

    if (work->field_940 != 0)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CEBC4(LiquidWork *work)
{
    int n;
    int limit;

    switch (GM_GameLevel)
    {
    case 2:
    case 3:
        work->field_950 = 7;
        break;
    default:
        work->field_950 = 5;
        break;
    }

    work->field_954 = work->field_9AC;

    if (GM_PlayerStatus & PLAYER_ACT_ONLY)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }

    if (work->field_968 == 0)
    {
        switch (GM_GameLevel)
        {
        case 1:
        case 2:
        case 3:
            n = work->field_980 + 2;
            break;
        default:
            n = work->field_980 + 1;
            break;
        }

        if (work->control.mov.vy % n > 0 || n > 2)
        {
            work->field_960 = 5;
            work->field_964 = 18;
            work->field_97C = 0;
            work->field_968 = 0;
            return;
        }
    }

    switch (GM_GameLevel)
    {
    case 1:
        limit = 3;
        break;
    case 2:
    case 3:
        limit = 1;
        break;
    default:
        limit = 5;
        break;
    }

    if (work->field_968 > limit)
    {
        if (GM_PlayerPosition.vy & 1)
        {
            work->field_964 = 10;
        }
        else
        {
            work->field_964 = 11;
        }
        work->field_968 = 0;
        work->field_980++;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CED40(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_964 = 12;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 14;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CED80(LiquidWork *work)
{
    if (work->field_968 >= 11)
    {
        work->field_960 = 5;
        work->field_964 = 25;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 10;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CEDCC(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_964 = 12;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 15;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CEE0C(LiquidWork *work)
{
    if (work->field_968 >= 11)
    {
        work->field_960 = 5;
        work->field_964 = 25;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 11;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CEE58(LiquidWork *work)
{
    work->field_950 = 12;
    work->field_954 = work->field_9AC;

    if (work->field_9B0 < 3000)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else if (work->field_9B0 > 8000)
    {
        work->field_960 = 3;
        work->field_964 = 13;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CEEBC(LiquidWork *work)
{
    work->field_950 = 12;
    work->field_954 = work->field_9AC;

    if (work->field_9B0 < 2000)
    {
        printf("go tekken 1");
        work->field_960 = 5;
        work->field_964 = 19;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CEF30(LiquidWork *work)
{
    work->field_950 = 12;
    work->field_954 = work->field_9AC;

    if (work->field_9B0 < 2000)
    {
        work->field_964 = 12;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CEF70(LiquidWork *work)
{
    work->field_950 = 12;
    work->field_954 = work->field_9AC;

    if (work->field_9B0 < 1500)
    {
        if (GV_Time & 1)
        {
            work->field_960 = 3;
            work->field_964 = 14;
        }
        else
        {
            work->field_960 = 5;
            work->field_964 = 18;
        }
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CEFE4(LiquidWork *work)
{
    work->field_954 = work->field_9AC;

    if (work->field_9B0 < 6000)
    {
        work->field_950 = 12;
    }

    if (GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND))
    {
        if (work->field_9B0 < 1500)
        {
            work->field_960 = 5;
            work->field_964 = 27;
            work->field_97C = 0;
            work->field_968 = 0;
            return;
        }
    }
    else if (work->field_9B0 < 1500)
    {
        work->field_960 = 5;
        work->field_964 = 21;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }

    if (work->field_968 > 600)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CF090(LiquidWork *work)
{
    work->field_950 = 13;
    work->field_954 = work->field_9AC;

    if (work->field_940 != 0 && work->field_9B0 > 3000)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CF0EC(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 5;
        work->field_964 = 20;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 13;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF138(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 13;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF184(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 13;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF1CC(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 13;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF214(LiquidWork *work)
{
    int hard;

    if (work->field_940 != 0 || work->field_968 >= 61)
    {
        printf("phase2 life = %d \n", work->life);
        if (work->life < 64)
        {
            work->field_95C = 4;
            work->field_960 = 1;
            work->field_964 = 3;
        }
        else
        {
            switch (GM_GameLevel)
            {
            case 2:
            case 3:
                hard = 1;
                break;
            default:
                hard = 0;
                break;
            }

            if (work->field_99C == 1 || hard)
            {
                work->field_960 = 5;
                work->field_964 = 28;
            }
            else if (s18a_liq_act_800CCD5C(&work->control.mov))
            {
                work->field_960 = 3;
                work->field_964 = 14;
            }
            else
            {
                work->field_960 = 2;
                work->field_964 = 9;
            }
        }
        work->field_99C = 0;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        if (work->field_9B8 == 4)
        {
            work->field_99C = 0;
        }
        work->field_968++;
    }
}

void s18a_liq_act_800CF338(LiquidWork *work)
{
    if (work->field_940 != 0 || work->field_968 >= 61)
    {
        s18a_dword_800C3490++;
        if (work->life < 180)
        {
            s18a_dword_800C3480 = 0;
            work->field_95C = 2;
        }
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CF3B0(LiquidWork *work)
{
    if (work->field_940 != 0 || work->field_968 >= 61)
    {
        if (work->field_99C == 1)
        {
            work->field_960 = 5;
            work->field_964 = 22;
        }
        else if (s18a_liq_act_800CCD5C(&work->control.mov))
        {
            work->field_960 = 3;
            work->field_964 = 14;
        }
        else
        {
            work->field_960 = 2;
            work->field_964 = 9;
        }
        work->field_99C = 0;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        if (work->field_9B8 == 4)
        {
            work->field_99C = 0;
        }
        work->field_968++;
    }
}

void s18a_liq_act_800CF470(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 13;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 22;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF4BC(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 23;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF508(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 23;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF554(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        if ((GM_PlayerStatus & PLAYER_ACT_ONLY) && GM_Vitality >= 41)
        {
            work->field_960 = 3;
            work->field_964 = 17;
        }
        else
        {
            work->field_960 = 3;
            work->field_964 = 14;
        }
        work->field_97C = 0;
        work->field_968 = 0;
        work->field_958 = 0;
    }
    else
    {
        work->field_950 = 23;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF5DC(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 23;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF628(LiquidWork *work)
{
    if (work->field_968 > 0 && work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 26;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF684(LiquidWork *work)
{
    if (work->field_968 > 0 && work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 26;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF6E0(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 26;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF72C(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 15;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 24;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF778(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        if (work->field_9B0 < 1000)
        {
            work->field_960 = 2;
            work->field_964 = 9;
        }
        else
        {
            work->field_960 = 3;
            work->field_964 = 15;
        }
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 20;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF7E4(LiquidWork *work)
{
    if (work->field_968 > 0 && work->field_940 != 0)
    {
        work->field_964 = 29;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 20;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF838(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 20;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF884(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        if (work->field_9B0 < 1000)
        {
            work->field_960 = 2;
            work->field_964 = 9;
        }
        else
        {
            work->field_960 = 3;
            work->field_964 = 15;
        }
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 19;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF8F0(LiquidWork *work)
{
    if (work->field_968 > 0 && work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 19;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF94C(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 19;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF998(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 18;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CF9E4(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        if (work->field_9B0 < 1000)
        {
            work->field_960 = 2;
            work->field_964 = 9;
        }
        else
        {
            work->field_960 = 3;
            work->field_964 = 15;
        }
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 18;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CFA50(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 20;
        work->field_968++;
    }
}

void s18a_liq_act_800CFA90(LiquidWork *work)
{
    if (work->field_968 > 0 && work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 27;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CFAEC(LiquidWork *work)
{
    if (work->field_968 > 0 && work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 27;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CFB48(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 27;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CFB94(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 21;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CFBE0(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_964 = 29;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 21;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CFC24(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 1;
        work->field_964 = 2;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 21;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CFC70(LiquidWork *work)
{
    if (work->field_940 != 0)
    {
        work->field_95C = 3;
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 30;
        work->field_968++;
    }
}

void s18a_liq_act_800CFCB4(LiquidWork *work)
{
    int time;

    work->field_950 = 5;
    work->field_954 = work->field_9AC;

    switch (GM_GameLevel)
    {
    case 1:
        time = 10;
        break;
    case 2:
        time = 5;
        break;
    case 3:
        work->field_950 = 7;
        time = 2;
        break;
    default:
        time = 15;
        break;
    }

    if (work->field_968 > time)
    {
        work->field_960 = 2;
        work->field_964 = 8;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

void s18a_liq_act_800CFD54(LiquidWork *work)
{
    if (work->field_968 >= 4)
    {
        if (GM_PlayerStatus & (PLAYER_ACT_ONLY | PLAYER_DAMAGED))
        {
            s18a_liq_act_800CCE24(work, 0);
        }
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 3;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

void s18a_liq_act_800CFDDC(LiquidWork *work)
{
    switch (work->field_964)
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
