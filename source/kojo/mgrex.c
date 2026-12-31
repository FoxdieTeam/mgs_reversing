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
#include "menu/menuman.h"

#include "common.h"
#include "mgrex.h"

/******************************************************************************
 * definitions and typedefs and structures
 */

#define MGREX_NAME      0x4754  // GV_StrCode("メタルギアREX")

/******************************************************************************
 * locals
 */

MGREXACT gMGRexAct = {};
static char LifebarName[] = "MG-REX";

int SECTION(".bss") s17a_800E5E30;
int SECTION(".bss") s17a_800E5E34;
int SECTION(".bss") s17a_800E5E38[8];

/******************************************************************************
 * publics
 */

void *NewMGRex(int name, int where, int argc, char **argv)
{
    LPMGREXACT lpAct;
    char*      lpOption;
    int        i;
    int        val;
    SVECTOR    size;
    MENU_BAR_CONF *bar;

    if(name != MGREX_NAME)
    {
        GV_ZeroMemory(&gMGRexAct, sizeof(MGREXACT));
        printf("mem clear ok!\n");
        return (void*)-1;
    }

    if((lpAct = GV_NewActor(GV_ACTOR_USER, sizeof(MGREXACT))) == NULL)
        return NULL;

    GV_SetNamedActor(&lpAct->actor, MGRexAct, MGRexDie, "mgrex.c");

    lpAct->nName = name;
    lpAct->nMap = where;

    if(GM_InitControl(&lpAct->control, 0, where) < 0)
    {
        GV_DestroyActor(&lpAct->actor);
        return NULL;
    }

    lpAct->light[0].t[0] = gMGRexAct.light[0].t[0];
    lpAct->light[0].t[1] = gMGRexAct.light[0].t[1];
    lpAct->light[0].t[2] = gMGRexAct.light[0].t[2];
    if(GCL_GetOption('a'))
    {
        lpAct->light[0].t[0] = 16;
        lpAct->light[0].t[1] = 16;
        lpAct->light[0].t[2] = 16;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->light[0].t[0] = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->light[0].t[1] = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->light[0].t[2] = GCL_StrToInt(lpOption);
    }

    lpAct->field_05AC = gMGRexAct.field_05AC;
    lpAct->field_05B0 = gMGRexAct.field_05B0;
    lpAct->field_05B4 = gMGRexAct.field_05B4;
    lpAct->field_05B8 = gMGRexAct.field_05B8;
    if(GCL_GetOption('e'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05AC = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05B0 = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05B4 = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05B8 = GCL_StrToInt(lpOption);
    }

    lpAct->field_05D4 = gMGRexAct.field_05D4;
    lpAct->nDecayBulletLength = gMGRexAct.nDecayBulletLength;
    lpAct->nDecayLaserLength = gMGRexAct.nDecayLaserLength;
    lpAct->nDecayATMLength = gMGRexAct.nDecayATMLength;
    if(GCL_GetOption('c'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05D4 = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->nDecayBulletLength = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->nDecayLaserLength = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->nDecayATMLength = GCL_StrToInt(lpOption) * 1000;
    }

    lpAct->field_05BC = gMGRexAct.field_05BC;
    lpAct->field_05C0 = gMGRexAct.field_05C0;
    lpAct->field_05C4 = gMGRexAct.field_05C4;
    lpAct->field_05C8 = gMGRexAct.field_05C8;
    lpAct->field_05CC = gMGRexAct.field_05CC;
    lpAct->field_05D0 = gMGRexAct.field_05D0;
    if(GCL_GetOption('d'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05BC = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05C0 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05C4 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05C8 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05CC = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05D0 = GCL_StrToInt(lpOption);
    }

    lpAct->field_05E4 = gMGRexAct.field_05E4;
    lpAct->field_05E8 = gMGRexAct.field_05E8;
    lpAct->field_05EC = gMGRexAct.field_05EC;
    if(GCL_GetOption('s'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05E4 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05E8 = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05EC = GCL_StrToInt(lpOption) * 4096 / 360;
    }

    lpAct->field_05F0 = gMGRexAct.field_05F0;
    lpAct->field_05F4 = gMGRexAct.field_05F4;
    lpAct->field_05F8 = gMGRexAct.field_05F8;
    lpAct->field_05FC = gMGRexAct.field_05FC;
    lpAct->field_0600 = gMGRexAct.field_0600;
    lpAct->field_0604 = gMGRexAct.field_0604;
    lpAct->field_0608 = gMGRexAct.field_0608;
    lpAct->field_060C = gMGRexAct.field_060C;
    lpAct->field_0610 = gMGRexAct.field_0610;
    lpAct->field_0614 = gMGRexAct.field_0614;
    lpAct->field_0618 = gMGRexAct.field_0618;
    lpAct->nBulletLength = gMGRexAct.nBulletLength;
    lpAct->field_0620 = gMGRexAct.field_0620;
    if(GCL_GetOption('g'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05F0 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05F4 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05F8 = GCL_StrToInt(lpOption) + 1;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_05FC = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0600 = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0604 = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0608 = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_060C = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0610 = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0614 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0618 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->nBulletLength = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0620 = GCL_StrToInt(lpOption) * 1000000 / 108000;
    }

    lpAct->field_0624 = gMGRexAct.field_0624;
    lpAct->field_0628 = gMGRexAct.field_0628;
    lpAct->field_062C = gMGRexAct.field_062C;
    lpAct->field_0630 = gMGRexAct.field_0630;
    lpAct->field_0634 = gMGRexAct.field_0634;
    lpAct->field_0638 = gMGRexAct.field_0638;
    lpAct->field_063C = gMGRexAct.field_063C;
    lpAct->field_0640 = gMGRexAct.field_0640;
    lpAct->field_0644 = gMGRexAct.field_0644;
    lpAct->nLaserLength = gMGRexAct.nLaserLength;
    lpAct->field_064C = gMGRexAct.field_064C;
    lpAct->field_0650 = gMGRexAct.field_0650;
    lpAct->field_0654 = gMGRexAct.field_0654;
    lpAct->field_0658 = gMGRexAct.field_0658;
    lpAct->field_065C = gMGRexAct.field_065C;
    if(GCL_GetOption('l'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0624 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0628 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_062C = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0630 = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0634 = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0638 = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_063C = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0640 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0644 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->nLaserLength = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_064C = GCL_StrToInt(lpOption) * 1000000 / 108000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0650 = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0654 = __min(__max(GCL_StrToInt(lpOption), 0), 255);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0658 = __min(__max(GCL_StrToInt(lpOption), 0), 255);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_065C = __min(__max(GCL_StrToInt(lpOption), 0), 255);
    }

    lpAct->field_0660 = gMGRexAct.field_0660;
    lpAct->field_0664 = gMGRexAct.field_0664;
    lpAct->field_0668 = gMGRexAct.field_0668;
    lpAct->field_066C = gMGRexAct.field_066C;
    lpAct->field_0670 = gMGRexAct.field_0670;
    lpAct->field_0674 = gMGRexAct.field_0674;
    lpAct->field_0678 = gMGRexAct.field_0678;
    lpAct->nATMLength = gMGRexAct.nATMLength;
    lpAct->field_0680 = gMGRexAct.field_0680;
    lpAct->field_0684 = gMGRexAct.field_0684;
    if(GCL_GetOption('m'))
    {
        lpAct->field_0684 = NULL;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0660 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0664 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0668 = GCL_StrToInt(lpOption) + 1;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_066C = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0670 = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0674 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0678 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->nATMLength = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0680 = GCL_StrToInt(lpOption) * 1000000 / 108000;
        if((lpOption = GCL_NextStr()) != NULL)
            if(GCL_StrToInt(lpOption) == 1)
                lpAct->field_0684 = &GM_PlayerPosition;
    }

    lpAct->control.mov  = gMGRexAct.control.mov;
    lpAct->control.turn = gMGRexAct.control.turn;
    lpAct->field_0688   = gMGRexAct.field_0688;
    lpAct->field_0690   = gMGRexAct.field_0690;
    lpAct->field_0698   = gMGRexAct.field_0698;
    lpAct->field_06A0   = gMGRexAct.field_06A0;
    lpAct->field_06A8   = gMGRexAct.field_06A8;
    lpAct->field_06B0   = gMGRexAct.field_06B0;
    if(GCL_GetOption('p'))
    {
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->control.mov.vx = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->control.mov.vy = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->control.mov.vz = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->control.turn.vx = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->control.turn.vy = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->control.turn.vz = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0688.pad = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0688.vx  = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0688.vy  = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0688.vz  = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0690.pad = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0690.vx  = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0690.vy  = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0690.vz  = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0698.pad = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0698.vx  = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0698.vy  = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_0698.vz  = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_06A0.pad = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_06A0.vx  = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_06A0.vy  = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_06A0.vz  = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_06A8.pad = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_06A8.vx  = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_06A8.vy  = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_06A8.vz  = GCL_StrToInt(lpOption) * 1000;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_06B0.pad = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_06B0.vx  = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_06B0.vy  = GCL_StrToInt(lpOption) * 4096 / 360;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_06B0.vz  = GCL_StrToInt(lpOption) * 4096 / 360;
    }
    else
    {
        if(lpAct->field_0698.pad)
            lpAct->control.mov = gMGRexAct.field_0698;

        if(lpAct->field_06A0.pad)
            lpAct->control.turn = gMGRexAct.field_06A0;
    }

    if(GCL_GetOption('z'))
    {
        lpAct->field_1764 = -1;
        lpAct->field_1768 = -1;
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_1768 = GCL_StrToInt(lpOption);
        if((lpOption = GCL_NextStr()) != NULL)
            lpAct->field_1764 = GCL_StrToInt(lpOption);
    }
    else
    {
        lpAct->field_1764 = gMGRexAct.field_1764;
        lpAct->field_1768 = gMGRexAct.field_1768;
    }

    if(lpAct->field_05BC > 0)
        lpAct->nBehaveMode = 0;
    else
        lpAct->nBehaveMode = 3;

    if(GCL_GetOption('b'))
    {
        val = GCL_StrToInt(GCL_NextStr());
        if(val == 0)
            lpAct->nBehaveMode = 0;
        else if(val == 1)
            lpAct->nBehaveMode = 3;
        else if(val == 2)
            lpAct->nBehaveMode = 5;
    }

    lpAct->control.r_sphere = -2;
    lpAct->control.interp = 0;
    GM_ConfigControlAttribute(&lpAct->control, 5);

    GM_InitObject(&lpAct->objWaist, GV_StrCode("mgrexw"), 0x11D, 0);
    GM_ConfigObjectJoint(&lpAct->objWaist);
    GM_ConfigMotionControl(&lpAct->objWaist, &lpAct->waistMCtrl, GV_StrCode("mgrexw"), lpAct->waistMSegs1, lpAct->waistMSegs2, &lpAct->waistControl, lpAct->waistRots);
    GM_ConfigMotionAdjust(&lpAct->objWaist, lpAct->waistAdjust);
    GM_ConfigObjectLight(&lpAct->objWaist, lpAct->light);
    lpAct->waistMCtrl.rot = &lpAct->control.rot;
    lpAct->objWaist.objs->waist_rot = NULL;

    GM_InitObject(&lpAct->objLeftLeg, GV_StrCode("mgrexll"), 0x11D, 0);
    GM_ConfigObjectJoint(&lpAct->objLeftLeg);
    GM_ConfigMotionControl(&lpAct->objLeftLeg, &lpAct->lLegMCtrl, GV_StrCode("mgrexll"), lpAct->lLegMSegs1, lpAct->lLegMSegs2, &lpAct->lLegControl, lpAct->lLegRots);
    GM_ConfigMotionAdjust(&lpAct->objLeftLeg, lpAct->lLegAdjust);
    GM_ConfigObjectLight(&lpAct->objLeftLeg, lpAct->light);
    GM_ConfigObjectRoot(&lpAct->objLeftLeg, &lpAct->objWaist, 0);
    lpAct->objLeftLeg.objs->waist_rot = NULL;

    GM_InitObject(&lpAct->objRightLeg, GV_StrCode("mgrexrl"), 0x11D, 0);
    GM_ConfigObjectJoint(&lpAct->objRightLeg);
    GM_ConfigMotionControl(&lpAct->objRightLeg, &lpAct->rLegMCtrl, GV_StrCode("mgrexrl"), lpAct->rLegMSegs1, lpAct->rLegMSegs2, &lpAct->rLegControl, lpAct->rLegRots);
    GM_ConfigMotionAdjust(&lpAct->objRightLeg, lpAct->rLegAdjust);
    GM_ConfigObjectLight(&lpAct->objRightLeg, lpAct->light);
    GM_ConfigObjectRoot(&lpAct->objRightLeg, &lpAct->objWaist, 0);
    lpAct->objRightLeg.objs->waist_rot = NULL;

    lpAct->unused1 = 1;
    lpAct->field_0710 = 1;
    lpAct->control.rot.vx = lpAct->control.turn.vx;
    lpAct->control.rot.vy = lpAct->control.turn.vy;
    lpAct->control.rot.vz = lpAct->control.turn.vz;
    lpAct->field_075C = lpAct->field_05F8 / 2;
    lpAct->field_0760 = lpAct->field_05F8 / 2;
    lpAct->field_0768 = lpAct->field_0668 / 2;
    lpAct->field_0778 = lpAct->field_05F0;
    lpAct->field_077C = lpAct->field_05F0;

    lpAct->nWeaponMinLength = lpAct->nBulletLength;
    lpAct->nWeaponMinLength = __min(lpAct->nWeaponMinLength, lpAct->nLaserLength);
    lpAct->nWeaponMinLength = __min(lpAct->nWeaponMinLength, lpAct->nATMLength);

    lpAct->nWeaponMaxLength = lpAct->nBulletLength;
    lpAct->nWeaponMaxLength = __max(lpAct->nWeaponMaxLength, lpAct->nLaserLength);
    lpAct->nWeaponMaxLength = __max(lpAct->nWeaponMaxLength, lpAct->nATMLength);

    lpAct->nWeaponMeanLength = (lpAct->nWeaponMinLength + lpAct->nWeaponMaxLength) / 2;
/***** BEGIN MEMLEAK *****/
    lpAct->nWeaponDecayMinLength
        = lpAct->nBulletLength - lpAct->nDecayBulletLength;
    lpAct->nWeaponDecayMinLength = __min(lpAct->nWeaponDecayMinLength,
        lpAct->nLaserLength - lpAct->nDecayLaserLength);
    lpAct->nWeaponDecayMinLength = __min(lpAct->nWeaponDecayMinLength,
        lpAct->nATMLength - lpAct->nDecayATMLength);
    lpAct->nWeaponDecayMaxLength
        = lpAct->nBulletLength - lpAct->nDecayBulletLength;
    lpAct->nWeaponDecayMaxLength = __max(lpAct->nWeaponDecayMaxLength,
        lpAct->nLaserLength - lpAct->nDecayLaserLength);
    lpAct->nWeaponDecayMaxLength = __max(lpAct->nWeaponDecayMaxLength,
        lpAct->nATMLength - lpAct->nDecayATMLength);
/***** END MEMLEAK *****/
    lpAct->nWeaponDecayMeanLength = (lpAct->nWeaponDecayMinLength + lpAct->nWeaponDecayMaxLength) / 2;

    lpAct->nSizeZ = (lpAct->objLeftLeg.objs->objs[8].model->uz - lpAct->objLeftLeg.objs->objs[8].model->lz) / 2;

    size.vx = lpAct->nSizeZ;
    size.vy = lpAct->nSizeZ + 500;
    size.vz = lpAct->nSizeZ;

    GM_SetTarget(&lpAct->targetLeftLeg, TARGET_AVAIL, NO_SIDE, &size);
    GM_SetTarget(&lpAct->targetRightLeg, TARGET_AVAIL, NO_SIDE, &size);
    GM_SetPowerTarget(&lpAct->targetLeftLeg, POWER_DECREASE, -1, lpAct->field_05E4, 0, &DG_ZeroVector);
    GM_SetPowerTarget(&lpAct->targetRightLeg, POWER_DECREASE, -1, lpAct->field_05E4, 0, &DG_ZeroVector);
    lpAct->targetLeftLeg.weapon = WP_Max;
    lpAct->targetRightLeg.weapon = WP_Max;

    size.vy = lpAct->nSizeZ * 2;
    lpAct->field_1948 = GM_AllocTarget();
    lpAct->field_194C = GM_AllocTarget();
    GM_SetTarget(lpAct->field_1948, (TARGET_AVAIL|TARGET_PUSH), NO_SIDE, &size);
    GM_SetPowerTarget(lpAct->field_1948, POWER_CONST, -1, 0, 0, &DG_ZeroVector);
    GM_SetTarget(lpAct->field_194C, (TARGET_AVAIL|TARGET_PUSH), NO_SIDE, &size);
    GM_SetPowerTarget(lpAct->field_194C, POWER_CONST, -1, 0, 0, &DG_ZeroVector);

    lpAct->field_06B8.vx = (lpAct->objWaist.objs->objs[2].model->ux - lpAct->objWaist.objs->objs[2].model->lx) * 5 / 16;
    lpAct->field_06B8.vy = (lpAct->objWaist.objs->objs[2].model->uy - lpAct->objWaist.objs->objs[2].model->ly) / 5;
    lpAct->field_06C0.vx = -((lpAct->objWaist.objs->objs[2].model->ux - lpAct->objWaist.objs->objs[2].model->lx) * 5 / 16);
    lpAct->field_06C0.vy = (lpAct->objWaist.objs->objs[2].model->uy - lpAct->objWaist.objs->objs[2].model->ly) / 5;

    lpAct->field_06C8 = lpAct->field_05FC + lpAct->field_060C;
    lpAct->field_06CC = lpAct->field_0600 + lpAct->field_060C;
    lpAct->field_06D0 = lpAct->field_0604;
    lpAct->field_06D4 = lpAct->field_0608 + lpAct->field_0610;

    lpAct->field_06D8.vy = (lpAct->objWaist.objs->objs[9].model->ly - lpAct->objWaist.objs->objs[9].model->uy) / 2;
    lpAct->field_06D8.vz = (lpAct->objWaist.objs->objs[9].model->uz - lpAct->objWaist.objs->objs[9].model->lz) * 3 / 4;

    lpAct->field_06E0 = lpAct->field_062C + lpAct->field_0638;
    lpAct->field_06E4 = lpAct->field_0630 + lpAct->field_0638;
    lpAct->field_06E8 = lpAct->field_0634 + lpAct->field_063C;

    lpAct->field_06EC.vy = -((lpAct->objLeftLeg.objs->objs[1].model->uy - lpAct->objLeftLeg.objs->objs[1].model->ly) / 5);
    lpAct->field_06EC.vz = (lpAct->objLeftLeg.objs->objs[1].model->uz - lpAct->objLeftLeg.objs->objs[1].model->lz) * 6 / 7;
    lpAct->field_06F4.vy = -((lpAct->objRightLeg.objs->objs[1].model->uy - lpAct->objRightLeg.objs->objs[1].model->ly) / 5);
    lpAct->field_06F4.vz = (lpAct->objRightLeg.objs->objs[1].model->uz - lpAct->objRightLeg.objs->objs[1].model->lz) * 6 / 7;

    for(i = 0; i < 10; i++)
    {
        lpAct->objWaist.objs->objs[i].world = DG_ZeroMatrix;
    }
    for(i = 0; i < 13; i++)
    {
        lpAct->objLeftLeg.objs->objs[i].world = DG_ZeroMatrix;
    }
    for(i = 0; i < 13; i++)
    {
        lpAct->objRightLeg.objs->objs[i].world = DG_ZeroMatrix;
    }

    lpAct->field_1A9C = lpAct->objWaist.objs->objs[3].model->ty;

    if(lpAct->nBehaveMode == 0)
    {
        lpAct->field_1960 = TRUE;
        lpAct->nMode = -1;
        MGRexSetMode(lpAct, 12, 0);
        GM_ConfigObjectAction(&lpAct->objWaist, 47, 0, 0);
        GM_ConfigObjectAction(&lpAct->objLeftLeg, 47, 0, 0);
        GM_ConfigObjectAction(&lpAct->objRightLeg, 47, 0, 0);
        lpAct->life_total = lpAct->nLifeOld = lpAct->nLifeNow = lpAct->field_05BC;
    }
    else if(lpAct->nBehaveMode == 3)
    {
        MGRexSetMode(lpAct, 0, 0);
        GM_ConfigObjectAction(&lpAct->objWaist, 0, 0, 0);
        GM_ConfigObjectAction(&lpAct->objLeftLeg, 0, 0, 0);
        GM_ConfigObjectAction(&lpAct->objRightLeg, 0, 0, 0);
        lpAct->life_total = lpAct->nLifeOld = lpAct->nLifeNow = lpAct->field_05C4;
        lpAct->objWaist.objs->objs[3].model->ty -= 500;
    }
    else
    {
        lpAct->field_1960 = TRUE;
        lpAct->nMode = -1;
        MGRexSetMode(lpAct, 13, 0);
        GM_ConfigObjectAction(&lpAct->objWaist, 49, 0, 0);
        GM_ConfigObjectAction(&lpAct->objLeftLeg, 49, 0, 0);
        GM_ConfigObjectAction(&lpAct->objRightLeg, 49, 0, 0);
        lpAct->objWaist.objs->objs[3].model->ty -= 500;
    }

    lpAct->life_conf.name = LifebarName;
    bar = &lpAct->life_conf;
    bar->color_l[0] = 0x10;
    bar->color_l[1] = 0x6F;
    bar->color_l[2] = 0x9F;
    bar->color_r[0] = 0x1A;
    bar->color_r[1] = 0xBB;
    bar->color_r[2] = 0x8A;

    GM_InitObjectNoRots(&lpAct->objCockpit, GV_StrCode("pit_t"), 0x15D, 0);
    GM_ConfigObjectLight((OBJECT *)&lpAct->objCockpit, lpAct->light);
    GM_ConfigObjectRoot((OBJECT *)&lpAct->objCockpit, &lpAct->objWaist, 2);

    GM_InitObjectNoRots(&lpAct->objCockpit3, GV_StrCode("pit_u"), 0x15D, 0);
    GM_ConfigObjectLight((OBJECT *)&lpAct->objCockpit3, lpAct->light);
    GM_ConfigObjectRoot((OBJECT *)&lpAct->objCockpit3, &lpAct->objWaist, 3);

    GM_InitObject(&lpAct->objCockpit2, GV_StrCode("pit_liq"), 0x31D, 0);
    GM_ConfigObjectRoot(&lpAct->objCockpit2, &lpAct->objWaist, 3);
    GM_ConfigObjectLight(&lpAct->objCockpit2, lpAct->liqLight);
    GM_ConfigObjectJoint(&lpAct->objCockpit2);

    if(lpAct->nBehaveMode == 0)
    {
        GM_InitObjectNoRots(&lpAct->objRadar, GV_StrCode("radar_f1"), 0x15D, 0);
        DG_InvisibleObjs(lpAct->objCockpit.objs);
        DG_InvisibleObjs(lpAct->objCockpit2.objs);
        DG_InvisibleObjs(lpAct->objCockpit3.objs);
        lpAct->field_1A28 = &lpAct->objWaist.objs->objs[6];
    }
    else if((lpAct->nBehaveMode == 3) || (lpAct->nBehaveMode == 5))
    {
        GM_InitObjectNoRots(&lpAct->objRadar, GV_StrCode("radar_f3"), 0x15D, 0);
        lpAct->field_1A28 = &lpAct->objCockpit2.objs->objs[1];
    }

    GM_ConfigObjectLight((OBJECT *)&lpAct->objRadar, lpAct->light);
    GM_ConfigObjectRoot((OBJECT *)&lpAct->objRadar, &lpAct->objWaist, 6);

    GM_InitControl(&lpAct->control2, name, where);
    GM_ConfigControlAttribute(&lpAct->control2, 0);
    lpAct->control2.r_sphere = -2;
    GM_ConfigControlRadarparam(&lpAct->control2, 0, 20000, 200, 0);

    if(lpAct->nBehaveMode == 0)
    {
        lpAct->field_1970 = 0;
        lpAct->field_1974 = 0;
        lpAct->field_1978 = 0;
        lpAct->field_197C = 0;
    }
    else
    {
        lpAct->field_1970 = gMGRexAct.field_1970;
        lpAct->field_1974 = gMGRexAct.field_1974;
        lpAct->field_1978 = gMGRexAct.field_1978;
        lpAct->field_197C = gMGRexAct.field_197C;
    }

    GM_InitObjectNoRots(&lpAct->objLeftHatch, GV_StrCode("l_hatch1") + lpAct->field_1970, 0x15D, 0);
    GM_ConfigObjectLight((OBJECT *)&lpAct->objLeftHatch, lpAct->light);
    GM_ConfigObjectRoot((OBJECT *)&lpAct->objLeftHatch, &lpAct->objLeftLeg, 1);

    GM_InitObjectNoRots(&lpAct->objRightHatch, GV_StrCode("r_hatch1") + lpAct->field_1974, 0x15D, 0);
    GM_ConfigObjectLight((OBJECT *)&lpAct->objRightHatch, lpAct->light);
    GM_ConfigObjectRoot((OBJECT *)&lpAct->objRightHatch, &lpAct->objRightLeg, 1);

    gMGRexAct = *lpAct;

    lpAct->lpBodySegments = GV_Malloc(sizeof(HZD_SEG) * 45);
    MGRexPutBodySegments(lpAct, lpAct->lpBodySegments);
    for(i = 0; i < 37; i++)
    {
        HZD_QueueDynamicSegment2(lpAct->control.map->hzd, &lpAct->lpBodySegments[i], 0x7F);
    }

    lpAct->lpFootSegments = &lpAct->lpBodySegments[37];
    MGRexPutFootSegments(lpAct, lpAct->lpFootSegments);
    for(i = 0; i < 8; i++)
    {
        HZD_QueueDynamicSegment2(lpAct->control.map->hzd, &lpAct->lpFootSegments[i], 0x51);
    }

    lpAct->field_1980 = 1;
    lpAct->field_1984 = 255;
    lpAct->field_1A2C = GM_PlayerPosition;
    lpAct->field_06FC = 2;
    lpAct->field_1ACC = 3;
    s17a_800E5E30 = 0;
    lpAct->nTime = 0;
    s17a_800E5E34 = 0;
    lpAct->nBodyTurn = lpAct->waistRots[0].vy;
    GM_GameStatus &= ~STATE_DEMO;

    return (void*)lpAct;
}
