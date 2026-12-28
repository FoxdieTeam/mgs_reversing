/******************************************************************************
 * System   : METALGEAR^3 for PlayStation
 * Computer : PlayStation
 * OS       : PlayStation
 * Compiler : psyq
 * Module   : メタルギアREX 地形
 */

/******************************************************************************
 * included
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <memory.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "common.h"
#include "mgrex.h"

/***↓↓↓↓↓ TODO: ALL OF THIS IS NOT HERE IN THE MEMLEAK ↓↓↓↓↓***/
extern int amissile_alive_8009F490;
extern SVECTOR svector_8009F494;
extern int dword_8009F49C;

/******************************************************************************
 * definitions and typedefs and structures
 */

typedef struct
{
    SVECTOR *vec;
    MATRIX mat;
} ScrPad;

#define SCRPAD  ((ScrPad*)SCRPAD_ADDR)

typedef struct {
    SVECTOR tmp[8];
    HZD_SEG segs[8];
} ScrPad2;

#define SCRPAD2 ((ScrPad2*)SCRPAD_ADDR)

#define TMP     (SCRPAD2->tmp)
#define SEGS    (SCRPAD2->segs)

typedef struct
{
    SVECTOR pos;
    SVECTOR vec;
    SVECTOR rot;
    int unit;
} WALL;

/******************************************************************************
 * locals
 */

static WALL LeftLegWalls[] =
{
    {
        {0, -550, 1900},
        {1000, 1000, 3500},
        {135, 0, 0},
        1
    },
    {
        {-63, -1700, 1900},
        {1000, 1000, 3500},
        {210, 0, 0},
        4
    }
};

static WALL RightLegWalls[] =
{
    {
        {0, -550, 1900},
        {1000, 1000, 3500},
        {135, 0, 0},
        1
    },
    {
        {63, -1700, 1900},
        {1000, 1000, 3500},
        {210, 0, 0},
        4
    }
};

static WALL WaistWalls[] =
{
    {
        {0, 6700, -700},
        {1000, 1000, 3100},
        {230, 0, 0},
        0
    },
    {
        {0, 750, -2300},
        {3200, 1350, 2000},
        {125, 0, 0},
        2
    },
    {
        {0, 1200, 1000},
        {700, 500, 2000},
        {125, 0, 0},
        2
    },
    {
        {0, -425, 1900},
        {650, 550, 2400},
        {150, 0, 0},
        3
    },
    {
        {0, 800, -1000},
        {2500, 1000, 2500},
        {0, 0, 0},
        4
    },
    {
        {640, 0, 900},
        {1000, 1000, 2200},
        {0, 0, 0},
        6
    },
    {
        {0, 0, 5400},
        {1000, 1000, 7750},
        {0, 0, 0},
        8
    }
};

static SVECTOR s17a_800C556C[] =
{
    {-3500, 0, -3600, 3000},
    {-3500, 0, -600, 3000},
    {-1000, 0, 400, 3000},
    {-500, 0, 3900, 3000},
    {500, 0, 3900, 3000},
    {1000, 0, 400, 3000},
    {3500, 0, -600, 3000},
    {3200, 0, -3600, 3000},
};

static SVECTOR s17a_800C55AC[] =
{
    {-2000, 0, -3700, 3000},
    {-2000, 0, 2300, 3000},
    {2000, 0, 2300, 3000},
    {2000, 0, -3700, 3000},
};

static SVECTOR s17a_800C55CC[] =
{
    {-500, 0, -1000, 3000},
    {-500, 0, 3500, 3000},
    {2000, 0, 3500, 3000},
    {2500, 0, 2500, 3000},
    {1000, 0, -1000, 3000},
};

static SVECTOR s17a_800C55F4[] =
{
    {-850, 0, -3000, 3000},
    {-350, 0, 14000, 3000},
    {150, 0, 14000, 3000},
    {650, 0, -3000, 3000},
};

static SVECTOR s17a_800C5614[] =
{
    {-1050, 0, -1500, 3000},
    {-1050, -2000, 6000, 3000},
    {950, -2000, 6000, 3000},
    {950, 0, -1500, 3000},
};

static SVECTOR s17a_800C5634[] =
{
    {-1050, -2000, -3500, 1000},
    {-1050, -3000, 4000, 1000},
    {950, -3000, 4000, 1000},
    {950, -2000, -3500, 1000},
};

static SVECTOR s17a_800C5654[] =
{
    {1050, 1000, -1500, 3000},
    {1050, -2000, 6000, 3000},
    {-950, -2000, 6000, 3000},
    {-950, 1000, -1500, 3000},
};

static SVECTOR s17a_800C5674[] =
{
    {1050, -2000, -3500, 1000},
    {1050, -3000, 4000, 1000},
    {-950, -3000, 4000, 1000},
    {-950, -2000, -3500, 1000},
};

static SVECTOR LeftFootSegments[] =
{
    {500, -200, 500},
    {-500, -200, 500},
    {-500, -200, -1500},
    {500, -200, -1500},
};

static SVECTOR RightFootSegments[] =
{
    {500, -200, 500},
    {-500, -200, 500},
    {-500, -200, -1500},
    {500, -200, -1500},
};
/***↑↑↑↑↑ TODO: ALL OF THIS IS NOT HERE IN THE MEMLEAK ↑↑↑↑↑***/

/******************************************************************************
 * publics
 */

/******************************************************************************
 * 壁当たり検査
 * caution    : この関数は処理能力を要求します。
 */
int MGRexOnlineHazardCheck(    /* HZD_OnlineHazardCheck 関数戻り値 */
    HZD_HDL*   lpHazard,    /* 当たり???????? */
    SVECTOR*   lpSVect1,    /* 直線開始座... */
    SVECTOR*   lpSVect2,
    int        nChkFlag,
    int        nSegFlag)
{
    SVECTOR svect1;
    SVECTOR svect2;
    SVECTOR svect3;
    int nDx, nDy, nDz, nDist, nStep, nCur, i;

    nDx = (lpSVect2->vx - lpSVect1->vx) / 4;
    nDy = (lpSVect2->vy - lpSVect1->vy) / 4;
    nDz = (lpSVect2->vz - lpSVect1->vz) / 4;

    nDist = SquareRoot0(nDx * nDx + nDy * nDy + nDz * nDz) * 4;
    nStep = nDist / 20000 + 1;

    svect3.vx = nDx / nStep;
    svect3.vy = nDy / nStep;
    svect3.vz = nDz / nStep;

    svect1 = *lpSVect1;
    svect2 = *lpSVect1;

    svect2.vx += svect3.vx;
    svect2.vy += svect3.vy;
    svect2.vz += svect3.vz;

    nCur = 0;

    for(i = 0; i < nStep; i++)
    {
        nCur += 20000;

        if(nCur > nDist)
            svect2 = *lpSVect2;

        if(HZD_OnlineHazardCheck(lpHazard, &svect1, &svect2, nChkFlag, nSegFlag))
            return 1;

        svect1.vx += svect3.vx;
        svect1.vy += svect3.vy;
        svect1.vz += svect3.vz;
        svect2.vx += svect3.vx;
        svect2.vy += svect3.vy;
        svect2.vz += svect3.vz;
    }

    return 0;
}

int MGRexOnlineHazardCheck2(
    HZD_HDL*    lpHazard,
    SVECTOR*    lpSVect1,
    SVECTOR*    lpSVect2,
    int         nChkFlag,
    int         nSegFlag)
{
    if ((GM_PlayerPosition.vx >= -16000) && (GM_PlayerPosition.vx <= 16000) &&
        (GM_PlayerPosition.vy >= 0) &&
        (GM_PlayerPosition.vz >= -28000) && (GM_PlayerPosition.vz <= 27000))
    {
        return 0;
    }

    return MGRexOnlineHazardCheck(lpHazard, lpSVect1, lpSVect2, nChkFlag, nSegFlag);
}

/******************************************************************************
 */

void MGRexCheckMissile(
    LPMGREXACT  lpAct)
{
    ScrPad *scr;
    WALL *wall;
    SVECTOR *vec;
    DG_OBJS *objs;
    DG_OBJ *obj;
    int i;
    int count;
    int vx;
    int vy;
    int vz;
    int *p;
    int *spad;
    int t;
    int v;
    spad = (int*)getScratchAddr(0);
    dword_8009F49C = 0;

    if(amissile_alive_8009F490 == NULL)
        return;

    scr = (ScrPad*) (spad + 4);
    wall = LeftLegWalls;
    objs = lpAct->objLeftLeg.objs;
    count = 0;

    for(i = 0; i < 2; i++, scr++, wall++, count++)
    {
        obj = &objs->objs[wall->unit];
        RotMatrix_gte(&wall->rot, &scr->mat);
        scr->mat.t[2] = 0;
        scr->mat.t[1] = 0;
        scr->mat.t[0] = 0;
        CompMatrix(&obj->world, &scr->mat, &scr->mat);
        DG_SetPos(&scr->mat);
        DG_MovePos(&wall->pos);
        ReadRotMatrix(&scr->mat);
        scr->vec = &wall->vec;
    }

    objs = lpAct->objRightLeg.objs;
    wall = RightLegWalls;
    for(i = 0; i < 2; count++, i++, scr++, wall++)
    {
        obj = &objs->objs[wall->unit];
        RotMatrix_gte(&wall->rot, &scr->mat);
        scr->mat.t[2] = 0;
        scr->mat.t[1] = 0;
        scr->mat.t[0] = 0;
        CompMatrix(&obj->world, &scr->mat, &scr->mat);
        DG_SetPos(&scr->mat);
        DG_MovePos(&wall->pos);
        ReadRotMatrix(&scr->mat);
        scr->vec = &wall->vec;
    }

    objs = lpAct->objWaist.objs;
    wall = WaistWalls;
    for(i = 0; i < 7; count++, i++, scr++, wall++)
    {
        obj = &objs->objs[wall->unit];
        RotMatrix_gte(&wall->rot, &scr->mat);
        scr->mat.t[2] = 0;
        scr->mat.t[1] = 0;
        scr->mat.t[0] = 0;
        CompMatrix(&obj->world, &scr->mat, &scr->mat);
        DG_SetPos(&scr->mat);
        DG_MovePos(&wall->pos);
        ReadRotMatrix(&scr->mat);
        scr->vec = &wall->vec;
    }

    scr = (ScrPad*)(spad + 4);
    for(i = count; i > 0; scr++, i--)
    {
        DG_TransposeMatrix(&scr->mat, &scr->mat);
        p = (int*)getScratchAddr(0);
        v = svector_8009F494.vx;
        t = scr->mat.t[0];
        v -= t;
        *p = v;
        v = svector_8009F494.vy;
        t = scr->mat.t[1];
        v -= t;
        *++p = v;
        v = svector_8009F494.vz;
        t = scr->mat.t[2];
        v -= t;
        *++p = v;
        p = (int*)getScratchAddr(0);
        ApplyMatrixLV(&scr->mat, (VECTOR*)p, (VECTOR*)p);
        vec = scr->vec;
        vx = vec->vx;
        vy = vec->vy;
        vz = vec->vz;
        if (((((((*((int*)getScratchAddr(0))) < vx) && ((-vx) < (*((int*)getScratchAddr(0)))))
            && ((*((int*)getScratchAddr(1))) < vy)) && ((-vy) < (*((int*)getScratchAddr(1)))))
            && ((*((int*)getScratchAddr(2))) < vz)) && ((-vz) < (*((int*)getScratchAddr(2)))))
        {
            dword_8009F49C = 1;
            if(GM_GameLevel > 0)
            {
                s17a_800E3BA8(lpAct, 2);
                lpAct->field_1A2C = GM_PlayerControl->mov;
            }
        }
    }

}

/******************************************************************************
 */

static void TransformBodySegments(
    HZD_SEG*    lpSegs,
    SVECTOR*    lpSVectTemp,
    SVECTOR*    lpSVect1,
    int         nCount)
{
    SVECTOR *vec0, *vec1;
    int i;

    vec0 = lpSVectTemp;

    for(i = nCount; i > 0; i--)
    {
        *vec0 = *lpSVect1;
        lpSVect1++;
        vec0++;
    }

    DG_PutVector(lpSVectTemp, lpSVectTemp, nCount);

    vec0 = lpSVectTemp;
    vec1 = lpSVectTemp + 1;

    for(i = nCount; i > 0; i--)
    {
        if(i == 1)
            vec1 = lpSVectTemp;

        lpSegs->p1.x = vec0->vx;
        lpSegs->p1.z = vec0->vz;
        lpSegs->p1.y = vec0->pad;
        lpSegs->p1.h = 2000;

        lpSegs->p2.x = vec1->vx;
        lpSegs->p2.z = vec1->vz;
        lpSegs->p2.y = vec1->pad;
        lpSegs->p2.h = 2000;

        vec0++;
        vec1++;
        lpSegs++;
    }
}

static void PutSegments(
    HZD_SEG*    lpSegs,
    HZD_SEG*    lpOut,
    int         nCount)
{
    int i;

    for(i = nCount; i > 0; i--)
    {
        HZD_SetDynamicSegment(lpSegs, lpOut);
        lpSegs++;
        lpOut++;
    }
}

void MGRexPutBodySegments(
    LPMGREXACT  lpAct,
    HZD_SEG*    lpSegs)
{
    DG_SetPos(&lpAct->objWaist.objs->objs[2].world);
    TransformBodySegments(SEGS, TMP, s17a_800C556C, 8);
    PutSegments(SEGS, lpSegs, 8);

    lpSegs += 8;

    DG_SetPos(&lpAct->objWaist.objs->objs[4].world);
    TransformBodySegments(SEGS, TMP, s17a_800C55AC, 4);
    PutSegments(SEGS, lpSegs, 4);

    lpSegs += 4;

    DG_SetPos(&lpAct->objWaist.objs->objs[6].world);
    TransformBodySegments(SEGS, TMP, s17a_800C55CC, 5);
    PutSegments(SEGS, lpSegs, 5);

    lpSegs += 5;

    DG_SetPos(&lpAct->objWaist.objs->objs[8].world);
    TransformBodySegments(SEGS, TMP, s17a_800C55F4, 4);
    PutSegments(SEGS, lpSegs, 4);

    lpSegs += 4;

    DG_SetPos(&lpAct->objLeftLeg.objs->objs[1].world);
    TransformBodySegments(SEGS, TMP, s17a_800C5614, 4);
    PutSegments(SEGS, lpSegs, 4);

    lpSegs += 4;

    DG_SetPos(&lpAct->objLeftLeg.objs->objs[7].world);
    TransformBodySegments(SEGS, TMP, s17a_800C5634, 4);
    PutSegments(SEGS, lpSegs, 4);

    lpSegs += 4;

    DG_SetPos(&lpAct->objRightLeg.objs->objs[1].world);
    TransformBodySegments(SEGS, TMP, s17a_800C5654, 4);
    PutSegments(SEGS, lpSegs, 4);

    lpSegs += 4;

    DG_SetPos(&lpAct->objRightLeg.objs->objs[7].world);
    TransformBodySegments(SEGS, TMP, s17a_800C5674, 4);
    PutSegments(SEGS, lpSegs, 4);
}

static void TransformFootSegments(
    HZD_SEG*    lpSegs,
    SVECTOR*    lpSVectTemp,
    SVECTOR*    lpSVect1,
    int         nCount)
{
    SVECTOR *vec0, *vec1;
    int i;

    vec0 = lpSVectTemp;

    for(i = nCount; i > 0; i--)
    {
        *vec0 = *lpSVect1;
        lpSVect1++;
        vec0++;
    }

    DG_PutVector(lpSVectTemp, lpSVectTemp, nCount);

    vec0 = lpSVectTemp;
    vec1 = lpSVectTemp + 1;

    for(i = nCount; i > 0; i--)
    {
        if(i == 1)
            vec1 = lpSVectTemp;

        lpSegs->p1.x = vec0->vx;
        lpSegs->p1.z = vec0->vz;
        lpSegs->p1.y = vec0->vy;
        lpSegs->p1.h = 3000;

        lpSegs->p2.x = vec1->vx;
        lpSegs->p2.z = vec1->vz;
        lpSegs->p2.y = vec1->vy;
        lpSegs->p2.h = 3000;

        vec0++;
        vec1++;
        lpSegs++;
    }
}

void MGRexPutFootSegments(
    LPMGREXACT  lpAct,
    HZD_SEG*    lpSegs)
{
    DG_SetPos(&lpAct->objLeftLeg.objs->objs[8].world);
    TransformFootSegments(SEGS, TMP, LeftFootSegments, 4);
    PutSegments(SEGS, lpSegs, 4);

    lpSegs += 4;

    DG_SetPos(&lpAct->objRightLeg.objs->objs[8].world);
    TransformFootSegments(SEGS, TMP, RightFootSegments, 4);
    PutSegments(SEGS, lpSegs, 4);
}
