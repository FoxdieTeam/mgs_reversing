#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game/game.h"

#include "common.h"
#include "unknown.h"

/******************************************************************************
 * definitions and typedefs and structures
 */

#define __detx(a, b, c) (((b).y - (a).y) * ((c).z - (b).z) - ((b).z - (a).z) * ((c).y - (b).y))
#define __dety(a, b, c) (((b).z - (a).z) * ((c).x - (b).x) - ((b).x - (a).x) * ((c).z - (b).z))
#define __detz(a, b, c) (((b).x - (a).x) * ((c).y - (b).y) - ((b).y - (a).y) * ((c).x - (b).x))

/******************************************************************************
 * publics
 */

void GetHazard2(HZD_VEC *pOut, HZD_VEC *pOut2, MATRIX *pTransform, SVECTOR *pMin, SVECTOR *pMax)
{
    VECTOR   cross;
    SVECTOR *va;
    SVECTOR *vb;
    int      idx;
    int      i;
    int      len;
    int      min, max;

    va = (SVECTOR *)getScratchAddr(0);
    vb = (SVECTOR *)getScratchAddr(16);

    va[0].vx = pMin->vx;
    va[0].vy = pMin->vy;
    va[0].vz = pMin->vz;

    va[1].vx = pMin->vx;
    va[1].vy = pMin->vy;
    va[1].vz = pMax->vz;

    va[2].vx = pMax->vx;
    va[2].vy = pMin->vy;
    va[2].vz = pMax->vz;

    va[3].vx = pMax->vx;
    va[3].vy = pMin->vy;
    va[3].vz = pMin->vz;

    va[4].vx = pMin->vx;
    va[4].vy = pMax->vy;
    va[4].vz = pMin->vz;

    va[5].vx = pMin->vx;
    va[5].vy = pMax->vy;
    va[5].vz = pMax->vz;

    va[6].vx = pMax->vx;
    va[6].vy = pMax->vy;
    va[6].vz = pMax->vz;

    va[7].vx = pMax->vx;
    va[7].vy = pMax->vy;
    va[7].vz = pMin->vz;

    DG_SetPos(pTransform);
    DG_PutVector(va, va, 8);

    vb[0] = va[0];

    idx = 0;
    for (i = 0; i < 8; i++)
    {
        if ((va[i].vx < vb[0].vx) || ((va[i].vx == vb[0].vx) && (va[i].vz < vb[0].vz)))
        {
            idx = i;
            vb[0] = va[i];
        }
    }

    if (idx >= 4)
    {
        idx -= 4;
    }

    vb[4] = vb[0];

    vb[0].vy = __min(va[idx].vy, va[idx + 4].vy);
    vb[4].vy = __max(va[idx].vy, va[idx + 4].vy);

    if (++idx >= 4)
    {
        idx = 0;
    }

    vb[1] = (va[idx].vz >= va[idx + 4].vz) ? va[idx] : va[idx + 4];
    vb[5] = vb[1];
    vb[1].vy = __min(va[idx].vy, va[idx + 4].vy);
    vb[5].vy = __max(va[idx].vy, va[idx + 4].vy);

    if (++idx >= 4)
    {
        idx = 0;
    }

    vb[2] = (va[idx].vx >= va[idx + 4].vx) ? va[idx] : va[idx + 4];
    vb[6] = vb[2];
    vb[2].vy = __min(va[idx].vy, va[idx + 4].vy);
    vb[6].vy = __max(va[idx].vy, va[idx + 4].vy);

    if (++idx >= 4)
    {
        idx = 0;
    }

    vb[3] = (va[idx].vz <= va[idx + 4].vz) ? va[idx] : va[idx + 4];
    vb[7] = vb[3];
    vb[3].vy = __min(va[idx].vy, va[idx + 4].vy);
    vb[7].vy = __max(va[idx].vy, va[idx + 4].vy);

    pOut[0].x = vb[0].vx;
    pOut[0].z = vb[0].vz;
    pOut[0].y = vb[0].vy;
    pOut[0].h = vb[4].vy - vb[0].vy;

    pOut[1].x = vb[1].vx;
    pOut[1].z = vb[1].vz;
    pOut[1].y = vb[1].vy;
    pOut[1].h = vb[5].vy - vb[1].vy;

    pOut[2].x = vb[1].vx;
    pOut[2].z = vb[1].vz;
    pOut[2].y = vb[1].vy;
    pOut[2].h = vb[5].vy - vb[1].vy;

    pOut[3].x = vb[2].vx;
    pOut[3].z = vb[2].vz;
    pOut[3].y = vb[2].vy;
    pOut[3].h = vb[6].vy - vb[2].vy;

    pOut[4].x = vb[3].vx;
    pOut[4].z = vb[3].vz;
    pOut[4].y = vb[3].vy;
    pOut[4].h = vb[7].vy - vb[3].vy;

    pOut[5].x = vb[2].vx;
    pOut[5].z = vb[2].vz;
    pOut[5].y = vb[2].vy;
    pOut[5].h = vb[6].vy - vb[2].vy;

    pOut[6].x = vb[0].vx;
    pOut[6].z = vb[0].vz;
    pOut[6].y = vb[0].vy;
    pOut[6].h = vb[4].vy - vb[0].vy;

    pOut[7].x = vb[3].vx;
    pOut[7].z = vb[3].vz;
    pOut[7].y = vb[3].vy;
    pOut[7].h = vb[7].vy - vb[3].vy;

    pOut2[2].x = vb[0].vx;
    pOut2[2].z = vb[0].vz;
    pOut2[2].y = vb[0].vy;

    pOut2[3].x = vb[3].vx;
    pOut2[3].z = vb[3].vz;
    pOut2[3].y = vb[3].vy;

    pOut2[4].x = vb[2].vx;
    pOut2[4].z = vb[2].vz;
    pOut2[4].y = vb[2].vy;

    pOut2[5].x = vb[1].vx;
    pOut2[5].z = vb[1].vz;
    pOut2[5].y = vb[1].vy;
    pOut2[5].h = 0;

    pOut2[0] = pOut2[2];
    pOut2[0].h = 0;

    pOut2[0].x = __min(pOut2[0].x, pOut2[3].x);
    pOut2[0].x = __min(pOut2[0].x, pOut2[4].x);
    pOut2[0].x = __min(pOut2[0].x, pOut2[5].x);

    pOut2[0].z = __min(pOut2[0].z, pOut2[3].z);
    pOut2[0].z = __min(pOut2[0].z, pOut2[4].z);
    pOut2[0].z = __min(pOut2[0].z, pOut2[5].z);

    pOut2[0].y = __min(pOut2[0].y, pOut2[3].y);
    pOut2[0].y = __min(pOut2[0].y, pOut2[4].y);
    pOut2[0].y = __min(pOut2[0].y, pOut2[5].y);

    pOut2[1] = pOut2[2];
    pOut2[1].h = 0;

    pOut2[1].x = __max(pOut2[1].x, pOut2[3].x);
    pOut2[1].x = __max(pOut2[1].x, pOut2[4].x);
    pOut2[1].x = __max(pOut2[1].x, pOut2[5].x);

    pOut2[1].z = __max(pOut2[1].z, pOut2[3].z);
    pOut2[1].z = __max(pOut2[1].z, pOut2[4].z);
    pOut2[1].z = __max(pOut2[1].z, pOut2[5].z);

    pOut2[1].y = __max(pOut2[1].y, pOut2[3].y);
    pOut2[1].y = __max(pOut2[1].y, pOut2[4].y);
    pOut2[1].y = __max(pOut2[1].y, pOut2[5].y);

    cross.vx = __detx(pOut2[2], pOut2[3], pOut2[4]) >> 16;
    cross.vy = __dety(pOut2[2], pOut2[3], pOut2[4]) >> 16;
    cross.vz = __detz(pOut2[2], pOut2[3], pOut2[4]) >> 16;

    len = cross.vx * cross.vx + cross.vy * cross.vy + cross.vz * cross.vz;
    len = SquareRoot0(len);
    if (len == 0)
    {
        len = 1;
    }

    pOut2[2].h = (cross.vx * 255) / len;
    pOut2[3].h = (cross.vz * 255) / len;
    pOut2[4].h = (cross.vy * 255) / len;
    if (pOut2[4].h == 0)
    {
        pOut2[4].h = 1;
    }

    pOut2[8].x = vb[4].vx;
    pOut2[8].z = vb[4].vz;
    pOut2[8].y = vb[4].vy;

    pOut2[9].x = vb[7].vx;
    pOut2[9].z = vb[7].vz;
    pOut2[9].y = vb[7].vy;

    pOut2[10].x = vb[6].vx;
    pOut2[10].z = vb[6].vz;
    pOut2[10].y = vb[6].vy;

    pOut2[11].x = vb[5].vx;
    pOut2[11].z = vb[5].vz;
    pOut2[11].y = vb[5].vy;
    pOut2[11].h = 0;

    pOut2[6].x = pOut2[0].x;
    pOut2[6].z = pOut2[0].z;
    pOut2[6].h = 0;

    min = __min(pOut2[8].y, pOut2[9].y);
    min = __min(min, pOut2[10].y);
    min = __min(min, pOut2[11].y);
    pOut2[6].y = min;

    pOut2[7].x = pOut2[1].x;
    pOut2[7].z = pOut2[1].z;
    pOut2[7].h = 0;

    max = __max(pOut2[8].y, pOut2[9].y);
    max = __max(max, pOut2[10].y);
    max = __max(max, pOut2[11].y);
    pOut2[7].y = max;

    pOut2[8].h = pOut2[2].h;
    pOut2[9].h = pOut2[3].h;
    pOut2[10].h = pOut2[4].h;
}

void sub_8007EF34(SVECTOR *pOutVec1, SVECTOR *pOutVec2, MATRIX *pInMtx)
{
    int tmp;
    int distance;
    MATRIX rotMtx;
    SVECTOR vec1;
    SVECTOR vec2;
    ReadRotMatrix(&rotMtx);
    pOutVec1->vx = pInMtx->t[0];
    pOutVec1->vy = pInMtx->t[1];
    pOutVec1->vz = pInMtx->t[2];
    DG_SetPos(pInMtx);
    vec1.vx = 0;
    vec1.vy = 0;
    vec1.vz = 0;
    vec2.vx = 0;
    vec2.vy = 0;
    vec2.vz = 100;
    DG_PutVector(&vec1, &vec1, 1);
    DG_PutVector(&vec2, &vec2, 1);
    tmp = (short) (vec2.vx - vec1.vx) * (short) (vec2.vx - vec1.vx);
    vec2.vx -= vec1.vx;
    vec2.vy -= vec1.vy;
    vec2.vz -= vec1.vz;
    distance = SquareRoot0(tmp + (vec2.vz * vec2.vz));
    pOutVec2->vx = -((short) ratan2(vec2.vy, distance));
    pOutVec2->vy = ratan2(vec2.vx, vec2.vz);
    pOutVec2->vz = 0;
    DG_SetPos(&rotMtx);
}

void CreateRay(RAY *ray, VECTOR *from, VECTOR *to)
{
    ray->pos.vx = from->vx;
    ray->pos.vy = from->vy;
    ray->pos.vz = from->vz;
    ray->dir.vx = to->vx - from->vx;
    ray->dir.vy = to->vy - from->vy;
    ray->dir.vz = to->vz - from->vz;
}

void CreateCullPlane(VECTOR *plane, VECTOR *a, VECTOR *b, VECTOR *c)
{
    // cross(b - a, c - b)
    plane->vx = (b->vy - a->vy) * (c->vz - b->vz) - (b->vz - a->vz) * (c->vy - b->vy);
    plane->vy = (b->vz - a->vz) * (c->vx - b->vx) - (b->vx - a->vx) * (c->vz - b->vz);
    plane->vz = (b->vx - a->vx) * (c->vy - b->vy) - (b->vy - a->vy) * (c->vx - b->vx);

    // dot(-a, cross(b, c))
    plane->pad = plane->vx * -a->vx + plane->vy * -a->vy + plane->vz * -a->vz;
}

VECTOR * PlaneTest(VECTOR *res, RAY *ray, VECTOR *plane)
{
    VECTOR vect1;
    int denom, t;

    denom = plane->vx * ray->dir.vx + plane->vy * ray->dir.vy + plane->vz * ray->dir.vz;
    if ( denom == 0 )
    {
        vect1.vx = 0x7FFFFFFF;
        vect1.vy = 0x7FFFFFFF;
        vect1.vz = 0x7FFFFFFF;
    }
    else
    {
        t = ((-plane->vx * ray->pos.vx - plane->vy * ray->pos.vy - plane->vz * ray->pos.vz - plane->pad) << 12) / denom;
        vect1.vx = ray->pos.vx + ((ray->dir.vx * t) >> 12);
        vect1.vy = ray->pos.vy + ((ray->dir.vy * t) >> 12);
        vect1.vz = ray->pos.vz + ((ray->dir.vz * t) >> 12);
    }

    *res = vect1;
    return res;
}
