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
#include "okajima/stgfd_io.h"   // for NewStnFade

/******************************************************************************
 * definitions and typedefs and structures
 */

#define REFRECTION6     GV_StrCode("refrection6")

typedef struct tagINVERSLIGHTACT
{
    GV_ACT   actor;
    int      nMap;
    DG_PRIM* lpPrim[8];
    RECT     rect[8];
    SVECTOR  verts[8];
    int      offset[8];
    int      nTime;
    SVECTOR  svectPos;
} INVERSLIGHTACT, *PINVERSLIGHTACT, *LPINVERSLIGHTACT;

/******************************************************************************
 * functions
 */

static void Act(LPINVERSLIGHTACT lpAct);
static void Die(LPINVERSLIGHTACT lpAct);
static void SetPosition(LPINVERSLIGHTACT lpAct, int index, DVECTOR* lpdvectPos);

/******************************************************************************
 * publics
 */

void* NewInverseLight(
    SVECTOR *lpsvectPos)
{
    LPINVERSLIGHTACT lpAct;
    short            defs[8][2];
    DVECTOR          coords;
    long             p, flag;
    DG_TEX*          lpTex;
    int              i;

    if((lpAct = GV_NewActor(GV_ACTOR_USER, sizeof(INVERSLIGHTACT))) == NULL)
        return NULL;

    GV_SetNamedActor(&lpAct->actor, Act, Die, "inverlt.c");

    lpAct->nTime = 15;
    lpAct->nMap = GM_CurrentMap;
    lpAct->svectPos = *lpsvectPos;

    defs[0][0] = 8;
    defs[0][1] = 8;
    defs[1][0] = 34;
    defs[1][1] = 11;
    defs[2][0] = 6;
    defs[2][1] = 20;
    defs[3][0] = 25;
    defs[3][1] = 33;
    defs[4][0] = 12;
    defs[4][1] = 37;
    defs[5][0] = 70;
    defs[5][1] = 50;
    defs[6][0] = 11;
    defs[6][1] = -7;
    defs[7][0] = 50;
    defs[7][1] = -9;

    SetRotMatrix(&DG_Chanl(0)->eye_inv);
    SetTransMatrix(&DG_Chanl(0)->eye_inv);
    RotTransPers(&lpAct->svectPos, (long*)&coords, &p, &flag);

    lpTex = DG_GetTexture(REFRECTION6);

    for(i = 0; i < 8; i++)
    {
        lpAct->rect[i].x = defs[i][0] / 2;
        lpAct->rect[i].y = defs[i][0] / 2;
        lpAct->rect[i].w = defs[i][0];
        lpAct->rect[i].h = defs[i][0];
        lpAct->offset[i] = defs[i][1];

        SetPosition(lpAct, i, &coords);

        lpAct->lpPrim[i] = GM_MakePrim(DG_PRIM_RECTANGLE | DG_PRIM_ON_CAMERA | DG_PRIM_POLY_FT4, 1, &lpAct->verts[i], &lpAct->rect[i]);
        DG_RaisePrim(lpAct->lpPrim[i], 320);

#define PACK0   (((POLY_FT4*)lpAct->lpPrim[i]->packs[0]) + 0)
#define PACK1   (((POLY_FT4*)lpAct->lpPrim[i]->packs[0]) + 1)

        setPolyFT4(PACK0);
        setPolyFT4(PACK1);
        setRGB0(PACK0, 30, 30, 30);
        setRGB0(PACK1, 25, 25, 25);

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

static void Act(
    LPINVERSLIGHTACT lpAct)
{
    DVECTOR coords;
    long    p, flag;
    int     i;

    if(lpAct->nTime <= 0)
    {
        GV_DestroyActor(&lpAct->actor);
        return;
    }

    GM_SetCurrentMap(lpAct->nMap);

    if(lpAct->nTime == 15)
    {
        AN_Stn_G_Sonic(&lpAct->svectPos);
        AN_Stn_G_Center(&lpAct->svectPos);
        NewStnFade();
        sub_800790E8();
    }

    if(lpAct->nTime == 14)
        sub_8007913C();

    SetRotMatrix(&DG_Chanl(0)->eye_inv);
    SetTransMatrix(&DG_Chanl(0)->eye_inv);
    RotTransPers(&lpAct->svectPos, (long*)&coords, &p, &flag);

    for(i = 0; i < 8; i++)
    {
        SetPosition(lpAct, i, &coords);
    }

    lpAct->nTime--;
}

static void Die(
    LPINVERSLIGHTACT lpAct)
{
    int i;

    for(i = 0; i < 8; i++)
    {
        GM_FreePrim(lpAct->lpPrim[i]);
    }
}

static void SetPosition(
    LPINVERSLIGHTACT lpAct,
    int              index,
    DVECTOR*         lpdvectPos)
{
    lpAct->verts[index].vx = lpdvectPos->vx - lpdvectPos->vx * lpAct->offset[index] / 16;
    lpAct->verts[index].vy = lpdvectPos->vy - lpdvectPos->vy * lpAct->offset[index] / 16;
    lpAct->verts[index].vz = 320;
}
