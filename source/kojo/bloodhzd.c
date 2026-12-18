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
#include "unknown.h"

/******************************************************************************
 * definitions and typedefs and structures
 */

#define BLOOD_CHI01     GV_StrCode("chi_01")
#define BLOOD_CHI02     GV_StrCode("chi_02")
#define BLOOD_CHI03     GV_StrCode("chi_03")
#define BLOOD_CHI04     GV_StrCode("chi_04")
#define BLOOD_CHI05     GV_StrCode("chi_05")

typedef struct tagBLOODHZDACT
{
    GV_ACT   actor;
    int      nMap;
    DG_PRIM* lpPrim[5];
    SVECTOR  vertices[5 * 4];
} BLOODHZDACT, *PBLOODHZDACT, *LPBLOODHZDACT;

#define PACK0   (((POLY_FT4*)lpAct->lpPrim[i]->packs[0]) + 0)
#define PACK1   (((POLY_FT4*)lpAct->lpPrim[i]->packs[0]) + 1)

/******************************************************************************
 * functions
 */

static void Act(LPBLOODHZDACT lpAct);
static void Die(LPBLOODHZDACT lpAct);

/******************************************************************************
 * publics
 */

void* NewBloodHazard(
    MATRIX* lpWorld,
    int     nWidth,
    int     nHeight,
    int     nSize,
    int     nLength)
{
    SVECTOR       svect1;
    SVECTOR       svect2;
    SVECTOR       svect3;
    SVECTOR       svect4;
    LPBLOODHZDACT lpAct;
    DG_TEX*       lpTex;
    MAP*          lpMap;
    HZD_FLR*      lpFloor;
    HZD_SEG*      lpWall;
    int           i;

    lpTex = NULL;

    if((lpAct = GV_NewActor(GV_ACTOR_USER, sizeof(BLOODHZDACT))) == NULL)
        return NULL;

    GV_SetNamedActor(&lpAct->actor, Act, Die, "bloodhzd.c");
    lpAct->nMap = GM_CurrentMap;

    GetMatrix(&svect1, &svect2, lpWorld);

    for(i = 0; i < 5; i++)
    {
        svect3.vx = rand() % nWidth;
        svect3.vy = rand() % nHeight;

        lpAct->lpPrim[i] = GM_MakePrim(DG_PRIM_POLY_FT4, 1, &lpAct->vertices[i * 4], NULL);

        if(((svect3.vx / (nWidth / 3)) == 1) && ((svect3.vy / (nHeight / 3)) == 1))
        {
            lpTex = DG_GetTexture(BLOOD_CHI01);
        }
        else if(((svect3.vx / (nWidth >> 1)) == 0) && ((svect3.vy / (nHeight >> 1)) == 0))
        {
            lpTex = DG_GetTexture(BLOOD_CHI02);
        }
        else if(((svect3.vx / (nWidth >> 1)) == 1) && ((svect3.vy / (nHeight >> 1)) == 0))
        {
            lpTex = DG_GetTexture(BLOOD_CHI03);
        }
        else if(((svect3.vx / (nWidth >> 1)) == 0) && ((svect3.vy / (nHeight >> 1)) == 1))
        {
            lpTex = DG_GetTexture(BLOOD_CHI04);
        }
        else if(((svect3.vx / (nWidth >> 1)) == 1) && ((svect3.vy / (nHeight >> 1)) == 1))
        {
            lpTex = DG_GetTexture(BLOOD_CHI05);
        }
        else if(((svect3.vx * 2) & 1) && ((svect3.vy * 2) & 1))
        {
            lpTex = DG_GetTexture(BLOOD_CHI05);
        }

        // DG_SetPacketTexture4(PACK0, lpTex);
        {
            int u, v, w, h;
            u = lpTex->off_x;
            w = lpTex->w;
            v = lpTex->off_y;
            h = lpTex->h;
            setUVWH(PACK0, u, v, w, h);
            PACK0->tpage = lpTex->tpage;
            PACK0->clut  = lpTex->clut;
        }
        // DG_SetPacketTexture4(PACK1, lpTex);
        {
            int u, v, w, h;
            u = lpTex->off_x;
            w = lpTex->w;
            v = lpTex->off_y;
            h = lpTex->h;
            setUVWH(PACK1, u, v, w, h);
            PACK1->tpage = lpTex->tpage;
            PACK1->clut  = lpTex->clut;
        }

        PACK0->tpage |= (2<<5);
        PACK1->tpage |= (2<<5);

        setPolyFT4(PACK0);
        setPolyFT4(PACK1);

        setRGB0(PACK0, 0, 255, 255);
        setRGB0(PACK1, 0, 255, 255);

        setSemiTrans(PACK0, 1);
        setSemiTrans(PACK1, 1);

        svect3.vx = (svect3.vx - (nWidth >> 1)) + svect2.vx;
        svect3.vy = (svect3.vy - (nHeight >> 1)) + svect2.vy;
        svect3.vz = svect2.vz;

        memset(&svect4, 0x00, sizeof(SVECTOR));
        svect4.vz = nLength;
        DG_SetPos2(&DG_ZeroVector, &svect3);
        DG_PutVector(&svect4, &svect4, 1);

        svect4.vx += svect1.vx;
        svect4.vy += svect1.vy;
        svect4.vz += svect1.vz;

        lpMap = GM_GetMap(lpAct->nMap);
        if(HZD_OnlineHazardCheck(lpMap->hzd, &svect1, &svect4, HZD_CHK_ALL, 0) == 0)
        {
            continue;
        }

        if((DWORD)HZD_GetOnlineHazard() & 0x80000000)
        {
            lpWall = HZD_GetOnlineHazard();
            svect4.vx = -((lpWall->p1.z - lpWall->p2.z) * -lpWall->p1.h);
            svect4.vy = 0;
            svect4.vz = (lpWall->p1.x - lpWall->p2.x) * -lpWall->p1.h;
        }
        else
        {
            lpFloor = HZD_GetOnlineHazard();

            svect4.vx = (lpFloor->p2.y - lpFloor->p3.y) * (lpFloor->p1.z - lpFloor->p2.z) -
                        (lpFloor->p2.z - lpFloor->p3.z) * (lpFloor->p1.y - lpFloor->p2.y);
            svect4.vy = (lpFloor->p2.z - lpFloor->p3.z) * (lpFloor->p1.x - lpFloor->p2.x) -
                        (lpFloor->p2.x - lpFloor->p3.x) * (lpFloor->p1.z - lpFloor->p2.z);
            svect4.vz = (lpFloor->p2.x - lpFloor->p3.x) * (lpFloor->p1.y - lpFloor->p2.y) -
                        (lpFloor->p2.y - lpFloor->p3.y) * (lpFloor->p1.x - lpFloor->p2.x);
        }

        svect3.vx = -ratan2(svect4.vy, SquareRoot0(svect4.vx * svect4.vx + svect4.vz * svect4.vz));
        svect3.vy = ratan2(svect4.vx, svect4.vz);
        svect3.vz = 0;

        lpAct->vertices[i * 4 + 0].vx = -(nSize >> 1);
        lpAct->vertices[i * 4 + 0].vy = -(nSize >> 1);
        lpAct->vertices[i * 4 + 1].vx = -(nSize >> 1);
        lpAct->vertices[i * 4 + 1].vy = (nSize >> 1);
        lpAct->vertices[i * 4 + 2].vx = (nSize >> 1);
        lpAct->vertices[i * 4 + 2].vy = -(nSize >> 1);
        lpAct->vertices[i * 4 + 3].vx = (nSize >> 1);
        lpAct->vertices[i * 4 + 3].vy = (nSize >> 1);

        HZD_GetOnlinePoint(&svect4);

        DG_SetPos2(&svect4, &svect3);
        DG_PutVector(&lpAct->vertices[i * 4], &lpAct->vertices[i * 4], 4);
    }

    return (void*)lpAct;
}

/******************************************************************************
 * statics
 */

static void Act(
    LPBLOODHZDACT lpAct)
{
    GM_SetCurrentMap(lpAct->nMap);
}

static void Die(
    LPBLOODHZDACT lpAct)
{
    int i;

    for(i = 0; i < 5; i++)
    {
        GM_FreePrim(lpAct->lpPrim[i]);
    }
}
