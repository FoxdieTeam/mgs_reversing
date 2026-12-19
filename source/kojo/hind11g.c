/******************************************************************************
 * System   : METALGEAR^3 for PlayStation
 * Computer : PlayStation
 * OS       : PlayStation
 * Compiler : psyq
 * Module   : 
 */

/******************************************************************************
 * included
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "common.h"
#include "hind.h"

#include "mts.h"
#include "takabe/cinema.h"

/*---------------------------------------------------------------------------*/

static void s11g_hind_800D46B8(SVECTOR *pos, int se_id)
{
    GM_SeSetMode(pos, se_id, GM_SEMODE_BOMB);
}

static void s11g_hind_800D46D8(LPHINDACT lpAct, int index)
{
    if (lpAct->field_94C != 1 && lpAct->field_930 == 0)
    {
        if (GM_StreamStatus() == -1)
        {
            GM_VoxStream(lpAct->vox_ids[index], 0);
        }
    }
}

static void s11g_hind_800D4744(LPHINDACT lpAct)
{
    if (lpAct->field_94C != 1 && lpAct->field_930 == 0)
    {
        lpAct->field_5F0 = 90;
        NewCinemaScreen(90, 0);

        lpAct->field_A70 = lpAct->body.objs->def->models[2].verts;
        lpAct->body.objs->def->models[2].verts = lpAct->field_970;

        lpAct->last_item = GM_Item;
        lpAct->last_weapon = GM_Weapon;

        if (GM_Item == IT_Scope  ||
            GM_Item == IT_Camera ||
            GM_Item == IT_NVG    ||
            GM_Item == IT_ThermG)
        {
            GM_Item = IT_None;
        }

        if (GM_Weapon == WP_Rifle ||
            GM_Weapon == WP_Stinger)
        {
            GM_Weapon = WP_None;
        }

        switch (lpAct->field_8C4++ % 4)
        {
        case 0:
            s11g_hind_800D46D8(lpAct, 0);
            break;
        case 1:
            s11g_hind_800D46D8(lpAct, 1);
            break;
        case 2:
            s11g_hind_800D46D8(lpAct, 2);
            break;
        case 3:
            s11g_hind_800D46D8(lpAct, 3);
            break;
        }

        if (lpAct->control.mov.vx <= 0)
        {
            lpAct->field_5D8 = 1;
        }
        else
        {
            lpAct->field_5D8 = -1;
        }
    }
}

static void s11g_hind_800D48E8(LPHINDACT lpAct)
{
    lpAct->field_62C.vx = GM_PlayerPosition.vx + GV_RandS(2) * 500;
    lpAct->field_62C.vy = GM_PlayerPosition.vy + GV_RandS(2) * 500;
    lpAct->field_62C.vz = GM_PlayerPosition.vz + GV_RandS(2) * 500;
}

static int s11g_hind_800D4990(LPHINDACT lpAct)
{
    SVECTOR midpoint;

    midpoint.vx = (GM_PlayerPosition.vx + lpAct->field_63C.vx) / 2;
    midpoint.vy = (GM_PlayerPosition.vy + lpAct->field_63C.vy) / 2;
    midpoint.vz = (GM_PlayerPosition.vz + lpAct->field_63C.vz) / 2;

    return HZD_OnlineHazardCheck(lpAct->control.map->hzd, &GM_PlayerPosition, &midpoint, HZD_CHK_FIX, HZD_SEG_NO_PLAYER) != 0;
}

static void s11g_hind_800D4A24(long *vec, long *pos, long *old, int len)
{
    int interp;

    interp = (*vec * (len - 1) + *pos) / len;
    *old = *vec - interp;
    *vec = interp;
}

static void s11g_hind_800D4A80(VECTOR *vec, VECTOR *pos, int len)
{
    vec->vx = (vec->vx * (len - 1) + pos->vx) / len;
    vec->vy = (vec->vy * (len - 1) + pos->vy) / len;
    vec->vz = (vec->vz * (len - 1) + pos->vz) / len;
}

static void s11g_hind_800D4B68(SVECTOR *vec, SVECTOR *pos, int len)
{
    SVECTOR diff;
    int     interp;

    interp = len - 1;

    vec->vx &= 0xFFF;
    vec->vy &= 0xFFF;
    vec->vz &= 0xFFF;

    pos->vx &= 0xFFF;
    pos->vy &= 0xFFF;
    pos->vz &= 0xFFF;

    diff.vx = pos->vx - vec->vx;
    diff.vy = pos->vy - vec->vy;
    diff.vz = pos->vz - vec->vz;

    if (diff.vx >= 2048)
    {
        vec->vx += 4096;
    }

    if (diff.vy >= 2048)
    {
        vec->vy += 4096;
    }

    if (diff.vz >= 2048)
    {
        vec->vz += 4096;
    }

    if (diff.vx <= -2048)
    {
        pos->vx += 4096;
    }

    if (diff.vy <= -2048)
    {
        pos->vy += 4096;
    }

    if (diff.vz <= -2048)
    {
        pos->vz += 4096;
    }

    vec->vx = (vec->vx * interp + pos->vx) / len;
    vec->vy = (vec->vy * interp + pos->vy) / len;
    vec->vz = (vec->vz * interp + pos->vz) / len;
}

static void s11g_hind_800D4DD0(LPHINDACT lpAct)
{
    switch (lpAct->field_5C8)
    {
    case 0:
        lpAct->field_5C8 = 1;
        lpAct->field_5E4 = 8;
        lpAct->field_60C = lpAct->field_4BC;
        /* fallthrough */
    case 1:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D4A80(&lpAct->field_5FC, &lpAct->field_60C, 16);
        }
        else
        {
            lpAct->field_5C8 = 2;
            lpAct->field_5E4 = GV_RandU(16) + 60;
            lpAct->field_60C = lpAct->field_4BC;
            lpAct->field_60C.vy = 20000;
        }
        break;
    case 2:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D4A80(&lpAct->field_5FC, &lpAct->field_60C, 64);
        }
        else
        {
            lpAct->field_8CC = 1;
            lpAct->field_5C8 = 3;
            lpAct->field_5E4 = GV_RandU(32) + 90;
            lpAct->field_5E8 = GV_RandU(2);

            if (lpAct->field_60C.vx < 0)
            {
                lpAct->field_60C.vx = GV_RandU(16384) + 55000;
                lpAct->field_60C.vy = GV_RandU(4096) + 20000;
                lpAct->field_60C.vz = 8000 - GV_RandU(4096);
            }
            else
            {
                lpAct->field_60C.vx = -(GV_RandU(16384) + 55000);
                lpAct->field_60C.vy = 20000;
                lpAct->field_60C.vz = 12000 - GV_RandU(4096);
            }

            lpAct->field_61C = lpAct->field_60C;
        }
        break;
    case 3:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D4A80(&lpAct->field_5FC, &lpAct->field_60C, 128);
        }
        else
        {
            if (lpAct->field_5E8 < 0)
            {
                lpAct->field_5C8 = 4;
                lpAct->field_5E4 = GV_RandU(128) + 128;

                if (lpAct->field_60C.vx < 0)
                {
                    lpAct->field_60C.vx = -20000;
                }

                if (lpAct->field_60C.vx > 0)
                {
                    lpAct->field_60C.vx = 20000;
                }

                lpAct->field_60C.vy = 7000;
                lpAct->field_60C.vz = GM_PlayerPosition.vz + GV_RandS(4096);
                if (lpAct->field_60C.vz > 12000)
                {
                    lpAct->field_60C.vz = 12000 - GV_RandS(4096);
                }
            }
            else
            {
                lpAct->field_5C8 = 3;
                lpAct->field_5E4 = GV_RandU(16) + 10;
                lpAct->field_60C.vx = lpAct->field_61C.vx + GV_RandS(8192);
                lpAct->field_60C.vy = lpAct->field_61C.vy + GV_RandS(8192);
                lpAct->field_60C.vz = lpAct->field_61C.vz + GV_RandS(8192);
            }

            lpAct->field_5E8--;
        }
        break;
    case 4:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D4A80(&lpAct->field_5FC, &lpAct->field_60C, 32);
        }
        else
        {
            lpAct->field_5C4 = 2;
            lpAct->field_5C8 = 0;
        }
        break;
    }
}

static void s11g_hind_800D50F0(LPHINDACT lpAct)
{
    switch (lpAct->field_5C8)
    {
    case 0:
        lpAct->field_5C8 = 1;
        lpAct->field_5E4 = 8;
        lpAct->field_60C = lpAct->field_4BC;
        /* fallthrough */
    case 1:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D4A80(&lpAct->field_5FC, &lpAct->field_60C, 16);
        }
        else
        {
            lpAct->field_5C8 = 2;
            lpAct->field_5E4 = GV_RandU(16) + 60;
            lpAct->field_60C = lpAct->field_4BC;
            lpAct->field_60C.vy = 20000;
        }
        break;
    case 2:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D4A80(&lpAct->field_5FC, &lpAct->field_60C, 64);
        }
        else
        {
            lpAct->field_5C8 = 3;
            lpAct->field_5E4 = GV_RandU(32) + 150;
            lpAct->field_5E8 = (GV_RandU(4) * 2) + 8;
            lpAct->field_60C.vx = GV_RandS(4096) + 2000;
            lpAct->field_60C.vy = GV_RandU(1024) + 9000;
            lpAct->field_60C.vz = GV_RandS(2048) - 15000;
        }
        break;
    case 3:
        if ((lpAct->field_5D4 == 1) && (GM_PlayerStatus & PLAYER_INVINCIBLE))
        {
            lpAct->field_5D4 = 0;
            lpAct->field_5C4 = 0;
            lpAct->field_5C8 = 0;
            s11g_hind_800D4744(lpAct);
        }
        else if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D4A80(&lpAct->field_5FC, &lpAct->field_60C, 128);
        }
        else
        {
            switch (lpAct->field_8C0++ % 4)
            {
            case 0:
                s11g_hind_800D46D8(lpAct, 4);
                break;
            case 1:
                s11g_hind_800D46D8(lpAct, 5);
                break;
            case 2:
                s11g_hind_800D46D8(lpAct, 6);
                break;
            case 3:
                s11g_hind_800D46D8(lpAct, 7);
                break;
            }

            if (GV_RandU(4) != 0)
            {
                if (!(lpAct->field_5E8 & 1) && (lpAct->field_5EC < 0))
                {
                    s11g_hind_800D48E8(lpAct);
                    lpAct->field_5D4 = 1;
                }
                else
                {
                    lpAct->field_5D4 = 0;
                    lpAct->field_954 = GV_RandU(8) + 8;
                }

                lpAct->field_5C8 = 3;
                lpAct->field_5E4 = GV_RandU(32) + 150;
                lpAct->field_60C.vx = GV_RandS(4096) + 2000;
                lpAct->field_60C.vy = GV_RandU(4096) + 12000;
                lpAct->field_60C.vz = GV_RandS(2048) - 2000;
            }
            else
            {
                lpAct->field_5D4 = 0;
                lpAct->field_954 = GV_RandU(8) + 8;
                lpAct->field_5C4 = 0;
                lpAct->field_5C8 = 0;
            }

            lpAct->field_5E8--;
        }
        break;
    }
}

static void s11g_hind_800D5420(LPHINDACT lpAct)
{
    switch (lpAct->field_5C8)
    {
    case 0:
        lpAct->field_5C8 = 1;
        lpAct->field_5E4 = 8;
        lpAct->field_60C = lpAct->field_4BC;
        lpAct->field_61C = lpAct->field_4BC;
        lpAct->field_5E8 = GV_RandU(4) + 4;
        s11g_hind_800D48E8(lpAct);
        /* fallthrough */
    case 1:
        if ((lpAct->field_5D4 == 1) && (GM_PlayerStatus & PLAYER_DAMAGED) && (lpAct->field_5EC < 0))
        {
            lpAct->field_5D4 = 0;
            lpAct->field_954 = GV_RandU(2) + 4;
            lpAct->field_5E4 = -1;
            lpAct->field_5E8 = -1;
            lpAct->field_5EC = 60;
            s11g_hind_800D4744(lpAct);
        }

        if (lpAct->field_5E4 <= 0)
        {
            lpAct->field_61C.vy += 1500;
            if (lpAct->field_61C.vy > 8000)
            {
                lpAct->field_61C.vy = GV_RandS(4096) + 5000;
            }

            if ((lpAct->field_5E8 < 0) || s11g_hind_800D4990(lpAct))
            {
                if (GV_RandU(2) == 0)
                {
                    lpAct->field_5D4 = 0;
                    lpAct->field_954 = GV_RandU(4) + 4;

                    if (GV_RandU(8) == 0)
                    {
                        switch (GV_RandU(8))
                        {
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                        case 4:
                        case 5:
                            s11g_hind_800D46D8(lpAct, 11);
                            break;
                        case 6:
                            s11g_hind_800D46D8(lpAct, 12);
                            break;
                        case 7:
                            s11g_hind_800D46D8(lpAct, 16);
                            break;
                        }
                    }

                    if (GV_RandU(8))
                    {
                        lpAct->field_5C4 = 0;
                        lpAct->field_5C8 = 0;
                    }
                    else
                    {
                        lpAct->field_5C4 = 1;
                        lpAct->field_5C8 = 0;
                    }
                }
                else
                {
                    switch (GV_RandU(4))
                    {
                    case 0:
                        s11g_hind_800D46D8(lpAct, 10);
                        break;
                    case 1:
                        s11g_hind_800D46D8(lpAct, 9);
                        break;
                    }

                    lpAct->field_5C8 = 2;
                    lpAct->field_5E4 = GV_RandU(32) + 60;
                    lpAct->field_60C.vx = lpAct->field_61C.vx;
                    lpAct->field_60C.vy = lpAct->field_61C.vy + GV_RandU(4096);
                    lpAct->field_60C.vz = GM_PlayerPosition.vz + GV_RandS(8192);
                    if (lpAct->field_60C.vz > 12000)
                    {
                        lpAct->field_60C.vz = 12000 - GV_RandS(4096);
                    }
                }
            }
            else
            {
                if (!(lpAct->field_5E8 & 0x1) && (lpAct->field_5EC < 0))
                {
                    s11g_hind_800D48E8(lpAct);
                    lpAct->field_5D4 = 1;
                }
                else
                {
                    lpAct->field_5D4 = 0;
                    lpAct->field_954 = GV_RandU(4) + 4;
                }

                lpAct->field_5C8 = 1;
                lpAct->field_5E4 = GV_RandU(32) + 60;
                lpAct->field_60C.vx = lpAct->field_61C.vx;
                lpAct->field_60C.vy = lpAct->field_61C.vy + GV_RandS(2048);
                lpAct->field_60C.vz = GM_PlayerPosition.vz + GV_RandS(8192);
                if (lpAct->field_60C.vz > 12000)
                {
                    lpAct->field_60C.vz = 12000 - GV_RandS(4096);
                }
            }

            lpAct->field_5E8--;
        }
        else
        {
            s11g_hind_800D4A80(&lpAct->field_5FC, &lpAct->field_60C, 128);
        }
        break;
    case 2:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D4A80(&lpAct->field_5FC, &lpAct->field_60C, 128);
            return;
        }
        else
        {
            lpAct->field_5C8 = 1;
            lpAct->field_5E4 = GV_RandU(32) + 60;
            lpAct->field_5E8 = GV_RandU(2) + 2;
            lpAct->field_60C.vx = lpAct->field_61C.vx;
            lpAct->field_60C.vy = lpAct->field_61C.vy - GV_RandU(8192);
            lpAct->field_60C.vz = GM_PlayerPosition.vz + GV_RandS(8192);
            if (lpAct->field_60C.vz > 12000)
            {
                lpAct->field_60C.vz = 12000 - GV_RandS(4096);
            }
        }
        break;
    }
}

/*---------------------------------------------------------------------------*/

void s11g_hind_800D5820(LPHINDACT lpAct)
{
    SVECTOR rot;
    SVECTOR sp18;
    SVECTOR turn;
    SVECTOR pos;
    int     dx, dz;
    long    sp30;
    long    sp34;
    int     time;

    if (lpAct->field_938 == 1)
    {
        s11g_hind_800D46D8(lpAct, 8);
        GV_DestroyActor(&lpAct->actor);
    }

    lpAct->field_62C.vx = GM_PlayerPosition.vx;
    lpAct->field_62C.vy = GM_PlayerPosition.vy;
    lpAct->field_62C.vz = GM_PlayerPosition.vz;

    lpAct->field_5E0++;
    lpAct->field_5E4--;
    lpAct->field_5EC--;

    lpAct->field_8BC = GM_StreamStatus();

    switch (lpAct->field_5C4)
    {
    case 0:
        s11g_hind_800D4DD0(lpAct);
        break;
    case 1:
        s11g_hind_800D50F0(lpAct);
        break;
    case 2:
        s11g_hind_800D5420(lpAct);
        break;
    }

    time = lpAct->field_5E0;
    lpAct->field_5FC.vy += (rsin(time * 64) - rsin((time - 1) * 64)) / 2;
    lpAct->field_5FC.vx += rsin(time * 23) - rsin((time - 1) * 23);
    lpAct->field_5FC.vz += rsin(time * 32) - rsin((time - 1) * 32);

    if (GM_GameStatus & STATE_BEHIND_CAMERA)
    {
        pos.vx = (GM_RenderCamera.position.vx * 7 + lpAct->field_4BC.vx) / 8;
        pos.vy = GM_RenderCamera.position.vy;
        pos.vz = (GM_RenderCamera.position.vz * 7 + lpAct->field_4BC.vz) / 8;
    }
    else
    {
        pos.vx = (GM_PlayerPosition.vx * 7 + lpAct->field_4BC.vx) / 8;
        pos.vy = GM_PlayerPosition.vy;
        pos.vz = (GM_PlayerPosition.vz * 7 + lpAct->field_4BC.vz) / 8;
    }

    s11g_hind_800D4A24(&lpAct->field_4BC.vx, &lpAct->field_5FC.vx, &sp30, 40);
    turn.vx = sp30;

    s11g_hind_800D4A24(&lpAct->field_4BC.vy, &lpAct->field_5FC.vy, &sp34, 26);
    turn.vy = 0;

    s11g_hind_800D4A24(&lpAct->field_4BC.vz, &lpAct->field_5FC.vz, &sp30, 40);
    turn.vz = -sp30;

    dx = (GM_PlayerPosition.vx - lpAct->field_4BC.vx) >> 1;
    dz = (GM_PlayerPosition.vz - lpAct->field_4BC.vz) >> 1;

    sp18.vy = ratan2(dx, dz) & 0xFFF;
    sp18.vx = 0;
    sp18.vz = 0;

    s11g_hind_800D4B68(&lpAct->control.turn, &sp18, 128);

    rot.vx = 0;
    rot.vy = lpAct->control.rot.vy;
    rot.vz = 0;

    DG_SetPos2(&DG_ZeroVector, &rot);
    DG_PutVector(&turn, &turn, 1);

    lpAct->control.turn.vx = turn.vz;
    lpAct->control.turn.vz = turn.vx;

    lpAct->body.rots[1].vy -= lpAct->field_4B4;
    if (lpAct->body.rots[1].vy < 0)
    {
        lpAct->body.rots[1].vy += 4096;
    }

    lpAct->body.rots[2].vx -= lpAct->field_4B8;
    if (lpAct->body.rots[2].vx < 0)
    {
        lpAct->body.rots[2].vx += 4096;
    }

    if ((mts_get_tick_count() - lpAct->last_time) >= 8)
    {
        lpAct->last_time = mts_get_tick_count();

        if (lpAct->field_930 == 0)
        {
            if (lpAct->field_5F0 > 0)
            {
                GM_SeSet2(0, 63, 181);
            }
            else
            {
                switch (lpAct->field_8CC)
                {
                case 0:
                    s11g_hind_800D46B8(&pos, 181);
                    break;
                case 1:
                    lpAct->field_8CC = 2;
                    GM_SeSet2(0, 127, 179);
                    s11g_hind_800D46B8(&pos, 181);
                    break;
                case 2:
                    lpAct->field_8CC = 3;
                    s11g_hind_800D46B8(&pos, 182);
                    break;
                case 3:
                    lpAct->field_8CC = 4;
                    s11g_hind_800D46B8(&pos, 183);
                    break;
                case 4:
                    lpAct->field_8CC = 0;
                    s11g_hind_800D46B8(&pos, 184);
                    break;
                }
            }
        }
        else
        {
            GM_SeSet2(0, 8, 181);
        }
    }

    if (lpAct->field_958 == 0 && (mts_get_tick_count() - lpAct->last_time2) >= 4)
    {
        lpAct->last_time2 =  mts_get_tick_count();

        if (lpAct->field_930 == 0 && lpAct->field_5D4 == 1)
        {
            s11g_hind_800D46B8(&pos, 177);
        }
    }
}
