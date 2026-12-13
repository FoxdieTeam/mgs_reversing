#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "item.h"
#include "strcode.h"
#include "vibrate.h"

/*---------------------------------------------------------------------------*/

#define CON_FLAG    ( DG_FLAG_TEXT | DG_FLAG_PAINT | DG_FLAG_TRANS \
                    | DG_FLAG_ONEPIECE )
#define ITEM_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_ONEPIECE | DG_FLAG_AMBIENT \
                    | DG_FLAG_IRTEXTURE )

typedef struct _CON {
    TARGET *target;
    OBJECT_NO_ROTS obj[2];
    SVECTOR pos;
    SVECTOR rot;
    MATRIX light[2];
} CON;

typedef struct _CONTOP {
    OBJECT_NO_ROTS obj;
    MATRIX light[2];
} CONTOP;

/* FIXME: work out what this is */
typedef struct _DynPan {
    OBJECT_NO_ROTS obj;
    SVECTOR pos;
    SVECTOR rot;
    MATRIX light[2];
} DynPan;

typedef struct _ITEM {
    OBJECT_NO_ROTS obj;
    SVECTOR *pos;
    SVECTOR *rot;
    SVECTOR field_2C;
    SVECTOR field_34;
    MATRIX light[2];
    int field_7C;
} ITEM;

typedef struct _Work {
    GV_ACT actor;
    int    map;
    CON    containers[72];
    int    field_2C04[144]; 
    DynPan field_2E44[8]; 
    int    field_31E4[8]; 
    CONTOP tops[4]; 
    ITEM   items[4];      

    int     field_3594[5][2];/* 0x3594 */
    HZD_SEG segs[4][2][4];   /* 0x35BC - four HZD_SEG per [i][j] */
    char    pad_37BC[0x383C - 0x37BC];
    HZD_FLR floors[4][2][2]; /* 0x383C - two HZD_FLR per [i][j] */
    char    pad_3B3C[0x3C0C - 0x3B3C];
    SVECTOR field_3C0C[4];   /* 0x3C0C */
    int     field_3C2C[36];  /* 0x3C2C */
    int     field_3CBC[36];
    int     field_3D4C[36];  /* 0x3D4C - the three run up to field_3DDC */
    int     field_3DDC;
    int     field_3DE0[6][6];/* 0x3DE0 - model name codes */
    int     field_3E70[36];  /* 0x3E70 */
    int     field_3F00[4];   /* 0x3F00 */
    int     field_3F10[4];   /* 0x3F10 - countdown, reset to 32 (800D6004/603C) */
    int     field_3F20[4];   /* 0x3F20 - cycle counter (800D6004/603C) */
    int     field_3F30[4];   /* 0x3F30 */
    SVECTOR field_3F40[4];   /* 0x3F40 */
    SVECTOR field_3F60[4];   /* 0x3F60 */
    short   field_3F80[4][4];/* 0x3F80 - bounds [min_x, min_z, max_x, max_z] per row */
    HZD_SEG slots[4][2];     /* 0x3FA0 - two HZD_SEG per row */
    int     field_4020[4];   /* 0x4020 - flag per row */
    char    pad_4030[0x4040 - 0x4030];
    int     field_4040[4];
    int     stage;
    int     field_4054;
    int     field_4058;
    int     field_405C;
    int     field_4060[40];
    char    pad_4100[0x4160 - 0x4100];
    int     field_4160[4];
} Work;

/*---------------------------------------------------------------------------*/

extern DG_OBJS *Takabe_MakePreshade(int model, DG_LITS *lit);

extern int s15c_dword_800E346C;
extern SVECTOR s15c_dword_800E3474;

static u_char s15c_dword_800C35CC[] = {0x00, 0x04, 0x7F, 0x04, 0x00, 0x00};
static u_char s15c_dword_800C35D4[] = {0x55, 0x04, 0x87, 0x08, 0x64, 0x0A, 0x41, 0x0C, 0x00, 0x00};

static int SECTION(".bss") s15c_dword_800E344C[4];
int        SECTION(".bss") s15c_dword_800E345C[4];

/*---------------------------------------------------------------------------*/

static void InitObject( OBJECT_NO_ROTS *obj, int model, int flag )
{
    GV_ZeroMemory( obj, sizeof(*obj) );
    obj->flag = flag;
    obj->map_name = GM_CurrentMap;
    obj->objs = Takabe_MakePreshade( model, GM_GetMap( GM_CurrentMap )->lit );
}

void s15c_dyncon_800D3F24(HZD_SEG *seg, HZD_FLR *flr, MATRIX *world, SVECTOR *min, SVECTOR *max)
{
    VECTOR   normal;
    SVECTOR  corners[8];
    SVECTOR  lo[4];
    SVECTOR  hi[4];
    int      i, idx;
    int      len;

    corners[0].vx = min->vx;
    corners[0].vy = min->vy;
    corners[0].vz = min->vz;
    corners[1].vx = min->vx;
    corners[1].vy = min->vy;
    corners[1].vz = max->vz;
    corners[2].vx = max->vx;
    corners[2].vy = min->vy;
    corners[2].vz = max->vz;
    corners[3].vx = max->vx;
    corners[3].vy = min->vy;
    corners[3].vz = min->vz;
    corners[4].vx = min->vx;
    corners[4].vy = max->vy;
    corners[4].vz = min->vz;
    corners[5].vx = min->vx;
    corners[5].vy = max->vy;
    corners[5].vz = max->vz;
    corners[6].vx = max->vx;
    corners[6].vy = max->vy;
    corners[6].vz = max->vz;
    corners[7].vx = max->vx;
    corners[7].vy = max->vy;
    corners[7].vz = min->vz;

    DG_SetPos(world);
    DG_PutVector(corners, corners, 8);

    // min x
    idx = 0;
    lo[0] = corners[0];
    for (i = 0; i < 8; i++)
    {
        if (corners[i].vx < lo[0].vx || (corners[i].vx == lo[0].vx && corners[i].vz < lo[0].vz))
        {
            idx = i;
            lo[0] = corners[i];
        }
    }

    if (idx >= 4)
    {
        idx -= 4;
    }

    hi[0] = lo[0];
    lo[0].vy = (corners[idx].vy < corners[idx + 4].vy) ? corners[idx].vy : corners[idx + 4].vy;
    hi[0].vy = (corners[idx + 4].vy < corners[idx].vy) ? corners[idx].vy : corners[idx + 4].vy;

    // max z
    idx = 0;
    lo[1] = corners[0];
    for (i = 0; i < 8; i++)
    {
        if (corners[i].vz > lo[1].vz || (corners[i].vz == lo[1].vz && corners[i].vx < lo[1].vx))
        {
            idx = i;
            lo[1] = corners[i];
        }
    }

    if (idx >= 4)
    {
        idx -= 4;
    }

    hi[1] = lo[1];
    lo[1].vy = (corners[idx].vy < corners[idx + 4].vy) ? corners[idx].vy : corners[idx + 4].vy;
    hi[1].vy = (corners[idx + 4].vy < corners[idx].vy) ? corners[idx].vy : corners[idx + 4].vy;

    // max x
    idx = 0;
    lo[2] = corners[0];
    for (i = 0; i < 8; i++)
    {
        if (corners[i].vx > lo[2].vx || (corners[i].vx == lo[2].vx && corners[i].vz > lo[2].vz))
        {
            idx = i;
            lo[2] = corners[i];
        }
    }

    if (idx >= 4)
    {
        idx -= 4;
    }

    hi[2] = lo[2];
    lo[2].vy = (corners[idx].vy < corners[idx + 4].vy) ? corners[idx].vy : corners[idx + 4].vy;
    hi[2].vy = (corners[idx + 4].vy < corners[idx].vy) ? corners[idx].vy : corners[idx + 4].vy;

    // min z
    idx = 0;
    lo[3] = corners[0];
    for (i = 0; i < 8; i++)
    {
        if (corners[i].vz < lo[3].vz || (corners[i].vz == lo[3].vz && corners[i].vx > lo[3].vx))
        {
            idx = i;
            lo[3] = corners[i];
        }
    }

    if (idx >= 4)
    {
        idx -= 4;
    }

    hi[3] = lo[3];
    lo[3].vy = (corners[idx].vy < corners[idx + 4].vy) ? corners[idx].vy : corners[idx + 4].vy;
    hi[3].vy = (corners[idx + 4].vy < corners[idx].vy) ? corners[idx].vy : corners[idx + 4].vy;

    seg[0].p1.x = lo[0].vx;
    seg[0].p1.z = lo[0].vz;
    seg[0].p1.y = lo[0].vy;
    seg[0].p1.h = hi[0].vy - lo[0].vy;
    seg[0].p2.x = lo[1].vx;
    seg[0].p2.z = lo[1].vz;
    seg[0].p2.y = lo[1].vy;
    seg[0].p2.h = hi[1].vy - lo[1].vy;
    seg[1].p1.x = lo[1].vx;
    seg[1].p1.z = lo[1].vz;
    seg[1].p1.y = lo[1].vy;
    seg[1].p1.h = hi[1].vy - lo[1].vy;
    seg[1].p2.x = lo[2].vx;
    seg[1].p2.z = lo[2].vz;
    seg[1].p2.y = lo[2].vy;
    seg[1].p2.h = hi[2].vy - lo[2].vy;
    seg[2].p1.x = lo[3].vx;
    seg[2].p1.z = lo[3].vz;
    seg[2].p1.y = lo[3].vy;
    seg[2].p1.h = hi[3].vy - lo[3].vy;
    seg[2].p2.x = lo[2].vx;
    seg[2].p2.z = lo[2].vz;
    seg[2].p2.y = lo[2].vy;
    seg[2].p2.h = hi[2].vy - lo[2].vy;
    seg[3].p1.x = lo[0].vx;
    seg[3].p1.z = lo[0].vz;
    seg[3].p1.y = lo[0].vy;
    seg[3].p1.h = hi[0].vy - lo[0].vy;
    seg[3].p2.x = lo[3].vx;
    seg[3].p2.z = lo[3].vz;
    seg[3].p2.y = lo[3].vy;
    seg[3].p2.h = hi[3].vy - lo[3].vy;

    flr[0].p1.x = lo[0].vx;
    flr[0].p1.z = lo[0].vz;
    flr[0].p1.y = lo[0].vy;
    flr[0].p2.x = lo[3].vx;
    flr[0].p2.z = lo[3].vz;
    flr[0].p2.y = lo[3].vy;
    flr[0].p3.x = lo[2].vx;
    flr[0].p3.z = lo[2].vz;
    flr[0].p3.y = lo[2].vy;
    flr[0].p4.x = lo[1].vx;
    flr[0].p4.z = lo[1].vz;
    flr[0].p4.y = lo[1].vy;
    flr[0].p4.h = 0;

    flr[0].b1 = flr[0].p1;
    flr[0].b1.h = 0;
    flr[0].b1.x = MIN(flr[0].b1.x, flr[0].p2.x);
    flr[0].b1.x = MIN(flr[0].b1.x, flr[0].p3.x);
    flr[0].b1.x = MIN(flr[0].b1.x, flr[0].p4.x);
    flr[0].b1.z = MIN(flr[0].b1.z, flr[0].p2.z);
    flr[0].b1.z = MIN(flr[0].b1.z, flr[0].p3.z);
    flr[0].b1.z = MIN(flr[0].b1.z, flr[0].p4.z);
    flr[0].b1.y = MIN(flr[0].b1.y, flr[0].p2.y);
    flr[0].b1.y = MIN(flr[0].b1.y, flr[0].p3.y);
    flr[0].b1.y = MIN(flr[0].b1.y, flr[0].p4.y);

    flr[0].b2 = flr[0].p1;
    flr[0].b2.h = 0;
    flr[0].b2.x = MAX(flr[0].b2.x, flr[0].p2.x);
    flr[0].b2.x = MAX(flr[0].b2.x, flr[0].p3.x);
    flr[0].b2.x = MAX(flr[0].b2.x, flr[0].p4.x);
    flr[0].b2.z = MAX(flr[0].b2.z, flr[0].p2.z);
    flr[0].b2.z = MAX(flr[0].b2.z, flr[0].p3.z);
    flr[0].b2.z = MAX(flr[0].b2.z, flr[0].p4.z);
    flr[0].b2.y = MAX(flr[0].b2.y, flr[0].p2.y);
    flr[0].b2.y = MAX(flr[0].b2.y, flr[0].p3.y);
    flr[0].b2.y = MAX(flr[0].b2.y, flr[0].p4.y);

    normal.vx = ((flr[0].p2.y - flr[0].p1.y) * (flr[0].p3.z - flr[0].p2.z) - (flr[0].p2.z - flr[0].p1.z) * (flr[0].p3.y - flr[0].p2.y)) >> 16;
    normal.vy = ((flr[0].p2.z - flr[0].p1.z) * (flr[0].p3.x - flr[0].p2.x) - (flr[0].p2.x - flr[0].p1.x) * (flr[0].p3.z - flr[0].p2.z)) >> 16;
    normal.vz = ((flr[0].p2.x - flr[0].p1.x) * (flr[0].p3.y - flr[0].p2.y) - (flr[0].p2.y - flr[0].p1.y) * (flr[0].p3.x - flr[0].p2.x)) >> 16;

    len = SquareRoot0(normal.vx * normal.vx + normal.vy * normal.vy + normal.vz * normal.vz);
    if (len == 0)
    {
        len = 1;
    }

    flr[0].p1.h = normal.vx * 255 / len;
    flr[0].p2.h = normal.vz * 255 / len;
    flr[0].p3.h = normal.vy * 255 / len;

    flr[1].p1.x = hi[0].vx;
    flr[1].p1.z = hi[0].vz;
    flr[1].p1.y = hi[0].vy;
    flr[1].p2.x = hi[3].vx;
    flr[1].p2.z = hi[3].vz;
    flr[1].p2.y = hi[3].vy;
    flr[1].p3.x = hi[2].vx;
    flr[1].p3.z = hi[2].vz;
    flr[1].p3.y = hi[2].vy;
    flr[1].p4.x = hi[1].vx;
    flr[1].p4.z = hi[1].vz;
    flr[1].p4.y = hi[1].vy;
    flr[1].p4.h = 0;

    flr[1].b1 = flr[1].p1;
    flr[1].b1.h = 0;
    flr[1].b1.x = MIN(flr[1].b1.x, flr[1].p2.x);
    flr[1].b1.x = MIN(flr[1].b1.x, flr[1].p3.x);
    flr[1].b1.x = MIN(flr[1].b1.x, flr[1].p4.x);
    flr[1].b1.z = MIN(flr[1].b1.z, flr[1].p2.z);
    flr[1].b1.z = MIN(flr[1].b1.z, flr[1].p3.z);
    flr[1].b1.z = MIN(flr[1].b1.z, flr[1].p4.z);
    flr[1].b1.y = MIN(flr[1].b1.y, flr[1].p2.y);
    flr[1].b1.y = MIN(flr[1].b1.y, flr[1].p3.y);
    flr[1].b1.y = MIN(flr[1].b1.y, flr[1].p4.y);

    flr[1].b2 = flr[1].p1;
    flr[1].b2.h = 0;
    flr[1].b2.x = MAX(flr[1].b2.x, flr[1].p2.x);
    flr[1].b2.x = MAX(flr[1].b2.x, flr[1].p3.x);
    flr[1].b2.x = MAX(flr[1].b2.x, flr[1].p4.x);
    flr[1].b2.z = MAX(flr[1].b2.z, flr[1].p2.z);
    flr[1].b2.z = MAX(flr[1].b2.z, flr[1].p3.z);
    flr[1].b2.z = MAX(flr[1].b2.z, flr[1].p4.z);
    flr[1].b2.y = MAX(flr[1].b2.y, flr[1].p2.y);
    flr[1].b2.y = MAX(flr[1].b2.y, flr[1].p3.y);
    flr[1].b2.y = MAX(flr[1].b2.y, flr[1].p4.y);

    normal.vx = ((flr[1].p2.y - flr[1].p1.y) * (flr[1].p3.z - flr[1].p2.z) - (flr[1].p2.z - flr[1].p1.z) * (flr[1].p3.y - flr[1].p2.y)) >> 16;
    normal.vy = ((flr[1].p2.z - flr[1].p1.z) * (flr[1].p3.x - flr[1].p2.x) - (flr[1].p2.x - flr[1].p1.x) * (flr[1].p3.z - flr[1].p2.z)) >> 16;
    normal.vz = ((flr[1].p2.x - flr[1].p1.x) * (flr[1].p3.y - flr[1].p2.y) - (flr[1].p2.y - flr[1].p1.y) * (flr[1].p3.x - flr[1].p2.x)) >> 16;

    len = SquareRoot0(normal.vx * normal.vx + normal.vy * normal.vy + normal.vz * normal.vz);
    if (len == 0)
    {
        len = 1;
    }

    flr[1].p1.h = normal.vx * 255 / len;
    flr[1].p2.h = normal.vz * 255 / len;
    flr[1].p3.h = normal.vy * 255 / len;
}

void s15c_dyncon_800D5090(Work *work, int i)
{
    HZD_HDL *hzd = GM_GetMap(work->map)->hzd;

    HZD_QueueDynamicSegment2(hzd, &work->slots[i][0], 0x80);
    HZD_QueueDynamicSegment2(hzd, &work->slots[i][1], 0x80);

    work->field_4020[i] = 1;
}

void s15c_dyncon_800D5114(Work *work, int i)
{
    HZD_HDL *hzd = GM_GetMap(work->map)->hzd;

    HZD_DequeueDynamicSegment(hzd, &work->slots[i][0]);
    HZD_DequeueDynamicSegment(hzd, &work->slots[i][1]);

    work->field_4020[i] = 0;
}

void s15c_dyncon_800D518C(Work *work, int i, int j)
{
    HZD_HDL *hzd = GM_GetMap(work->map)->hzd;

    HZD_QueueDynamicSegment2(hzd, &work->segs[i][j][0], 0x180);
    HZD_QueueDynamicSegment2(hzd, &work->segs[i][j][1], 0x180);
    HZD_QueueDynamicSegment2(hzd, &work->segs[i][j][2], 0x180);
    HZD_QueueDynamicSegment2(hzd, &work->segs[i][j][3], 0x180);

    HZD_QueueDynamicFloor(hzd, &work->floors[i][j][0]);
    HZD_QueueDynamicFloor(hzd, &work->floors[i][j][1]);
}

void s15c_dyncon_800D5270(Work *work, int i, int j)
{
    HZD_HDL *hzd = GM_GetMap(work->map)->hzd;

    HZD_QueueDynamicSegment2(hzd, &work->segs[i][j][0], 0x100);
    HZD_QueueDynamicSegment2(hzd, &work->segs[i][j][1], 0x100);
    HZD_QueueDynamicSegment2(hzd, &work->segs[i][j][2], 0x100);
    HZD_QueueDynamicSegment2(hzd, &work->segs[i][j][3], 0x100);

    HZD_QueueDynamicFloor(hzd, &work->floors[i][j][0]);
    HZD_QueueDynamicFloor(hzd, &work->floors[i][j][1]);
}

void s15c_dyncon_800D5354(Work *work, int i, int j)
{
    HZD_HDL *hzd = GM_GetMap(work->map)->hzd;

    HZD_DequeueDynamicSegment(hzd, &work->segs[i][j][0]);
    HZD_DequeueDynamicSegment(hzd, &work->segs[i][j][1]);
    HZD_DequeueDynamicSegment(hzd, &work->segs[i][j][2]);
    HZD_DequeueDynamicSegment(hzd, &work->segs[i][j][3]);

    HZD_DequeueDynamicFloor(hzd, &work->floors[i][j][0]);
    HZD_DequeueDynamicFloor(hzd, &work->floors[i][j][1]);
}

void s15c_dyncon_800D5428(Work *work, int i, int depth)
{
    SVECTOR a = DG_ZeroVector;
    SVECTOR b = DG_ZeroVector;
    int flag = 0;

    switch (i)
    {
    case 0:
        a.vx = -0xDAC;
        a.vz = -0x109A;
        break;
    case 1:
        flag = 1;
        a.vx = 0x1B58;
        a.vz = -0x5DC;
        break;
    case 2:
        flag = 1;
        a.vx = -0x1B58;
        a.vz = 0x1194;
        break;
    case 3:
        a.vx = 0xDAC;
        a.vz = 0x1D4C;
        break;
    }

    (void)b;

    work->slots[i][0].p1.y = 0;
    work->slots[i][0].p1.h = 0xDAC;
    work->slots[i][0].p2.y = 0;
    work->slots[i][0].p2.h = 0xDAC;
    work->slots[i][1].p1.y = 0;
    work->slots[i][1].p1.h = 0xDAC;
    work->slots[i][1].p2.y = 0;
    work->slots[i][1].p2.h = 0xDAC;

    if (flag == 0)
    {
        int div = depth * 1500 / 128;

        work->slots[i][0].p1.x = a.vx - 0x9C4;
        work->slots[i][0].p1.z = a.vz - div;
        work->slots[i][0].p2.x = a.vx + 0x9C4;
        work->slots[i][0].p2.z = a.vz - div;
        work->slots[i][1].p1.x = a.vx - 0x9C4;
        work->slots[i][1].p1.z = a.vz + div;
        work->slots[i][1].p2.x = a.vx + 0x9C4;
        work->slots[i][1].p2.z = a.vz + div;
    }
    else
    {
        int div = depth * 2000 / 128;

        work->slots[i][0].p1.x = a.vx - div;
        work->slots[i][0].p1.z = a.vz - 0x9C4;
        work->slots[i][0].p2.x = a.vx - div;
        work->slots[i][0].p2.z = a.vz + 0x9C4;
        work->slots[i][1].p1.x = a.vx + div;
        work->slots[i][1].p1.z = a.vz - 0x9C4;
        work->slots[i][1].p2.x = a.vx + div;
        work->slots[i][1].p2.z = a.vz + 0x9C4;
    }
}

void s15c_dyncon_800D567C(Work *work, int s1, int s2, int code)
{
    MATRIX    world;
    SVECTOR   pos;
    SVECTOR   rot;
    SVECTOR   a;
    SVECTOR   b;

    pos = work->containers[work->field_3594[s1][s2]].pos;
    rot = DG_ZeroVector;

    switch (code)
    {
    case 1:
        a = work->field_3C0C[0];
        b = work->field_3C0C[1];
        rot.vy = work->containers[work->field_3594[s1][s2]].rot.vy;
        break;
    case 2:
        a = work->field_3C0C[2];
        b = work->field_3C0C[3];
        rot.vy = work->containers[work->field_3594[s1][s2]].rot.vz + 2048;
        break;
    case 3:
        a = work->field_3C0C[2];
        b = work->field_3C0C[3];
        rot.vy = work->containers[work->field_3594[s1][s2]].rot.vz - 1024;
        break;
    }

    DG_SetPos2(&pos, &rot);
    ReadRotMatrix(&world);
    s15c_dyncon_800D3F24(&work->segs[s1][s2][0], &work->floors[s1][s2][0], &world, &a, &b);
}

void s15c_dyncon_800D5910(Work *work, int row, int col, int unused)
{
    row += col * 3;
    row <<= 2;

    if (work->field_3CBC[row] >= 6)
    {
        work->field_3CBC[row] = 5;
    }

    if (work->field_3CBC[row + 1] >= 6)
    {
        work->field_3CBC[row + 1] = 5;
    }

    if (work->field_3CBC[row + 2] >= 6)
    {
        work->field_3CBC[row + 2] = 5;
    }

    if (work->field_3CBC[row + 3] >= 6)
    {
        work->field_3CBC[row + 3] = 5;
    }
}

void s15c_dyncon_800D59C0(SVECTOR *vec, int code)
{
    switch (code)
    {
    case 0:
        {
            int x = vec->vx;
            int z = vec->vz;
            vec->vx = -x;
            vec->vz = -z;
        }
        break;
    case 1:
        {
            int x = vec->vx;
            vec->vx = -x;
        }
        break;
    case 3:
        {
            int z = vec->vz;
            vec->vz = -z;
        }
        break;
    }
}

void s15c_dyncon_800D5A3C(Work *work, int code, int i, int mode, int rz, int rx,
                          int ax, int ay, int az, int bx, int by, int bz)
{
    SVECTOR vec;

    if ((code & 1) == 0)
    {
        work->containers[i + 4].rot.vz += rz;
    }
    else
    {
        work->containers[i + 4].rot.vz -= rz;
    }

    work->containers[i + 4].rot.vx += rx;

    vec.vx = ax;
    vec.vy = ay;
    vec.vz = az;
    s15c_dyncon_800D59C0(&vec, code);

    if (mode == 5)
    {
        switch (code)
        {
        case 0:
            vec.vz = 0;
            break;

        case 1:
            vec.vx = 0;
            break;

        case 2:
            vec.vx = 0;
            break;

        case 3:
            vec.vz = 0;
            break;
        }
    }

    work->field_3F40[code] = vec;

    vec.vx = bx;
    vec.vy = by;
    vec.vz = bz;
    s15c_dyncon_800D59C0(&vec, code);

    work->containers[i + 4].pos.vx += vec.vx;
    work->containers[i + 4].pos.vy += vec.vy;
    work->containers[i + 4].pos.vz += vec.vz;
}

void s15c_dyncon_800D5C38(Work *work, int i, int j)
{
    OBJECT_NO_ROTS *obj;
    SVECTOR rot;

    obj = &work->field_2E44[i * 2].obj;
    rot = work->containers[j].rot;

    DG_SetPos2(&work->containers[j].pos, &rot);
    InitObject(obj, GV_StrCode("pan1"), CON_FLAG);
    obj->objs->objs[0].raise = -250;
    work->field_31E4[i * 2] = 1;

    GM_ActObject2((OBJECT *)obj);

    if ((i % 2) == 1)
    {
        rot.vy += 2048;
    }

    obj = &work->field_2E44[i * 2 + 1].obj;
    DG_SetPos2(&work->containers[j].pos, &rot);
    InitObject(obj, GV_StrCode("pan2"), CON_FLAG);
    obj->objs->objs[0].raise = -250;
    work->field_31E4[i * 2 + 1] = 1;

    GM_ActObject2((OBJECT *)obj);
}

void s15c_dyncon_800D5DC0(SVECTOR *vec, SVECTOR *target, int len)
{
    vec->vx = (vec->vx * (len - 1) + target->vx) / len;
    vec->vy = (vec->vy * (len - 1) + target->vy) / len;
    vec->vz = (vec->vz * (len - 1) + target->vz) / len;
}

void s15c_dyncon_800D5EA8(Work *work, int i,
                          short ax, short ay, short az,
                          short bx, short by, short bz)
{
    work->field_3F60[i].vx = ax;
    work->field_3F60[i].vy = ay;
    work->field_3F60[i].vz = az;
    work->field_3F40[i].vx = bx;
    work->field_3F40[i].vy = by;
    work->field_3F40[i].vz = bz;
}

void s15c_dyncon_800D5EDC(Work *work, int a1, int a2)
{
    if (a1 == 4)
    {
        return;
    }
    s15c_dyncon_800D5354(work, a1, 1);
    s15c_dyncon_800D567C(work, a1, 1, a2);
    if (work->stage == 3)
    {
        s15c_dyncon_800D518C(work, a1, 1);
    }
    else
    {
        s15c_dyncon_800D5270(work, a1, 1);
    }
}

void s15c_dyncon_800D5F68(Work *work, int index, int arg2, int rx, int ry, int rz, int px, int py, int pz, int sp3c)
{
    work->containers[index].rot.vx += rx;
    work->containers[index].rot.vy += ry;
    work->containers[index].rot.vz += rz;
    work->containers[index].pos.vx += px;
    work->containers[index].pos.vy += py;
    work->containers[index].pos.vz += pz;

    s15c_dyncon_800D5EDC(work, arg2, sp3c);
}

void s15c_dyncon_800D6004(Work *work, int i)
{
    work->field_3F10[i] = work->field_3F10[i] - 1;
    if (work->field_3F10[i] == 0)
    {
        work->field_3F10[i] = 32;
        work->field_3F20[i] = work->field_3F20[i] + 1;
    }
}

void s15c_dyncon_800D603C(Work *work, int i)
{
    work->field_3F10[i] = work->field_3F10[i] - 1;
    if (work->field_3F10[i] == 0)
    {
        work->field_3F20[i] = work->field_3F20[i] + 1;
    }
}

void s15c_dyncon_800D6070(Work *work, int row, int idx)
{
    work->containers[row].pos.vx += work->field_3F40[idx].vx * work->field_3F10[idx] / 128;
    work->containers[row].pos.vy += work->field_3F40[idx].vy * work->field_3F10[idx] / 128;
    work->containers[row].pos.vz += work->field_3F40[idx].vz * work->field_3F10[idx] / 128;
}

void s15c_dyncon_800D6128(Work *work, SVECTOR *pos, int range)
{
    int  i;
    int *out;

    out = s15c_dword_800E344C;
    for (i = 0; i < 4; i++)
    {
        if (work->field_3F20[i] > 0)
        {
            if (work->field_3F80[i][0] - range < pos->vx &&
                pos->vx < work->field_3F80[i][2] + range &&
                work->field_3F80[i][1] - range < pos->vz &&
                pos->vz < work->field_3F80[i][3] + range)
            {
                work->field_3F30[i] = 0;
            }
        }
        else if (work->field_3F10[i] != 0)
        {
            work->field_3F30[i] = 0;
        }
        out[i] = work->field_3F30[i];
    }
}

static void InitItem(Work *work)
{
    OBJECT_NO_ROTS *obj;
    SVECTOR *vec;
    int i, n;

    obj = &work->items[0].obj;
    vec = &work->items[0].field_34;
    work->items[0].field_2C = DG_ZeroVector;
    vec->vx = -250;
    vec->vy = 0x708;
    vec->vz = -250;
    GM_InitObjectNoRots(obj, KMD_BOX_04, ITEM_FLAG, 0);
    GM_ConfigObjectLight((OBJECT *)obj, work->items[0].light);
    work->items[0].obj.objs->objs[0].raise = 250;

    obj = &work->items[1].obj;
    vec = &work->items[1].field_34;
    work->items[1].field_2C = DG_ZeroVector;
    vec->vx = 250;
    vec->vy = 0x708;
    vec->vz = -250;
    GM_InitObjectNoRots(obj, KMD_BOX_01, ITEM_FLAG, 0);
    GM_ConfigObjectLight((OBJECT *)obj, work->items[1].light);
    work->items[1].obj.objs->objs[0].raise = 250;

    obj = &work->items[2].obj;
    vec = &work->items[2].field_34;
    work->items[2].field_2C = DG_ZeroVector;
    vec->vx = -250;
    vec->vy = 0x708;
    vec->vz = -250;
    GM_InitObjectNoRots(obj, KMD_BOX_01, ITEM_FLAG, 0);
    GM_ConfigObjectLight((OBJECT *)obj, work->items[2].light);
    work->items[2].obj.objs->objs[0].raise = 0;

    obj = &work->items[3].obj;
    vec = &work->items[3].field_34;
    work->items[3].field_2C = DG_ZeroVector;
    vec->vx = 250;
    vec->vy = 0x708;
    vec->vz = -250;
    GM_InitObjectNoRots(obj, KMD_BOX_05, ITEM_FLAG, 0);
    GM_ConfigObjectLight((OBJECT *)obj, work->items[3].light);
    work->items[3].obj.objs->objs[0].raise = 250;

    for (i = 0; i < 4; i++)
    {
        n = work->field_3F00[i] / 4 * 8 + work->field_3F00[i] % 4 + 4;
        work->items[i].pos = &work->containers[n].pos;
        work->items[i].rot = &work->containers[n].rot;
        work->items[i].field_7C = 0;
    }
}

static void PutItem(Work *work, SVECTOR *pos, SVECTOR *step, int type)
{
    ITEM_INFO item;

    switch (type)
    {
    case 0:
        item.message = "NIKITA MISSILE * 4";
        item.type = 3;
        item.id = WP_Nikita;
        item.num = 4;
        break;
    case 1:
        item.message = "C4 * 2";
        item.id = WP_C4;
        item.type = 0;
        item.num = 2;
        break;
    case 2:
        item.message = "C4 * 2";
        item.type = 0;
        item.id = WP_C4;
        item.num = 2;
        break;
    case 3:
        item.message = "RATION";
        item.type = 4;
        item.id = IT_Ration;
        item.num = 1;
        break;
    }

    item.time = -1;
    NewItemPut(pos, step, &item);
}

static void Act(Work *work)
{
    SVECTOR vec;
    SVECTOR pos;
    MATRIX  rot1;
    MATRIX  rot2;
    int i, n, index, row, col, count, hit, side, k, half, twice, vx;
    CON      *box, *upper, *crate, *box4, *box6;
    OBJECT_NO_ROTS *obj;
    ITEM     *item;

    GM_CurrentMap = work->map;

    if (work->stage == 1)
    {
        item = work->items;
        for (i = 0; i < 4; i++, item++)
        {
            switch (item->field_7C)
            {
            case 0:
                item->field_2C.vx = 0;
                item->field_2C.vz = 0;
                item->field_2C.vy -= 90;
                DG_SetPos2(item->pos, item->rot);
                DG_PutVector(&item->field_34, &vec, 1);
                DG_SetPos2(&vec, &item->field_2C);
                GM_ActObject2((OBJECT *)&item->obj);
                DG_GetLightMatrix2(&vec, item->light);
                break;

            case 1:
                item->field_2C.vx = 0;
                item->field_2C.vz = 0;
                item->field_2C.vy -= 90;
                DG_SetPos2(&DG_ZeroVector, item->rot);
                ReadRotMatrix(&rot1);
                DG_SetPos2(item->pos, item->rot);
                DG_PutVector(&item->field_34, &vec, 1);
                DG_SetPos2(&vec, &item->field_2C);
                ReadRotMatrix(&rot2);
                CompMatrix(&rot1, &rot2, &rot1);
                SetRotMatrix(&rot1);
                GM_ActObject2((OBJECT *)&item->obj);
                DG_GetLightMatrix2(&vec, item->light);
                break;

            case 2:
                DG_SetPos2(&DG_ZeroVector, item->rot);
                ReadRotMatrix(&rot1);
                DG_SetPos2(item->pos, item->rot);
                item->field_34.vy += 300;
                DG_PutVector(&item->field_34, &vec, 1);
                DG_InvisibleObjs(item->obj.objs);
                PutItem(work, &vec, &DG_ZeroVector, i);
                item->field_7C = 3;
                break;
            }
        }
    }

    if (s15c_dword_800E346C == 1)
    {
        GV_DestroyActor(&work->actor);
    }

    if (work->stage == 1)
    {
        for (k = 0; k < 4; k++)
        {
            work->field_3F30[k] = 1;
        }

        s15c_dyncon_800D6128(work, &s15c_dword_800E3474, 10000);
        s15c_dyncon_800D6128(work, &GM_PlayerPosition, 5000);
    }

    count = 0;
    for (row = 0; row < 3; row++)
    {
        for (col = 0; col < 3; col++)
        {
            hit = 0xFF;

            for (index = 0; index < 2; index++)
            {
                for (i = 0; i < 2; count++, i++)
                {
                    if ((count == 3 && work->field_3F30[0] == 0) ||
                        (count == 21 && work->field_3F30[1] == 0) ||
                        (count == 24 && work->field_3F30[2] == 0) ||
                        (count == 34 && work->field_3F30[3] == 0))
                    {
                        continue;
                    }

                    if (work->stage == 1 && (work->containers[count].target->damaged & TARGET_POWER))
                    {
                        work->containers[count].target->damaged &= ~TARGET_POWER;

                        GV_SubVec3(&work->containers[count].pos, &GM_PlayerPosition, &vec);
                        pos.vx = GM_PlayerPosition.vx + vec.vx / 8;
                        pos.vy = work->containers[count].pos.vy;
                        pos.vz = GM_PlayerPosition.vz + vec.vz / 8;

                        if (work->stage == 1)
                        {
                            GM_SeSet(&pos, 0xBD);
                        }

                        if (++work->field_3C2C[count] >= work->field_3DDC)
                        {
                            hit = index * 2 + i;
                            work->field_3C2C[count] = 0;
                            work->field_3CBC[count]++;
                        }
                    }

                    if (work->stage >= 2 && work->stage <= 3 && work->field_3CBC[count] < work->field_4060[count])
                    {
                        if (++work->field_3C2C[count] >= work->field_3DDC)
                        {
                            hit = index * 2 + i;
                            work->field_3C2C[count] = 0;
                            work->field_3CBC[count]++;
                        }
                    }
                }
            }

            if (hit != 0xFF)
            {
                // Both branches are identical and get merged by the compiler;
                // the test on i only exists to steer gcc's register allocation.
                if (i)
                {
                    s15c_dyncon_800D5910(work, col, row, hit);
                }
                else
                {
                    s15c_dyncon_800D5910(work, col, row, hit);
                }
            }
        }
    }

    for (n = 0; n < 36; n++)
    {
        if (work->field_3CBC[n] == work->field_3D4C[n])
        {
            continue;
        }

        index = n / 4 * 8 + n % 4;
        box = &work->containers[index];

        GV_SubVec3(&box->pos, &GM_PlayerPosition, &vec);
        pos.vx = GM_PlayerPosition.vx + vec.vx / 8;
        pos.vy = work->containers[index].pos.vy;
        pos.vz = GM_PlayerPosition.vz + vec.vz / 8;

        work->field_3D4C[n] = work->field_3CBC[n];

        if (work->stage == 1)
        {
            GM_SeSet(&pos, 0xB4);
        }

        side = 1 - work->field_3CBC[n] % 2;
        GM_FreeObject((OBJECT *)&box->obj[side]);
        work->field_2C04[index * 2 + side] = 0;

        side = work->field_3CBC[n] % 2;
        obj = &box->obj[side];
        work->field_2C04[index * 2 + side] = 1;

        if ((n == 21 || n == 34) && (work->field_3CBC[n] >= 4 && work->field_3CBC[n] <= 5))
        {
            work->containers[index].rot.vy += 0x800;
            DG_SetPos2(&box->pos, &box->rot);
            work->containers[index].rot.vy -= 0x800;
        }
        else
        {
            DG_SetPos2(&work->containers[index].pos, &work->containers[index].rot);
        }

        InitObject(obj, work->field_3DE0[work->field_3E70[n]][work->field_3CBC[n]], 0x47);
        GM_ActObject2((OBJECT *)obj);

        for (k = 0; k < 4; k++)
        {
            if (n != work->field_3F00[k])
            {
                continue;
            }

            if (work->field_3CBC[n] == 4)
            {
                work->field_3F10[k] = 32;
                s15c_dyncon_800D5A3C(work, k, index, work->field_3CBC[n], -80, 112, -48, -24, -48, -48, -212, -48);
                s15c_dyncon_800D5C38(work, k, index);

                upper = &work->containers[index + 4];
                GM_FreeObject((OBJECT *)&upper->obj[0]);
                obj = &upper->obj[1];
                work->field_2C04[(index + 4) * 2] = 0;
                DG_SetPos2(&upper->pos, &upper->rot);
                InitObject(obj, GV_StrCode("con_all"), 0x47);
                work->field_2C04[(index + 4) * 2 + 1] = 1;
            }

            if (work->field_3CBC[n] == 5)
            {
                work->field_3F10[k] = 32;
                s15c_dyncon_800D5A3C(work, k, index, work->field_3CBC[n], -112, 32, -80, -52, -80, -80, -240, -80);
                if (k == 2)
                {
                    vx = work->field_3F40[k].vx;
                    work->field_3F40[k].vx = -vx;
                }
            }
        }
    }

    for (k = 0; k < 4; k++)
    {
        if (work->field_3F10[k] == 0 || work->field_4160[k] != 0)
        {
            continue;
        }

        index = work->field_3F00[k] / 4 * 8 + work->field_3F00[k] % 4;

        GV_SubVec3(&work->containers[index].pos, &GM_PlayerPosition, &vec);
        pos.vx = GM_PlayerPosition.vx + vec.vx / 8;
        pos.vy = work->containers[index].pos.vy;
        pos.vz = GM_PlayerPosition.vz + vec.vz / 8;

        switch (work->field_3F20[k])
        {
        case 0:
            if (work->stage == 2)
            {
                switch (k)
                {
                case 0:
                    crate = &work->containers[7];
                    crate->pos.vx = -4000;
                    crate->pos.vy = 749;
                    crate->pos.vz = -3500;
                    crate->rot.vx = 1023;
                    crate->rot.vy = 1023;
                    crate->rot.vz = -511;
                    s15c_dyncon_800D5EDC(work, 0, 2);
                    s15c_dyncon_800D5354(work, 0, 0);
                    work->field_4040[k] = 1;
                    break;
                case 1:
                    crate = &work->containers[45];
                    crate->pos.vx = 8000;
                    crate->pos.vy = 749;
                    crate->pos.vz = -750;
                    crate->rot.vx = 1023;
                    crate->rot.vy = 2048;
                    crate->rot.vz = -511;
                    s15c_dyncon_800D5EDC(work, 1, 3);
                    s15c_dyncon_800D5354(work, 1, 0);
                    work->field_4040[k] = 1;
                    break;
                case 2:
                    crate = &work->containers[52];
                    crate->pos.vx = -7999;
                    crate->pos.vy = 749;
                    crate->pos.vz = 4999;
                    crate->rot.vx = 1023;
                    crate->rot.vy = 1024;
                    crate->rot.vz = -511;
                    s15c_dyncon_800D5EDC(work, 2, 2);
                    s15c_dyncon_800D5354(work, 2, 0);
                    work->field_4040[k] = 1;
                    break;
                case 3:
                    crate = &work->containers[70];
                    crate->pos.vx = 4000;
                    crate->pos.vy = 749;
                    crate->pos.vz = 8000;
                    crate->rot.vx = 1023;
                    crate->rot.vy = -1023;
                    crate->rot.vz = 511;
                    s15c_dyncon_800D5EDC(work, 3, 2);
                    s15c_dyncon_800D5354(work, 3, 0);
                    work->field_4040[k] = 1;
                    break;
                }
                work->field_4160[k] = 1;
            }
            else if (work->stage == 3)
            {
                switch (k)
                {
                case 0:
                    crate = &work->containers[7];
                    crate->pos.vx = -10000;
                    crate->pos.vy = -10000;
                    crate->pos.vz = -10000;
                    crate->rot.vx = 0;
                    crate->rot.vy = 0;
                    crate->rot.vz = 0;
                    s15c_dyncon_800D5EDC(work, 0, 2);
                    DG_InvisibleObjs((&work->containers[index + 4])->obj[0].objs);
                    s15c_dyncon_800D5354(work, 0, 0);
                    work->field_4040[k] = 1;
                    break;
                case 1:
                    crate = &work->containers[45];
                    crate->pos.vx = 10000;
                    crate->pos.vy = -10000;
                    crate->pos.vz = -10000;
                    crate->rot.vx = 0;
                    crate->rot.vy = 0;
                    crate->rot.vz = 0;
                    s15c_dyncon_800D5EDC(work, 1, 3);
                    DG_InvisibleObjs((&work->containers[index + 4])->obj[0].objs);
                    s15c_dyncon_800D5354(work, 1, 0);
                    work->field_4040[k] = 1;
                    break;
                case 2:
                    crate = &work->containers[52];
                    crate->pos.vx = -10000;
                    crate->pos.vy = -10000;
                    crate->pos.vz = 10000;
                    crate->rot.vx = 0;
                    crate->rot.vy = 0;
                    crate->rot.vz = 0;
                    s15c_dyncon_800D5EDC(work, 2, 2);
                    DG_InvisibleObjs((&work->containers[index + 4])->obj[0].objs);
                    s15c_dyncon_800D5354(work, 2, 0);
                    work->field_4040[k] = 1;
                    break;
                case 3:
                    crate = &work->containers[70];
                    crate->pos.vx = 10000;
                    crate->pos.vy = -10000;
                    crate->pos.vz = 10000;
                    crate->rot.vx = 0;
                    crate->rot.vy = 0;
                    crate->rot.vz = 0;
                    s15c_dyncon_800D5EDC(work, 3, 2);
                    DG_InvisibleObjs((&work->containers[index + 4])->obj[0].objs);
                    s15c_dyncon_800D5354(work, 3, 0);
                    work->field_4040[k] = 1;
                    break;
                }
                work->field_4160[k] = 1;
            }
            else
            {
                if (work->stage == 1)
                {
                    work->items[k].field_7C = 1;
                    if (work->stage == 1 && GV_RandU(2) == 0)
                    {
                        GM_SeSet(&pos, 0xB2);
                    }
                }

                s15c_dyncon_800D6070(work, index + 4, k);
                s15c_dyncon_800D603C(work, k);
            }
            break;

        case 1:
            if (work->stage == 1 && GV_RandU(2) == 0)
            {
                GM_SeSet(&pos, 0xB2);
            }

            if (work->field_3F10[k] == 32)
            {
                s15c_dyncon_800D5428(work, k, 0);
            }
            else
            {
                s15c_dyncon_800D5114(work, k);
                s15c_dyncon_800D5428(work, k, (32 - work->field_3F10[k]) * 4);
            }

            s15c_dyncon_800D5090(work, k);

            if (k == 0 || k == 1)
            {
                work->containers[index + 4].rot.vy += 16;
            }
            else
            {
                work->containers[index + 4].rot.vy -= 16;
            }

            s15c_dyncon_800D6070(work, index + 4, k);

        case 2:
            s15c_dyncon_800D6004(work, k);
            s15c_dyncon_800D5EDC(work, k, 1);
            break;

        case 3:
            n = 32 - work->field_3F10[k];

            if (work->stage == 1 && GV_RandU(2) == 0)
            {
                GM_SeSet(&pos, 0xB2);
            }

            half = n / 2;
            twice = n * 2;
            switch (k)
            {
            case 0:
                s15c_dyncon_800D5F68(work, index + 4, 0, n, n, -half, n, -half, -half, 2);
                break;
            case 1:
                s15c_dyncon_800D5F68(work, index + 4, 1, n, n, half, -half, -half, -twice, 3);
                break;
            case 2:
                s15c_dyncon_800D5F68(work, index + 4, 2, twice, -half, -half, n, -half, -twice, 3);
                break;
            case 3:
                s15c_dyncon_800D5F68(work, index + 4, 3, n, -n, half, -n, -half, half, 2);
                break;
            }

            s15c_dyncon_800D6070(work, index + 4, k);

            if (--work->field_3F10[k] == 0)
            {
                work->field_3F10[k] = 8;
                work->field_3F20[k]++;

                switch (k)
                {
                case 0:
                    s15c_dyncon_800D5EA8(work, 0, 0x380, 0x400, -0x200, -4000, 750, -3500);
                    break;
                case 1:
                    s15c_dyncon_800D5EA8(work, 1, 0x380, 0x800, -0x200, 8000, 750, -750);
                    break;
                case 2:
                    s15c_dyncon_800D5EA8(work, 2, 0x380, 0x400, -0x200, -8000, 750, 5000);
                    break;
                case 3:
                    s15c_dyncon_800D5EA8(work, 3, 0x380, -0x400, 0x200, 4000, 750, 8000);
                    break;
                }

                if (work->stage == 1)
                {
                    GM_SeSet(&work->containers[index + 4].pos, 0x29);
                }
            }
            break;

        case 4:
            if (work->stage == 1 && GV_RandU(2) == 0)
            {
                GM_SeSet(&pos, 0xB2);
            }

            box4 = &work->containers[index + 4];
            work->field_3F10[k]--;
            s15c_dyncon_800D5DC0(&box4->pos, &work->field_3F40[k], 2);
            s15c_dyncon_800D5DC0(&box4->rot, &work->field_3F60[k], 2);

            switch (k)
            {
            case 0:
                s15c_dyncon_800D5EDC(work, 0, 2);
                break;
            case 1:
                s15c_dyncon_800D5EDC(work, 1, 3);
                break;
            case 2:
                s15c_dyncon_800D5EDC(work, 2, 2);
                break;
            case 3:
                s15c_dyncon_800D5EDC(work, 3, 2);
                break;
            }

            if (work->field_3F10[k] == 0)
            {
                work->field_3F10[k] = 8;
                work->field_3F20[k]++;
                work->field_3F60[k].vx = 0x400;

                if (work->stage == 1)
                {
                    GM_SeSet(&pos, 0xB1);
                }

                GM_SetNoise(255, 32, &work->containers[index + 4].pos);
                NewPadVibration((u_char *)&s15c_dword_800C35CC, 1);
                NewPadVibration((u_char *)&s15c_dword_800C35D4, 2);
            }
            break;

        case 5:
            box6 = &work->containers[index + 4];
            work->field_3F10[k]--;
            s15c_dyncon_800D5DC0(&box6->pos, &work->field_3F40[k], 2);
            s15c_dyncon_800D5DC0(&box6->rot, &work->field_3F60[k], 2);

            if (work->field_3F10[k] == 0)
            {
                s15c_dyncon_800D5354(work, k, 0);
                work->field_4040[k] = 1;
                s15c_dyncon_800D5114(work, k);

                if (work->stage == 1)
                {
                    GM_SeSet(&pos, 0xB1);
                }

                GM_SetNoise(255, 32, &work->containers[index + 4].pos);
                work->field_3F10[k] = 32;
                work->field_3F20[k]++;

                if (work->stage == 1)
                {
                    work->items[k].field_7C = 2;
                }
            }
            break;
        }

        obj = &work->containers[index + 4].obj[1];
        DG_SetPos2(&work->containers[index + 4].pos, &work->containers[index + 4].rot);
        GM_ActObject2((OBJECT *)obj);
        s15c_dword_800E345C[k] = work->field_3F20[k];
    }
}

int s15c_dyncon_800D7AB4(Work *work)
{
    SVECTOR size;
    SVECTOR pos;
    TARGET *target;
    int     n;
    int     p;
    int     j;
    int     i;
    int     k;
    int     l;
    int     m;

    size.vx = 0x3F2;
    size.vy = 0x375;
    size.vz = 0x2F8;

    n = 0;
    p = 0;
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            for (k = 0; k < 2; k++)
            {
                for (l = 0; l < 2; l++)
                {
                    for (m = 0; m < 2; m++)
                    {
                        if (k == 0)
                        {
                            if (work->stage == 1)
                            {
                                target = GM_AllocTarget();
                                work->containers[p].target = target;
                                if (target != NULL)
                                {
                                    GM_SetTarget(target, TARGET_POWER | TARGET_SEEK, PLAYER_SIDE, &size);
                                }
                                pos = work->containers[n].pos;
                                pos.vy += 0x1B5;
                                GM_MoveTarget(target, &pos);
                            }
                            work->field_3C2C[p] = 0;
                            work->field_3CBC[p] = 0;
                            work->field_3D4C[p] = 0;
                            work->field_3E70[p] = (m == l) ? 2 : 3;
                            p++;
                        }
                        n++;
                    }
                }
            }
        }
    }

    work->field_3F00[0] = 3;
    work->field_3F00[1] = 0x15;
    work->field_3F00[2] = 0x18;
    work->field_3F00[3] = 0x22;

    for (m = 0; m < 4; m++)
    {
        work->field_3F10[m] = 0;
        work->field_3F20[m] = 0;
        work->field_3F30[m] = 1;
    }

    work->field_3E70[work->field_3F00[0]] = 0;
    work->field_3E70[work->field_3F00[1]] = 1;
    work->field_3E70[work->field_3F00[2]] = 0;
    work->field_3E70[work->field_3F00[3]] = 1;

    work->field_3E70[28] = 4;
    work->field_3E70[29] = 5;
    work->field_3E70[30] = 5;
    work->field_3E70[31] = 4;

    return 1;
}

int s15c_dyncon_800D7D44(Work *work)
{
    int i, j;

    work->field_3594[0][0] = 3;
    work->field_3594[0][1] = 7;
    work->field_3594[1][0] = 41;
    work->field_3594[1][1] = 45;
    work->field_3594[2][0] = 48;
    work->field_3594[2][1] = 52;
    work->field_3594[3][0] = 66;
    work->field_3594[3][1] = 70;
    work->field_3594[4][0] = 37;
    work->field_3594[4][1] = 39;

    GM_CurrentMap = work->map;

    for (i = 0; i < 5; i++)
    {
        for (j = 0; j < 2; j++)
        {
            if (i != 4)
            {
                s15c_dyncon_800D567C(work, i, j, 1);
                s15c_dyncon_800D518C(work, i, j);
            }
        }
    }

    return 1;
}

void s15c_dyncon_800D7E30( Work *work, int top, int index, int model )
{
    SVECTOR pos;
    OBJECT_NO_ROTS *obj;

    pos = work->containers[ index ].pos;
    pos.vy += 1749;

    obj = &work->tops[ top ].obj;

    DG_SetPos2( &pos, &work->containers[ index ].rot );
    InitObject( obj, model, CON_FLAG );
    obj->objs->objs[ 0 ].raise = -250;

    GM_ActObject2( (OBJECT *)obj );
}

void s15c_dyncon_800D7EF4( Work *work, int index, int model )
{
    CON *con;
    OBJECT_NO_ROTS *obj;

    con = &work->containers[ index ];
    obj = &con->obj[ 0 ];

    DG_SetPos2( &con->pos, &con->rot );
    InitObject( obj, model, CON_FLAG );
    work->field_2C04[ index * 2 ] = 1;

    GM_ActObject2( (OBJECT *)obj );
}

void s15c_dyncon_800D7F88(Work *work)
{
    int n;
    int p;
    int i;
    int j;
    int k;
    int l;
    int m;

    n = 0;
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            for (k = 0; k < 2; k++)
            {
                for (l = 0; l < 2; l++)
                {
                    for (m = 0; m < 2; m++)
                    {
                        int dx = m * 2000 - 8000;

                        work->containers[n].pos.vx = j * 7000 + dx;
                        work->containers[n].pos.vy = k * 1750;
                        work->containers[n].pos.vz = (i * 6000 - 5250) + l * 1500;
                        work->containers[n].rot.vx = 0;
                        work->containers[n].rot.vy = (1 - l) * 2048;
                        work->containers[n].rot.vz = 0;
                        n++;
                    }
                }
            }
        }
    }

    n = 0;
    p = 0;
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            if (j == 1 && i == 2)
            {
                s15c_dyncon_800D7EF4(work, n, GV_StrCode("con_uf0"));
                s15c_dyncon_800D7E30(work, p, n, GV_StrCode("con_ten"));
                p++;
                n++;
                s15c_dyncon_800D7EF4(work, n, GV_StrCode("con_ub0"));
                s15c_dyncon_800D7E30(work, p, n, GV_StrCode("con_ten"));
                p++;
                n++;
                s15c_dyncon_800D7EF4(work, n, GV_StrCode("con_ub0"));
                s15c_dyncon_800D7E30(work, p, n, GV_StrCode("con_ten"));
                p++;
                n++;
                s15c_dyncon_800D7EF4(work, n, GV_StrCode("con_uf0"));
                s15c_dyncon_800D7E30(work, p, n, GV_StrCode("con_ten"));
                p++;
                n += 5;
            }
            else
            {
                s15c_dyncon_800D7EF4(work, n, GV_StrCode("con_uf0"));
                n++;
                s15c_dyncon_800D7EF4(work, n, GV_StrCode("con_ub0"));
                n++;
                s15c_dyncon_800D7EF4(work, n, GV_StrCode("con_ub0"));
                n++;
                s15c_dyncon_800D7EF4(work, n, GV_StrCode("con_uf0"));
                n++;
                s15c_dyncon_800D7EF4(work, n, GV_StrCode("con_tf"));
                n++;
                s15c_dyncon_800D7EF4(work, n, GV_StrCode("con_tb"));
                n++;
                s15c_dyncon_800D7EF4(work, n, GV_StrCode("con_tb"));
                n++;
                s15c_dyncon_800D7EF4(work, n, GV_StrCode("con_tf"));
                n++;
            }
        }
    }
}

void s15c_dyncon_800D82FC(Work *work)
{
    int i;
    int j;

    for (i = 0; i < 72; i++)
    {
        if (work->field_2C04[i * 2] == 1)
        {
            GM_FreeObject((OBJECT *)&work->containers[i].obj[0]);
            work->field_2C04[i * 2] = 0;
        }

        if (work->field_2C04[i * 2 + 1] == 1)
        {
            GM_FreeObject((OBJECT *)&work->containers[i].obj[1]);
            work->field_2C04[i * 2 + 1] = 0;
        }
    }

    for (i = 0; i < 8; i++)
    {
        if (work->field_31E4[i] == 1)
        {
            GM_FreeObject((OBJECT *)&work->field_2E44[i].obj);
            work->field_31E4[i] = 0;
        }
    }

    for (i = 0; i < 4; i++)
    {
        GM_FreeObject((OBJECT *)&work->tops[i].obj);
    }

    if (work->stage != 0)
    {
        for (i = 0; i < 5; i++)
        {
            for (j = 0; j < 2; j++)
            {
                if (i != 4 && j == 0 && work->field_4040[i] == 0)
                {
                    s15c_dyncon_800D5354(work, i, j);
                }
            }
        }

        for (i = 0; i < 4; i++)
        {
            if (work->field_4020[i] == 1)
            {
                s15c_dyncon_800D5114(work, i);
            }
        }
    }

    if (work->stage == 1)
    {
        for (i = 0; i < 36; i++)
        {
            GM_FreeTarget(work->containers[i].target);
        }

        GM_FreeObject((OBJECT *)&work->items[0].obj);
        GM_FreeObject((OBJECT *)&work->items[1].obj);
        GM_FreeObject((OBJECT *)&work->items[2].obj);
        GM_FreeObject((OBJECT *)&work->items[3].obj);
    }
}

int s15c_dyncon_800D8510( Work *work )
{
    int i;

    for (i = 143; i >= 0; i--)
    {
        work->field_2C04[i] = 0;
    }

    for (i = 7; i >= 0; i--)
    {
        work->field_31E4[i] = 0;
    }

    for (i = 0; i < 4; i++)
    {
        work->field_4020[i] = 0;
        s15c_dword_800E345C[i] = 0;
        work->field_3F20[i] = 0;
    }

    work->field_3C0C[0].vx = -1000;
    work->field_3C0C[0].vy = 0;
    work->field_3C0C[0].vz = -750;
    work->field_3C0C[1].vx = 1000;
    work->field_3C0C[1].vy = 1750;
    work->field_3C0C[1].vz = 750;
    work->field_3C0C[2].vx = -1000;
    work->field_3C0C[2].vy = -750;
    work->field_3C0C[2].vz = 0;
    work->field_3C0C[3].vx = 1000;
    work->field_3C0C[3].vy = 750;
    work->field_3C0C[3].vz = 1750;

    work->field_3F80[0][0] = -5000;
    work->field_3F80[0][1] = -5500;
    work->field_3F80[0][2] = -2000;
    work->field_3F80[0][3] = -3000;
    work->field_3F80[1][0] = 5000;
    work->field_3F80[1][1] = -3000;
    work->field_3F80[1][2] = 9000;
    work->field_3F80[1][3] = 500;
    work->field_3F80[2][0] = -9000;
    work->field_3F80[2][1] = 3000;
    work->field_3F80[2][2] = -5000;
    work->field_3F80[2][3] = 6000;
    work->field_3F80[3][0] = 2000;
    work->field_3F80[3][1] = 6000;
    work->field_3F80[3][2] = 5000;
    work->field_3F80[3][3] = 9000;

    work->field_3DE0[0][0] = GV_StrCode("con_uf0");
    work->field_3DE0[0][1] = GV_StrCode("con_uf1");
    work->field_3DE0[0][2] = GV_StrCode("con_uf2");
    work->field_3DE0[0][3] = GV_StrCode("con_uf3");
    work->field_3DE0[0][4] = GV_StrCode("br5");
    work->field_3DE0[0][5] = GV_StrCode("br6");
    work->field_3DE0[1][0] = GV_StrCode("con_ub0");
    work->field_3DE0[1][1] = GV_StrCode("con_ub1");
    work->field_3DE0[1][2] = GV_StrCode("con_ub2");
    work->field_3DE0[1][3] = GV_StrCode("con_ub3");
    work->field_3DE0[1][4] = GV_StrCode("br7");
    work->field_3DE0[1][5] = GV_StrCode("br8");

    work->field_3DE0[2][0] = GV_StrCode("con_uf0");
    work->field_3DE0[2][1] = GV_StrCode("con_uf1");
    work->field_3DE0[2][2] = GV_StrCode("con_uf2");
    work->field_3DE0[2][3] = GV_StrCode("con_uf3");
    work->field_3DE0[2][4] = GV_StrCode("con_uf3");
    work->field_3DE0[2][5] = GV_StrCode("con_uf3");
    work->field_3DE0[3][0] = GV_StrCode("con_ub0");
    work->field_3DE0[3][1] = GV_StrCode("con_ub1");
    work->field_3DE0[3][2] = GV_StrCode("con_ub2");
    work->field_3DE0[3][3] = GV_StrCode("con_ub3");
    work->field_3DE0[3][4] = GV_StrCode("con_ub3");
    work->field_3DE0[3][5] = GV_StrCode("con_ub3");

    work->field_3DE0[4][0] = GV_StrCode("con_uf0");
    work->field_3DE0[4][1] = GV_StrCode("con_uf1");
    work->field_3DE0[4][2] = GV_StrCode("con_uf2");
    work->field_3DE0[4][3] = GV_StrCode("con_uf3");
    work->field_3DE0[4][4] = GV_StrCode("con_uf3");
    work->field_3DE0[4][5] = GV_StrCode("con_uf3");
    work->field_3DE0[5][0] = GV_StrCode("con_ub0");
    work->field_3DE0[5][1] = GV_StrCode("con_ub1");
    work->field_3DE0[5][2] = GV_StrCode("con_ub2");
    work->field_3DE0[5][3] = GV_StrCode("con_ub3");
    work->field_3DE0[5][4] = GV_StrCode("con_ub3");
    work->field_3DE0[5][5] = GV_StrCode("con_ub3");

    s15c_dyncon_800D7F88(work);

    if (work->stage == 0)
    {
        return 1;
    }

    if (s15c_dyncon_800D7D44(work) >= 0)
    {
        if (s15c_dyncon_800D7AB4(work) < 0)
        {
            return -1;
        }

        return 1;
    }

    return -1;
}

void s15c_dyncon_800D88C8(Work *work)
{
    GCL_ARGS args;
    long data[20];
    long *iter;
    int i;

    iter = data;
    for (i = 0; i < 20; i++)
    {
        *iter++ = ((work->field_3CBC[i * 2] & 0xff) << 8) | (work->field_3CBC[i * 2 + 1] & 0xff);
    }

    // BUG: these overflow data[] (and are read from the wrong place)
    *iter = ((s15c_dword_800E345C[i] & 0xff) << 8) | (s15c_dword_800E345C[i + 1] & 0xff);
    *iter = ((s15c_dword_800E345C[i + 2] & 0xff) << 8) | (s15c_dword_800E345C[i + 3] & 0xff);

    if (work->field_4054 >= 0)
    {
        args.argc = 8;
        args.argv = &data[0];
        GCL_ForceExecProc(work->field_4054, &args);
    }

    if (work->field_4058 >= 0)
    {
        args.argc = 8;
        args.argv = &data[8];
        GCL_ForceExecProc(work->field_4058, &args);
    }

    if (work->field_405C >= 0)
    {
        args.argc = 4;
        args.argv = &data[16];
        GCL_ForceExecProc(work->field_405C, &args);
    }
}

static void Die(Work *work)
{
    s15c_dyncon_800D82FC(work);

    if (work->stage == 1)
    {
        s15c_dyncon_800D88C8(work);
    }
}

static void GetShorts(char *opt, short *data, int count)
{
    int i;
    char *str;

    for (i = 0; i < count; i++)
    {
        str = GCL_NextStr();
        if (str == NULL) break;
        *data = GCL_StrToInt(str);
        data++;
    }
}

static int GetResources(Work *work, int where)
{
    u_short data[20];
    char *opt;
    int i;

    opt = GCL_GetOption('s');
    if (opt != NULL)
    {
        work->stage = GCL_StrToInt(opt);
    }
    else
    {
        work->stage = 1;
    }

    opt = GCL_GetOption('c');
    if (opt != NULL)
    {
        work->field_3DDC = GCL_StrToInt(opt);
        if (work->field_3DDC <= 0) work->field_3DDC = 1;
    }
    else
    {
        work->field_3DDC = 1;
    }

    work->map = where;
    GM_CurrentMap = where;

    if (s15c_dyncon_800D8510(work) < 0) return -1;

    if (work->stage == 1)
    {
        opt = GCL_GetOption('f');
        if (opt != NULL)
        {
            work->field_4054 = GCL_StrToInt(opt);
        }
        else
        {
            work->field_4054 = -1;
        }

        opt = GCL_GetOption('g');
        if (opt != NULL)
        {
            work->field_4058 = GCL_StrToInt(opt);
        }
        else
        {
            work->field_4058 = -1;
        }

        opt = GCL_GetOption('h');
        if (opt != NULL)
        {
            work->field_405C = GCL_StrToInt(opt);
        }
        else
        {
            work->field_405C = -1;
        }

        InitItem(work);
    }

    if (work->stage == 2 || work->stage == 3)
    {
        opt = GCL_GetOption('l');
        if (opt != NULL)
        {
            GetShorts(opt, &data[0], 8);
        }

        opt = GCL_GetOption('m');
        if (opt != NULL)
        {
            GetShorts(opt, &data[8], 8);
        }

        opt = GCL_GetOption('n');
        if (opt != NULL)
        {
            GetShorts(opt, &data[16], 4);
        }

        for (i = 0; i < 20; i++)
        {
            work->field_4060[i * 2 + 0] = data[i] >> 8;
            work->field_4060[i * 2 + 1] = data[i] & 255;
        }
    }

    work->field_4160[0] = 0;
    work->field_4160[1] = 0;
    work->field_4160[2] = 0;
    work->field_4160[3] = 0;

    work->field_4040[0] = 0;
    work->field_4040[1] = 0;
    work->field_4040[2] = 0;
    work->field_4040[3] = 0;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewDynamicContainer(int name, int where)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_USER, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(work, Act, Die, "dyncon.c");
        if (GetResources(work, where) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }
    return (void *)work;
}
