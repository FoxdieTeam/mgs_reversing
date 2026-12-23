/******************************************************************************
 * included
 */

#include "common.h"

/******************************************************************************
 * definitions and typedefs and structures
 */

/* for GetHazard */
typedef struct
{
    SVECTOR bound1[8];
    SVECTOR bound2[8];
} ScrPad;

#define __detx(a, b, c) (((b).y - (a).y) * ((c).z - (b).z) - ((b).z - (a).z) * ((c).y - (b).y))
#define __dety(a, b, c) (((b).z - (a).z) * ((c).x - (b).x) - ((b).x - (a).x) * ((c).z - (b).z))
#define __detz(a, b, c) (((b).x - (a).x) * ((c).y - (b).y) - ((b).y - (a).y) * ((c).x - (b).x))

/* for GetHazard2 */
typedef struct
{
    char    reserved[16];
    SVECTOR bound1[8];
    SVECTOR bound2[8];
    HZD_SEG segment;
    SVECTOR normal;
} ScrPad2;

static SVECTOR FloorDir = {0, 255, 0, 0};

/******************************************************************************
 * publics
 */

/******************************************************************************
 */
#ifdef PAL
// PAL: const-qualified inputs (loads are not reordered after the scratchpad stores)
void GetHazard(
    HZD_SEG* lpSegment,
    HZD_FLR* lpFloor,
    MATRIX*  lpWorld,
    const SVECTOR* lpsvectBoundMin,
    const SVECTOR* lpsvectBoundMax)
#else
void GetHazard(
    HZD_SEG* lpSegment,
    HZD_FLR* lpFloor,
    MATRIX*  lpWorld,
    SVECTOR* lpsvectBoundMin,
    SVECTOR* lpsvectBoundMax)
#endif
{
    VECTOR normal;
    SVECTOR *bound1, *bound2;
    int first, i, len, min, max;

    bound1 = ((ScrPad*)SCRPAD_ADDR)->bound1;
    bound2 = ((ScrPad*)SCRPAD_ADDR)->bound2;

    bound1[0].vx = lpsvectBoundMin->vx;
    bound1[0].vy = lpsvectBoundMin->vy;
    bound1[0].vz = lpsvectBoundMin->vz;

    bound1[1].vx = lpsvectBoundMin->vx;
    bound1[1].vy = lpsvectBoundMin->vy;
    bound1[1].vz = lpsvectBoundMax->vz;

    bound1[2].vx = lpsvectBoundMax->vx;
    bound1[2].vy = lpsvectBoundMin->vy;
    bound1[2].vz = lpsvectBoundMax->vz;

    bound1[3].vx = lpsvectBoundMax->vx;
    bound1[3].vy = lpsvectBoundMin->vy;
    bound1[3].vz = lpsvectBoundMin->vz;

    bound1[4].vx = lpsvectBoundMin->vx;
    bound1[4].vy = lpsvectBoundMax->vy;
    bound1[4].vz = lpsvectBoundMin->vz;

    bound1[5].vx = lpsvectBoundMin->vx;
    bound1[5].vy = lpsvectBoundMax->vy;
    bound1[5].vz = lpsvectBoundMax->vz;

    bound1[6].vx = lpsvectBoundMax->vx;
    bound1[6].vy = lpsvectBoundMax->vy;
    bound1[6].vz = lpsvectBoundMax->vz;

    bound1[7].vx = lpsvectBoundMax->vx;
    bound1[7].vy = lpsvectBoundMax->vy;
    bound1[7].vz = lpsvectBoundMin->vz;

    DG_SetPos(lpWorld);
    DG_PutVector(bound1, bound1, 8);

#ifdef PAL
    first = 0;
    bound2[0] = bound1[0];

#else
    bound2[0] = bound1[0];

    first = 0;
#endif
    for(i = 0; i < 8; i++)
    {
        if((bound1[i].vx < bound2[0].vx)
            || ((bound1[i].vx == bound2[0].vx) && (bound1[i].vz < bound2[0].vz)))
        {
            first = i;
            bound2[0] = bound1[i];
        }
    }

    if(first >= 4)
        first -= 4;

    bound2[4] = bound2[0];

    bound2[0].vy = __min(bound1[first].vy, bound1[first + 4].vy);
    bound2[4].vy = __max(bound1[first].vy, bound1[first + 4].vy);

    if(++first >= 4)
        first = 0;

    bound2[1] = (bound1[first].vz >= bound1[first + 4].vz) ? bound1[first] : bound1[first + 4];
    bound2[5] = bound2[1];
    bound2[1].vy = __min(bound1[first].vy, bound1[first + 4].vy);
    bound2[5].vy = __max(bound1[first].vy, bound1[first + 4].vy);

    if(++first >= 4)
        first = 0;

    bound2[2] = (bound1[first].vx >= bound1[first + 4].vx) ? bound1[first] : bound1[first + 4];
    bound2[6] = bound2[2];
    bound2[2].vy = __min(bound1[first].vy, bound1[first + 4].vy);
    bound2[6].vy = __max(bound1[first].vy, bound1[first + 4].vy);

    if(++first >= 4)
        first = 0;

    bound2[3] = (bound1[first].vz <= bound1[first + 4].vz) ? bound1[first] : bound1[first + 4];
    bound2[7] = bound2[3];
    bound2[3].vy = __min(bound1[first].vy, bound1[first + 4].vy);
    bound2[7].vy = __max(bound1[first].vy, bound1[first + 4].vy);

    lpSegment[0].p1.x = bound2[0].vx;
    lpSegment[0].p1.z = bound2[0].vz;
    lpSegment[0].p1.y = bound2[0].vy;
    lpSegment[0].p1.h = bound2[4].vy - bound2[0].vy;

    lpSegment[0].p2.x = bound2[1].vx;
    lpSegment[0].p2.z = bound2[1].vz;
    lpSegment[0].p2.y = bound2[1].vy;
    lpSegment[0].p2.h = bound2[5].vy - bound2[1].vy;

    lpSegment[1].p1.x = bound2[1].vx;
    lpSegment[1].p1.z = bound2[1].vz;
    lpSegment[1].p1.y = bound2[1].vy;
    lpSegment[1].p1.h = bound2[5].vy - bound2[1].vy;

    lpSegment[1].p2.x = bound2[2].vx;
    lpSegment[1].p2.z = bound2[2].vz;
    lpSegment[1].p2.y = bound2[2].vy;
    lpSegment[1].p2.h = bound2[6].vy - bound2[2].vy;

    lpSegment[2].p1.x = bound2[3].vx;
    lpSegment[2].p1.z = bound2[3].vz;
    lpSegment[2].p1.y = bound2[3].vy;
    lpSegment[2].p1.h = bound2[7].vy - bound2[3].vy;

    lpSegment[2].p2.x = bound2[2].vx;
    lpSegment[2].p2.z = bound2[2].vz;
    lpSegment[2].p2.y = bound2[2].vy;
    lpSegment[2].p2.h = bound2[6].vy - bound2[2].vy;

    lpSegment[3].p1.x = bound2[0].vx;
    lpSegment[3].p1.z = bound2[0].vz;
    lpSegment[3].p1.y = bound2[0].vy;
    lpSegment[3].p1.h = bound2[4].vy - bound2[0].vy;

    lpSegment[3].p2.x = bound2[3].vx;
    lpSegment[3].p2.z = bound2[3].vz;
    lpSegment[3].p2.y = bound2[3].vy;
    lpSegment[3].p2.h = bound2[7].vy - bound2[3].vy;

    lpFloor[0].p1.x = bound2[0].vx;
    lpFloor[0].p1.z = bound2[0].vz;
    lpFloor[0].p1.y = bound2[0].vy;
    lpFloor[0].p2.x = bound2[3].vx;
    lpFloor[0].p2.z = bound2[3].vz;
    lpFloor[0].p2.y = bound2[3].vy;
    lpFloor[0].p3.x = bound2[2].vx;
    lpFloor[0].p3.z = bound2[2].vz;
    lpFloor[0].p3.y = bound2[2].vy;
    lpFloor[0].p4.x = bound2[1].vx;
    lpFloor[0].p4.z = bound2[1].vz;
    lpFloor[0].p4.y = bound2[1].vy;
    lpFloor[0].p4.h = 0;

    lpFloor[0].b1 = lpFloor[0].p1;
    lpFloor[0].b1.h = 0;

    lpFloor[0].b1.x = __min(lpFloor[0].b1.x, lpFloor[0].p2.x);
    lpFloor[0].b1.x = __min(lpFloor[0].b1.x, lpFloor[0].p3.x);
    lpFloor[0].b1.x = __min(lpFloor[0].b1.x, lpFloor[0].p4.x);

    lpFloor[0].b1.z = __min(lpFloor[0].b1.z, lpFloor[0].p2.z);
    lpFloor[0].b1.z = __min(lpFloor[0].b1.z, lpFloor[0].p3.z);
    lpFloor[0].b1.z = __min(lpFloor[0].b1.z, lpFloor[0].p4.z);

    lpFloor[0].b1.y = __min(lpFloor[0].b1.y, lpFloor[0].p2.y);
    lpFloor[0].b1.y = __min(lpFloor[0].b1.y, lpFloor[0].p3.y);
    lpFloor[0].b1.y = __min(lpFloor[0].b1.y, lpFloor[0].p4.y);

    lpFloor[0].b2 = lpFloor[0].p1;
    lpFloor[0].b2.h = 0;

    lpFloor[0].b2.x = __max(lpFloor[0].b2.x, lpFloor[0].p2.x);
    lpFloor[0].b2.x = __max(lpFloor[0].b2.x, lpFloor[0].p3.x);
    lpFloor[0].b2.x = __max(lpFloor[0].b2.x, lpFloor[0].p4.x);

    lpFloor[0].b2.z = __max(lpFloor[0].b2.z, lpFloor[0].p2.z);
    lpFloor[0].b2.z = __max(lpFloor[0].b2.z, lpFloor[0].p3.z);
    lpFloor[0].b2.z = __max(lpFloor[0].b2.z, lpFloor[0].p4.z);

    lpFloor[0].b2.y = __max(lpFloor[0].b2.y, lpFloor[0].p2.y);
    lpFloor[0].b2.y = __max(lpFloor[0].b2.y, lpFloor[0].p3.y);
    lpFloor[0].b2.y = __max(lpFloor[0].b2.y, lpFloor[0].p4.y);

    normal.vx = __detx(lpFloor[0].p1, lpFloor[0].p2, lpFloor[0].p3) >> 16;
    normal.vy = __dety(lpFloor[0].p1, lpFloor[0].p2, lpFloor[0].p3) >> 16;
    normal.vz = __detz(lpFloor[0].p1, lpFloor[0].p2, lpFloor[0].p3) >> 16;

    len = normal.vx * normal.vx + normal.vy * normal.vy + normal.vz * normal.vz;
    len = SquareRoot0(len);
    if(len == 0)
        len = 1;

    lpFloor[0].p1.h = (normal.vx * 255) / len;
    lpFloor[0].p2.h = (normal.vz * 255) / len;
    lpFloor[0].p3.h = (normal.vy * 255) / len;
    if(lpFloor[0].p3.h == 0)
        lpFloor[0].p3.h = 1;

    lpFloor[1].p1.x = bound2[4].vx;
    lpFloor[1].p1.z = bound2[4].vz;
    lpFloor[1].p1.y = bound2[4].vy;

    lpFloor[1].p2.x = bound2[7].vx;
    lpFloor[1].p2.z = bound2[7].vz;
    lpFloor[1].p2.y = bound2[7].vy;

    lpFloor[1].p3.x = bound2[6].vx;
    lpFloor[1].p3.z = bound2[6].vz;
    lpFloor[1].p3.y = bound2[6].vy;

    lpFloor[1].p4.x = bound2[5].vx;
    lpFloor[1].p4.z = bound2[5].vz;
    lpFloor[1].p4.y = bound2[5].vy;
    lpFloor[1].p4.h = 0;

    lpFloor[1].b1.x = lpFloor[0].b1.x;
    lpFloor[1].b1.z = lpFloor[0].b1.z;
    lpFloor[1].b1.h = 0;

    min = __min(lpFloor[1].p1.y, lpFloor[1].p2.y);
    min = __min(min, lpFloor[1].p3.y);
    min = __min(min, lpFloor[1].p4.y);
    lpFloor[1].b1.y = min;

    lpFloor[1].b2.x = lpFloor[0].b2.x;
    lpFloor[1].b2.z = lpFloor[0].b2.z;
    lpFloor[1].b2.h = 0;

    max = __max(lpFloor[1].p1.y, lpFloor[1].p2.y);
    max = __max(max, lpFloor[1].p3.y);
    max = __max(max, lpFloor[1].p4.y);
    lpFloor[1].b2.y = max;

    lpFloor[1].p1.h = lpFloor[0].p1.h;
    lpFloor[1].p2.h = lpFloor[0].p2.h;
    lpFloor[1].p3.h = lpFloor[0].p3.h;
}

/******************************************************************************
 */
void GetMatrix(
    SVECTOR* lpsvectPos,
    SVECTOR* lpsvectRot,
    MATRIX*  lpWorld)
{
    MATRIX rot;
    SVECTOR svect1, svect2;
    int dis;

    ReadRotMatrix(&rot);

    DG_COPY_VEC(lpsvectPos, (VECTOR*)lpWorld->t);

    DG_SetPos(lpWorld);
    setVector(&svect1, 0, 0, 0);
    setVector(&svect2, 0, 0, 100);
    DG_PutVector(&svect1, &svect1, 1);
    DG_PutVector(&svect2, &svect2, 1);

    svect2.vx -= svect1.vx;
    svect2.vy -= svect1.vy;
    svect2.vz -= svect1.vz;

    dis = SquareRoot0(svect2.vx * svect2.vx + svect2.vz * svect2.vz);
    lpsvectRot->vx = -ratan2(svect2.vy, dis);
    lpsvectRot->vy = ratan2(svect2.vx, svect2.vz);
    lpsvectRot->vz = 0;

    DG_SetPos(&rot);
}

/******************************************************************************
 */
#ifdef PAL
void CreateRay(
    LPRAY   lpRay,
    const VECTOR* lpvectFrom,
    const VECTOR* lpvectTo)
#else
void CreateRay(
    LPRAY   lpRay,
    VECTOR* lpvectFrom,
    VECTOR* lpvectTo)
#endif
{
    lpRay->pos.vx = lpvectFrom->vx;
    lpRay->pos.vy = lpvectFrom->vy;
    lpRay->pos.vz = lpvectFrom->vz;
    lpRay->dir.vx = lpvectTo->vx - lpvectFrom->vx;
    lpRay->dir.vy = lpvectTo->vy - lpvectFrom->vy;
    lpRay->dir.vz = lpvectTo->vz - lpvectFrom->vz;
}

/******************************************************************************
 */
#ifdef PAL
void CreateCullPlane(
    VECTOR* lpvectPlane,
    const VECTOR* lpvect1,
    const VECTOR* lpvect2,
    const VECTOR* lpvect3)
#else
void CreateCullPlane(
    VECTOR* lpvectPlane,
    VECTOR* lpvect1,
    VECTOR* lpvect2,
    VECTOR* lpvect3)
#endif
{
    // cross(lpvect2 - lpvect1, lpvect3 - lpvect2)
    lpvectPlane->vx = (lpvect2->vy - lpvect1->vy) * (lpvect3->vz - lpvect2->vz) - (lpvect2->vz - lpvect1->vz) * (lpvect3->vy - lpvect2->vy);
    lpvectPlane->vy = (lpvect2->vz - lpvect1->vz) * (lpvect3->vx - lpvect2->vx) - (lpvect2->vx - lpvect1->vx) * (lpvect3->vz - lpvect2->vz);
    lpvectPlane->vz = (lpvect2->vx - lpvect1->vx) * (lpvect3->vy - lpvect2->vy) - (lpvect2->vy - lpvect1->vy) * (lpvect3->vx - lpvect2->vx);

    // dot(cross(lpvect2, lpvect3), -lpvect1)
    lpvectPlane->pad = lpvectPlane->vx * -lpvect1->vx + lpvectPlane->vy * -lpvect1->vy + lpvectPlane->vz * -lpvect1->vz;
}

/******************************************************************************
 */
#ifdef PAL
VECTOR* PlaneTest(
    VECTOR* lpvectRes,
    const RAY* lpRay,
    const VECTOR* lpvectPlane)
#else
VECTOR* PlaneTest(
    VECTOR* lpvectRes,
    LPRAY   lpRay,
    VECTOR* lpvectPlane)
#endif
{
    VECTOR vect1;
    int denom, t;

    denom = lpvectPlane->vx * lpRay->dir.vx + lpvectPlane->vy * lpRay->dir.vy + lpvectPlane->vz * lpRay->dir.vz;
    if(denom == 0)
    {
        vect1.vx = 0x7FFFFFFF;
        vect1.vy = 0x7FFFFFFF;
        vect1.vz = 0x7FFFFFFF;
    }
    else
    {
        t = ((-lpvectPlane->vx * lpRay->pos.vx - lpvectPlane->vy * lpRay->pos.vy - lpvectPlane->vz * lpRay->pos.vz - lpvectPlane->pad) << 12) / denom;
        vect1.vx = lpRay->pos.vx + ((lpRay->dir.vx * t) >> 12);
        vect1.vy = lpRay->pos.vy + ((lpRay->dir.vy * t) >> 12);
        vect1.vz = lpRay->pos.vz + ((lpRay->dir.vz * t) >> 12);
    }

    *lpvectRes = vect1;
#ifdef PAL
    do { return lpvectRes; } while (0);
#else
    return lpvectRes;
#endif
}

/******************************************************************************
 */
void InitChain(
    void* lpAddress)
{
    if(lpAddress == NULL)
        return;

    *(void**)lpAddress = lpAddress;
    *(void**)((char*)lpAddress + sizeof(void*)) = lpAddress;
}

/******************************************************************************
 */
void NextChain(
    void* lpManeger,
    void* lpChain)
{
    if((lpManeger == NULL) || (lpChain == NULL))
        return;

    *(void**)lpChain = *(void**)lpManeger;
    *(void**)((char*)lpChain + sizeof(void*)) = lpManeger;

    if(*(void**)lpManeger == lpManeger)
        *(void**)((char*)lpManeger + sizeof(void*)) = lpChain;
    else
        *(void**)((char*)(*(void**)lpManeger) + sizeof(void*)) = lpChain;

    *(void**)lpManeger = lpChain;
}

/******************************************************************************
 */
void DeleteChain(
    void* lpManeger,
    void* lpDelete)
{
    if((lpManeger == NULL) || (lpDelete == NULL))
        return;

    if(*(void**)lpDelete == lpManeger)
        *(void**)((char*)lpManeger + sizeof(void*))
            = *(void**)((char*)lpDelete + sizeof(void*));
    else
        *(void**)((char*)(*(void**)lpDelete) + sizeof(void*))
            = *(void**)((char*)lpDelete + sizeof(void*));

    if(*(void**)((char*)lpDelete + sizeof(void*)) == lpManeger)
        *(void**)lpManeger = *(void**)lpDelete;
    else
        *(void**)(*(void**)
            ((char*)lpDelete + sizeof(void*))) = *(void**)lpDelete;

    InitChain(lpDelete);
}

/******************************************************************************
 */
#ifdef PAL
// PAL: const-qualified inputs (loads are not reordered after the scratchpad stores)
void GetHazard2(
    HZD_SEG* lpSegment,
    HZD_FLR* lpFloor,
    MATRIX*  lpWorld,
    const SVECTOR* lpsvectBoundMin,
    const SVECTOR* lpsvectBoundMax)
#else
void GetHazard2(
    HZD_SEG* lpSegment,
    HZD_FLR* lpFloor,
    MATRIX*  lpWorld,
    SVECTOR* lpsvectBoundMin,
    SVECTOR* lpsvectBoundMax)
#endif
{
    ScrPad2 *scrpad;
    SVECTOR *vec;
    int i, x, z, height, min, max;

    scrpad = ((ScrPad2*)SCRPAD_ADDR);

    DG_SetPos(lpWorld);
    DG_RotVector(&FloorDir, &scrpad->normal, 1);

    scrpad->bound1[0].vx = lpsvectBoundMin->vx;
    scrpad->bound1[0].vy = lpsvectBoundMin->vy;
    scrpad->bound1[0].vz = lpsvectBoundMin->vz;

    scrpad->bound1[1].vx = lpsvectBoundMin->vx;
    scrpad->bound1[1].vy = lpsvectBoundMin->vy;
    scrpad->bound1[1].vz = lpsvectBoundMax->vz;

    scrpad->bound1[2].vx = lpsvectBoundMax->vx;
    scrpad->bound1[2].vy = lpsvectBoundMin->vy;
    scrpad->bound1[2].vz = lpsvectBoundMax->vz;

    scrpad->bound1[3].vx = lpsvectBoundMax->vx;
    scrpad->bound1[3].vy = lpsvectBoundMin->vy;
    scrpad->bound1[3].vz = lpsvectBoundMin->vz;

    scrpad->bound1[4].vx = lpsvectBoundMin->vx;
    scrpad->bound1[4].vy = lpsvectBoundMax->vy;
    scrpad->bound1[4].vz = lpsvectBoundMin->vz;

    scrpad->bound1[5].vx = lpsvectBoundMin->vx;
    scrpad->bound1[5].vy = lpsvectBoundMax->vy;
    scrpad->bound1[5].vz = lpsvectBoundMax->vz;

    scrpad->bound1[6].vx = lpsvectBoundMax->vx;
    scrpad->bound1[6].vy = lpsvectBoundMax->vy;
    scrpad->bound1[6].vz = lpsvectBoundMax->vz;

    scrpad->bound1[7].vx = lpsvectBoundMax->vx;
    scrpad->bound1[7].vy = lpsvectBoundMax->vy;
    scrpad->bound1[7].vz = lpsvectBoundMin->vz;

    DG_PutVector(scrpad->bound1, scrpad->bound2, 8);

    vec = scrpad->bound2;
    for(i = 4; i > 0; i--, vec++)
    {
        x = (vec[0].vx + vec[4].vx) / 2;
        z = (vec[0].vz + vec[4].vz) / 2;
        vec[0].vx = vec[4].vx = x;
        vec[0].vz = vec[4].vz = z;
    }

    height = scrpad->bound2[4].vy - scrpad->bound2[0].vy;

    scrpad->segment.p1.x = scrpad->bound2[0].vx;
    scrpad->segment.p1.z = scrpad->bound2[0].vz;
    scrpad->segment.p1.y = scrpad->bound2[0].vy;
    scrpad->segment.p1.h = height;
    scrpad->segment.p2.x = scrpad->bound2[1].vx;
    scrpad->segment.p2.z = scrpad->bound2[1].vz;
    scrpad->segment.p2.y = scrpad->bound2[1].vy;
    scrpad->segment.p2.h = height;
    HZD_SetDynamicSegment(&scrpad->segment, &lpSegment[0]);

    scrpad->segment.p1.x = scrpad->bound2[1].vx;
    scrpad->segment.p1.z = scrpad->bound2[1].vz;
    scrpad->segment.p1.y = scrpad->bound2[1].vy;
    scrpad->segment.p1.h = height;
    scrpad->segment.p2.x = scrpad->bound2[2].vx;
    scrpad->segment.p2.z = scrpad->bound2[2].vz;
    scrpad->segment.p2.y = scrpad->bound2[2].vy;
    scrpad->segment.p2.h = height;
    HZD_SetDynamicSegment(&scrpad->segment, &lpSegment[1]);

    scrpad->segment.p1.x = scrpad->bound2[3].vx;
    scrpad->segment.p1.z = scrpad->bound2[3].vz;
    scrpad->segment.p1.y = scrpad->bound2[3].vy;
    scrpad->segment.p1.h = height;
    scrpad->segment.p2.x = scrpad->bound2[2].vx;
    scrpad->segment.p2.z = scrpad->bound2[2].vz;
    scrpad->segment.p2.y = scrpad->bound2[2].vy;
    scrpad->segment.p2.h = height;
    HZD_SetDynamicSegment(&scrpad->segment, &lpSegment[2]);

    scrpad->segment.p1.x = scrpad->bound2[0].vx;
    scrpad->segment.p1.z = scrpad->bound2[0].vz;
    scrpad->segment.p1.y = scrpad->bound2[0].vy;
    scrpad->segment.p1.h = height;
    scrpad->segment.p2.x = scrpad->bound2[3].vx;
    scrpad->segment.p2.z = scrpad->bound2[3].vz;
    scrpad->segment.p2.y = scrpad->bound2[3].vy;
    scrpad->segment.p2.h = height;
    HZD_SetDynamicSegment(&scrpad->segment, &lpSegment[3]);

    lpFloor[0].p1.x = scrpad->bound2[0].vx;
    lpFloor[0].p1.z = scrpad->bound2[0].vz;
    lpFloor[0].p1.y = scrpad->bound2[0].vy;
    lpFloor[0].p2.x = scrpad->bound2[3].vx;
    lpFloor[0].p2.z = scrpad->bound2[3].vz;
    lpFloor[0].p2.y = scrpad->bound2[3].vy;
    lpFloor[0].p3.x = scrpad->bound2[2].vx;
    lpFloor[0].p3.z = scrpad->bound2[2].vz;
    lpFloor[0].p3.y = scrpad->bound2[2].vy;
    lpFloor[0].p4.x = scrpad->bound2[1].vx;
    lpFloor[0].p4.z = scrpad->bound2[1].vz;
    lpFloor[0].p4.y = scrpad->bound2[1].vy;
    lpFloor[0].p4.h = 0;

    lpFloor[1].p1.x = scrpad->bound2[4].vx;
    lpFloor[1].p1.z = scrpad->bound2[4].vz;
    lpFloor[1].p1.y = scrpad->bound2[4].vy;
    lpFloor[1].p2.x = scrpad->bound2[7].vx;
    lpFloor[1].p2.z = scrpad->bound2[7].vz;
    lpFloor[1].p2.y = scrpad->bound2[7].vy;
    lpFloor[1].p3.x = scrpad->bound2[6].vx;
    lpFloor[1].p3.z = scrpad->bound2[6].vz;
    lpFloor[1].p3.y = scrpad->bound2[6].vy;
    lpFloor[1].p4.x = scrpad->bound2[5].vx;
    lpFloor[1].p4.z = scrpad->bound2[5].vz;
    lpFloor[1].p4.y = scrpad->bound2[5].vy;
    lpFloor[1].p4.h = 0;

    lpFloor[0].b1.h = 0;
    lpFloor[0].b2.h = 0;
    lpFloor[1].b1.h = 0;
    lpFloor[1].b2.h = 0;

#ifdef PAL
    max = scrpad->bound2[0].vx;
    min = max;

    if (scrpad->bound2[1].vx < min)
    {
        min = scrpad->bound2[1].vx;
    }
    if (max < scrpad->bound2[1].vx)
    {
        max = scrpad->bound2[1].vx;
    }

    if (scrpad->bound2[2].vx < min)
    {
        min = scrpad->bound2[2].vx;
    }
    if (max < scrpad->bound2[2].vx)
    {
        max = scrpad->bound2[2].vx;
    }

    if (scrpad->bound2[3].vx < min)
    {
        min = scrpad->bound2[3].vx;
    }
    if (max < scrpad->bound2[3].vx)
    {
        max = scrpad->bound2[3].vx;
    }

#else
    min = scrpad->bound2[0].vx;
    max = scrpad->bound2[0].vx;
    min = __min(min, scrpad->bound2[1].vx);
    max = __max(max, scrpad->bound2[1].vx);
    min = __min(min, scrpad->bound2[2].vx);
    max = __max(max, scrpad->bound2[2].vx);
    min = __min(min, scrpad->bound2[3].vx);
    max = __max(max, scrpad->bound2[3].vx);
#endif
#ifdef PAL
    lpFloor[1].b1.x = lpFloor[0].b1.x = min;
    lpFloor[1].b2.x = lpFloor[0].b2.x = max;
#else
    lpFloor[0].b1.x = min;
    lpFloor[1].b1.x = min;
    lpFloor[0].b2.x = max;
    lpFloor[1].b2.x = max;
#endif

#ifdef PAL
    max = scrpad->bound2[0].vy;
    min = max;

    if (scrpad->bound2[1].vy < min)
    {
        min = scrpad->bound2[1].vy;
    }
    if (max < scrpad->bound2[1].vy)
    {
        max = scrpad->bound2[1].vy;
    }

    if (scrpad->bound2[2].vy < min)
    {
        min = scrpad->bound2[2].vy;
    }
    if (max < scrpad->bound2[2].vy)
    {
        max = scrpad->bound2[2].vy;
    }

    if (scrpad->bound2[3].vy < min)
    {
        min = scrpad->bound2[3].vy;
    }
    if (max < scrpad->bound2[3].vy)
    {
        max = scrpad->bound2[3].vy;
    }

#else
    min = scrpad->bound2[0].vy;
    max = scrpad->bound2[0].vy;
    min = __min(min, scrpad->bound2[1].vy);
    max = __max(max, scrpad->bound2[1].vy);
    min = __min(min, scrpad->bound2[2].vy);
    max = __max(max, scrpad->bound2[2].vy);
    min = __min(min, scrpad->bound2[3].vy);
    max = __max(max, scrpad->bound2[3].vy);
#endif
    lpFloor[0].b1.y = min;
    lpFloor[0].b2.y = max;

#ifdef PAL
    max = scrpad->bound2[0].vz;
    min = max;

    if (scrpad->bound2[1].vz < min)
    {
        min = scrpad->bound2[1].vz;
    }
    if (max < scrpad->bound2[1].vz)
    {
        max = scrpad->bound2[1].vz;
    }

    if (scrpad->bound2[2].vz < min)
    {
        min = scrpad->bound2[2].vz;
    }
    if (max < scrpad->bound2[2].vz)
    {
        max = scrpad->bound2[2].vz;
    }

    if (scrpad->bound2[3].vz < min)
    {
        min = scrpad->bound2[3].vz;
    }
    if (max < scrpad->bound2[3].vz)
    {
        max = scrpad->bound2[3].vz;
    }

#else
    min = scrpad->bound2[0].vz;
    max = scrpad->bound2[0].vz;
    min = __min(min, scrpad->bound2[1].vz);
    max = __max(max, scrpad->bound2[1].vz);
    min = __min(min, scrpad->bound2[2].vz);
    max = __max(max, scrpad->bound2[2].vz);
    min = __min(min, scrpad->bound2[3].vz);
    max = __max(max, scrpad->bound2[3].vz);
#endif
#ifdef PAL
    lpFloor[1].b1.z = lpFloor[0].b1.z = min;
    lpFloor[1].b2.z = lpFloor[0].b2.z = max;
#else
    lpFloor[0].b1.z = min;
    lpFloor[1].b1.z = min;
    lpFloor[0].b2.z = max;
    lpFloor[1].b2.z = max;
#endif

#ifdef PAL
    max = scrpad->bound2[4].vy;
    min = max;

    if (scrpad->bound2[5].vy < min)
    {
        min = scrpad->bound2[5].vy;
    }
    if (max < scrpad->bound2[5].vy)
    {
        max = scrpad->bound2[5].vy;
    }

    if (scrpad->bound2[6].vy < min)
    {
        min = scrpad->bound2[6].vy;
    }
    if (max < scrpad->bound2[6].vy)
    {
        max = scrpad->bound2[6].vy;
    }

    if (scrpad->bound2[7].vy < min)
    {
        min = scrpad->bound2[7].vy;
    }
    if (max < scrpad->bound2[7].vy)
    {
        max = scrpad->bound2[7].vy;
    }

#else
    min = scrpad->bound2[4].vy;
    max = scrpad->bound2[4].vy;
    min = __min(min, scrpad->bound2[5].vy);
    max = __max(max, scrpad->bound2[5].vy);
    min = __min(min, scrpad->bound2[6].vy);
    max = __max(max, scrpad->bound2[6].vy);
    min = __min(min, scrpad->bound2[7].vy);
    max = __max(max, scrpad->bound2[7].vy);
#endif
    lpFloor[1].b1.y = min;
    lpFloor[1].b2.y = max;

    if(scrpad->normal.vy == 0)
        scrpad->normal.vy = 1;

    lpFloor[0].p1.h = scrpad->normal.vx;
    lpFloor[0].p2.h = scrpad->normal.vz;
    lpFloor[0].p3.h = scrpad->normal.vy;
    lpFloor[1].p1.h = scrpad->normal.vx;
    lpFloor[1].p2.h = scrpad->normal.vz;
    lpFloor[1].p3.h = scrpad->normal.vy;
}
