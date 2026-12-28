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
#include "okajima/stngrnd.h"    // for AN_Stn_G_*

/******************************************************************************
 * definitions and typedefs and structures
 */

#define REFRECTION6     GV_StrCode("refrection6")

typedef struct tagINVERSLIGHT2ACT
{
    GV_ACT   actor;
    int      nMap;
    DG_PRIM* lpPrim[8];
    RECT     rect[8];
    SVECTOR  svect[8];
    int      nColorR;
    int      nColorG;
    int      nColorB;
    int      fD0;
    int      fD4;
    int      fD8;
    int      fDC;
    SVECTOR  svectPos;
    int      fE8;
} INVERSLIGHT2ACT, *PINVERSLIGHT2ACT, *LPINVERSLIGHT2ACT;

/******************************************************************************
 * functions
 */

static void Act(LPINVERSLIGHT2ACT lpAct);
static void Die(LPINVERSLIGHT2ACT lpAct);
static void InitRects(LPINVERSLIGHT2ACT lpAct, int nScale);

/******************************************************************************
 * publics
 */

void* NewInverseLight2(
    SVECTOR* svect1,
    int      arg1,
    int      arg2,
    int      arg3,
    int      nColorR,
    int      nColorG,
    int      nColorB,
    int      arg7,
    int      arg8)
{
    LPINVERSLIGHT2ACT lpAct;
    DG_TEX*           lpTex;
    int               i;

    if((lpAct = GV_NewActor(GV_ACTOR_USER, sizeof(INVERSLIGHT2ACT))) == NULL)
        return NULL;

    GV_SetNamedActor(&lpAct->actor, Act, Die, "inverlt2.c");

    lpAct->nColorR = nColorR;
    lpAct->nColorG = nColorG;
    lpAct->nColorB = nColorB;

    lpAct->fD0 = arg1;
    lpAct->fD4 = arg1;
    lpAct->fD8 = arg2;
    lpAct->fDC = arg3;

    lpAct->nMap = GM_CurrentMap;

    lpAct->svectPos = *svect1;

    if(lpAct->nColorR < 5)
        lpAct->nColorR = 5;

    if(lpAct->nColorG < 5)
        lpAct->nColorG = 5;

    if(lpAct->nColorB < 5)
        lpAct->nColorB = 5;

    if(lpAct->fD8 <= 0)
        lpAct->fD8 = 1;

    lpAct->rect[0].w = arg7 / 6;
    lpAct->rect[0].h = arg7 / 6;
    lpAct->rect[1].w = arg7 / 3;
    lpAct->rect[1].h = arg7 / 3;
    lpAct->rect[2].w = arg7 / 2;
    lpAct->rect[2].h = arg7 / 2;
    lpAct->rect[3].w = (arg7 * 4) / 6;
    lpAct->rect[3].h = (arg7 * 4) / 6;
    lpAct->rect[4].w = (arg7 * 5) / 6;
    lpAct->rect[4].h = (arg7 * 5) / 6;
    lpAct->rect[5].w = arg7;
    lpAct->rect[5].h = arg7;
    lpAct->rect[6].w = arg8 / 2;
    lpAct->rect[6].h = arg8 / 2;
    lpAct->rect[7].w = arg8;
    lpAct->rect[7].h = arg8;

    lpAct->svect[0].vz = 320;
    lpAct->svect[1].vz = 320;
    lpAct->svect[2].vz = 320;
    lpAct->svect[3].vz = 320;
    lpAct->svect[4].vz = 320;
    lpAct->svect[5].vz = 320;
    lpAct->svect[6].vz = 320;
    lpAct->svect[7].vz = 320;

    InitRects(lpAct, 100);

    lpTex = DG_GetTexture(REFRECTION6);

    for(i = 0; i < 8; i++)
    {
        lpAct->lpPrim[i] =  GM_MakePrim(DG_PRIM_RECTANGLE | DG_PRIM_ON_CAMERA | DG_PRIM_POLY_FT4, 1, &lpAct->svect[i], &lpAct->rect[i]);
        lpAct->lpPrim[i]->raise = 320;

#define PACK0   (((POLY_FT4*)lpAct->lpPrim[i]->packs[0]) + 0)
#define PACK1   (((POLY_FT4*)lpAct->lpPrim[i]->packs[0]) + 1)

        setPolyFT4(PACK0);
        setPolyFT4(PACK1);
        setRGB0(PACK0, lpAct->nColorR, lpAct->nColorG, lpAct->nColorB);
        setRGB0(PACK1, lpAct->nColorR - 5, lpAct->nColorG - 5, lpAct->nColorB - 5);

        {
            int x, y, w, h;
            x = lpTex->off_x;
            w = lpTex->w;
            y = lpTex->off_y;
            h = lpTex->h;
            setUVWH(PACK0, x, y, w, h);
            PACK0->tpage = lpTex->tpage;
            PACK0->clut = lpTex->clut;
        }
        {
            int x, y, w, h;
            x = lpTex->off_x;
            w = lpTex->w;
            y = lpTex->off_y;
            h = lpTex->h;
            setUVWH(PACK1, x, y, w, h);
            PACK1->tpage = lpTex->tpage;
            PACK1->clut = lpTex->clut;
        }

        setSemiTrans(PACK0, 1);
        setSemiTrans(PACK1, 1);

#undef PACK0
#undef PACK1
    }

    return (void*)lpAct;
}

/******************************************************************************
 * statics
 */

// Can't match below function without this macro
#define ACTASSERT(cond)                         \
do {                                            \
    if (cond) {                                 \
        GV_DestroyActor(&lpAct->actor);         \
        return;                                 \
    }                                           \
} while (0)

static void Act(
    LPINVERSLIGHT2ACT lpAct)
{
    int temp_s3;
    int temp_lo;
    int temp_a1;
    int nColorR, nColorG, nColorB;
    int i;

    ACTASSERT(lpAct->fD0 <= 0);

    temp_s3 = lpAct->fD4 - lpAct->fD0;
    temp_lo = ((lpAct->fD8 - temp_s3) * 100) / lpAct->fD8;

    GM_CurrentMap = lpAct->nMap;

    if((temp_lo == 0) && (lpAct->fE8 == 0))
    {
        lpAct->fE8 = 1;
        AN_Stn_G_Sonic(&lpAct->svectPos);
        AN_Stn_G_Center(&lpAct->svectPos);
        sub_800790E8();
    }
    else if(lpAct->fE8 == 1)
    {
        lpAct->fE8 = 2;
        sub_8007913C();
    }

    InitRects(lpAct, temp_lo);

    if(lpAct->fDC < temp_s3)
    {
        temp_a1 = lpAct->fD4 - lpAct->fDC;
        if(temp_a1 <= 0)
            temp_lo = 0;
        else
            temp_lo = ((lpAct->fD4 - temp_s3) * 100) / temp_a1;

        nColorR = (lpAct->nColorR * temp_lo) / 100;
        nColorG = (lpAct->nColorG * temp_lo) / 100;
        nColorB = (lpAct->nColorB * temp_lo) / 100;

        if(nColorR < 5)
            nColorR = 5;

        if(nColorG < 5)
            nColorG = 5;

        if(nColorB < 5)
            nColorB = 5;

        for(i = 0; i < 8; i++)
        {
            ((POLY_FT4*)lpAct->lpPrim[i]->packs[0])[0].r0 = nColorR;
            ((POLY_FT4*)lpAct->lpPrim[i]->packs[0])[0].g0 = nColorG;
            ((POLY_FT4*)lpAct->lpPrim[i]->packs[0])[0].b0 = nColorB;

            ((POLY_FT4*)lpAct->lpPrim[i]->packs[0])[1].r0 = nColorR - 5;
            ((POLY_FT4*)lpAct->lpPrim[i]->packs[0])[1].g0 = nColorG - 5;
            ((POLY_FT4*)lpAct->lpPrim[i]->packs[0])[1].b0 = nColorB - 5;
        }
    }

    lpAct->fD0--;
}

static void Die(
    LPINVERSLIGHT2ACT lpAct)
{
    int i;

    if(lpAct->fE8 == 1)
        sub_8007913C();

    for(i = 0; i < 8; i++)
    {
        GM_FreePrim(lpAct->lpPrim[i]);
    }
}

static void InitRects(
    LPINVERSLIGHT2ACT lpAct,
    int               nScale)
{
    SVECTOR sxy;
    SVECTOR sp18;
    long    p;
    long    flag;
    short   screen;

    SetRotMatrix(&DG_Chanl(0)->eye_inv);
    SetTransMatrix(&DG_Chanl(0)->eye_inv);
    RotTransPers(&lpAct->svectPos, (long*)&sxy, &p, &flag);

    if(sxy.vy == 0)
        sp18.vx = 0;
    else
    {
        screen = abs((sxy.vx * 112) / sxy.vy);
        sp18.vx = (screen * nScale) / 100;
    }

    if(sxy.vx == 0)
        sp18.vy = 0;
    else
    {
        screen = abs((sxy.vy * 160) / sxy.vx);
        sp18.vy = (screen * nScale) / 100;
    }

    if(sxy.vx <= 0)
        sp18.vx *= -1;

    if(sxy.vy <= 0)
        sp18.vy *= -1;

    lpAct->rect[0].x = (lpAct->rect[0].w / 2) - sxy.vx + (sp18.vx / 6);
    lpAct->rect[0].y = (lpAct->rect[0].h / 2) - sxy.vy + (sp18.vy / 6);

    lpAct->rect[1].x = (lpAct->rect[1].w / 2) - sxy.vx + (sp18.vx / 3);
    lpAct->rect[1].y = (lpAct->rect[1].h / 2) - sxy.vy + (sp18.vy / 3);

    lpAct->rect[2].x = (lpAct->rect[2].w / 2) - sxy.vx + (sp18.vx / 2);
    lpAct->rect[2].y = (lpAct->rect[2].h / 2) - sxy.vy + (sp18.vy / 2);

    lpAct->rect[3].x = (lpAct->rect[3].w / 2) - sxy.vx + ((sp18.vx * 4) / 6);
    lpAct->rect[3].y = (lpAct->rect[3].h / 2) - sxy.vy + ((sp18.vy * 4) / 6);

    lpAct->rect[4].x = (lpAct->rect[4].w / 2) - sxy.vx + ((sp18.vx * 5) / 6);
    lpAct->rect[4].y = (lpAct->rect[4].h / 2) - sxy.vy + ((sp18.vy * 5) / 6);

    lpAct->rect[5].x = (lpAct->rect[5].w / 2) - sxy.vx + sp18.vx;
    lpAct->rect[5].y = (lpAct->rect[5].h / 2) - sxy.vy + sp18.vy;

    sp18.vx >>= 1;
    sp18.vy >>= 1;

    lpAct->rect[6].x = (lpAct->rect[6].w / 2) - sxy.vx + (-sp18.vx / 2);
    lpAct->rect[6].y = (lpAct->rect[6].h / 2) - sxy.vy + (-sp18.vy / 2);

    lpAct->rect[7].x = (lpAct->rect[7].w / 2) - sxy.vx - sp18.vx;
    lpAct->rect[7].y = (lpAct->rect[7].h / 2) - sxy.vy - sp18.vy;
}
