#include "game.h"
#include "item.h"

/*---------------------------------------------------------------------------*/

typedef struct _Work {
    GV_ACT  actor;
    int     map;

    char    pad_24[0x3594 - 0x24];
    int     field_3594[5][2];/* 0x3594 */
    HZD_SEG segs[4][2][4];   /* 0x35BC - four HZD_SEG per [i][j] */
    char    pad_37BC[0x383C - 0x37BC];
    HZD_FLR floors[4][2][2]; /* 0x383C - two HZD_FLR per [i][j] */
    char    pad_3B3C[0x3C0C - 0x3B3C];
    SVECTOR field_3C0C[4];   /* 0x3C0C */
    char    pad_3C2C[0x3CBC - 0x3C2C];
    int     field_3CBC[36];
    char    pad_3D4C[0x3DDC - 0x3D4C];
    int     field_3DDC;
    char    pad_3DE0[0x3F00 - 0x3DE0];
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

typedef struct _DynStack {
    char  pad[0x70];
    short val_70;
    short val_72;
    short val_74;
    short pad2;
    short val_78;
    short val_7A;
    short val_7C;
    char  pad3[0x1E];
} DynStack;

/*---------------------------------------------------------------------------*/

extern DG_OBJS *Takabe_MakePreshade(int model, DG_LITS *lit);
extern int s15c_dword_800E345C[4];

int SECTION(".bss") s15c_dword_800E344C[4];

extern const char s15c_aNikitamissile_800E2D80[];
extern const char s15c_aC_800E2D94[];
extern const char s15c_aRation_800E2D9C[];

/*---------------------------------------------------------------------------*/

void s15c_dyncon_800D3EBC(OBJECT_NO_ROTS *obj, int model, int flag)
{
    GV_ZeroMemory(obj, sizeof(*obj));
    obj->flag = flag;
    obj->map_name = GM_CurrentMap;
    obj->objs = Takabe_MakePreshade(model, GM_GetMap(GM_CurrentMap)->lit);
}

#pragma INCLUDE_ASM("asm/overlays/s15c/s15c_dyncon_800D3F24.s")
extern void s15c_dyncon_800D3F24(HZD_SEG *segs, HZD_FLR *floors, MATRIX *mtx, SVECTOR *a, SVECTOR *b);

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
    MATRIX    mtx;
    SVECTOR   pos;
    SVECTOR   rot;
    SVECTOR   a;
    SVECTOR   b;
    DynStack *ds;

    ds  = (DynStack *)work + work->field_3594[s1][s2];
    pos = *(SVECTOR *)&ds->val_70;
    rot = DG_ZeroVector;

    switch (code)
    {
    case 1:
        a = work->field_3C0C[0];
        b = work->field_3C0C[1];
        ds = (DynStack *)work + work->field_3594[s1][s2];
        rot.vy = ds->val_7A;
        break;
    case 2:
        a = work->field_3C0C[2];
        b = work->field_3C0C[3];
        ds = (DynStack *)work + work->field_3594[s1][s2];
        rot.vy = ds->val_7C + 0x800;
        break;
    case 3:
        a = work->field_3C0C[2];
        b = work->field_3C0C[3];
        ds = (DynStack *)work + work->field_3594[s1][s2];
        rot.vy = ds->val_7C - 0x400;
        break;
    }

    DG_SetPos2(&pos, &rot);
    ReadRotMatrix(&mtx);
    s15c_dyncon_800D3F24(&work->segs[s1][s2][0], &work->floors[s1][s2][0],
                         &mtx, &a, &b);
}

#pragma INCLUDE_ASM("asm/overlays/s15c/s15c_dyncon_800D5910.s")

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

#pragma INCLUDE_ASM("asm/overlays/s15c/s15c_dyncon_800D5A3C.s")
#pragma INCLUDE_ASM("asm/overlays/s15c/s15c_dyncon_800D5C38.s")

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

void s15c_dyncon_800D5F68(Work *work, int index, int arg2, int a3_val,
                          int sp28, int sp2c, int sp30, int sp34,
                          int sp38, int sp3c)
{
    DynStack *item = (DynStack *)work + index;

    item->val_78 += (short)a3_val;
    item->val_7A += (short)sp28;

    item->val_7C += (short)sp2c;
    item->val_70 += (short)sp30;

    item->val_72 += (short)sp34;
    item->val_74 += (short)sp38;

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
    DynStack *item = (DynStack *)work + row;

    item->val_70 += (work->field_3F40[idx].vx * work->field_3F10[idx]) / 128;
    item->val_72 += (work->field_3F40[idx].vy * work->field_3F10[idx]) / 128;
    item->val_74 += (work->field_3F40[idx].vz * work->field_3F10[idx]) / 128;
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

#pragma INCLUDE_ASM("asm/overlays/s15c/s15c_dyncon_800D61E0.s")
void s15c_dyncon_800D61E0(Work *work);

void s15c_dyncon_800D6434(Work *work, SVECTOR *pos, SVECTOR *step, int type)
{
    ITEM_INFO item;

    switch (type)
    {
    case 0:
        item.message = s15c_aNikitamissile_800E2D80;
        item.type = 3;
        item.id = WP_Nikita;
        item.num = 4;
        break;
    case 1:
        item.message = s15c_aC_800E2D94;
        item.id = WP_C4;
        item.type = 0;
        item.num = 2;
        break;
    case 2:
        item.message = s15c_aC_800E2D94;
        item.type = 0;
        item.id = WP_C4;
        item.num = 2;
        break;
    case 3:
        item.message = s15c_aRation_800E2D9C;
        item.type = 4;
        item.id = IT_Ration;
        item.num = 1;
        break;
    }

    item.time = -1;
    NewItemPut(pos, step, &item);
}

#pragma INCLUDE_ASM("asm/overlays/s15c/s15c_dyncon_800D6528.s")
extern void s15c_dyncon_800D6528(void *work);

#pragma INCLUDE_ASM("asm/overlays/s15c/s15c_dyncon_800D7A84.s")
#pragma INCLUDE_ASM("asm/overlays/s15c/s15c_dyncon_800D7AB4.s")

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

#pragma INCLUDE_ASM("asm/overlays/s15c/s15c_dyncon_800D7E30.s")
#pragma INCLUDE_ASM("asm/overlays/s15c/s15c_dyncon_800D7EF4.s")
#pragma INCLUDE_ASM("asm/overlays/s15c/s15c_dyncon_800D7F88.s")

#pragma INCLUDE_ASM("asm/overlays/s15c/s15c_dyncon_800D82FC.s")
extern void s15c_dyncon_800D82FC(void *work);

#pragma INCLUDE_ASM("asm/overlays/s15c/s15c_dyncon_800D8510.s")
int s15c_dyncon_800D8510(Work *work);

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

void s15c_dyncon_800D89F8(Work *work)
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

        s15c_dyncon_800D61E0(work);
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

void *NewDynamicContainer(int name, int where)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_USER, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(work, s15c_dyncon_800D6528, s15c_dyncon_800D89F8, "dyncon.c");
        if (GetResources(work, where) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }
    return (void *)work;
}
