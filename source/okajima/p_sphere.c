#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

#define BODY_DATA   GV_StrCode("nja_ball")
#define BODY_FLAG   (DG_FLAG_TEXT|DG_FLAG_TRANS|DG_FLAG_SHADE|DG_FLAG_GBOUND\
                    |DG_FLAG_ONEPIECE|DG_FLAG_AMBIENT)

typedef struct _Work {
    GV_ACT  actor;
    OBJECT  body[2];
    MATRIX  light[2][2];
    MATRIX *world[2];
    SVECTOR pos[2];
    SVECTOR rot[2];
    int     size[2];
    int     size_end[2];
    int     ang[2];
    int     time[2];
    int     unused1[2];
    int     unused2;
    int     unused3;
    int    *state;
    SVECTOR particle_rot[2];
    SVECTOR particle_pos[2];
} Work;

/*---------------------------------------------------------------------------*/

extern void *NewPlasmaL(SVECTOR *start, SVECTOR *end, int time);

int psphere_alive = 0;

/*---------------------------------------------------------------------------*/

static void ScaleObj(Work *work, OBJECT *object, int size)
{
    VECTOR v;

    v.vx = size;
    v.vy = size;
    v.vz = size;
    ScaleMatrix(&object->objs->world, &v);
}

static void Act(Work *work)
{
    SVECTOR sv;
    OBJECT *object;
    SVECTOR *pos, *rot;
    int *size;
    int *size_end;
    int i, j, value, x, y, z, r, g, b;

    object = work->body;
    pos = work->pos;
    rot = work->rot;
    size = work->size;
    size_end = work->size_end;

    GM_SetCurrentMap( GM_PlayerMap );

    if (*work->state != -1)
    {
        switch (*work->state)
        {
        case 1:
            *work->state = 0;
            work->size[0] = 2048;
            work->size_end[0] = 4096;
            work->size[1] = 2048;
            work->size_end[1] = 2048;
            break;
        case 2:
            *work->state = 0;
            work->size[0] = 4096;
            work->size_end[0] = 2048;
            work->size[1] = 2048;
            work->size_end[1] = 2048;
            break;
        case 0:
            break;
        case 3:
            *work->state = -1;
            work->size_end[0] = 0;
            work->size_end[1] = 0;
            break;
        }
    }

    for (i = 0; i < 2; i++, object++, pos++, rot++, size++, size_end++)
    {
        work->ang[i]++;
        work->time[i]++;
        pos->vx = work->world[i]->t[0];
        pos->vy = work->world[i]->t[1];
        pos->vz = work->world[i]->t[2];
        rot->vx += 32;
        rot->vy += 123;
        rot->vz += 295;

        if (*size > *size_end)
        {
            *size = *size * 31 / 32;
        }
        else
        {
            *size = *size_end;
        }

        value = *size;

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
                if (((GV_Time + j) % 2) == j)
                {
                    work->particle_rot[j].vx += (short)(128 + GV_RandU(128));
                    work->particle_rot[j].vy += (short)(128 + GV_RandU(128));
                    work->particle_rot[j].vz += (short)(128 + GV_RandU(128));

                    sv.vx = 0;
                    sv.vy = 0;
                    sv.vz = value * 1000 / 4096;

                    DG_SetPos2(pos, &work->particle_rot[j]);
                    DG_PutVector(&sv, &sv, 1);
                    NewPlasmaL(&work->particle_pos[j], &sv, 2);
                    work->particle_pos[j] = sv;
                }
            }
        }

        DG_SetPos2(pos, rot);
        GM_ActObject2(object);
        ScaleObj(work, object, value);

        if (value > 4096)
        {
            value = 4096;
        }

        r = value / 8;
        g = value / 8;
        b = value / 4;

        work->light[i][0].m[0][0] = x + rsin(work->ang[i] * 64) / 8;
        work->light[i][0].m[0][1] = y + rsin(work->ang[i] * 154) / 8;
        work->light[i][0].m[0][2] = z + rsin(work->ang[i] * 334) / 8;
        work->light[i][1].m[0][0] = r;
        work->light[i][1].m[1][0] = g;
        work->light[i][1].m[2][0] = b;
        work->light[i][0].m[1][0] = x + rsin(work->ang[i] * 164) / 2;
        work->light[i][0].m[1][1] = y + rsin(work->ang[i] * 254) / 2;
        work->light[i][0].m[1][2] = z + rsin(work->ang[i] * 384) / 2;
        work->light[i][1].m[0][1] = r;
        work->light[i][1].m[1][1] = g;
        work->light[i][1].m[2][1] = b;
        work->light[i][0].m[2][0] = x + rsin(work->ang[i] * 264);
        work->light[i][0].m[2][1] = y + rsin(work->ang[i] * 354);
        work->light[i][0].m[2][2] = z + rsin(work->ang[i] * 434);
        work->light[i][1].m[0][2] = r;
        work->light[i][1].m[1][2] = g;
        work->light[i][1].m[2][2] = b;
    }
}

static void Die(Work *work)
{
    int i;

    for (i = 0; i < 2; i++)
    {
        GM_FreeObject(&work->body[i]);
    }

    psphere_alive = 0;
}

static int GetResources(Work *work, DG_OBJS **root_objs, int *state)
{
    int i, j;
    OBJECT *body;
    SVECTOR *pos, *rot;
    int *size;
    DG_TEX *tex;

    body = work->body;
    pos = work->pos;
    rot = work->rot;
    size = work->size;

    work->state = state;
    work->world[0] = &(*root_objs)->objs[0].world;
    work->world[1] = &(*root_objs)->objs[4].world;
    work->unused2 = 0;
    work->unused3 = 8;

    for (i = 0; i < 2; i++, body++, pos++, rot++, size++)
    {
        work->light[i][0].t[0] = 0;
        work->light[i][0].t[1] = 0;
        work->light[i][0].t[2] = 0;

        GM_InitObject(body, BODY_DATA, BODY_FLAG, 0);
        GM_ConfigObjectJoint(body);
        GM_ConfigObjectLight(body, work->light[i]);

        pos->vx = work->world[i]->t[0];
        pos->vy = work->world[i]->t[1];
        pos->vz = work->world[i]->t[2];

        rot->vx = GV_RandU(4096);
        rot->vy = GV_RandU(4096);
        rot->vz = GV_RandU(4096);

        *size = 128;
        work->ang[i] = GV_RandU(4096);
        work->time[i] = 0;
        work->unused1[i] = 0;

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

    tex = DG_GetTexture(GV_StrCode("ballhlf"));
    if (tex == NULL) return -1;

    tex->tpage &= ~(3<<5);
    tex->tpage |= 1<<5;

    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewPlasmaSphere(DG_OBJS **root_objs, int *state)
{
    Work *work;

    if (psphere_alive == 1) return NULL;
    work = GV_NewActor(GV_ACTOR_PREV, sizeof(Work));
    if (work != NULL)
    {
        psphere_alive = 1;
        GV_SetNamedActor(work, Act, Die, "p_sphere.c");
        if (GetResources(work, root_objs, state) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }
    return (void *)work;
}
