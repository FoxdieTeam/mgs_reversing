#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "common.h"

/******************************************************************************
 * definitions and typedefs and structures
 */

typedef struct
{
    char    reserved[16];
    SVECTOR bound1[8];
    SVECTOR bound2[8];
    HZD_SEG segment;
    SVECTOR normal;
} ScrPad;

#define SCRPAD ((ScrPad*)SCRPAD_ADDR)

static SVECTOR FloorDir = {0, 255, 0, 0};

/******************************************************************************
 * publics
 */

void GetHazard2(
    HZD_SEG* lpSegment,
    HZD_FLR* lpFloor,
    MATRIX*  lpWorld,
    SVECTOR* lpsvectBoundMin,
    SVECTOR* lpsvectBoundMax)
{
    ScrPad *scrpad;
    SVECTOR *vec;
    int i, x, z, height, min, max;

    scrpad = SCRPAD;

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

    min = scrpad->bound2[0].vx;
    max = scrpad->bound2[0].vx;
    min = __min(min, scrpad->bound2[1].vx);
    max = __max(max, scrpad->bound2[1].vx);
    min = __min(min, scrpad->bound2[2].vx);
    max = __max(max, scrpad->bound2[2].vx);
    min = __min(min, scrpad->bound2[3].vx);
    max = __max(max, scrpad->bound2[3].vx);
    lpFloor[0].b1.x = min;
    lpFloor[1].b1.x = min;
    lpFloor[0].b2.x = max;
    lpFloor[1].b2.x = max;

    min = scrpad->bound2[0].vy;
    max = scrpad->bound2[0].vy;
    min = __min(min, scrpad->bound2[1].vy);
    max = __max(max, scrpad->bound2[1].vy);
    min = __min(min, scrpad->bound2[2].vy);
    max = __max(max, scrpad->bound2[2].vy);
    min = __min(min, scrpad->bound2[3].vy);
    max = __max(max, scrpad->bound2[3].vy);
    lpFloor[0].b1.y = min;
    lpFloor[0].b2.y = max;

    min = scrpad->bound2[0].vz;
    max = scrpad->bound2[0].vz;
    min = __min(min, scrpad->bound2[1].vz);
    max = __max(max, scrpad->bound2[1].vz);
    min = __min(min, scrpad->bound2[2].vz);
    max = __max(max, scrpad->bound2[2].vz);
    min = __min(min, scrpad->bound2[3].vz);
    max = __max(max, scrpad->bound2[3].vz);
    lpFloor[0].b1.z = min;
    lpFloor[1].b1.z = min;
    lpFloor[0].b2.z = max;
    lpFloor[1].b2.z = max;

    min = scrpad->bound2[4].vy;
    max = scrpad->bound2[4].vy;
    min = __min(min, scrpad->bound2[5].vy);
    max = __max(max, scrpad->bound2[5].vy);
    min = __min(min, scrpad->bound2[6].vy);
    max = __max(max, scrpad->bound2[6].vy);
    min = __min(min, scrpad->bound2[7].vy);
    max = __max(max, scrpad->bound2[7].vy);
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
