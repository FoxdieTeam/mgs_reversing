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
#include "bullet/blast.h"
#include "okajima/blurpure.h"
#include "okajima/spark.h"
#include "takabe/cinema.h"
#include "takabe/fadeio.h"
#include "takabe/spark2.h"

/*---------------------------------------------------------------------------*/

extern int amissile_alive_8009F490;

extern void AN_Blast_Rand( SVECTOR *pos );
extern void AN_BlackSmoke2( SVECTOR *pos, SVECTOR *speed, int index, int script );
extern void *NewBlastoff( SVECTOR *arg0, int arg1, int arg2, int *arg3 );

static inline int RandBase(int range, int base)
{
    return GV_RandU(range) + base;
}

/*---------------------------------------------------------------------------*/

static int s11g_hind_800D5CD8(SVECTOR *from, SVECTOR *to, SVECTOR *out)
{
    int dx, dy, dz;
    int len;
    int height;

    dx = (from->vx - to->vx) / 16;
    dy = (from->vy - to->vy) / 16;
    dz = (from->vz - to->vz) / 16;

    len = SquareRoot0(dx * dx + dy * dy + dz * dz) * 16;
    height = to->vy - from->vy;

    out->vy = ratan2(to->vx - from->vx, to->vz - from->vz) & 0xFFF;
    out->vx = ratan2(len, height) & 0xFFF;
    out->vz = 0;

    return len;
}

static void s11g_hind_800D5DE4(SVECTOR *out, int *yaw)
{
    MATRIX *eye;

    eye = &DG_Chanl(0)->eye;
    out->vx = eye->t[0];
    out->vy = eye->t[1];
    out->vz = eye->t[2];
    *yaw = ratan2(eye->m[0][2], eye->m[2][2]);
}

static void s11g_hind_800D5E44(LPHINDACT lpAct, int a1)
{
    lpAct->field_95C = 30;
    lpAct->field_960 = a1;
}

static void s11g_hind_800D5E54(int arg0, SVECTOR *arg1, int se_id)
{
    SVECTOR sp10;
    SVECTOR pos;
    int     yaw;
    short   ang;
    int     vol;
    int     pan;

    if (!(GM_GameStatus & STATE_CAM_CHANGE) && !GM_Camera.first_person)
    {
        s11g_hind_800D5CD8(&GM_PlayerPosition, arg1, &sp10);
        ang = sp10.vy + 1024;
        sp10.vy = ang - GM_RenderCamera.rotate.vy;
    }
    else
    {
        s11g_hind_800D5DE4(&pos, &yaw);
        s11g_hind_800D5CD8(&pos, arg1, &sp10);
        ang = sp10.vy + 1024;
        sp10.vy = ang - yaw;
    }

    sp10.vy &= 0xFFF;

    pan = (rcos(sp10.vy) * 31) / 4096;
    if (pan < 0)
    {
        pan += 255;
    }

    vol = 63;
    if (arg0 > 4000)
    {
        vol = 63 - ((arg0 - 4000) * 63) / 8000;
    }

    if (vol < 20)
    {
        vol = 20;
    }

    GM_SeSet2(pan, vol, se_id);
}

static void s11g_hind_800D60D8(int arg0, SVECTOR *arg1, int se_id)
{
    s11g_hind_800D5E54(arg0, arg1, se_id);
}

static void s11g_hind_800D5FB4(LPHINDACT lpAct, int a1)
{
    MATRIX  matrix;
    SVECTOR rotation;
    VECTOR  scale;

    if (a1 == 0)
    {
        rotation.vx = GV_RandS(512) + 1024;
        rotation.vy = GV_RandS(512);
        rotation.vz = GV_RandS(512);

        scale.vx = lpAct->nMissileScale * 7;
        scale.vy = lpAct->nMissileScale * 7;
        scale.vz = lpAct->nMissileScale * 7;
    }
    else
    {
        rotation.vx = 1024;
        rotation.vy = 0;
        rotation.vz = 0;

        scale.vx = lpAct->nMissileScale * 4;
        scale.vy = lpAct->nMissileScale * 4;
        scale.vz = lpAct->nMissileScale * 4;
    }

    rotation.vx += lpAct->move_missile_rot.vx;
    rotation.vy += lpAct->move_missile_rot.vy;
    rotation.vz += lpAct->move_missile_rot.vz;

    RotMatrixYXZ(&rotation, &matrix);

    matrix.t[0] = lpAct->move_missile_pos.vx;
    matrix.t[1] = lpAct->move_missile_pos.vy;
    matrix.t[2] = lpAct->move_missile_pos.vz;

    ScaleMatrix(&matrix, &scale);
    NewSpark(&matrix, 0);

}

static void s11g_hind_800D60F0(LPHINDACT lpAct)
{
    int dx, dz;
    int len;
    int height;

    dx = (lpAct->move_missile_target_pos.vx - lpAct->move_missile_pos_v.vx) >> 1;
    dz = (lpAct->move_missile_target_pos.vz - lpAct->move_missile_pos_v.vz) >> 1;
    lpAct->move_missile_rot.vy = ratan2(dx, dz) & 0xFFF;

    len = SquareRoot0(dz * dz + dx * dx);
    height = (lpAct->move_missile_target_pos.vy - lpAct->move_missile_pos_v.vy) >> 1;

    lpAct->move_missile_rot.vx = (ratan2(len, height) - 1024) & 0xFFF;
    lpAct->move_missile_rot.vz = 0;
}

static void s11g_hind_800D619C(LPHINDACT lpAct, int index)
{
    if (lpAct->field_94C != 1)
    {
        if (GM_StreamStatus() == -1)
        {
            GM_VoxStream(lpAct->vox_ids[index], 0);
        }
    }
}

static void s11g_hind_800D61F8(LPHINDACT lpAct)
{
    lpAct->field_65C.vx = GV_RandS(128);
    lpAct->field_65C.vy = GV_RandS(128);
    lpAct->field_65C.vz = GV_RandS(128);

    lpAct->field_664.vx = GV_RandS(512);
    lpAct->field_664.vy = GV_RandS(512);
    lpAct->field_664.vz = GV_RandS(512);
}

static void s11g_hind_800D6260(long *vec, long *pos, long *old, int len)
{
    int interp;

    interp = (*vec * (len - 1) + *pos) / len;
    *old = *vec - interp;
    *vec = interp;
}

static void s11g_hind_800D62BC(VECTOR *vec, VECTOR *pos, int len)
{
    vec->vx = (vec->vx * (len - 1) + pos->vx) / len;
    vec->vy = (vec->vy * (len - 1) + pos->vy) / len;
    vec->vz = (vec->vz * (len - 1) + pos->vz) / len;
}

static void s11g_hind_800D63A4(SVECTOR *vec, SVECTOR *pos, int len)
{
    vec->vx = (vec->vx * (len - 1) + pos->vx) / len;
    vec->vy = (vec->vy * (len - 1) + pos->vy) / len;
    vec->vz = (vec->vz * (len - 1) + pos->vz) / len;
}

static void s11g_hind_800D648C(SVECTOR *a, SVECTOR *b, int len)
{
    SVECTOR diff;
    int     scale;

    a->vx &= 0xFFF;
    a->vy &= 0xFFF;
    a->vz &= 0xFFF;

    b->vx &= 0xFFF;
    b->vy &= 0xFFF;
    b->vz &= 0xFFF;

    diff.vx = b->vx - a->vx;
    diff.vy = b->vy - a->vy;
    diff.vz = b->vz - a->vz;

    if (diff.vx >= 2048)
    {
        a->vx += 4096;
    }

    if (diff.vy >= 2048)
    {
        a->vy += 4096;
    }

    if (diff.vz >= 2048)
    {
        a->vz += 4096;
    }

    if (diff.vx <= -2048)
    {
        b->vx += 4096;
    }

    if (diff.vy <= -2048)
    {
        b->vy += 4096;
    }

    if (diff.vz <= -2048)
    {
        b->vz += 4096;
    }

    scale = len - 1;
    a->vy = (a->vy * scale + b->vy) / len;

    len = 8;
    scale = len - 1;
    a->vx = (a->vx * scale + b->vx) / len;
    a->vz = (a->vz * scale + b->vz) / len;
}

static void s11g_hind_800D66F0(LPHINDACT lpAct)
{
    SVECTOR pos;
    SVECTOR speed;

    pos.vx = (GV_RandS(2048) * lpAct->field_66C) / 4096;
    pos.vy = (GV_RandS(2048) * lpAct->field_66C) / 4096;
    pos.vz = (GV_RandS(4096) * lpAct->field_66C) / 4096;

    DG_SetPos2(&DG_ZeroVector, &lpAct->control.rot);
    DG_PutVector(&pos, &pos, 1);
    GV_AddVec3(&pos, &lpAct->field_63C, &pos);

    speed = DG_ZeroVector;

    if (lpAct->field_66C < 819)
    {
        AN_BlackSmoke2(&pos, &speed, 1, 0);
    }
    else if (lpAct->field_66C < 1024)
    {
        AN_BlackSmoke2(&pos, &speed, 1, 1);
    }
    else if (lpAct->field_66C < 1365)
    {
        AN_BlackSmoke2(&pos, &speed, 1, 2);
    }
    else
    {
        AN_BlackSmoke2(&pos, &speed, 1, 3);
    }
}

static void s11g_hind_800D6848(LPHINDACT lpAct)
{
    SVECTOR vec;
    SVECTOR rot;
    VECTOR  pos;
    SVECTOR step;
    SVECTOR rot2;
    SVECTOR step2;
    SVECTOR rot3;
    SVECTOR step3;
    SVECTOR rot4;
    SVECTOR blast;
    int     dist;

    lpAct->target1->damaged |= TARGET_POWER;
    lpAct->target2->damaged |= TARGET_POWER;
    lpAct->target3->damaged |= TARGET_POWER;

    dist = GV_DiffVec3(&lpAct->move_missile_target_pos, &lpAct->move_missile_pos);

    switch (lpAct->field_5C8)
    {
    case 0:
        lpAct->field_5E4 = 150;
        lpAct->field_5C8 = 1;
        /* fallthrough */
    case 1:
        vec.vx = 0;
        vec.vy = 0;
        vec.vz = 4096;

        rot.vx = 0;
        rot.vy = lpAct->control.rot.vy;
        rot.vz = 0;

        DG_SetPos2(&DG_ZeroVector, &rot);
        DG_PutVector(&vec, &vec, 1);

        lpAct->field_60C.vx += vec.vx;
        lpAct->field_60C.vy = 30000;
        lpAct->field_60C.vz += vec.vz;

        pos.vx = 130000;
        pos.vy = 30000;
        pos.vz = 20000;
        s11g_hind_800D62BC(&lpAct->field_60C, &pos, 64);

        lpAct->field_62C = lpAct->field_60C;
        s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 128);

        if (lpAct->field_5E4 < 0)
        {
            lpAct->field_5E4 = 150;
            lpAct->field_5C8 = 2;
            lpAct->field_60C.vx = 130000;
            lpAct->field_60C.vy = 23000;
            lpAct->field_60C.vz = 20000;
        }
        break;
    case 2:
        if (lpAct->field_5E4 < 0)
        {
            lpAct->field_5C8 = 17;
            lpAct->field_5E4 = 90;
            lpAct->field_60C.vy = 23000;
            lpAct->field_60C.vx = 130000;
            lpAct->field_60C.vz = 20000;
        }

        s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 128);
        lpAct->field_62C = lpAct->field_5FC;
        break;
    case 17:
        if (lpAct->field_5E4 > 1)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 64);
        }
        else if (lpAct->field_5E4 > 0)
        {
            lpAct->last_item = GM_Item;
            lpAct->last_weapon = GM_Weapon;

            if (GM_Item == IT_Scope || GM_Item == IT_Camera ||
                GM_Item == IT_NVG || GM_Item == IT_ThermG)
            {
                GM_Item = IT_None;
            }

            if (GM_Weapon == WP_Rifle || GM_Weapon == WP_Stinger)
            {
                GM_Weapon = WP_None;
            }
        }
        else if (GM_Vitality != 0 && GM_GameOverTimer == 0)
        {
            s11g_hind_800D619C(lpAct, 18);
            lpAct->field_8E4 = NewBlurPure();
            GM_GameStatus |= STATE_RADAR_OFF | STATE_MENU_DISABLE | STATE_LIFE_OFF;
            lpAct->field_8E0 = (int)NewCinemaScreen(2000000000, 1);
            lpAct->nMissileDemoMode2 = 11;
            lpAct->field_5C8 = 18;
            lpAct->field_5E4 = 90;
            lpAct->field_60C.vx = 10000;
            lpAct->field_60C.vy = 23000;
            lpAct->field_60C.vz = -8000;
            lpAct->field_5FC = lpAct->field_60C;
            lpAct->field_4BC = lpAct->field_5FC;
        }
        else
        {
            lpAct->nMissileDemoMode2 = 0;
        }
        break;
    case 18:
        lpAct->field_60C.vx = 10000;
        lpAct->field_60C.vy = 23000;
        lpAct->field_60C.vz = -4000;
        lpAct->field_5FC = lpAct->field_60C;
        lpAct->field_4BC = lpAct->field_5FC;

        lpAct->field_62C.vx = GM_RenderCamera.position.vx;
        lpAct->field_62C.vy = GM_RenderCamera.position.vy;
        lpAct->field_62C.vz = GM_RenderCamera.position.vz;
        lpAct->nMissileDemoMode2 = 11;

        lpAct->move_missile_pos_v = lpAct->field_4BC;
        lpAct->move_missile_pos_v.vx += 2000;
        lpAct->move_missile_pos_v.vy -= 4000;
        lpAct->move_missile_pos_v.vz += 4000;
        lpAct->move_missile_rot = lpAct->control.rot;

        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 256);
        }
        else
        {
            lpAct->field_60C.vx += 3000;
            lpAct->field_60C.vy += 3000;
            lpAct->field_60C.vz -= 10000;
            GM_SeSet2(0, 63, SE_ALERT_SIREN);
            GM_SeSet2(0, 63, 191);
            GM_SeSet2(0, 63, 188);
            lpAct->field_5C8 = 21;
            lpAct->field_5E4 = 70;
        }
        break;
    case 21:
        s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 32);

        lpAct->field_62C.vx = GM_RenderCamera.position.vx;
        lpAct->field_62C.vy = GM_RenderCamera.position.vy;
        lpAct->field_62C.vz = GM_RenderCamera.position.vz;
        lpAct->nMissileDemoMode2 = 11;

        if (lpAct->field_5E4 > 0)
        {
            step.vx = 0;
            step.vy = 0;
            step.vz = 1000;
            rot2 = lpAct->move_missile_rot;
            DG_SetPos2(&DG_ZeroVector, &rot2);
            DG_PutVector(&step, &step, 1);

            lpAct->move_missile_pos_v.vx += step.vx;
            lpAct->move_missile_pos_v.vy += step.vy;
            lpAct->move_missile_pos_v.vz += step.vz;

            AN_Blast_Mini(&lpAct->move_missile_pos);

            vec = lpAct->move_missile_pos;
            vec.vx += GV_RandS(256);
            vec.vy += GV_RandS(256);
            vec.vz += GV_RandS(256);
            AN_Blast_Mini(&vec);

            s11g_hind_800D5FB4(lpAct, 0);
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 256);
        }
        else
        {
            GM_GameStatus &= ~(STATE_RADAR_OFF | STATE_MENU_DISABLE | STATE_LIFE_OFF);

            if (lpAct->field_8E0)
            {
                NewCinemaScreenClose((void *)lpAct->field_8E0);
                lpAct->field_8E0 = 0;
            }

            if (lpAct->field_8E4)
            {
                GV_DestroyActor(lpAct->field_8E4);
                lpAct->field_8E4 = NULL;
            }

            if (lpAct->last_weapon == WP_Rifle || lpAct->last_weapon == WP_Stinger)
            {
                GM_Weapon = lpAct->last_weapon;
            }

            if (lpAct->last_item == IT_Scope || lpAct->last_item == IT_Camera ||
                lpAct->last_item == IT_NVG || lpAct->last_item == IT_ThermG)
            {
                GM_Item = lpAct->last_item;
            }

            lpAct->field_60C.vx = 130000;
            lpAct->field_60C.vy = 25000;
            lpAct->field_60C.vz = 15000;
            lpAct->nMissileDemoMode2 = 0;
            lpAct->field_5FC = lpAct->field_60C;
            lpAct->field_4BC = lpAct->field_5FC;
            lpAct->field_5C8 = 5;
            lpAct->field_5E4 = 30;
            lpAct->move_missile_pos_v = lpAct->field_4BC;
            lpAct->move_missile_target_pos.vx = 4000;
            lpAct->move_missile_target_pos.vy = 2000;
            lpAct->move_missile_target_pos.vz = 6500;
            lpAct->move_missile_pos_v.vx += 2000;
            lpAct->move_missile_pos_v.vy -= 4000;
            lpAct->move_missile_pos_v.vz += 4000;
            s11g_hind_800D60F0(lpAct);
        }
        break;
    case 5:
        if (lpAct->field_5E4 > 0)
        {
            lpAct->nMissileDemoMode = 1;
            lpAct->move_missile_pos_v = lpAct->field_4BC;
            s11g_hind_800D60F0(lpAct);
        }
        else
        {
            GM_SeSet2(0, 63, 188);
            GM_SeSet2(0, 63, 189);
            lpAct->field_5C8 = 6;
            lpAct->field_5E4 = 120;
            lpAct->field_5E8 = 22;
            lpAct->field_5EC = 22;
        }
        break;
    case 6:
        if (lpAct->field_5E4 > 0)
        {
            if (lpAct->field_5E4 == 117)
            {
                NewBlastoff(&lpAct->move_missile_pos_delay, 70, 0, &lpAct->nMissileScale);
                NewBlastoff(&lpAct->move_missile_pos_delay, 70, 1, &lpAct->nMissileScale);
                NewBlastoff(&lpAct->move_missile_pos_delay, 70, 2, &lpAct->nMissileScale);
                NewBlastoff(&lpAct->move_missile_pos_delay, 70, 3, &lpAct->nMissileScale);
            }

            if (lpAct->field_5EC > 0)
            {
                lpAct->field_5EC--;
            }
            else
            {
                GM_SeSet2(0, 63, SE_STINGER_LOCKON);

                if (--lpAct->field_5E8 <= 0)
                {
                    lpAct->field_5E8 = 1;
                }

                lpAct->field_5EC = lpAct->field_5E8;
            }

            s11g_hind_800D60F0(lpAct);

            step2.vx = 0;
            step2.vy = 0;
            step2.vz = 1000;
            rot3 = lpAct->move_missile_rot;
            DG_SetPos2(&DG_ZeroVector, &rot3);
            DG_PutVector(&step2, &step2, 1);

            lpAct->move_missile_pos_delay = lpAct->move_missile_pos_blast;
            lpAct->move_missile_pos_blast = lpAct->move_missile_pos;

            lpAct->move_missile_pos_v.vx += step2.vx;
            lpAct->move_missile_pos_v.vy += step2.vy;
            lpAct->move_missile_pos_v.vz += step2.vz;
        }
        else
        {
            GM_SeSet2(0, 63, SE_STINGER_LOCKON);
            lpAct->field_5C8 = 7;
            lpAct->field_5E4 = 10000;
        }
        break;
    case 7:
        if (dist > 2500)
        {
            GM_SeSet2(0, 63, SE_STINGER_LOCKON);
            s11g_hind_800D60F0(lpAct);

            step3.vx = 0;
            step3.vy = 0;
            step3.vz = 1000;
            rot4 = lpAct->move_missile_rot;
            DG_SetPos2(&DG_ZeroVector, &rot4);
            DG_PutVector(&step3, &step3, 1);

            lpAct->move_missile_pos_delay = lpAct->move_missile_pos_blast;
            lpAct->move_missile_pos_blast = lpAct->move_missile_pos;

            lpAct->move_missile_pos_v.vx += step3.vx;
            lpAct->move_missile_pos_v.vy += step3.vy;
            lpAct->move_missile_pos_v.vz += step3.vz;
        }
        else
        {
            GM_SetNoise(255, 32, &DG_ZeroVector);

            GM_PadVibration = GV_RandU(2);
            lpAct->field_948 = 255;
            GM_PadVibration2 = 255;
            GM_SeSet2(0, 255, 192);

            lpAct->field_5C8 = 8;
            lpAct->field_5E4 = 50;
            lpAct->move_missile_pos_help2 = lpAct->move_missile_target_pos;
            lpAct->nMissileDemoMode = 2;
            AN_Blast_high(&lpAct->move_missile_pos_help2);

            if (lpAct->field_8EC != -1)
            {
                GCL_ExecProc(lpAct->field_8EC, NULL);
            }
        }
        break;
    case 8:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D60F0(lpAct);

            lpAct->move_missile_pos_help2.vx -= 200;
            blast = lpAct->move_missile_pos_help2;
            blast.vx += GV_RandS(4096);
            blast.vz += GV_RandS(4096);

            if (GV_RandU(2) == 0)
            {
                GM_SeSet2(0, 255, SE_EXPLOSION);
            }

            if (GV_RandU(8) == 0)
            {
                GM_SeSet2(0, 255, SE_RICOCHET_WEAK);
            }

            if (GV_RandU(16) == 0)
            {
                GM_SeSet2(0, 255, SE_RICOCHET_STRONG);
                GM_SetNoise(255, 32, &DG_ZeroVector);
            }

            AN_Blast_Rand(&blast);

            GM_MoveTarget(&lpAct->field_57C, &lpAct->move_missile_pos_help2);
            GM_PowerTarget(&lpAct->field_57C);

            lpAct->field_948 -= 8;
            if (lpAct->field_948 < 0)
            {
                lpAct->field_948 = GV_RandU(128) + 128;
            }

            GM_PadVibration = GV_RandU(2);
            GM_PadVibration2 = lpAct->field_948;
        }
        else
        {
            lpAct->target1->damaged &= ~TARGET_POWER;
            lpAct->target2->damaged &= ~TARGET_POWER;
            lpAct->target3->damaged &= ~TARGET_POWER;

            lpAct->field_658 = 0;
            lpAct->field_5C4 = 0;
            lpAct->field_5C8 = 0;
        }
        break;
    }
}

static void s11g_hind_800D7644(LPHINDACT lpAct)
{
    SVECTOR vec;
    SVECTOR spark_rot;
    SVECTOR spark_pos;
    SVECTOR rot;
    SVECTOR cam_rot;
    SVECTOR cam_vec;
    MATRIX  mat;
    VECTOR  pos;
    SVECTOR step;
    SVECTOR rot2;
    SVECTOR step2;
    SVECTOR rot3;
    SVECTOR step3;
    SVECTOR rot4;
    SVECTOR blast;
    int     dist;
    int     swing;

    lpAct->target1->damaged |= TARGET_POWER;
    lpAct->target2->damaged |= TARGET_POWER;
    lpAct->target3->damaged |= TARGET_POWER;

    dist = GV_DiffVec3(&lpAct->move_missile_target_pos, &lpAct->move_missile_pos);

    if ((GV_Time & 3) == 0)
    {
        s11g_hind_800D66F0(lpAct);
    }

    switch (lpAct->field_5C8)
    {
    case 0:
        if (GM_GameOverTimer == 0)
        {
            GM_SetSong(SE_JOUCHUU_OFF);
        }

        lpAct->field_60C.vy = 23000;
        s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 32);

        if (lpAct->field_5FC.vy < 10000)
        {
            lpAct->field_5C8 = 0;
        }
        else
        {
            lpAct->field_5E4 = 150;
            lpAct->field_5C8 = 1;
            s11g_hind_800D5E54(0, &lpAct->control.mov, 132);
        }
        /* fallthrough */
    case 1:
        vec.vx = 0;
        vec.vy = 0;
        vec.vz = 4096;

        rot.vx = 0;
        rot.vy = lpAct->control.rot.vy;
        rot.vz = 0;

        DG_SetPos2(&DG_ZeroVector, &rot);
        DG_PutVector(&vec, &vec, 1);

        lpAct->field_60C.vx += vec.vx;
        lpAct->field_60C.vy = 30000;
        lpAct->field_60C.vz += vec.vz;

        pos.vx = 100000;
        pos.vy = 30000;
        pos.vz = 25000;
        s11g_hind_800D62BC(&lpAct->field_60C, &pos, 64);

        lpAct->field_62C = lpAct->field_60C;
        s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 128);

        if (lpAct->field_5E4 < 0)
        {
            lpAct->field_5E4 = 150;
            lpAct->field_5C8 = 2;
            lpAct->field_60C.vy = 23000;
            lpAct->field_60C.vx = 100000;
            lpAct->field_60C.vz = 20000;
        }
        break;
    case 2:
        if (lpAct->field_5E4 < 0)
        {
            lpAct->field_5C8 = 17;
            lpAct->field_5E4 = 90;
            lpAct->field_60C.vy = 23000;
            lpAct->field_60C.vx = 100000;
            lpAct->field_60C.vz = 20000;
        }

        s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 128);
        lpAct->field_62C = lpAct->field_5FC;
        break;
    case 17:
        if (lpAct->field_5E4 > 1)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 64);
        }
        else if (lpAct->field_5E4 > 0)
        {
            lpAct->last_item = GM_Item;
            lpAct->last_weapon = GM_Weapon;

            if (GM_Item == IT_Scope || GM_Item == IT_Camera || GM_Item == IT_NVG || GM_Item == IT_ThermG)
            {
                GM_Item = IT_None;
            }

            if (GM_Weapon == WP_Rifle || GM_Weapon == WP_Stinger)
            {
                GM_Weapon = WP_None;
            }
        }
        else if (GM_Vitality != 0 && GM_GameOverTimer == 0)
        {
            s11g_hind_800D619C(lpAct, 18);
            lpAct->field_8E4 = NewBlurPure();
            GM_GameStatus |= STATE_RADAR_OFF | STATE_MENU_DISABLE | STATE_LIFE_OFF;
            lpAct->field_8E0 = (int)NewCinemaScreen(2000000000, 1);
            lpAct->nMissileDemoMode2 = 12;
            lpAct->field_5C8 = 18;
            lpAct->field_5E4 = 90;
            lpAct->field_60C.vx = 10000;
            lpAct->field_60C.vy = 23000;
            lpAct->field_60C.vz = -10000;
            lpAct->field_5FC = lpAct->field_60C;
            lpAct->field_4BC = lpAct->field_5FC;
        }
        else
        {
            lpAct->nMissileDemoMode2 = 0;
        }
        break;
    case 18:
        lpAct->field_60C.vx = 10000;
        lpAct->field_60C.vy = 23000;
        lpAct->field_60C.vz = -14000;
        lpAct->field_5FC = lpAct->field_60C;
        lpAct->field_4BC = lpAct->field_5FC;

        if (!(GV_Time & 15) && GV_RandU(4) == 0)
        {
            spark_rot.vx = GV_RandS(1024);
            spark_rot.vy = GV_RandU(4096);
            spark_rot.vz = 0;
            spark_pos.vx = lpAct->control.mov.vx + GV_RandS(4096);
            spark_pos.vy = lpAct->control.mov.vy - GV_RandU(2048);
            spark_pos.vz = lpAct->control.mov.vz + GV_RandS(4096);
            DG_SetPos2(&spark_pos, &spark_rot);
            ReadRotMatrix(&mat);
            NewSpark2(&mat);
        }

        lpAct->nMissileDemoMode2 = 12;

        lpAct->move_missile_pos_v = lpAct->field_4BC;
        lpAct->move_missile_pos_v.vx += 2000;
        lpAct->move_missile_pos_v.vy -= 4000;
        lpAct->move_missile_pos_v.vz -= 4000;
        lpAct->move_missile_rot = lpAct->control.rot;

        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 256);
        }
        else
        {
            lpAct->field_60C.vx += 3000;
            lpAct->field_60C.vy += 3000;
            lpAct->field_60C.vz += 10000;
            GM_SeSet2(0, 63, SE_ALERT_SIREN);
            GM_SeSet2(0, 63, 191);
            GM_SeSet2(0, 63, 188);
            lpAct->field_5C8 = 21;
            lpAct->field_5E4 = 40;
        }
        break;
    case 21:
        s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 32);

        if (!(GV_Time & 15) && GV_RandU(4) == 0)
        {
            spark_rot.vx = GV_RandS(1024);
            spark_rot.vy = GV_RandU(4096);
            spark_rot.vz = 0;
            spark_pos.vx = lpAct->control.mov.vx + GV_RandS(4096);
            spark_pos.vy = lpAct->control.mov.vy - GV_RandU(2048);
            spark_pos.vz = lpAct->control.mov.vz + GV_RandS(4096);
            DG_SetPos2(&spark_pos, &spark_rot);
            ReadRotMatrix(&mat);
            NewSpark2(&mat);
        }

        lpAct->field_62C.vx = GM_RenderCamera.position.vx;
        lpAct->field_62C.vy = GM_RenderCamera.position.vy;
        lpAct->field_62C.vz = GM_RenderCamera.position.vz;
        lpAct->nMissileDemoMode2 = 12;

        if (lpAct->field_5E4 > 0)
        {
            step.vx = 0;
            step.vy = 0;
            step.vz = 1000;
            rot2 = lpAct->move_missile_rot;
            DG_SetPos2(&DG_ZeroVector, &rot2);
            DG_PutVector(&step, &step, 1);

            lpAct->move_missile_pos_v.vx += step.vx;
            lpAct->move_missile_pos_v.vy += step.vy;
            lpAct->move_missile_pos_v.vz += step.vz;

            AN_Blast_Mini(&lpAct->move_missile_pos);

            vec = lpAct->move_missile_pos;
            vec.vx += GV_RandS(256);
            vec.vy += GV_RandS(256);
            vec.vz += GV_RandS(256);
            AN_Blast_Mini(&vec);

            s11g_hind_800D5FB4(lpAct, 0);
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 256);
        }
        else
        {
            GM_GameStatus &= ~(STATE_RADAR_OFF | STATE_MENU_DISABLE | STATE_LIFE_OFF);

            if (lpAct->field_8E0)
            {
                NewCinemaScreenClose((void *)lpAct->field_8E0);
                lpAct->field_8E0 = 0;
            }

            if (lpAct->field_8E4)
            {
                GV_DestroyActor(lpAct->field_8E4);
                lpAct->field_8E4 = NULL;
            }

            if (lpAct->last_weapon == WP_Rifle || lpAct->last_weapon == WP_Stinger)
            {
                GM_Weapon = lpAct->last_weapon;
            }

            if (lpAct->last_item == IT_Scope || lpAct->last_item == IT_Camera ||
                lpAct->last_item == IT_NVG || lpAct->last_item == IT_ThermG)
            {
                GM_Item = lpAct->last_item;
            }

            lpAct->field_60C.vx = 100000;
            lpAct->field_60C.vy = 25000;
            lpAct->field_60C.vz = 7000;
            lpAct->nMissileDemoMode2 = 0;
            lpAct->field_5FC = lpAct->field_60C;
            lpAct->field_4BC = lpAct->field_5FC;
            lpAct->field_5C8 = 5;
            lpAct->field_5E4 = 30;
            lpAct->move_missile_pos_v = lpAct->field_4BC;
            lpAct->move_missile_target_pos.vx = 5000;
            lpAct->move_missile_target_pos.vy = 500;
            lpAct->move_missile_target_pos.vz = -3000;
            lpAct->move_missile_pos_v.vx += 2000;
            lpAct->move_missile_pos_v.vy -= 4000;
            lpAct->move_missile_pos_v.vz -= 4000;
            s11g_hind_800D60F0(lpAct);
        }
        break;
    case 5:
        if (!(GV_Time & 15) && GV_RandU(4) == 0)
        {
            spark_rot.vx = GV_RandS(1024);
            spark_rot.vy = GV_RandU(4096);
            spark_rot.vz = 0;
            spark_pos.vx = lpAct->control.mov.vx + GV_RandS(4096);
            spark_pos.vy = lpAct->control.mov.vy - GV_RandU(2048);
            spark_pos.vz = lpAct->control.mov.vz + GV_RandS(4096);
            DG_SetPos2(&spark_pos, &spark_rot);
            ReadRotMatrix(&mat);
            NewSpark2(&mat);
        }

        if (lpAct->field_5E4 > 0)
        {
            lpAct->nMissileDemoMode = 1;
            lpAct->move_missile_pos_v = lpAct->field_4BC;
            s11g_hind_800D60F0(lpAct);
        }
        else
        {
            GM_SeSet2(0, 63, 188);
            GM_SeSet2(0, 63, 189);
            lpAct->field_5C8 = 6;
            lpAct->field_5E4 = 90;
            lpAct->field_5E8 = 23;
            lpAct->field_5EC = 23;
        }
        break;
    case 6:
        if (lpAct->field_5E4 > 0)
        {
            if (lpAct->field_5E4 == 87)
            {
                NewBlastoff(&lpAct->move_missile_pos_delay, 20, 0, &lpAct->nMissileScale);
                NewBlastoff(&lpAct->move_missile_pos_delay, 20, 1, &lpAct->nMissileScale);
                NewBlastoff(&lpAct->move_missile_pos_delay, 20, 2, &lpAct->nMissileScale);
                NewBlastoff(&lpAct->move_missile_pos_delay, 20, 3, &lpAct->nMissileScale);
            }

            if (lpAct->field_5EC > 0)
            {
                lpAct->field_5EC--;
            }
            else
            {
                GM_SeSet2(0, 63, SE_STINGER_LOCKON);

                if (--lpAct->field_5E8 <= 0)
                {
                    lpAct->field_5E8 = 1;
                }

                lpAct->field_5EC = lpAct->field_5E8;
            }

            s11g_hind_800D60F0(lpAct);

            step2.vx = 0;
            step2.vy = 0;
            step2.vz = 1000;
            rot3 = lpAct->move_missile_rot;
            DG_SetPos2(&DG_ZeroVector, &rot3);
            DG_PutVector(&step2, &step2, 1);

            lpAct->move_missile_pos_delay = lpAct->move_missile_pos_blast;
            lpAct->move_missile_pos_blast = lpAct->move_missile_pos;

            lpAct->move_missile_pos_v.vx += step2.vx;
            lpAct->move_missile_pos_v.vy += step2.vy;
            lpAct->move_missile_pos_v.vz += step2.vz;
        }
        else
        {
            GM_SeSet2(0, 63, SE_STINGER_LOCKON);
            lpAct->field_5C8 = 7;
            lpAct->field_5E4 = 10000;
        }
        break;
    case 7:
        if (dist > 3000)
        {
            GM_SeSet2(0, 63, SE_STINGER_LOCKON);
            s11g_hind_800D60F0(lpAct);

            step3.vx = 0;
            step3.vy = 0;
            step3.vz = 1000;
            rot4 = lpAct->move_missile_rot;
            DG_SetPos2(&DG_ZeroVector, &rot4);
            DG_PutVector(&step3, &step3, 1);

            lpAct->move_missile_pos_delay = lpAct->move_missile_pos_blast;
            lpAct->move_missile_pos_blast = lpAct->move_missile_pos;

            lpAct->move_missile_pos_v.vx += step3.vx;
            lpAct->move_missile_pos_v.vy += step3.vy;
            lpAct->move_missile_pos_v.vz += step3.vz;
        }
        else
        {
            GM_SetNoise(255, 32, &DG_ZeroVector);

            if (GM_GameOverTimer == 0)
            {
                GM_SetSong(SNG_PLAY_01);
            }

            GM_SeSet2(0, 255, 192);
            lpAct->nMissileDemoMode = 4;
            lpAct->field_5C8 = 8;
            lpAct->field_5E4 = 100;
            lpAct->move_missile_pos_help2 = lpAct->move_missile_target_pos;
            AN_Blast_high(&lpAct->move_missile_pos_help2);
        }
        break;
    case 8:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D60F0(lpAct);

            lpAct->move_missile_pos_help2.vx -= 200;

            blast = lpAct->move_missile_pos_help2;
            blast.vz += (lpAct->field_5E4 - 100) * (swing = ((GV_Time % 2) * 2 - 1) * 150);

            if (GM_GameLevel <= GM_LEVEL_EXTREME)
            {
                if (GM_GameLevel >= GM_LEVEL_HARD && (GM_PlayerPosition.vx >= 0 || GM_PlayerPosition.vz >= -1500))
                {
                    GM_MoveTarget(&lpAct->field_57C, &blast);
                    GM_PowerTarget(&lpAct->field_57C);
                }
            }

            blast.vx += GV_RandS(4096);
            blast.vz += GV_RandS(4096);
            AN_Blast_Rand(&blast);

            blast = lpAct->move_missile_pos_help2;
            blast.vz += (lpAct->field_5E4 - 100) * (swing = ((GV_Time % 2) * 2 - 1) * 60);
            blast.vx += GV_RandS(4096);
            blast.vz += GV_RandS(4096);
            AN_Blast_Rand(&blast);

            if (GV_RandU(2) == 0)
            {
                GM_SeSet2(0, 255, SE_EXPLOSION);
            }

            if (GV_RandU(8) == 0)
            {
                GM_SeSet2(0, 255, SE_RICOCHET_WEAK);
            }

            if (GV_RandU(16) == 0)
            {
                GM_SeSet2(0, 255, SE_RICOCHET_STRONG);
            }

            if (GM_Vitality == 0 || GM_GameOverTimer != 0)
            {
                lpAct->nMissileDemoMode2 = 0;
                return;
            }

            if (lpAct->field_5E4 == 5)
            {
                blast.vx = 600;
                blast.vy = 500;
                blast.vz = -5300;
                AN_Blast_high(&blast);
            }

            if (lpAct->field_5E4 == 4)
            {
                blast.vx = 260;
                blast.vy = 500;
                blast.vz = -2500;
                AN_Blast_high(&blast);
            }

            if (lpAct->field_5E4 == 2)
            {
                blast.vx = -570;
                blast.vy = 500;
                blast.vz = -3900;
                AN_Blast_high(&blast);
            }

            lpAct->field_948 -= 8;
            if (lpAct->field_948 < 0)
            {
                lpAct->field_948 = GV_RandU(128) + 128;
            }

            GM_PadVibration = GV_RandU(2);
            GM_PadVibration2 = lpAct->field_948;

            if (GM_Vitality != 0 && GM_GameOverTimer == 0 && lpAct->field_5E4 == 80)
            {
                lpAct->move_missile_pos_help2 = lpAct->move_missile_target_pos;
                lpAct->field_8E0 = (int)NewCinemaScreen(2000000000, 1);
                lpAct->nMissileDemoMode2 = 999;
                GM_GameStatus |= STATE_PADRELEASE;
                GM_GameStatus |= STATE_RADAR_OFF | STATE_MENU_DISABLE | STATE_LIFE_OFF | STATE_CUT_IN;

                if (lpAct->field_94C != 1)
                {
                    lpAct->field_8E4 = NewBlurPure();
                }

                lpAct->last_item = GM_Item;
                lpAct->last_weapon = GM_Weapon;

                if (GM_Item == IT_Scope || GM_Item == IT_Camera || GM_Item == IT_NVG || GM_Item == IT_ThermG)
                {
                    GM_Item = IT_None;
                }

                if (GM_Weapon == WP_Rifle || GM_Weapon == WP_Stinger)
                {
                    GM_Weapon = WP_None;
                }

                lpAct->field_60C.vx = 25000;
                lpAct->field_60C.vy = 10000;
                lpAct->field_60C.vz = -2000;
                lpAct->field_5FC = lpAct->field_60C;
                lpAct->field_4BC = lpAct->field_5FC;

                lpAct->field_908.vx = 0;
                lpAct->field_908.vy = 0;
                lpAct->field_908.vz = 0;
                lpAct->field_910 = lpAct->field_908;

                lpAct->field_918.vx = lpAct->field_60C.vx;
                lpAct->field_918.vy = lpAct->field_60C.vy;
                lpAct->field_918.vz = lpAct->field_60C.vz;
                lpAct->field_918.vx -= 1000;
                lpAct->field_918.vy += 3000;
                lpAct->field_918.vz -= 500;
                lpAct->field_920 = lpAct->field_918;

                DG_MakeCameraMatrix(DG_Chanl(0), &lpAct->field_918, &lpAct->field_908, 320);
                GM_Camera.mode = 0;
                GM_RenderCamera.position = lpAct->field_918;
                GM_RenderCamera.target = lpAct->field_908;
                s11g_hind_800D619C(lpAct, 9);
            }
            else if (lpAct->field_5E4 < 80)
            {
                lpAct->field_60C.vx = 10000;
                lpAct->field_60C.vy = 10000;
                lpAct->field_60C.vz = -2000;
                lpAct->field_5FC = lpAct->field_60C;
                lpAct->field_4BC = lpAct->field_5FC;

                DG_MakeCameraMatrix(DG_Chanl(0), &lpAct->field_918, &lpAct->field_908, 320);
                GM_Camera.mode = 0;
                GM_RenderCamera.position = lpAct->field_918;
                GM_RenderCamera.target = lpAct->field_908;

                if (!(GV_Time & 3))
                {
                    spark_rot.vx = GV_RandS(1024);
                    spark_rot.vy = GV_RandU(4096);
                    spark_rot.vz = 0;
                    spark_pos.vx = lpAct->field_60C.vx + GV_RandU(4096) + 1000;
                    spark_pos.vy = lpAct->field_60C.vy;
                    spark_pos.vz = lpAct->field_60C.vz + GV_RandS(2048);
                    DG_SetPos2(&spark_pos, &spark_rot);
                    ReadRotMatrix(&mat);
                    NewSpark2(&mat);
                }
            }
            else
            {
                GM_SetNoise(255, 32, &DG_ZeroVector);
            }
        }
        else if (GM_Vitality != 0 && GM_GameOverTimer == 0)
        {
            lpAct->field_5C8 = 9;
            lpAct->field_5E4 = 150;
            lpAct->field_5E8 = 5;
            lpAct->field_60C.vx = 30000;
            lpAct->field_60C.vy = 13000;
            lpAct->field_60C.vz = -10000;
            lpAct->field_908 = GM_PlayerPosition;
            lpAct->field_918.vx = -11000;
            lpAct->field_918.vy = 5000;
            lpAct->field_918.vz = 6300;
            lpAct->field_910.vx = lpAct->field_4BC.vx;
            lpAct->field_910.vy = lpAct->field_4BC.vy;
            lpAct->field_910.vz = lpAct->field_4BC.vz;
            lpAct->field_920 = lpAct->field_918;

            s11g_hind_800D5CD8(&lpAct->field_918, &lpAct->field_908, &cam_rot);
            cam_vec.vx = 0;
            cam_vec.vy = 4096;
            cam_vec.vz = 0;
            DG_SetPos2(&lpAct->field_918, &cam_rot);
            DG_PutVector(&cam_vec, &cam_vec, 1);
            DG_MakeCameraMatrix(DG_Chanl(0), &lpAct->field_918, &cam_vec, 320);
            GM_Camera.mode = 0;
            GM_RenderCamera.position = lpAct->field_918;
            GM_RenderCamera.target = lpAct->field_908;

            if (lpAct->field_8EC != -1)
            {
                GCL_ExecProc(lpAct->field_8EC, NULL);
            }

            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 32);
        }
        else
        {
            lpAct->nMissileDemoMode2 = 0;
            return;
        }
        break;
    case 9:
        if (GM_Vitality == 0 || GM_GameOverTimer != 0)
        {
            lpAct->nMissileDemoMode2 = 0;
            return;
        }

        if (!(GV_Time & 7))
        {
            spark_rot.vx = GV_RandS(1024);
            spark_rot.vy = GV_RandU(4096);
            spark_rot.vz = 0;
            spark_pos.vx = lpAct->field_60C.vx - RandBase(4096, 1000);
            spark_pos.vy = lpAct->field_60C.vy - GV_RandU(2048);
            spark_pos.vz = lpAct->field_60C.vz + GV_RandS(2048);
            DG_SetPos2(&spark_pos, &spark_rot);
            ReadRotMatrix(&mat);
            NewSpark2(&mat);
        }

        if (lpAct->field_5E4 > 0)
        {
            lpAct->field_60C.vx = 30000;
            lpAct->field_60C.vy = 13000;
            lpAct->field_60C.vz = -10000;
            lpAct->field_910.vx = lpAct->field_4BC.vx;
            lpAct->field_910.vy = lpAct->field_4BC.vy + 1000;
            lpAct->field_910.vz = lpAct->field_4BC.vz;
            s11g_hind_800D63A4(&lpAct->field_908, &lpAct->field_910, 128);

            s11g_hind_800D5CD8(&lpAct->field_918, &lpAct->field_908, &cam_rot);
            cam_vec.vx = 0;
            cam_vec.vy = 6096;
            cam_vec.vz = 0;
            DG_SetPos2(&lpAct->field_918, &cam_rot);
            DG_PutVector(&cam_vec, &cam_vec, 1);
            DG_MakeCameraMatrix(DG_Chanl(0), &lpAct->field_918, &cam_vec, (150 - lpAct->field_5E4) * 4 + 320);
            GM_Camera.mode = 0;
            GM_RenderCamera.position = lpAct->field_918;
            GM_RenderCamera.target = lpAct->field_908;
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 32);

            if (lpAct->field_5E4 == 30)
            {
                lpAct->field_900 = 1;
            }

            if (lpAct->field_5E4 == 50)
            {
                GM_SeSet2(0, 127, 130);
            }
        }
        else
        {
            lpAct->field_60C.vx = 30000;
            lpAct->field_60C.vy = 13000;
            lpAct->field_60C.vz = -10000;
            lpAct->field_910.vx = lpAct->field_4BC.vx;
            lpAct->field_910.vy = lpAct->field_4BC.vy;
            lpAct->field_910.vz = lpAct->field_4BC.vz;
            s11g_hind_800D63A4(&lpAct->field_908, &lpAct->field_910, 128);

            s11g_hind_800D5CD8(&lpAct->field_918, &lpAct->field_908, &cam_rot);
            cam_vec.vx = 0;
            cam_vec.vy = 4096;
            cam_vec.vz = 0;
            DG_SetPos2(&lpAct->field_918, &cam_rot);
            DG_PutVector(&cam_vec, &cam_vec, 1);
            DG_MakeCameraMatrix(DG_Chanl(0), &lpAct->field_918, &cam_vec, (150 - lpAct->field_5E4) * 6 + 320);
            GM_Camera.mode = 0;
            GM_RenderCamera.position = lpAct->field_918;
            GM_RenderCamera.target = lpAct->field_908;
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 32);

            lpAct->field_5C8 = 10;
            lpAct->field_5E4 = 30;
            lpAct->field_8E8 = NewFadeInOut(0, 30);
        }
        break;
    case 10:
        if (GM_Vitality == 0 || GM_GameOverTimer != 0)
        {
            lpAct->nMissileDemoMode2 = 0;
            return;
        }

        if (lpAct->field_5E4 > 0)
        {
            lpAct->field_910.vx = lpAct->field_4BC.vx;
            lpAct->field_910.vy = lpAct->field_4BC.vy;
            lpAct->field_910.vz = lpAct->field_4BC.vz;
            s11g_hind_800D63A4(&lpAct->field_908, &lpAct->field_910, 128);

            s11g_hind_800D5CD8(&lpAct->field_918, &lpAct->field_908, &cam_rot);
            cam_vec.vx = 0;
            cam_vec.vy = 4096;
            cam_vec.vz = 0;
            DG_SetPos2(&lpAct->field_918, &cam_rot);
            DG_PutVector(&cam_vec, &cam_vec, 1);
            DG_MakeCameraMatrix(DG_Chanl(0), &lpAct->field_918, &cam_vec, 1220);
            GM_Camera.mode = 0;
            GM_RenderCamera.position = lpAct->field_918;
            GM_RenderCamera.target = lpAct->field_908;
        }
        else
        {
            GM_GameStatus &= ~STATE_PADRELEASE;
            NewCinemaScreenClose((void *)lpAct->field_8E0);
            lpAct->field_8E0 = 0;

            lpAct->target1->damaged &= ~TARGET_POWER;
            lpAct->target2->damaged &= ~TARGET_POWER;
            lpAct->target3->damaged &= ~TARGET_POWER;

            lpAct->field_658 = 3;
            lpAct->field_5C4 = 0;
            lpAct->field_5C8 = 0;

            if (GM_GameOverTimer == 0)
            {
                GM_SetSong(SE_JOUCHUU_OFF);
            }
        }
        break;
    }

    lpAct->field_60C.vx += rsin(GV_Time * 362) / 4;
    lpAct->field_60C.vy += rsin(GV_Time * 232) / 16;
    lpAct->field_60C.vz += rsin(GV_Time * 292) / 4;
}

static void s11g_hind_800D9344(LPHINDACT lpAct)
{
    VECTOR  sp10;
    SVECTOR sp20;

    switch (lpAct->field_5C8)
    {
    case 0:
        if ((lpAct->field_430 * 7) / 8 < lpAct->field_434)
        {
            s11g_hind_800D5E44(lpAct, (GV_RandU(4096) % 2) + 130);
        }
        else
        {
            switch (lpAct->field_8C4++ % 3)
            {
            case 0:
                s11g_hind_800D619C(lpAct, 25);
                break;
            case 1:
                s11g_hind_800D619C(lpAct, 26);
                break;
            case 2:
                s11g_hind_800D619C(lpAct, 27);
                break;
            }
        }

        lpAct->field_5C8 = 4;
        lpAct->field_5E4 = GV_RandU(8) + 32;
        lpAct->field_8D0 = 1;

        sp20.vx = (GV_RandU(4096) + 10000) * (GV_RandU(2) * 2 - 1);
        sp20.vy = (-1000 - GV_RandU(4096));
        sp20.vz = (GV_RandU(4096) + 10000) * (GV_RandU(2) * 2 - 1);

        lpAct->field_60C.vx += sp20.vx;
        lpAct->field_60C.vy += sp20.vy;
        lpAct->field_60C.vz += sp20.vz;
        lpAct->field_5F4 += GV_RandS(256);
        /* fallthrough */
    case 4:
        if (lpAct->field_5E4 > 0)
        {
            sp10.vx = lpAct->field_60C.vx - lpAct->field_5FC.vx;
            sp10.vz = lpAct->field_60C.vz - lpAct->field_5FC.vz;
            SquareRoot0(sp10.vx * sp10.vx + sp10.vz * sp10.vz);
            s11g_hind_800D62BC(&lpAct->field_60C, &lpAct->field_5FC, 32);
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 32);
        }
        else
        {
            lpAct->field_5C8 = 5;
            lpAct->field_5E4 = GV_RandU(8) + 32;
            lpAct->field_60C = lpAct->field_4BC;
        }
        break;
    case 5:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 16);
        }
        else
        {
            lpAct->field_64C = 0;

            if (lpAct->field_5C4 == 2)
            {
                lpAct->field_5C8 = 6;
                lpAct->field_5E4 = 0;
            }
            else if (lpAct->field_5CC == 1 && lpAct->field_5D0 == 5)
            {
                lpAct->field_5C4 = lpAct->field_5CC;
                lpAct->field_5C8 = lpAct->field_5D0;
                lpAct->field_5E4 = 5;
            }
            else
            {
                lpAct->field_5C8 = 0;
                lpAct->field_5C4 = lpAct->field_5CC;
            }
        }
        break;
    }
}

static void s11g_hind_800D96B0(LPHINDACT lpAct)
{
    int diff;

    switch (lpAct->field_5C8)
    {
    case 0:
        lpAct->field_5C8 = 4;
        lpAct->field_5E4 = GV_RandU(16) + 30;

        if (lpAct->field_60C.vz < 4000 || lpAct->control.mov.vz < 4000)
        {
            lpAct->field_60C.vy = 10000;
        }
        else
        {
            lpAct->field_60C.vy = (lpAct->field_60C.vy + 13000) / 2;
        }
        /* fallthrough */
    case 4:
        lpAct->field_5D4 = 1;

        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 16);
            break;
        }

        lpAct->field_5C8 = 5;
        lpAct->field_5E4 = GV_RandU(16) + 20;
        lpAct->field_5E8 = GV_RandU(2);

        lpAct->field_60C.vx = (rcos(lpAct->field_5F4) * 25000) / 4096 + 9000;
        lpAct->field_60C.vz = (rsin(lpAct->field_5F4) * 25000) / 4096 + 9000;

        if (lpAct->field_60C.vz < 4000 || lpAct->control.mov.vz < 4000)
        {
            lpAct->field_60C.vy = (lpAct->field_60C.vy + 5000) / 2;
        }
        else
        {
            lpAct->field_60C.vy = (lpAct->field_60C.vy + 13000) / 2;
        }

        s11g_hind_800D61F8(lpAct);
        break;
    case 5:
        if (lpAct->field_5E4 < 10)
        {
            lpAct->field_5D4 = 1;
        }

        lpAct->field_62C.vx = GM_PlayerPosition.vx + lpAct->field_664.vx + lpAct->field_65C.vx * lpAct->field_5E4;
        lpAct->field_62C.vy = GM_PlayerPosition.vy + lpAct->field_664.vy + lpAct->field_65C.vy * lpAct->field_5E4;
        lpAct->field_62C.vz = GM_PlayerPosition.vz + lpAct->field_664.vz + lpAct->field_65C.vz * lpAct->field_5E4;

        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 40);
        }
        else if (lpAct->field_5E8 > 0)
        {
            lpAct->field_5E8--;
            lpAct->field_5C8 = 5;
            lpAct->field_5E4 = GV_RandU(16) + 40;

            if (GV_RandU(2))
            {
                diff = GV_RandU(64) + 256;
                lpAct->field_5F4 += diff;
            }
            else
            {
                diff = GV_RandU(64) + 256;
                lpAct->field_5F4 -= diff;
            }

            lpAct->field_60C.vx = (rcos(lpAct->field_5F4) * 25000) / 4096;
            lpAct->field_60C.vz = (rsin(lpAct->field_5F4) * 25000) / 4096;

            if (lpAct->field_60C.vz < 4000 || lpAct->control.mov.vz < 4000)
            {
                lpAct->field_60C.vy = (lpAct->field_60C.vy + 8000) / 2;
            }
            else
            {
                lpAct->field_60C.vy = (lpAct->field_60C.vy + 15000) / 2;
            }

            s11g_hind_800D61F8(lpAct);
        }
        else
        {
            lpAct->field_5C8 = 6;
            lpAct->field_5E4 = GV_RandU(16) + 16;
        }
        break;
    case 6:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 32);
        }
        else
        {
            lpAct->field_8CC = 1;
            lpAct->field_5C8 = 7;
            lpAct->field_5E4 = GV_RandU(32) + 70;
            lpAct->field_5F4 += 2048;
            lpAct->field_60C.vx = (rcos(lpAct->field_5F4) * 25000) / 4096 + 9000;
            lpAct->field_60C.vy = 13000;
            lpAct->field_60C.vz = (rsin(lpAct->field_5F4) * 25000) / 4096 + 9000;
        }
        break;
    case 7:
        lpAct->field_5D4 = 1;

        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 32);
        }
        else
        {
            lpAct->field_5C4 = 1;
            lpAct->field_5C8 = 0;
        }
        break;
    }
}

static void s11g_hind_800D9B80(LPHINDACT lpAct)
{
    int amount;
    int dir;
    int diff;

    switch (lpAct->field_5C8)
    {
    case 0:
        lpAct->field_5C8 = 4;
        lpAct->field_5E4 = 20;
        lpAct->field_60C = lpAct->field_4BC;
        lpAct->field_60C.vy = 10000;
        lpAct->field_5F8 = GV_RandU(2);
        /* fallthrough */
    case 4:
        lpAct->field_5D4 = 1;

        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 8);
            break;
        }

        lpAct->field_5F4 &= 0xFFF;

        if (lpAct->field_5F4 > 256 && lpAct->field_5F4 < 1792)
        {
            lpAct->field_5C8 = 4;
            lpAct->field_5E4 = 2;

            switch (GM_GameLevel)
            {
            default:
            case GM_LEVEL_EASY:
            case GM_LEVEL_NORMAL:
                amount = 8;
                break;
            case GM_LEVEL_HARD:
                amount = 16;
                break;
            case GM_LEVEL_EXTREME:
                amount = 16;
                break;
            }

            lpAct->field_5F4 = (lpAct->field_5F4 < 1024) ? lpAct->field_5F4 - amount : lpAct->field_5F4 + amount;
            lpAct->field_60C.vy = 13000;
        }
        else
        {
            lpAct->field_5C8 = 5;

            switch (GM_GameLevel)
            {
            default:
            case GM_LEVEL_EASY:
            case GM_LEVEL_NORMAL:
                lpAct->field_5E4 = GV_RandU(32) + 70;
                lpAct->field_5E8 = GV_RandU(4) * 4 + 4;
                break;
            case GM_LEVEL_HARD:
                lpAct->field_5E4 = GV_RandU(16) + 20;
                lpAct->field_5E8 = GV_RandU(2) + 3;
                break;
            case GM_LEVEL_EXTREME:
                lpAct->field_5E4 = GV_RandU(16) + 20;
                lpAct->field_5E8 = GV_RandU(2) + 2;
                break;
            }

            lpAct->field_60C.vy = 13000;
        }

        lpAct->field_60C.vx = rcos(lpAct->field_5F4) * 8;
        lpAct->field_60C.vz = rsin(lpAct->field_5F4) * 8;
        break;
    case 5:
        if (lpAct->field_5E4 > 0)
        {
            switch (GM_GameLevel)
            {
            default:
            case GM_LEVEL_EASY:
            case GM_LEVEL_NORMAL:
                s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 40);
                break;
            case GM_LEVEL_HARD:
                s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 32);
                break;
            case GM_LEVEL_EXTREME:
                s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 32);
                break;
            }
        }
        else if (lpAct->field_5E8 > 0)
        {
            lpAct->field_5E8--;
            lpAct->field_5C8 = 5;

            switch (GM_GameLevel)
            {
            default:
            case GM_LEVEL_EASY:
            case GM_LEVEL_NORMAL:
                lpAct->field_5E4 = GV_RandU(32) + 30;
                break;
            case GM_LEVEL_HARD:
                lpAct->field_5E4 = GV_RandU(16) + 20;
                break;
            case GM_LEVEL_EXTREME:
                lpAct->field_5E4 = GV_RandU(16) + 20;
                break;
            }

            if (lpAct->field_5F4 > 256 && lpAct->field_5F4 < 1792)
            {
                if (lpAct->field_5F4 > 1024)
                {
                    lpAct->field_5F8 = 1;
                }
                else
                {
                    lpAct->field_5F8 = 0;
                }

                lpAct->field_5E8 = GV_RandU(4) * 2 + 4;
            }
            else if (lpAct->field_5F4 > 2560 && lpAct->field_5F4 < 3587 && !(GV_Time & 63) && GV_RandU(2) == 0)
            {
                lpAct->field_5E8 = GV_RandU(4) * 2 + 4;
                lpAct->field_5F8 = 1 - lpAct->field_5F8;
            }

            if (lpAct->field_5F8 != 0)
            {
                lpAct->field_5F4 += 256;
            }
            else
            {
                lpAct->field_5F4 -= 256;
            }

            lpAct->field_60C.vx = (rcos(lpAct->field_5F4) * 30000) / 4096;
            lpAct->field_60C.vz = (rsin(lpAct->field_5F4) * 30000) / 4096;
            lpAct->field_60C.vy = (lpAct->field_60C.vy - 15000) / 2;
        }
        else
        {
            lpAct->field_5F4 &= 0xFFF;
            lpAct->field_5E8 = GV_RandU(2);
            lpAct->field_5E4 = GV_RandU(16) + 60;

            if (lpAct->field_5F8 != 0)
            {
                lpAct->field_5F4 += 256;
            }
            else
            {
                lpAct->field_5F4 -= 256;
            }

            lpAct->field_5C8 = 6;
        }
        break;
    case 6:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 16);
            break;
        }

        lpAct->field_8D4 = 1;
        lpAct->field_5C8 = 7;
        lpAct->field_5E4 = GV_RandU(16) + 60;
        dir = lpAct->field_5F4;

        if (lpAct->field_5F8 != 0)
        {
            dir += GV_RandU(256);
        }
        else
        {
            dir -= GV_RandU(256);
        }

        if (lpAct->field_5F4 <= 500 || lpAct->field_5F4 >= 1600)
        {
            lpAct->field_5F4 = dir;
        }

        lpAct->field_60C.vx = (rcos(lpAct->field_5F4) * 20000) / 4096;
        lpAct->field_60C.vy = 10000;
        lpAct->field_60C.vz = (rsin(lpAct->field_5F4) * 20000) / 4096;
        break;
    case 7:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 4);
            break;
        }

        lpAct->field_5C8 = 8;

        switch (GM_GameLevel)
        {
        default:
        case GM_LEVEL_EASY:
        case GM_LEVEL_NORMAL:
            lpAct->field_5E4 = GV_RandU(8) + 32;
            lpAct->field_5E8 = GV_RandU(2) + 2;
            break;
        case GM_LEVEL_HARD:
            lpAct->field_5E4 = GV_RandU(8) + 32;
            lpAct->field_5E8 = GV_RandU(2) + 1;
            break;
        case GM_LEVEL_EXTREME:
            lpAct->field_5E4 = GV_RandU(4) + 32;
            lpAct->field_5E8 = GV_RandU(2) + 1;
            break;
        }

        lpAct->field_60C.vx = (rcos(lpAct->field_5F4) * 25000) / 4096;
        lpAct->field_60C.vz = (rsin(lpAct->field_5F4) * 25000) / 4096;
        lpAct->field_60C.vy = (lpAct->field_60C.vy + 10000) / 2;

        switch (lpAct->field_8C0++ % 4)
        {
        case 1:
            s11g_hind_800D619C(lpAct, 23);
            break;
        case 0:
        case 2:
            s11g_hind_800D5E54(0, &lpAct->field_964, 132);
            break;
        case 3:
            s11g_hind_800D619C(lpAct, 24);
            break;
        }
        break;
    case 8:
        lpAct->field_5D4 = 1;

        if (lpAct->field_5E4 > 0)
        {
            switch (GM_GameLevel)
            {
            default:
            case GM_LEVEL_EASY:
            case GM_LEVEL_NORMAL:
                s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 64);
                break;
            case GM_LEVEL_HARD:
                s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 64);
                break;
            case GM_LEVEL_EXTREME:
                s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 64);
                break;
            }
        }
        else if (lpAct->field_5E8 > 0)
        {
            lpAct->field_5E8--;
            lpAct->field_5C8 = 8;
            lpAct->field_5E4 = GV_RandU(8) + 32;
            lpAct->field_5F8 = GV_RandU(2);

            if (lpAct->field_5F8 != 0)
            {
                diff = GV_RandS(128) - 512;
                lpAct->field_5F4 -= diff;
            }
            else
            {
                diff = GV_RandS(128) - 512;
                lpAct->field_5F4 += diff;
            }

            lpAct->field_60C.vx = (rcos(lpAct->field_5F4) * 25000) / 4096 + 5000;
            lpAct->field_60C.vz = (rsin(lpAct->field_5F4) * 25000) / 4096 + 5000;

            if (lpAct->field_60C.vz < 4000)
            {
                lpAct->field_60C.vy = (lpAct->field_60C.vy + 13000) / 2;
            }
            else
            {
                lpAct->field_60C.vy = (lpAct->field_60C.vy + 10000) / 2;
            }
        }
        else if (lpAct->field_434 < lpAct->field_430 / 5 && GV_RandU(4) < 3)
        {
            lpAct->field_5C8 = 5;
            lpAct->field_5E4 = GV_RandU(32) + 30;
            lpAct->field_5E8 = GV_RandU(4) * 4 + 4;
            lpAct->field_5F4 &= 0xFFF;
            lpAct->field_5F4 = (lpAct->field_5F4 / 512) * 512 + 256;
            lpAct->field_60C.vx = (rcos(lpAct->field_5F4) * 30000) / 4096;
            lpAct->field_60C.vz = (rsin(lpAct->field_5F4) * 30000) / 4096;
            lpAct->field_60C.vy = (lpAct->field_60C.vy + 10000) / 2;
        }
        else
        {
            lpAct->field_5C4 = 2;
            lpAct->field_5C8 = 0;
        }
        break;
    }
}

static void s11g_hind_800DA534(LPHINDACT lpAct)
{
    s11g_hind_800D61F8(lpAct);

    lpAct->field_5C8 = 5;
    lpAct->field_5E4 = 100;
    lpAct->field_5F8 = GV_RandU(2);

    if (lpAct->field_5F8 != 0)
    {
        lpAct->field_5F4 = (lpAct->field_5F4 + 2048) & 4095;
    }
    else
    {
        lpAct->field_5F4 = (lpAct->field_5F4 + 2048) & 4095;
    }

    if (lpAct->field_5F4 > 256 && lpAct->field_5F4 < 1792)
    {
        if (lpAct->field_5F4 < 1024)
        {
            lpAct->field_5F4 = 256;
        }
        else
        {
            lpAct->field_5F4 = 1792;
        }
    }

    lpAct->field_60C.vx = rcos(lpAct->field_5F4) * 43;
    lpAct->field_60C.vy = (lpAct->field_60C.vy + 10000) / 2;
    lpAct->field_60C.vz = rsin(lpAct->field_5F4) * 43;
}

static void s11g_hind_800DA614(LPHINDACT lpAct)
{
    int amount;

    s11g_hind_800D61F8(lpAct);

    lpAct->field_5C8 = 6;
    lpAct->field_5E4 = GV_RandU(8) + 16;

    switch (GM_GameLevel)
    {
    default:
    case GM_LEVEL_EASY:
    case GM_LEVEL_NORMAL:
        if ((lpAct->field_5E8 < 10) && ((lpAct->field_5E8 & 3) == 0))
        {
            if (GV_RandU(2) == 0)
            {
                lpAct->field_5F8 = 1 - lpAct->field_5F8;
            }
        }

        amount = 64;
        break;
    case GM_LEVEL_HARD:
        if ((lpAct->field_5E8 == 5) || (lpAct->field_5E8 == 10))
        {
            if (GV_RandU(2) == 0)
            {
                lpAct->field_5F8 = 1 - lpAct->field_5F8;
            }
        }

        amount = 70;
        break;
    case GM_LEVEL_EXTREME:
        if ((lpAct->field_5E8 == 5) || (lpAct->field_5E8 == 10))
        {
            if (GV_RandU(2) == 0)
            {
                lpAct->field_5F8 = 1 - lpAct->field_5F8;
            }
        }

        amount = 72;
        break;
    }

    if (lpAct->field_5F8 != 0)
    {
        lpAct->field_5F4 += amount;
    }
    else
    {
        lpAct->field_5F4 -= amount;
    }

    lpAct->field_60C.vx = rcos(lpAct->field_5F4) * ((lpAct->field_5E8 / 2) + 29);
    lpAct->field_60C.vy = 32000;
    lpAct->field_60C.vz = rsin(lpAct->field_5F4) * ((lpAct->field_5E8 / 2) + 29);
}

static void s11g_hind_800DA7C4(LPHINDACT lpAct)
{
    switch (lpAct->field_5C8)
    {
    case 0:
        lpAct->field_5C8 = 4;
        lpAct->field_5E4 = 0;
        lpAct->field_60C = lpAct->field_4BC;
        lpAct->field_60C.vy = 13000;
        /* fallthrough */
    case 4:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 32);
        }
        else
        {
            lpAct->field_5C8 = 7;
            lpAct->field_5E4 = 0;
        }
        break;
    case 5:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 128);
            lpAct->field_5D4 = 1;
        }
        else if (((lpAct->field_430 * 2) / 3) < lpAct->field_434)
        {
            if (GV_DiffDirS(lpAct->field_5F4, lpAct->control.turn.vy) > 0)
            {
                lpAct->field_5F8 = 1;
            }
            else
            {
                lpAct->field_5F8 = 0;
            }

            lpAct->field_5E8 = 24;
            s11g_hind_800DA614(lpAct);
        }
        else
        {
            lpAct->field_5C8 = 8;
            lpAct->field_5E4 = GV_RandU(16) + 32;
            lpAct->field_60C.vx = (rcos(lpAct->field_5F4) * 30000) / 4096;
            lpAct->field_60C.vy = 25000;
            lpAct->field_60C.vz = (rsin(lpAct->field_5F4) * 30000) / 4096;
            lpAct->field_5F4 += (GV_RandS(126) + 700) * (GV_RandU(2) * 2 - 1);
            lpAct->field_5F4 &= 4095;
        }
        break;
    case 6:
        if (lpAct->field_5E8 > 9)
        {
            lpAct->field_62C = lpAct->field_60C;
        }

        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 64);
        }
        else if (lpAct->field_5E8 > 0)
        {
            s11g_hind_800DA614(lpAct);
            lpAct->field_5E8--;
        }
        else
        {
            lpAct->field_5C8 = 7;
            lpAct->field_5E4 = 10;
        }
        break;
    case 7:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 32);
        }
        else
        {
            lpAct->field_8CC = 1;
            s11g_hind_800DA534(lpAct);
        }
        break;
    case 8:
        if (lpAct->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&lpAct->field_5FC, &lpAct->field_60C, 128);
        }
        else
        {
            lpAct->field_5C4 = 2;
            lpAct->field_5C8 = 0;
        }
        break;
    }
}

/*---------------------------------------------------------------------------*/

void s11g_hind_800DAAC8(LPHINDACT lpAct)
{
    SVECTOR  rot;
    SVECTOR  turn;
    SVECTOR  vec;
    SVECTOR  pos;
    SVECTOR  tmp;
    SVECTOR  tmp2;
    long     sp40;
    long     sp44;
    int      time;
    int      dist;
    int      delta;
    int      dx, dz;
    int      r1;
    int      r2;

    lpAct->field_5D4 = 0;
    lpAct->field_5F4 = (lpAct->field_5F4 + 4096) & 4095;

    lpAct->field_62C.vx = GM_PlayerPosition.vx;
    lpAct->field_62C.vy = GM_PlayerPosition.vy;
    lpAct->field_62C.vz = GM_PlayerPosition.vz;

    lpAct->field_5E0++;
    lpAct->field_5E4--;
    lpAct->field_5EC--;

    if (lpAct->field_8FC > 0)
    {
        lpAct->field_8FC--;
    }

    if (lpAct->field_434 < lpAct->field_430 / 3 && (GV_Time & 3) == 0)
    {
        s11g_hind_800D66F0(lpAct);
    }

    if (lpAct->field_5C4 != 4 && lpAct->field_658 == 0 && lpAct->control.mov.vy > 9000)
    {
        if (lpAct->field_8FC == 0)
        {
            lpAct->field_8FC = -1;
            lpAct->field_658 = 1;
            lpAct->field_5C4 = 0;
            lpAct->field_5C8 = 0;
        }
        else if (lpAct->field_434 < (lpAct->field_430 * 2) / 3 && lpAct->field_8FC > 0)
        {
            s11g_hind_800D5E54(0, &lpAct->field_964, 129);
            lpAct->field_8FC = -1;
            lpAct->field_658 = 1;
            lpAct->field_5C4 = 0;
            lpAct->field_5C8 = 0;
        }
    }

    switch (lpAct->field_658)
    {
    case 0:
        if (lpAct->field_5C4 != 4 && lpAct->field_64C != 0)
        {
            lpAct->field_5CC = lpAct->field_5C4;
            lpAct->field_5D0 = lpAct->field_5C8;
            lpAct->field_5C4 = 4;
            lpAct->field_5C8 = 0;
        }

        switch (lpAct->field_5C4)
        {
        case 0:
            s11g_hind_800DA7C4(lpAct);
            break;
        case 1:
            s11g_hind_800D9B80(lpAct);
            break;
        case 2:
            s11g_hind_800D96B0(lpAct);
            break;
        case 4:
            s11g_hind_800D9344(lpAct);
            break;
        }
        break;
    case 1:
        if (lpAct->field_5C4 == 0)
        {
            s11g_hind_800D6848(lpAct);
        }
        break;
    case 2:
        if (lpAct->field_5C4 == 0)
        {
            s11g_hind_800D7644(lpAct);
        }
        break;
    case 3:
        lpAct->field_A74 = 1;
        GV_DestroyActor(lpAct);
        break;
    }

    time = lpAct->field_5E0;
    lpAct->field_5FC.vx += rsin(time * 23) - rsin((time - 1) * 23);
    lpAct->field_5FC.vz += rsin(time * 32) - rsin((time - 1) * 32);

    if (amissile_alive_8009F490 == 1)
    {
        lpAct->field_93C = 1;
    }
    else if (lpAct->field_658 == 0 && lpAct->field_60C.vy > 0)
    {
        if (lpAct->field_5FC.vy > 20000)
        {
            lpAct->field_5FC.vy = 20000;
        }

        if (GM_RenderCamera.position.vy < 10000)
        {
            if (lpAct->field_93C == 0)
            {
                lpAct->field_93C = 1;
                lpAct->field_5FC.vy += 5000;
                lpAct->field_4BC.vy = lpAct->field_5FC.vy;
            }

            lpAct->field_5FC.vy -= (lpAct->field_5FC.vy - 15000) / 16;
        }
        else
        {
            if (lpAct->field_93C == 1)
            {
                lpAct->field_93C = 0;
                lpAct->field_5FC.vy -= 5000;
                lpAct->field_4BC.vy = lpAct->field_5FC.vy;
            }

            lpAct->field_5FC.vy -= (lpAct->field_5FC.vy - 10000) / 16;
        }
    }

    if (GM_GameStatus & STATE_CAM_CHANGE)
    {
        pos.vx = (GM_RenderCamera.position.vx * 31 + lpAct->field_4BC.vx) / 32;
        pos.vy = GM_RenderCamera.position.vy;
        pos.vz = (GM_RenderCamera.position.vz * 31 + lpAct->field_4BC.vz) / 32;
    }
    else
    {
        pos.vx = (GM_PlayerPosition.vx * 31 + lpAct->field_4BC.vx) / 32;
        pos.vy = GM_PlayerPosition.vy;
        pos.vz = (GM_PlayerPosition.vz * 31 + lpAct->field_4BC.vz) / 32;
    }

    dist = SquareRoot0(pos.vx * pos.vx + pos.vy * pos.vy + pos.vz * pos.vz);
    lpAct->field_964 = pos;

    delta = dist - lpAct->field_8C8;
    lpAct->field_8C8 = dist;

    if (lpAct->field_900 != 0)
    {
        s11g_hind_800D6260(&lpAct->field_4BC.vx, &lpAct->field_5FC.vx, &sp40, 4);
        vec.vx = sp40 / 2;
        s11g_hind_800D6260(&lpAct->field_4BC.vy, &lpAct->field_5FC.vy, &sp44, 4);
        vec.vy = 0;
        s11g_hind_800D6260(&lpAct->field_4BC.vz, &lpAct->field_5FC.vz, &sp40, 4);
        vec.vz = -sp40 / 2;
    }
    else
    {
        s11g_hind_800D6260(&lpAct->field_4BC.vx, &lpAct->field_5FC.vx, &sp40, 32);
        vec.vx = sp40 / 2;
        s11g_hind_800D6260(&lpAct->field_4BC.vy, &lpAct->field_5FC.vy, &sp44, 16);
        vec.vy = 0;
        s11g_hind_800D6260(&lpAct->field_4BC.vz, &lpAct->field_5FC.vz, &sp40, 32);
        vec.vz = -sp40 / 2;
    }

    if (vec.vx > 128)
    {
        vec.vx = 128;
    }
    else if (vec.vx < -128)
    {
        vec.vx = -128;
    }

    if (vec.vz > 128)
    {
        vec.vz = 128;
    }
    else if (vec.vz < -128)
    {
        vec.vz = -128;
    }

    dz = (lpAct->field_62C.vz - lpAct->field_4BC.vz) >> 1;
    dx = (lpAct->field_62C.vx - lpAct->field_4BC.vx) >> 1;

    rot.vx = 0;
    rot.vy = lpAct->control.rot.vy;
    rot.vz = 0;

    DG_SetPos2(&DG_ZeroVector, &rot);
    DG_PutVector(&vec, &vec, 1);

    turn.vx = vec.vz;
    turn.vy = ratan2(dx, dz) & 4095;
    turn.vz = vec.vx;

    switch (lpAct->field_5C4)
    {
    case 0:
        s11g_hind_800D648C(&lpAct->control.turn, &turn, 64);
        break;
    case 1:
        s11g_hind_800D648C(&lpAct->control.turn, &turn, 16);
        break;
    case 2:
        s11g_hind_800D648C(&lpAct->control.turn, &turn, 32);
        break;
    case 4:
        switch (lpAct->field_5C8)
        {
        case 4:
            tmp = turn;
            tmp.vy += ((lpAct->field_5E4 / 10) * 2 - 1) * 256;
            s11g_hind_800D648C(&lpAct->control.turn, &tmp, 32);
            /* fallthrough */
        case 5:
            tmp2 = turn;
            tmp2.vy -= ((lpAct->field_5E4 / 10) * 2 - 1) * 128;
            s11g_hind_800D648C(&lpAct->control.turn, &tmp2, 32);
            break;
        }
        break;
    }

    if (lpAct->field_900 != 0)
    {
        if (!(GV_Time & 15) || GV_RandU(16) == 0)
        {
            /* TODO: fix */
            r1 = dist / 8;
            r2 = dist / 8;

            tmp = lpAct->control.mov;
            tmp.vx += GV_RandU(32768) % r1;
            tmp.vy += (GV_RandU(32768) % r1) / 4;
            tmp.vz += GV_RandU(32768) % r2;
            AN_Blast_Rand(&tmp);

            GM_SeSet2(0, 63, 176);
            GM_SeSet2(0, 63, SE_EXPLOSION);

            if (GV_RandU(2))
            {
                GM_SeSet2(0, 63, SE_RICOCHET_WEAK);
            }

            if (GV_RandU(2))
            {
                GM_SeSet2(0, 63, SE_RICOCHET_STRONG);
            }

            lpAct->control.turn.vx += GV_RandS(512);
            lpAct->control.turn.vy += GV_RandS(512);
            lpAct->field_948 = 255;
        }

        GM_PadVibration = GV_RandU(2);
        GM_PadVibration2 = lpAct->field_948;
        lpAct->field_948 -= 8;
        s11g_hind_800D648C(&lpAct->control.turn, &turn, 16);
    }

    if (lpAct->field_95C > 0 && --lpAct->field_95C == 0)
    {
        s11g_hind_800D5E54(0, &pos, lpAct->field_960);
    }

    if (lpAct->field_940 == -1)
    {
        lpAct->field_940 = 1;

        if (GM_GameOverTimer == 0)
        {
            GM_SetSong(SNG_PLAY_02);
        }
    }

    if (GM_Vitality != 0 && GM_GameOverTimer == 0)
    {
        if (lpAct->field_940 == 0 && lpAct->control.mov.vy > 0)
        {
            lpAct->field_940 = 1;
            GM_SetSong(SNG_FIN_S);

            if (GM_GameOverTimer == 0)
            {
                GM_SetSong(SE_JOUCHUU_OFF);
            }

            lpAct->field_944 = 30;
        }
        else if (lpAct->field_940 == 1 && lpAct->control.mov.vy < 0)
        {
            lpAct->field_940 = 0;
            s11g_hind_800D5E54(0, &lpAct->control.mov, 200);
            GM_SeSet2(0, 127, 204);

            if (GM_GameOverTimer == 0)
            {
                GM_SetSong(SNG_FOUTP_L);
            }
        }
    }

    if (lpAct->field_8CC == 2)
    {
        lpAct->field_8CC = 3;
        s11g_hind_800D60D8(lpAct->field_8C8, &pos, 182);
    }
    else if (lpAct->field_8CC == 3)
    {
        lpAct->field_8CC = 4;
        s11g_hind_800D60D8(lpAct->field_8C8, &pos, 183);
    }
    else if (lpAct->field_8CC == 4)
    {
        lpAct->field_8CC = 5;
        s11g_hind_800D60D8(lpAct->field_8C8, &pos, 184);
    }

    if (lpAct->field_658 >= 2)
    {
        if ((mts_get_tick_count() - lpAct->last_time) >= 12)
        {
            lpAct->last_time = mts_get_tick_count();

            if (lpAct->nMissileDemoMode2 != 11)
            {
                s11g_hind_800D60D8(lpAct->field_8C8, &pos, 186);
            }
            else
            {
                GM_SeSet2(0, 127, 186);
            }
        }
    }
    else if ((mts_get_tick_count() - lpAct->last_time) >= 8)
    {
        lpAct->last_time = mts_get_tick_count();

        switch (lpAct->field_8CC)
        {
        case 0:
            s11g_hind_800D60D8(lpAct->field_8C8, &pos, 181);
            break;
        case 1:
            s11g_hind_800D60D8(lpAct->field_8C8, &pos, 181);

            if (ABS(lpAct->field_4BC.vx) < 10000 && ABS(lpAct->field_4BC.vz) < 10000)
            {
                lpAct->field_8CC = 2;
                GM_SeSet2(0, 127, 179);
            }
            break;
        case 5:
            s11g_hind_800D60D8(lpAct->field_8C8, &pos, 185);

            if (delta == 0)
            {
                lpAct->field_8CC = 0;
            }
            break;
        }
    }

    if ((mts_get_tick_count() - lpAct->last_time2) >= 4)
    {
        lpAct->last_time2 = mts_get_tick_count();

        if (lpAct->field_5D4 == 1)
        {
            s11g_hind_800D60D8(lpAct->field_8C8, &pos, 177);
        }
    }

    if (lpAct->field_8D0 == 1)
    {
        lpAct->field_8D0 = 0;
        s11g_hind_800D60D8(lpAct->field_8C8, &pos, 176);
    }

    if (lpAct->field_8D4 == 1)
    {
        lpAct->field_8D4 = 0;
        s11g_hind_800D60D8(0, &pos, 180);
    }

    lpAct->body.rots[1].vy -= lpAct->field_4B4;
    lpAct->body.rots[2].vx -= lpAct->field_4B8;
}
