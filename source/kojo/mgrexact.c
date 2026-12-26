/******************************************************************************
 * System   : METALGEAR^3 for PlayStation
 * Computer : PlayStation
 * OS       : PlayStation
 * Compiler : psyq
 * Module   : メタルギアREX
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
#include "strcode.h"

#include "common.h"
#include "mgrex.h"

#include "takabe/fadeio.h"
#include "takabe/thing.h"

extern void *NewMGSmoke1Offset(MATRIX *mat, SVECTOR *offset, int flag, int time);
extern void *NewMGSmoke2(MATRIX *mat, SVECTOR *offset, SVECTOR *vec, int time);
extern void *NewSpark2Laser(MATRIX *world);

extern MGREXACT gMGRexAct;
extern int s17a_800E5E30;

/******************************************************************************
 * locals
 */

static SVECTOR s17a_800C51D4[6] = {
    {6000, 0, 6000},
    {-6000, 0, 6000},
    {-5000, 0, 0},
    {0, 0, -5000},
    {-2000, 0, -5000},
    {2000, 0, -5000},
};

static SVECTOR s17a_800C5204 = {1500, 1500, 1500};
static SVECTOR s17a_800C520C = {400, 600, 400};
static SVECTOR s17a_800C5214 = {750, 70, 2932};
static SVECTOR s17a_800C521C = {750, 70, 3432};
static SVECTOR s17a_800C5224 = {0, -500, 1000};

static int s17a_800C522C = 0;

static SVECTOR s17a_800C5230 = {0, -2990, 500};
static SVECTOR s17a_800C5238 = {0, -600, 300};
static SVECTOR s17a_800C5240 = {0, -2459, 907};

static int SECTION(".bss") s17a_800E5E58;

/******************************************************************************
 * functions
 */

static void Behave1(LPMGREXACT lpAct);
static void Behave3(LPMGREXACT lpAct);
static void Behave2(LPMGREXACT lpAct);
static void Behave4(LPMGREXACT lpAct);
static void Behave0(LPMGREXACT lpAct);
static void Behave5(LPMGREXACT lpAct);
static void Behave6(LPMGREXACT lpAct);
static void s17a_800DB85C(LPMGREXACT lpAct);
static void s17a_800DBC24(LPMGREXACT lpAct);

/******************************************************************************
 * publics
 */

void MGRexAct(
    LPMGREXACT lpAct)
{
    SVECTOR svect1;
    GV_MSG msg;
    MATRIX *world;
    SVECTOR *vec;
    int nPlayerDis, nMinX, nMinZ, nMaxX, nMaxZ, i;

    lpAct->nTime++;

    lpAct->waistRots[0].vy = lpAct->nBodyTurn;
    memset(&lpAct->waistControl.step, 0x00, sizeof(SVECTOR));

    GM_ActMotion(&lpAct->objWaist);
    GM_ActMotion(&lpAct->objLeftLeg);
    GM_ActMotion(&lpAct->objRightLeg);

    lpAct->lLegRots[0] = lpAct->rLegRots[0] = DG_ZeroVector;

    lpAct->control.step.vx = lpAct->waistControl.step.vx * 10;
    lpAct->control.step.vy = 0;
    lpAct->control.step.vz = lpAct->waistControl.step.vz * 10;

    lpAct->control.mov.vy = lpAct->objWaist.height * 10;
    GM_ActControl(&lpAct->control);

    GM_ActObject(&lpAct->objWaist);
    DG_GetLightMatrix(&lpAct->control.mov, lpAct->light);
    DG_GetLightMatrix2(&lpAct->control.mov, lpAct->liqLight);

    if(!(GM_GameStatus & STATE_THERMG))
    {
        DG_COPY_VEC((VECTOR*)lpAct->liqLight[0].t, (VECTOR*)lpAct->light[0].t);
    }

    lpAct->waistRots[7].vx = 0;
    lpAct->waistRots[7].vy = 0;
    lpAct->waistRots[7].vz = 0;

    lpAct->waistRots[8] = lpAct->svectRailGunJointAngle;

    if(lpAct->nBehaveMode > 2)
    {
        lpAct->waistRots[3].vx = 170;
        lpAct->waistRots[3].vy = 0;
        lpAct->waistRots[3].vz = 0;
    }

    lpAct->field_1A3C = ratan2(lpAct->objWaist.objs->objs[4].world.m[0][2],
                               lpAct->objWaist.objs->objs[4].world.m[2][2]) & 4095;

    switch(lpAct->nBehaveMode)
    {
    case 0:
        Behave0(lpAct);
        break;
    case 1:
        Behave1(lpAct);
        break;
    case 2:
        Behave2(lpAct);
        break;
    case 3:
        Behave3(lpAct);
        break;
    case 4:
        Behave4(lpAct);
        break;
    case 5:
        Behave5(lpAct);
        break;
    case 6:
        Behave6(lpAct);
        break;
    case 7:
        break;
    }

    s17a_800DECE4(lpAct);
    s17a_800E44C0(lpAct);
    s17a_800DBC24(lpAct);

    lpAct->unused1 = 0;

    if(lpAct->nLifeNow == lpAct->nLifeOld)
        lpAct->nLifeTime = 10;
    else if(--lpAct->nLifeTime < 0)
        lpAct->nLifeOld = GV_NearSpeed(lpAct->nLifeOld, lpAct->nLifeNow, 64);

    world = &lpAct->objLeftLeg.objs->objs[8].world;
    DG_COPY_VEC(&svect1, (VECTOR*)world->t);
    GM_MoveTarget(lpAct->field_1948, &svect1);
    GM_PushTarget(lpAct->field_1948);

    world = &lpAct->objRightLeg.objs->objs[8].world;
    DG_COPY_VEC(&svect1, (VECTOR*)world->t);
    GM_MoveTarget(lpAct->field_194C, &svect1);
    GM_PushTarget(lpAct->field_194C);

    s17a_800DB85C(lpAct);

    MGRexPutBodySegments(lpAct, lpAct->lpBodySegments);
    MGRexPutFootSegments(lpAct, lpAct->lpFootSegments);
    MGRexCheckMissile(lpAct);

    nPlayerDis = SquareRoot0(
        (GM_SnakeCamera.position.vx - lpAct->control.mov.vx) * (GM_SnakeCamera.position.vx - lpAct->control.mov.vx) +
        (GM_SnakeCamera.position.vz - lpAct->control.mov.vz) * (GM_SnakeCamera.position.vz - lpAct->control.mov.vz));

    if(!lpAct->bInRange)
    {
        if((nPlayerDis < 10000) || (GM_SnakeCamera.position.vz < lpAct->control.mov.vz) || (s17a_800E5E30 != 0))
        {
            msg.address = 0xC356;
            msg._len = 2;
            msg.message[0] = 1;
            msg.message[1] = HASH_ENTER;
            GV_SendMessage(&msg);
            lpAct->bInRange = TRUE;
        }
    }
    else
    {
        if((nPlayerDis > 12000) && (lpAct->control.mov.vz + 2000 < GM_SnakeCamera.position.vz) && (s17a_800E5E30 == 0))
        {
            msg.address = 0xC356;
            msg._len = 2;
            msg.message[0] = 1;
            msg.message[1] = HASH_LEAVE;
            GV_SendMessage(&msg);
            lpAct->bInRange = FALSE;
        }
    }

    if(s17a_800E5E30 != 0)
        s17a_800E5E30--;

    lpAct->nBodyTurn = lpAct->waistRots[0].vy;
    RotMatrixY(lpAct->nBodyTurn, &lpAct->objWaist.objs->world);
    lpAct->waistRots[0].vy = 0;

    vec = (SVECTOR*)SCRPAD_ADDR;
    DG_SetPos(&lpAct->objWaist.objs->world);
    DG_PutVector(s17a_800C51D4, vec, 6);

    nMinX = nMinZ = 32000;
    for(i = 6; i > 0; i--)
    {
        nMinX = __min(nMinX, vec->vx);
        nMinZ = __min(nMinZ, vec->vz);
        vec++;
    }

    vec = (SVECTOR*)SCRPAD_ADDR;
    nMaxX = nMaxZ = -32000;
    for(i = 6; i > 0; i--)
    {
        nMaxX = __max(nMaxX, vec->vx);
        nMaxZ = __max(nMaxZ, vec->vz);
        vec++;
    }

    if(nMinX < -13000)
    {
        lpAct->control.mov.vx -= 13000;
        lpAct->control.mov.vx -= nMinX;
    }

    if(nMinZ < -25000)
    {
        lpAct->control.mov.vz -= 25000;
        lpAct->control.mov.vz -= nMinZ;
    }

    if(nMaxX > 13000)
    {
        lpAct->control.mov.vx += 13000;
        lpAct->control.mov.vx -= nMaxX;
    }

    if(nMaxZ > 25000)
    {
        lpAct->control.mov.vz += 25000;
        lpAct->control.mov.vz -= nMaxZ;
    }
}

void MGRexDie(
    LPMGREXACT lpAct)
{
    int i;

    GM_FreeControl(&lpAct->control);
    GM_FreeObject(&lpAct->objWaist);
    GM_FreeObject(&lpAct->objLeftLeg);
    GM_FreeObject(&lpAct->objRightLeg);
    GM_FreeControl(&lpAct->control2);
    GM_FreeObject((OBJECT*)&lpAct->objCockpit);
    GM_FreeObject((OBJECT*)&lpAct->objCockpit3);
    GM_FreeObject((OBJECT*)&lpAct->objCockpit2);
    GM_FreeObject((OBJECT*)&lpAct->objRadar);
    GM_FreeObject((OBJECT*)&lpAct->objLeftHatch);
    GM_FreeObject((OBJECT*)&lpAct->objRightHatch);

    lpAct->objWaist.objs->objs[3].model->ty = lpAct->field_1A9C;
    GM_FreeTarget(lpAct->field_1948);
    GM_FreeTarget(lpAct->field_194C);

    if(lpAct->lpBodySegments != NULL)
    {
        for(i = 0; i < 45; i++)
        {
            HZD_DequeueDynamicSegment(lpAct->control.map->hzd, &lpAct->lpBodySegments[i]);
        }

        GV_Free(lpAct->lpBodySegments);
        lpAct->lpBodySegments = NULL;
    }

    gMGRexAct = *lpAct;
}

/******************************************************************************
 * statics
 */

static void Behave1(
    LPMGREXACT lpAct)
{
    SVECTOR pos;

    if(--lpAct->field_0758 < 0)
        lpAct->field_0758 = 0;

    if(--lpAct->field_075C < 0)
        lpAct->field_075C = 0;

    if(--lpAct->field_0760 < 0)
        lpAct->field_0760 = 0;

    if(--lpAct->field_0764 < 0)
        lpAct->field_0764 = 0;

    if(--lpAct->field_0768 < 0)
        lpAct->field_0768 = 0;

    if(--lpAct->field_076C < 0)
        lpAct->field_076C = 0;

    if(--lpAct->field_0770 < 0)
        lpAct->field_0770 = 0;

    if(--lpAct->field_0774 < 0)
        lpAct->field_0774 = 0;

    s17a_800E3C7C(lpAct);

    switch(lpAct->field_1980)
    {
    case 0:
        lpAct->field_06FC = 1;
        s17a_800DD910(lpAct);
        break;
    case 1:
        if(lpAct->field_1988 == 0 || GM_GameLevel <= 0)
        {
            lpAct->field_06FC = 1;
            s17a_800DD910(lpAct);
        }
        else
        {
            s17a_800DF3E8(lpAct);
            switch (lpAct->field_06FC)
            {
            case 2:
                s17a_800DD910(lpAct);
                break;
            case 3:
                s17a_800E0328(lpAct);
                break;
            case 4:
                s17a_800DFAE8(lpAct);
                break;
            case 5:
                s17a_800DFF74(lpAct);
                break;
            case 6:
                s17a_800DF720(lpAct);
                break;
            case 7:
                break;
            default:
                lpAct->field_06FC = 2;
                break;
            }
        }
        break;
    case 2:
        s17a_800DF3E8(lpAct);
        switch (lpAct->field_06FC)
        {
        case 2:
            s17a_800DD910(lpAct);
            break;
        case 3:
            s17a_800E0328(lpAct);
            break;
        case 4:
            s17a_800DFAE8(lpAct);
            break;
        case 5:
            s17a_800DFF74(lpAct);
            break;
        case 6:
            s17a_800DF720(lpAct);
            break;
        case 7:
            break;
        default:
            lpAct->field_06FC = 2;
            break;
        }
        break;
    }

    if((lpAct->field_0720 == 0) && (lpAct->field_05BC > 0) && (lpAct->targetRadar == NULL))
    {
        lpAct->targetRadar = GM_AllocTarget();
        GM_SetTarget(lpAct->targetRadar, TARGET_POWER | TARGET_SEEK | TARGET_TOUCH, ENEMY_SIDE, &s17a_800C5204);
        GM_SetPowerTarget(lpAct->targetRadar, POWER_DECREASE, -1, lpAct->field_05BC, 0, &DG_ZeroVector);
        GM_InitControl(&lpAct->radarControl, lpAct->nName, lpAct->nMap);
        GM_ConfigControlAttribute(&lpAct->radarControl, 1);
    }
    if((lpAct->field_0720 == 0) && (lpAct->field_05BC <= 0) && (lpAct->targetRadar == NULL) &&
        (lpAct->field_05C4 > 0) && (lpAct->targetCockpit2 == NULL))
    {
        lpAct->targetCockpit2 = GM_AllocTarget();
        GM_SetTarget(lpAct->targetCockpit2, TARGET_POWER | TARGET_SEEK | TARGET_TOUCH, ENEMY_SIDE, &s17a_800C520C);
        GM_SetPowerTarget(lpAct->targetCockpit2, POWER_DECREASE, -1, lpAct->field_05C4, 0,
                          &DG_ZeroVector);
        GM_InitControl(&lpAct->cockpit2Control, lpAct->nName, lpAct->nMap);
        GM_ConfigControlAttribute(&lpAct->cockpit2Control, 1);
    }

    if(lpAct->targetRadar != NULL)
    {
        DG_SetPos(&lpAct->objWaist.objs->objs[6].world);
        DG_PutVector(&s17a_800C5214, &pos, 1);
        GM_MoveTarget(lpAct->targetRadar, &pos);
        lpAct->radarControl.mov = pos;

        if(lpAct->targetRadar->damaged)
        {
            lpAct->targetRadar->damaged = 0;
            lpAct->field_076C = lpAct->field_05C0;
            s17a_800E3BA8(lpAct, 2);
            lpAct->field_1A2C = GM_PlayerControl->mov;
            GM_SeSetPan(&pos, 0xB0, 0x3F);
            lpAct->field_1968 = 0x3C;
            NewMGSmoke1Offset(&lpAct->objWaist.objs->objs[6].world,
                              &s17a_800C521C, 1, 0x5A);
        }

        lpAct->field_05BC = lpAct->targetRadar->vital;
        lpAct->nLifeNow = lpAct->field_05BC;
        if(lpAct->nLifeNow < 0)
            lpAct->nLifeNow = 0;

        if(lpAct->field_05BC <= 0)
        {
            GM_FreeControl(&lpAct->radarControl);
            GM_FreeTarget(lpAct->targetRadar);
            lpAct->targetRadar = NULL;
            GM_FreeObject((OBJECT*)&lpAct->objRadar);
            GM_InitObjectNoRots(&lpAct->objRadar, GV_StrCode("radar_f2"),
                                0x15D, 0);
            GM_ConfigObjectLight((OBJECT*)&lpAct->objRadar, lpAct->light);
            GM_ConfigObjectRoot((OBJECT*)&lpAct->objRadar, &lpAct->objWaist, 6);
            if(lpAct->targetUnused != NULL)
            {
                GM_FreeControl(&lpAct->unusedControl);
                GM_FreeTarget(lpAct->targetUnused);
                lpAct->targetUnused = NULL;
            }
            lpAct->field_0720 = 2;
        }
        else
        {
            if(lpAct->field_1968 != 0)
            {
                lpAct->targetRadar->class = TARGET_AVAIL;
                lpAct->field_1968--;
            }
            else
                lpAct->targetRadar->class = TARGET_POWER | TARGET_SEEK;
        }
    }

    if(lpAct->targetCockpit2 != NULL)
    {
        pos.vx = lpAct->objCockpit2.objs->objs[1].world.t[0];
        pos.vy = lpAct->objCockpit2.objs->objs[1].world.t[1];
        pos.vz = lpAct->objCockpit2.objs->objs[1].world.t[2];
        GM_MoveTarget(lpAct->targetCockpit2, &pos);
        lpAct->cockpit2Control.mov = pos;

        if(lpAct->targetCockpit2->damaged)
        {
            lpAct->targetCockpit2->damaged = 0;
            lpAct->field_0770 = lpAct->field_05C8;
            s17a_800E3BA8(lpAct, 2);
            lpAct->field_1A2C = GM_PlayerControl->mov;
            GM_SeSetMode(&pos, 0xBE, GM_SEMODE_BOMB);
            GM_SeSetMode(&pos, 0x82, GM_SEMODE_BOMB);
            lpAct->field_1968 = 0x3C;
            NewMGSmoke1Offset(&lpAct->objCockpit2.objs->objs[1].world, &s17a_800C5224, 1,
                              0x5A);
        }

        lpAct->field_05C4 = lpAct->targetCockpit2->vital;
        lpAct->nLifeNow = lpAct->field_05C4;
        if(lpAct->nLifeNow < 0)
            lpAct->nLifeNow = 0;

        if(lpAct->field_05C4 <= 0)
        {
            GM_FreeControl(&lpAct->cockpit2Control);
            GM_FreeTarget(lpAct->targetCockpit2);
            lpAct->targetCockpit2 = NULL;
            if(lpAct->targetUnused != NULL)
            {
                GM_FreeControl(&lpAct->unusedControl);
                GM_FreeTarget(lpAct->targetUnused);
                lpAct->targetUnused = NULL;
            }
            lpAct->field_0720 = 1;
        }
        else
        {
            if(lpAct->field_1968 != 0)
            {
                lpAct->targetCockpit2->class = TARGET_AVAIL;
                lpAct->field_1968--;
            }
            else
                lpAct->targetCockpit2->class = TARGET_POWER | TARGET_SEEK;
        }
    }

    MENU_DrawBar2(28, 1500 * lpAct->nLifeOld / lpAct->life_total,
                  1500 * lpAct->nLifeNow / lpAct->life_total, 1500,
                  &lpAct->life_conf);

    if((lpAct->field_0720 == 1) || (lpAct->field_0720 == 2))
    {
        lpAct->field_0724 = 0;
        lpAct->field_1AA8 = 0;
        lpAct->nBehaveMode++;
        GM_ConfigControlAttribute(&lpAct->control2, 1);
        THING_Msg_SendMessage(0x3B49, HASH_STOP);
        NewFadeInOut(2, 0x1E);
    }
}

static void Behave3(
    LPMGREXACT lpAct)
{
    if(lpAct->nTime < 5)
        lpAct->field_1A2C = GM_PlayerPosition;

    Behave1(lpAct);
}

static void Behave2(
    LPMGREXACT lpAct)
{
    lpAct->field_0724 = -1;

    if(lpAct->field_1960 != 0)
        MGRexSetMode(lpAct, 2, 0);

    lpAct->field_198C.vx = GV_NearExp8(lpAct->field_198C.vx, GV_RandS(0x80));
    lpAct->field_198C.vy = GV_NearExp8(lpAct->field_198C.vy, GV_RandS(0x80));
    MENU_DrawBar2(28, lpAct->nLifeOld * 1500 / lpAct->life_total,
                  lpAct->nLifeNow * 1500 / lpAct->life_total, 1500,
                  (MENU_BAR_CONF*)&lpAct->life_conf);

    GM_GameStatus |= STATE_JAMMING;

    if(++lpAct->field_1AA8 > 32)
    {
        if(GM_GameOverTimer != 0)
        {
            MGRexSetMode(lpAct, 0, 0);
        }
        else
        {
            THING_Msg_SendMessage(0x62FE, 0x71F1);
            THING_Msg_SendMessage(0x7169, HASH_KILL);
            lpAct->field_0720 = 0;
            gMGRexAct = *lpAct;
            GV_DestroyActor(&lpAct->actor);
            GM_GameStatus &= ~STATE_JAMMING;
            GM_GameStatus &= ~STATE_SHOW_LIFEBAR;
            GCL_ExecProc(lpAct->field_1764, NULL);
        }
    }
}

static void Behave4(
    LPMGREXACT lpAct)
{
    lpAct->field_0724 = -1;

    if(lpAct->field_1960 != 0)
        MGRexSetMode(lpAct, 0xB, 0);

    MENU_DrawBar2(28, 1500 * lpAct->nLifeOld / lpAct->life_total,
                  1500 * lpAct->nLifeNow / lpAct->life_total, 1500,
                  &lpAct->life_conf);

    if(++lpAct->field_1AA8 > 39)
    {
        if(GM_GameOverTimer != 0)
        {
            MGRexSetMode(lpAct, 0, 0);
        }
        else
        {
            THING_Msg_SendMessage(0x62FE, 0x71F1);
            THING_Msg_SendMessage(0x7169, HASH_KILL);
            lpAct->field_0720 = 0;

            gMGRexAct = *lpAct;

            GV_DestroyActor(&lpAct->actor);
            GM_GameStatus &= ~STATE_SHOW_LIFEBAR;
            GCL_ExecProc(lpAct->field_1768, NULL);
        }
    }
}

static void Behave0(
    LPMGREXACT lpAct)
{
    SVECTOR vec;

    if(lpAct->nTime > 300)
    {
        lpAct->field_1A2C = GM_PlayerPosition;
        lpAct->nBehaveMode = 1;
    }

    if(lpAct->nTime == 180)
    {
        MGRexSetMode(lpAct, 0, 0);
    }
    else if(lpAct->nTime == 270)
    {
        DG_COPY_VEC( &vec, (VECTOR*)lpAct->objWaist.objs->objs[3].world.t );
        GM_SeSetPan(&vec, 177, 63);
    }

    if(lpAct->nTime == 120)
        GM_SeSetMode(&lpAct->control.mov, 179, GM_SEMODE_BOMB);
}

static void Behave5(
    LPMGREXACT lpAct)
{
    SVECTOR  vec;
    GV_MSG  *msg;
    int      count;

    if(lpAct->targetCockpit2 == NULL)
    {
        lpAct->targetCockpit2 = GM_AllocTarget();
        vec.vx = 0x190;
        vec.vy = 0x258;
        vec.vz = 0x190;
        GM_SetTarget(lpAct->targetCockpit2, TARGET_POWER | TARGET_SEEK | TARGET_TOUCH, ENEMY_SIDE, &vec);
        GM_SetPowerTarget(lpAct->targetCockpit2, POWER_DECREASE, -1, lpAct->field_05C4, 0,
                          &DG_ZeroVector);
    }

    vec.vx = lpAct->objCockpit2.objs->objs[1].world.t[0];
    vec.vy = lpAct->objCockpit2.objs->objs[1].world.t[1];
    vec.vz = lpAct->objCockpit2.objs->objs[1].world.t[2];
    GM_MoveTarget(lpAct->targetCockpit2, &vec);

    count = GV_ReceiveMessage(lpAct->nName, &msg);
    for(; count > 0; count--)
    {
        if(msg->message[0] == HASH_KILL)
        {
            GM_FreeTarget(lpAct->targetCockpit2);
            GV_DestroyActor(&lpAct->actor);
            break;
        }
        msg++;
    }
}

static void Behave6(
    LPMGREXACT lpAct)
{
    /* do nothing */
}

static void s17a_800DB85C(
    LPMGREXACT lpAct)
{
    SVECTOR svect1;
    SVECTOR svect2;
    int nFlag, nSoundId;
    MATRIX *lpWorld;
    DG_OBJ *lpObj;
    BOOL bPlaySound;

    nFlag = lpAct->field_1ACC;
    lpWorld = &lpAct->objLeftLeg.objs->objs[8].world;

    if(nFlag & 0x1)
    {
        if(lpWorld->t[1] > 750)
        {
            lpAct->field_1ACC &= ~0x1;
        }
    }
    else if(lpWorld->t[1] <= 750)
    {
        lpAct->field_1ACC |= 0x1;
        DG_COPY_VEC(&svect1, (VECTOR*)lpWorld->t);

        if(lpAct->field_1950 == 7 || lpAct->field_1950 == 9)
        {
            nSoundId = 192;
        }
        else
        {
            nSoundId = 184;
        }

        GM_SeSetMode(&svect1, nSoundId, GM_SEMODE_BOMB);
        svect1.vy = -32000;
        GM_SetNoise(255, 16, &svect1);
    }

    lpWorld = &lpAct->objRightLeg.objs->objs[8].world;

    if(nFlag & 0x2)
    {
        if(lpWorld->t[1] > 750)
        {
            lpAct->field_1ACC &= ~0x2;
        }
    }
    else if(lpWorld->t[1] <= 750)
    {
        lpAct->field_1ACC |= 0x2;
        DG_COPY_VEC(&svect2, (VECTOR*)lpWorld->t);

        if(lpAct->field_1950 == 8 || lpAct->field_1950 == 9)
        {
            nSoundId = 192;
        }
        else
        {
            nSoundId = 184;
        }

        GM_SeSetMode(&svect2, nSoundId, GM_SEMODE_BOMB);
        svect2.vy = -32000;
        GM_SetNoise(255, 16, &svect2);
    }

    lpObj = NULL;
    bPlaySound = FALSE;

    if(lpAct->objLeftLeg.action2 == 45)
    {
        if(lpAct->objLeftLeg.m_ctrl->info2.frame == 0)
        {
            bPlaySound = TRUE;
            lpObj = &lpAct->objLeftLeg.objs->objs[12];
        }

        if(lpAct->objLeftLeg.m_ctrl->info2.frame == 5)
        {
            bPlaySound = TRUE;
            lpObj = &lpAct->objLeftLeg.objs->objs[10];
        }
    }

    if(lpAct->objRightLeg.action2 == 46)
    {
        if(lpAct->objRightLeg.m_ctrl->info2.frame == 0)
        {
            bPlaySound = TRUE;
            lpObj = &lpAct->objRightLeg.objs->objs[12];
        }

        if(lpAct->objRightLeg.m_ctrl->info2.frame == 5)
        {
            bPlaySound = TRUE;
            lpObj = &lpAct->objRightLeg.objs->objs[10];
        }
    }

    if(bPlaySound)
    {
        DG_COPY_VEC(&svect1, (VECTOR*)lpObj->world.t);
        GM_SeSetMode(&svect1, 198, GM_SEMODE_BOMB);
    }

    if(lpAct->nBehaveMode < 3)
    {
        if((lpAct->field_1ACC & 0x4) && lpAct->field_1980 != 2)
        {
            lpAct->field_1ACC &= ~0x4;
            s17a_800C522C += GV_PassageTime;

            if(s17a_800C522C > 5)
            {
                DG_COPY_VEC(&svect1, (VECTOR *)lpAct->objWaist.objs->objs[6].world.t);
                s17a_800C522C = 0;
                GM_SeSetMode(&svect1, 199, GM_SEMODE_BOMB);
            }
        }
    }
}

static void s17a_800DBC24(
    LPMGREXACT lpAct)
{
    MATRIX world;
    MATRIX rot;

    if(lpAct->objWaist.action == 48 && lpAct->objWaist.m_ctrl->info1.frame == 59)
    {
        NewMGSmoke2(&lpAct->objLeftLeg.objs->objs[7].world, &s17a_800C5230, &s17a_800C5238, 30);
        NewMGSmoke2(&lpAct->objRightLeg.objs->objs[7].world, &s17a_800C5230, &s17a_800C5238, 30);
    }

    if(lpAct->objWaist.action == 12 && lpAct->objWaist.m_ctrl->info1.frame == 18)
    {
        NewMGSmoke2(&lpAct->objLeftLeg.objs->objs[7].world, &s17a_800C5230, &s17a_800C5238, 8);
        NewMGSmoke2(&lpAct->objRightLeg.objs->objs[7].world, &s17a_800C5230, &s17a_800C5238, 8);
    }

    if(lpAct->objWaist.action == 9 && lpAct->objWaist.m_ctrl->info1.frame == 24)
    {
        NewMGSmoke2(&lpAct->objLeftLeg.objs->objs[7].world, &s17a_800C5230, &s17a_800C5238, 10);
        NewMGSmoke2(&lpAct->objRightLeg.objs->objs[7].world, &s17a_800C5230, &s17a_800C5238, 10);
    }

    if (lpAct->objLeftLeg.action == 13)
    {
        if (lpAct->objLeftLeg.m_ctrl->info1.frame > 24)
        {
            s17a_800E5E58 = (s17a_800E5E58 + 1) & 1;

            if(s17a_800E5E58 == 1)
            {
                DG_SetPos(&lpAct->objLeftLeg.objs->objs[10].world);
            }
            else
            {
                DG_SetPos(&lpAct->objLeftLeg.objs->objs[12].world);
            }

            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&world);
            rot = DG_ZeroMatrix;
            RotMatrixX(-200, &rot);
            MulMatrix(&world, &rot);
            NewSpark2Laser(&world);
        }

        if(lpAct->field_1A64 == 25)
        {
            DG_SetPos(&lpAct->objLeftLeg.objs->objs[10].world);
            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&world);
            rot = DG_ZeroMatrix;
            RotMatrixX(-800, &rot);
            MulMatrix(&world, &rot);
            NewSpark2Laser(&world);

            DG_SetPos(&lpAct->objLeftLeg.objs->objs[12].world);
            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&world);
            rot = DG_ZeroMatrix;
            RotMatrixX(-800, &rot);
            MulMatrix(&world, &rot);
            NewSpark2Laser(&world);
        }
    }

    if(lpAct->objRightLeg.action == 14)
    {
        if(lpAct->objRightLeg.m_ctrl->info1.frame > 24)
        {
            s17a_800E5E58 = (s17a_800E5E58 + 1) & 1;

            if(s17a_800E5E58 != 0)
            {
                DG_SetPos(&lpAct->objRightLeg.objs->objs[10].world);
            }
            else
            {
                DG_SetPos(&lpAct->objRightLeg.objs->objs[12].world);
            }

            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&world);
            rot = DG_ZeroMatrix;
            RotMatrixX(-200, &rot);
            MulMatrix(&world, &rot);
            NewSpark2Laser(&world);
        }

        if(lpAct->field_1A64 == 25)
        {
            DG_SetPos(&lpAct->objRightLeg.objs->objs[10].world);
            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&world);
            rot = DG_ZeroMatrix;
            RotMatrixX(-800, &rot);
            MulMatrix(&world, &rot);
            NewSpark2Laser(&world);

            DG_SetPos(&lpAct->objRightLeg.objs->objs[12].world);
            DG_MovePos(&s17a_800C5240);
            ReadRotMatrix(&world);
            rot = DG_ZeroMatrix;
            RotMatrixX(-800, &rot);
            MulMatrix(&world, &rot);
            NewSpark2Laser(&world);
        }
    }
}
