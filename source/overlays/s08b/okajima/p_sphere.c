#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

typedef struct _Work
{
    GV_ACT  actor;           /* 0x000 */
    OBJECT  objs[2];         /* 0x020, 0x104 */
    MATRIX  light[2][2];     /* 0x1E8 */
    MATRIX *joint[2];        /* 0x268 */
    SVECTOR pos[2];          /* 0x270 */
    SVECTOR rot[2];          /* 0x280 */
    int     scale[2];        /* 0x290 */
    int     target_scale[2]; /* 0x298 */
    int     phase[2];        /* 0x2A0 */
    int     timer[2];        /* 0x2A8 */
    int     field_2B0[2];    /* 0x2B0 */
    int     field_2B8;       /* 0x2B8 */
    int     field_2BC;       /* 0x2BC */
    int    *state;           /* 0x2C0 */
    SVECTOR particle_rot[2]; /* 0x2C4 */
    SVECTOR particle_pos[2]; /* 0x2D4 */
} Work;

void *NewPlasmaL(SVECTOR *start, SVECTOR *end, int time);

int s08b_dword_800C361C = 0x00000000;

const char s08b_aNjaball_800E40B8[] = "nja_ball";
const char s08b_aBallhlf_800E40C4[] = "ballhlf";

void s08b_p_sphere_800D8F20(void *unused, OBJECT *object, int scale)
{
    VECTOR v;

    (void)unused;
    v.vx = scale;
    v.vy = scale;
    v.vz = scale;
    ScaleMatrix(&object->objs->world, &v);
}

void s08b_p_sphere_800D8F50(Work *work)
{
    OBJECT  *object;
    SVECTOR *pos;
    SVECTOR *rot;
    int     *scale;
    int     *target_scale;
    int      i;
    int      j;
    int      value;
    int      low;
    int      high;
    int      x, y, z;
    SVECTOR  vec;

    object = work->objs;
    pos = work->pos;
    rot = work->rot;
    scale = work->scale;
    target_scale = work->target_scale;
    GM_CurrentMap = GM_PlayerMap;

    if (*work->state != -1)
    {
        switch (*work->state)
        {
        case 1:
            *work->state = 0;
            work->scale[0] = 2048;
            work->target_scale[0] = 4096;
            work->scale[1] = 2048;
            work->target_scale[1] = 2048;
            break;
        case 2:
            *work->state = 0;
            work->scale[0] = 4096;
            work->target_scale[0] = 2048;
            work->scale[1] = 2048;
            work->target_scale[1] = 2048;
            break;
        case 0:
            break;
        case 3:
            *work->state = -1;
            work->target_scale[0] = 0;
            work->target_scale[1] = 0;
            break;
        }
    }

    for (i = 0; i < 2; i++, object++, pos++, rot++, scale++, target_scale++)
    {
        work->phase[i]++;
        work->timer[i]++;
        pos->vx = work->joint[i]->t[0];
        pos->vy = work->joint[i]->t[1];
        pos->vz = work->joint[i]->t[2];
        rot->vx += 32;
        rot->vy += 123;
        rot->vz += 295;
        if (*scale > *target_scale)
        {
            *scale = *scale * 31 / 32;
        }
        else
        {
            *scale = *target_scale;
        }

        value = *scale;
        if (*work->state == -1 && value < 500)
        {
            GV_DestroyActor(work);
            return;
        }

        x = DG_Chanl(0)->eye.m[0][2];
        y = DG_Chanl(0)->eye.m[1][2];
        z = DG_Chanl(0)->eye.m[2][2];
        if (i == 0)
        {
            for (j = 0; j < 2; j++)
            {
                if ((GV_Time + j) % 2 == j)
                {
                    work->particle_rot[j].vx += (short)(GV_RandU(128) + 128);
                    work->particle_rot[j].vy += (short)(GV_RandU(128) + 128);
                    work->particle_rot[j].vz += (short)(GV_RandU(128) + 128);
                    vec.vx = 0;
                    vec.vy = 0;
                    vec.vz = value * 1000 / 4096;
                    DG_SetPos2(pos, &work->particle_rot[j]);
                    DG_PutVector(&vec, &vec, 1);
                    NewPlasmaL(&work->particle_pos[j], &vec, 2);
                    work->particle_pos[j] = vec;
                }
            }
        }
        DG_SetPos2(pos, rot);
        GM_ActObject2(object);
        s08b_p_sphere_800D8F20(work, object, value);
        if (value > 4096)
        {
            value = 4096;
        }
        low = value / 8;
        high = value / 4;
        work->light[i][0].m[0][0] = x + rsin(work->phase[i] * 64) / 8;
        work->light[i][0].m[0][1] = y + rsin(work->phase[i] * 154) / 8;
        work->light[i][0].m[0][2] = z + rsin(work->phase[i] * 334) / 8;
        work->light[i][1].m[0][0] = low;
        work->light[i][1].m[1][0] = low;
        work->light[i][1].m[2][0] = high;
        work->light[i][0].m[1][0] = x + rsin(work->phase[i] * 164) / 2;
        work->light[i][0].m[1][1] = y + rsin(work->phase[i] * 254) / 2;
        work->light[i][0].m[1][2] = z + rsin(work->phase[i] * 384) / 2;
        work->light[i][1].m[0][1] = low;
        work->light[i][1].m[1][1] = low;
        work->light[i][1].m[2][1] = high;
        work->light[i][0].m[2][0] = x + rsin(work->phase[i] * 264);
        work->light[i][0].m[2][1] = y + rsin(work->phase[i] * 354);
        work->light[i][0].m[2][2] = z + rsin(work->phase[i] * 434);
        work->light[i][1].m[0][2] = low;
        work->light[i][1].m[1][2] = low;
        work->light[i][1].m[2][2] = high;
    }
}

void s08b_p_sphere_800D9574(Work *work)
{
    int i;

    for (i = 0; i < 2; i++)
    {
        GM_FreeObject(&work->objs[i]);
    }
    s08b_dword_800C361C = 0;
}
int s08b_p_sphere_800D95CC(Work *work, DG_OBJS **parent, int *state)
{
    int      i;
    int      j;
    OBJECT  *object;
    DG_TEX  *tex;
    SVECTOR *pos;
    SVECTOR *rot;
    int     *scale;

    object = work->objs;
    pos = work->pos;
    rot = work->rot;
    scale = work->scale;
    work->state = state;
    work->joint[0] = &(*parent)->objs[0].world;
    work->joint[1] = &(*parent)->objs[4].world;
    work->field_2B8 = 0;
    work->field_2BC = 8;
    for (i = 0; i < 2; i++, object++, pos++, rot++, scale++)
    {
        work->light[i][0].t[0] = 0;
        work->light[i][0].t[1] = 0;
        work->light[i][0].t[2] = 0;
        GM_InitObject(object, GV_StrCode(s08b_aNjaball_800E40B8), 0x16D, 0);
        GM_ConfigObjectJoint(object);
        GM_ConfigObjectLight(object, work->light[i]);
        pos->vx = work->joint[i]->t[0];
        pos->vy = work->joint[i]->t[1];
        pos->vz = work->joint[i]->t[2];
        rot->vx = GV_RandU(4096);
        rot->vy = GV_RandU(4096);
        rot->vz = GV_RandU(4096);
        *scale = 128;
        work->phase[i] = GV_RandU(4096);
        work->timer[i] = 0;
        work->field_2B0[i] = 0;
        if (i == 0)
        {
            for (j = 0; j < 2; j++)
            {
                work->particle_rot[j].vx = GV_RandU(4096);
                work->particle_rot[j].vy = GV_RandU(4096);
                work->particle_rot[j].vz = GV_RandU(4096);
                work->particle_pos[j] = *pos;
            }
        }
    }
    tex = DG_GetTexture(GV_StrCode(s08b_aBallhlf_800E40C4));
    if (tex == NULL)
    {
        return -1;
    }
    tex->tpage = (tex->tpage & ~0x60) | 0x20;
    return 0;
}


const char s08b_aPspherec_800E40CC[] = "p_sphere.c";

extern void s08b_p_sphere_800D8F50(Work *work);
extern int  s08b_p_sphere_800D95CC(Work *work, DG_OBJS **parent, int *state);

void *s08b_p_sphere_800D9834(DG_OBJS **parent, int *state)
{
    Work *work;

    if (s08b_dword_800C361C == 1)
    {
        return NULL;
    }

    work = GV_NewActor(4, sizeof(Work));
    if (work != NULL)
    {
        s08b_dword_800C361C = 1;
        GV_SetNamedActor(work, s08b_p_sphere_800D8F50, s08b_p_sphere_800D9574,
                         s08b_aPspherec_800E40CC);

        if (s08b_p_sphere_800D95CC(work, parent, state) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }

    return work;
}
