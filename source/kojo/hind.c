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

/******************************************************************************
 * functions
 */

/* hindact.c */
extern void HindAct(LPHINDACT lpAct);
extern void HindDie(LPHINDACT lpAct);

/******************************************************************************
 * locals
 */

static SVECTOR TargetSize = {5000, 3000, 5000};
static SVECTOR TargetForce = {100, 0, 0};

/******************************************************************************
 */

static void GetInts(char *opt, int *out)
{
    char *str;

    while((str = GCL_NextStr()) != NULL)
    {
        *out++ = GCL_StrToInt(str);
    }
}

/******************************************************************************
 * publics
 */

void* NewHindBoss(int nName, int nMap)
{
    SVECTOR   svect1;
    VECTOR    vect1, vect2, vect3;
    LPHINDACT lpAct;
    HZD_SEG*  lpHzdWall;
    HZD_FLR*  lpHzdFloor;
    int       i;
    char*     lpOption;

    if((lpAct = GV_NewActor(GV_ACTOR_USER, sizeof(HINDACT))) == NULL)
        return NULL;

    GV_SetNamedActor(lpAct, HindAct, HindDie, "hind.c");

    if(GM_InitControl(&lpAct->control, nName, nMap) < 0)
    {
        GV_DestroyActor(&lpAct->actor);
        return NULL;
    }

    lpAct->name = nName;

    lpAct->body_light[0].t[0] = 16;
    lpAct->body_light[0].t[1] = 16;
    lpAct->body_light[0].t[2] = 16;

    if(GCL_GetOption('a'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->body_light[0].t[0] = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->body_light[0].t[1] = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->body_light[0].t[2] = GCL_StrToInt(lpOption);
    }

    lpAct->field_41C = 233;
    lpAct->field_420 = 205;

    if(GCL_GetOption('r'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_41C = GCL_StrToInt(lpOption);

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_420 = GCL_StrToInt(lpOption);
    }

    if(GCL_GetOption('e'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_424 = GCL_StrToInt(lpOption) * 1000000 / 108000 * 16;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_428 = GCL_StrToInt(lpOption) * 16 / 30;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_42C = GCL_StrToInt(lpOption) * 4096 / 360;
    }

    lpAct->field_444 = 1;

    if(GCL_GetOption('d'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_430 = lpAct->field_434 = GCL_StrToInt(lpOption);

        lpAct->damage = 1024 / lpAct->field_430 + 1;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_438 = (GCL_StrToInt(lpOption) + 1);

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_43C = GCL_StrToInt(lpOption) * 1000000 / 108000 * 16;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_440 = GCL_StrToInt(lpOption) * 16 / 30;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_444 = GCL_StrToInt(lpOption);

        if(lpAct->field_444 <= 0)
            lpAct->field_444 = 1;
    }

    if(GCL_GetOption('g'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_448 = GCL_StrToInt(lpOption) + 1;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_44C = GCL_StrToInt(lpOption) * 4096 / 360;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_450 = GCL_StrToInt(lpOption) * 4096 / 360;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_454 = GCL_StrToInt(lpOption) * 4096 / 360;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_458 = GCL_StrToInt(lpOption) * 4096 / 360;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_45C = GCL_StrToInt(lpOption);

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_460 = GCL_StrToInt(lpOption);

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_464 = GCL_StrToInt(lpOption) * 1000;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_468 = GCL_StrToInt(lpOption) * 1000000 / 108000;
    }

    if(GCL_GetOption('m'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_46C = GCL_StrToInt(lpOption);

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_470 = GCL_StrToInt(lpOption);

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_474 = GCL_StrToInt(lpOption) + 1;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_478 = GCL_StrToInt(lpOption) * 4096 / 360;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_47C = GCL_StrToInt(lpOption) * 4096 / 360;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_480 = GCL_StrToInt(lpOption);

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_484 = GCL_StrToInt(lpOption);

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_488 = GCL_StrToInt(lpOption) * 1000;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_48C = GCL_StrToInt(lpOption) * 1000000 / 108000;

        if((lpOption = GCL_NextStr()) != NULL)
            if(GCL_StrToInt(lpOption) == 1)
                lpAct->field_490 = &GM_PlayerPosition;
    }

    if(GCL_GetOption('p'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_4BC.vx = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_4BC.vy = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_4BC.vz = (GCL_StrToInt(lpOption) * 1000);

        lpAct->field_5FC = lpAct->field_4BC;
        lpAct->field_60C = lpAct->field_4BC;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->control.turn.vx = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->control.turn.vy = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->control.turn.vz = GCL_StrToInt(lpOption) * 4096 / 360;

        if((lpOption = GCL_NextStr()) != NULL)
        {
            svect1.vx = 0;
            svect1.vy = 0;
            svect1.vz = 0;
            DG_SetPos2(&svect1, &lpAct->control.turn);
            svect1.vz = GCL_StrToInt(lpOption) * 1000000 / 108000 * 16;
            DG_PutVector(&svect1, &svect1, 1);
            lpAct->field_4DC = svect1.vx;
            lpAct->field_4E0 = svect1.vy;
            lpAct->field_4E4 = svect1.vz;
        }

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_4A0 = GCL_StrToInt(lpOption);

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_494 = GCL_StrToInt(lpOption) * 1000;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_498 = GCL_StrToInt(lpOption) * 1000;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_49C = GCL_StrToInt(lpOption) * 1000;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_4AA = GCL_StrToInt(lpOption);

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_4A4 = GCL_StrToInt(lpOption) * 4096 / 360;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_4A6 = GCL_StrToInt(lpOption) * 4096 / 360;

        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_4A8 = GCL_StrToInt(lpOption) * 4096 / 360;
    }

    if(GCL_GetOption('b'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_4AC = GCL_StrToInt(lpOption);
    }

    if(GCL_GetOption('w'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_4B0 = (GCL_StrToInt(lpOption) * 1000);
    }

    lpAct->end_proc = -1;

    if(GCL_GetOption('z'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->end_proc = GCL_StrToInt(lpOption);
    }

    lpAct->control.r_sphere = -2;
    lpAct->control.interp = 0;
    GM_ConfigControlAttribute(&lpAct->control, 4);

    GM_InitObject(&lpAct->body, GV_StrCode("hind"), 0x12D, 0);
    GM_ConfigObjectJoint(&lpAct->body);
    GM_ConfigObjectLight(&lpAct->body, lpAct->body_light);

    GM_InitObject(&lpAct->missile1, GV_StrCode("hindmsil"), 0x12D, 0);
    GM_ConfigObjectLight(&lpAct->missile1, lpAct->missile1_light);
    GM_ConfigObjectJoint(&lpAct->missile1);

    GM_InitObject(&lpAct->missile2, GV_StrCode("hindmsil"), 0x12D, 0);
    GM_ConfigObjectLight(&lpAct->missile2, lpAct->missile2_light);
    GM_ConfigObjectJoint(&lpAct->missile2);

    lpAct->field_414 = 1;

    lpAct->control.rot.vx = lpAct->control.turn.vx;
    lpAct->control.rot.vy = lpAct->control.turn.vy;
    lpAct->control.rot.vz = lpAct->control.turn.vz;

    lpAct->field_504 = (lpAct->field_448 / 2);
    lpAct->field_508 = (lpAct->field_474 / 2);

    lpAct->target1 = GM_AllocTarget();
    lpAct->target2 = GM_AllocTarget();
    lpAct->target3 = GM_AllocTarget();

    lpAct->target1->damaged &= ~TARGET_POWER;
    lpAct->target2->damaged &= ~TARGET_POWER;
    lpAct->target3->damaged &= ~TARGET_POWER;

    svect1.vx = lpAct->body.objs->objs[0].model->ux / 2;
    svect1.vy = -lpAct->body.objs->objs[0].model->ly / 4;
    svect1.vz = lpAct->body.objs->objs[0].model->uz / 2;

    if(lpAct->field_4AC != 2)
    {
        switch(GM_GameLevel)
        {
        default:
        case GM_LEVEL_VERYEASY:
        case GM_LEVEL_EASY:
            GM_SetTarget(lpAct->target1, (TARGET_POWER|TARGET_SEEK), ENEMY_SIDE, &svect1);
            GM_SetTarget(lpAct->target2, (TARGET_POWER|TARGET_SEEK), ENEMY_SIDE, &svect1);
            GM_SetTarget(lpAct->target3, (TARGET_POWER|TARGET_SEEK), ENEMY_SIDE, &svect1);
            break;
        case GM_LEVEL_NORMAL:
        case GM_LEVEL_HARD:
            svect1.vx = svect1.vx / 2;
            svect1.vy = svect1.vy / 2;
            svect1.vz = svect1.vz / 2;
            GM_SetTarget(lpAct->target1, (TARGET_POWER|TARGET_SEEK), ENEMY_SIDE, &svect1);
            GM_SetTarget(lpAct->target2, (TARGET_POWER|TARGET_SEEK), ENEMY_SIDE, &svect1);
            GM_SetTarget(lpAct->target3, (TARGET_POWER|TARGET_SEEK), ENEMY_SIDE, &svect1);
            break;
        case GM_LEVEL_EXTREME:
            svect1.vx = svect1.vx / 2;
            svect1.vy = svect1.vy / 2;
            svect1.vz = svect1.vz / 2;
            GM_SetTarget(lpAct->target1, (TARGET_POWER|TARGET_SEEK), ENEMY_SIDE, &svect1);
            GM_SetTarget(lpAct->target2, (TARGET_POWER|TARGET_SEEK), ENEMY_SIDE, &DG_ZeroVector);
            GM_SetTarget(lpAct->target3, (TARGET_POWER|TARGET_SEEK), ENEMY_SIDE, &DG_ZeroVector);

            lpAct->target2->class &= ~(TARGET_POWER|TARGET_SEEK);
            lpAct->target2->class |= TARGET_AVAIL;
            lpAct->target3->class &= ~(TARGET_POWER|TARGET_SEEK);
            lpAct->target3->class |= TARGET_AVAIL;
            break;
        }
    }
    else
    {
        GM_SetTarget(lpAct->target1, TARGET_STALE, ENEMY_SIDE, &svect1);
        GM_SetTarget(lpAct->target2, TARGET_STALE, ENEMY_SIDE, &svect1);
        GM_SetTarget(lpAct->target3, TARGET_STALE, ENEMY_SIDE, &svect1);

        lpAct->target1->damaged |= TARGET_POWER;
        lpAct->target2->damaged |= TARGET_POWER;
        lpAct->target3->damaged |= TARGET_POWER;
    }

    lpAct->life = 1024;
    lpAct->life_total = 1024;

    lpAct->field_4B4 = lpAct->field_41C * 4096 / 1800;
    lpAct->field_4B8 = lpAct->field_420 * 4096 / 1800;

    lpAct->nCullDis = __max(lpAct->body.objs->def->ux - lpAct->body.objs->def->lx,
                            lpAct->body.objs->def->uy - lpAct->body.objs->def->ly);
    lpAct->nCullDis = __max(lpAct->nCullDis,
                            lpAct->body.objs->def->uz - lpAct->body.objs->def->lz);
    lpAct->nCullDis = 33200 - lpAct->nCullDis / 3;

    vect1.vx = -lpAct->nCullDis;
    vect1.vy = 0;
    vect1.vz = 0;
    vect2.vx = -lpAct->nCullDis;
    vect2.vy = 1;
    vect2.vz = 0;
    vect3.vx = -lpAct->nCullDis;
    vect3.vy = 0;
    vect3.vz = 1;
    CreateCullPlane(&lpAct->cullPlaneLeft, &vect1, &vect2, &vect3);

    vect1.vx = lpAct->nCullDis;
    vect1.vy = 0;
    vect1.vz = 0;
    vect2.vx = lpAct->nCullDis;
    vect2.vy = 1;
    vect2.vz = 0;
    vect3.vx = lpAct->nCullDis;
    vect3.vy = 0;
    vect3.vz = 1;
    CreateCullPlane(&lpAct->cullPlaneRight, &vect1, &vect2, &vect3);

    vect1.vx = 0;
    vect1.vy = 0;
    vect1.vz = -lpAct->nCullDis;
    vect2.vx = 0;
    vect2.vy = 1;
    vect2.vz = -lpAct->nCullDis;
    vect3.vx = 1;
    vect3.vy = 0;
    vect3.vz = -lpAct->nCullDis;
    CreateCullPlane(&lpAct->cullPlaneTop, &vect1, &vect2, &vect3);

    vect1.vx = 0;
    vect1.vy = 0;
    vect1.vz = lpAct->nCullDis;
    vect2.vx = 0;
    vect2.vy = 1;
    vect2.vz = lpAct->nCullDis;
    vect3.vx = 1;
    vect3.vy = 0;
    vect3.vz = lpAct->nCullDis;
    CreateCullPlane(&lpAct->cullPlaneBottom, &vect1, &vect2, &vect3);

    lpAct->field_558 = 26200;
    lpAct->field_55C = 26200;
    lpAct->field_560 = 26200;
    lpAct->field_568 = -26200;
    lpAct->field_56C = -26200;
    lpAct->field_570 = -26200;

    lpHzdWall = lpAct->control.map->hzd->grp->walls;
    for(i = 0; i < lpAct->control.map->hzd->grp->n_walls; i++, lpHzdWall++)
    {
        lpAct->field_558 = __min(lpAct->field_558, lpHzdWall->p1.x);
        lpAct->field_55C = __min(lpAct->field_55C, lpHzdWall->p1.y);
        lpAct->field_560 = __min(lpAct->field_560, lpHzdWall->p1.z);

        lpAct->field_558 = __min(lpAct->field_558, lpHzdWall->p2.x);
        lpAct->field_55C = __min(lpAct->field_55C, lpHzdWall->p2.y);
        lpAct->field_560 = __min(lpAct->field_560, lpHzdWall->p2.z);

        lpAct->field_568 = __max(lpAct->field_568, lpHzdWall->p1.x);
        lpAct->field_56C = __max(lpAct->field_56C, lpHzdWall->p1.y);
        lpAct->field_570 = __max(lpAct->field_570, lpHzdWall->p1.z + lpHzdWall->p1.h);

        lpAct->field_568 = __max(lpAct->field_568, lpHzdWall->p2.x);
        lpAct->field_56C = __max(lpAct->field_56C, lpHzdWall->p2.y);
        lpAct->field_570 = __max(lpAct->field_570, lpHzdWall->p2.z + lpHzdWall->p2.h);
    }

    lpHzdFloor = lpAct->control.map->hzd->grp->floors;
    for(i = 0; i < lpAct->control.map->hzd->grp->n_floors; i++, lpHzdFloor++)
    {
        lpAct->field_558 = __min(lpAct->field_558, lpHzdFloor->b1.x);
        lpAct->field_55C = __min(lpAct->field_55C, lpHzdFloor->b1.y);
        lpAct->field_560 = __min(lpAct->field_560, lpHzdFloor->b1.z);

        lpAct->field_558 = __min(lpAct->field_558, lpHzdFloor->b2.x);
        lpAct->field_55C = __min(lpAct->field_55C, lpHzdFloor->b2.y);
        lpAct->field_560 = __min(lpAct->field_560, lpHzdFloor->b2.z);

        lpAct->field_568 = __max(lpAct->field_568, lpHzdFloor->b1.x);
        lpAct->field_56C = __max(lpAct->field_56C, lpHzdFloor->b1.y);
        lpAct->field_570 = __max(lpAct->field_570, lpHzdFloor->b1.z);

        lpAct->field_568 = __max(lpAct->field_568, lpHzdFloor->b2.x);
        lpAct->field_56C = __max(lpAct->field_56C, lpHzdFloor->b2.y);
        lpAct->field_570 = __max(lpAct->field_570, lpHzdFloor->b2.z);
    }

    for(i = 0; i < 11; i++)
    {
        lpAct->body.objs->objs[i].world = DG_ZeroMatrix;
    }

    if((lpOption = GCL_GetOption('v')) != NULL)
        GetInts(lpOption, lpAct->vox_ids);

    if((lpOption = GCL_GetOption('c')) != NULL)
        lpAct->field_8EC = GCL_StrToInt(lpOption);
    else
        lpAct->field_8EC = -1;

    if((lpOption = GCL_GetOption('s')) != NULL)
        lpAct->nSnowProc = GCL_StrToInt(lpOption);
    else
        lpAct->nSnowProc = -1;

    lpAct->field_5F4 = 1536;
    lpAct->field_8C0 = 0;
    lpAct->field_8C4 = 0;
    lpAct->field_5C4 = 0;
    lpAct->field_5C8 = 0;
    lpAct->field_5E0 = 0;
    lpAct->field_5E4 = 0;
    lpAct->field_5E8 = 0;
    lpAct->field_5EC = 0;
    lpAct->field_5F0 = 0;
    lpAct->field_5F8 = 0;
    lpAct->field_5D4 = 0;
    lpAct->field_5D8 = 0;
    lpAct->field_5DC = 0;
    lpAct->fight_start_flag = 0;
    lpAct->field_658 = 0;
    lpAct->field_644 = DG_ZeroVector;
    lpAct->field_8FC = 5400;
    lpAct->field_50C = 0;
    lpAct->nMissileDemoMode = 0;
    lpAct->nMissileDemoMode2 = 0;
    lpAct->field_8E0 = 0;
    lpAct->field_8CC = 0;
    lpAct->field_8D0 = 0;
    lpAct->field_8D4 = 0;
    lpAct->field_900 = 0;

    if(lpAct->field_4AC == 2)
        lpAct->field_930 = 1;
    else
        lpAct->field_930 = 0;

    lpAct->last_time = 0;
    lpAct->last_time2 = 0;
    lpAct->field_938 = 0;
    lpAct->field_8E4 = NULL;
    lpAct->field_93C = 0;
    lpAct->field_940 = -1;
    lpAct->field_94C = 0;
    lpAct->field_950 = 0;
    lpAct->field_954 = GV_RandU(8) + 8;
    lpAct->field_958 = 0;
    lpAct->field_95C = 0;
    lpAct->field_960 = 0;

    GM_InitObject(&lpAct->move_missile_body, GV_StrCode("hindmsil"), 0x25D, 0);
    GM_ConfigObjectJoint(&lpAct->move_missile_body);
    GM_ConfigObjectLight(&lpAct->move_missile_body, lpAct->move_missile_light);
    GM_SetTarget(&lpAct->field_57C, TARGET_POWER, ENEMY_SIDE, &TargetSize);

    switch(GM_GameLevel)
    {
    default:
    case GM_LEVEL_VERYEASY:
    case GM_LEVEL_EASY:
        GM_SetPowerTarget(&lpAct->field_57C, POWER_CONST | POWER_EXPLODE, 2, 0x100, 0, &TargetForce);
        break;
    case GM_LEVEL_NORMAL:
        GM_SetPowerTarget(&lpAct->field_57C, POWER_CONST | POWER_EXPLODE, 2, 0x200, 0, &TargetForce);
        break;
    case GM_LEVEL_HARD:
        GM_SetPowerTarget(&lpAct->field_57C, POWER_CONST | POWER_EXPLODE, 2, 0x400, 0, &TargetForce);
        break;
    case GM_LEVEL_EXTREME:
        GM_SetPowerTarget(&lpAct->field_57C, POWER_CONST | POWER_EXPLODE, 2, 0x800, 0, &TargetForce);
        break;
    }

    GM_VoxStream(lpAct->vox_ids[0], 0x40000000);

    for(i = 0; i < 32; i++)
    {
        lpAct->field_970[i] = DG_ZeroVector;
    }

    lpAct->field_A74 = 0;

    return (void*)lpAct;
}
