#include "game.h"

typedef struct _Work {
    GV_ACT   actor;
    CONTROL  control;
    OBJECT   body;
    MATRIX   light[2];
    int      field_1C0;
    int      field_1C4;
    int      field_1C8;
    u_short  field_1CC;
    u_short  field_1CE;

    char     pad_1D0[0x18];

    short    field_1E8;
    short    field_1EA;
    short    field_1EC;

    char     pad_1EE[0x2];

    short    field_1F0;

    char     pad_1F2[0x2];

    short    field_1F4;
    short    field_1F6;

    char     pad_1F8[0xA];

    u_short  field_202[7];

    /* FIXME: some sort of 8-byte struct */
    u_short  field_210[7][128];
    u_short *field_910;
    u_short  field_914;
    u_short  field_916;
    int      field_918;

    char     pad_91C[0x8];

    DG_PRIM *prim;

    char     pad_928[0x14];

    int      field_93C[7];
    int      field_958;

    char     pad_95C[0x1C];

    short    se_time;
    short    se_id;
} Work;

int s11d_hind_800C976C(short *p, int target, int step)
{
    int diff;

    diff = target - *p;

    if (diff < -step)
    {
        *p -= step;
    }
    else if (diff > step)
    {
        *p += step;
    }
    else
    {
        *p += diff;
    }

    return *p == target;
}

void s11d_hind_800C97B8(Work *work)
{
    OBJECT *body;
    int     rot;

    body = &work->body;

    rot = body->rots[1].vy;
    rot = (rot + work->field_1F4) & 4095;
    body->rots[1].vy = rot;

    rot = body->rots[2].vx;
    rot = (rot + work->field_1F6) & 4095;
    body->rots[2].vx = rot;
}

void s11d_hind_800C97F0(Work *work)
{
    if (work->se_time > 0 && --work->se_time == 0)
    {
        GM_SeSetMode(&work->control.mov, work->se_id, GM_SEMODE_BOMB);
    }
}

void s11d_hind_800C9838(Work *work)
{
    SVECTOR svec;

    (void)svec;

    if ((GV_Time & 3) == 0)
    {
        GM_SeSetMode(&work->control.mov, 182, GM_SEMODE_BOMB);
    }
}

void s11d_hind_800C9870(Work *work)
{
    int v1;

    v1 = (work->field_910[3] & 0x300) >> 8;
    if (v1 == 3)
    {
        GV_DestroyActor(work);
        return;
    }

    if (v1 == 1)
    {
        if (work->field_1C8 & 0x2)
        {
            work->field_1CC = 1;
            work->field_1CE = ((u_char *)work->field_910)[6] >> 5;
        }
        else
        {
            work->field_1CC = 0;
            work->field_1CE = 0xFFFF;
            work->field_1C4 = 0;
        }
    }
    else if (v1 == 2)
    {
        work->field_1CC = 0;
        work->field_1CE = 0xFFFF;
        work->field_1C4 = 0;
    }
}

void s11d_hind_800C9908(Work *work, int index)
{
    u_short *event;
    int shifted;

    index--;
    work->field_914 = index;

    event = work->field_210[index];
    work->field_916 = 1;
    work->field_910 = event;

    shifted = (event[3] & 0x1F) << 5;
    if (shifted != 0)
    {
        work->field_1F0 = shifted;
    }

    if (work->field_1C8 & 0x10)
    {
        work->field_1C8 |= 0x20;
        work->field_958 = 0;
        work->field_1EA = 0;
        work->field_1E8 = 0;
        work->field_1EC = work->control.mov.vy;
    }

    work->field_1C8 &= ~0x80;
    if ((((u_char *)work->field_910)[6] >> 5) == 4)
    {
        work->field_1C8 |= 0x80;
    }
}

void s11d_hind_800C99A8(Work *work)
{
    int a1;

    a1 = (work->field_910[3] & 0x1C00) >> 10;
    if (a1 == 0) a1 = work->field_914 + 1;

    s11d_hind_800C9908(work, a1);
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_hind_800C99F4.s")
void s11d_hind_800C99F4(Work *work);

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_hind_800C9B94.s")
void s11d_hind_800C9B94(Work *work);

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_hind_800C9C7C.s")
void s11d_hind_800C9C7C(Work *work);

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_hind_800C9D60.s")
void s11d_hind_800C9D60(Work *work);

void s11d_hind_800CA424(Work *work)
{
    SVECTOR dis, pos;

    if ((work->field_1C8 >> 7) & 0x1)
    {
        pos = GM_PlayerPosition;
        pos.vx = 0;
        GV_SubVec3(&pos, &work->control.mov, &dis);
        work->control.turn.vy = GV_VecDir2(&dis);
    }
}

void s11d_hind_800CA49C(Work *work)
{
    if (work->control.mov.vz < -14000
        && work->control.mov.vx > -4000
        && work->control.mov.vx < 3000)
    {
        DG_InvisibleObjs(work->body.objs);
    }
    else
    {
        DG_VisibleObjs(work->body.objs);
    }
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_hind_800CA504.s")
void s11d_hind_800CA504(Work *work);

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_hind_800CA6D8.s")

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_hind_800CABA8.s")
void s11d_hind_800CABA8(Work *work, int count);

void s11d_hind_800CAD9C(Work *work)
{
    int shifted;

    s11d_hind_800C99F4(work);

    if (work->field_918 == 0) return;

    s11d_hind_800C9870(work);

    if (work->field_916 == work->field_202[work->field_914])
    {
        s11d_hind_800C99A8(work);
        return;
    }

    work->control.interp = 15;
    work->field_910 += 4;
    work->field_916++;

    shifted = (work->field_910[3] & 0x1F) << 5;
    if (shifted != 0)
    {
        work->field_1F0 = shifted;
    }

    work->field_1C8 &= ~0x80;

    if ((((u_char *)work->field_910)[6] >> 5) == 4)
    {
        work->field_1C8 |= 0x80;
    }
}

void s11d_hind_800CAE6C(Work *work)
{
    int count;

    s11d_hind_800CA49C(work);
    s11d_hind_800CA504(work);

    if (work->field_1C8 & 0x20)
    {
        s11d_hind_800C9D60(work);
    }
    else
    {
        s11d_hind_800CAD9C(work);
        s11d_hind_800C9C7C(work);
        s11d_hind_800C9B94(work);
    }

    s11d_hind_800CA424(work);
    DG_InvisiblePrim(work->prim);

    if (work->field_1CC == 1)
    {
        count = work->field_1C4;
        work->field_1C4 = count + 1;
        s11d_hind_800CABA8(work, count);
    }

    s11d_hind_800C97F0(work);
}

static void Act(Work *work)
{
    CONTROL *ctrl;
    OBJECT *body;

    ctrl = &work->control;
    body = &work->body;

    GM_ActControl(ctrl);
    work->control.mov.vy += work->control.step.vy;
    GM_ActObject2(body);
    DG_GetLightMatrix(&ctrl->mov, work->light);
    s11d_hind_800C97B8(work);
    s11d_hind_800C9838(work);
    s11d_hind_800CAE6C(work);
}

static void Die(Work *work)
{
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body);
    GM_FreePrim(work->prim);
}

int s11d_hind_800CAFEC( HZD_PAT *patrol, u_short *count, SVECTOR *data )
{
    int n_points;
    HZD_PTP *point;

    n_points = *count = patrol->n_points;
    point = patrol->points;
    while ( --n_points >= 0 )
    {
        data->vx = point->x;
        data->vy = point->y;
        data->vz = point->z;
        data->pad = point->command;
        point++;
        data++;
    }

    return 0;
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_hind_800CB054.s")
#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_hind_800CB178.s")

void s11d_hind_800CB310(Work *work)
{
    int i, *data;
    char *str;

    if (GCL_GetOption('h') == NULL) return;

    i = 0;
    data = work->field_93C;
    while ((str = GCL_NextStr()) != NULL)
    {
        if (i == 7) break;
        *data = GCL_StrToInt(str);
        data++;
        i++;
    }

    work->field_1C8 |= 0x10;
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_hind_800CB3A0.s")
int s11d_hind_800CB3A0(Work *work, int name, int where); // GetResources

void *NewHind(int name, int where)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_USER, sizeof(Work));
    if (work == NULL) return NULL;

    GV_SetNamedActor(work, Act, Die, "hind.c");

    if (s11d_hind_800CB3A0(work, name, where) < 0)
    {
        GV_DestroyActor(work);
        return NULL;
    }

    return (void *)work;
}
