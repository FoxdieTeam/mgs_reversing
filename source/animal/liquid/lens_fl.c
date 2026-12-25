#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "okajima/stngrnd.h"    // for AN_Stn_G_Sonic, AN_Stn_G_Center
#include "takabe/fadeio.h"      // for NewFadeInOut

/*---------------------------------------------------------------------------*/

#define N_FLARES 8

typedef struct _Work
{
    GV_ACT   actor;
    RECT     rects[N_FLARES];
    DG_PRIM *prims[N_FLARES];
    int      scales[N_FLARES];
    SVECTOR  verts[N_FLARES];
    SVECTOR  pos;
    int      timer;
    int      unused;
    int      time;
    int      map;
    int      ready;
} Work;

/*---------------------------------------------------------------------------*/

extern SVECTOR stru_800BDF90;

/*---------------------------------------------------------------------------*/

static void InitPacket(POLY_FT4 *poly, DG_TEX *tex, int r, int g, int b)
{
    setPolyFT4(poly);
    setSemiTrans(poly, 1);
    setRGB0(poly, r, g, b);
    DG_SetPacketTexture4(poly, tex);
}

static void UpdateVertex(Work *work, int idx, DVECTOR vec)
{
    work->verts[idx].vx = vec.vx - (vec.vx * work->scales[idx]) / 16;
    work->verts[idx].vy = vec.vy - (vec.vy * work->scales[idx]) / 16;
    work->verts[idx].vz = 320;
}

static void Act(Work *work)
{
    DVECTOR screen;
    SVECTOR color1;
    SVECTOR color2;
    long    interp;
    long    flag;
    int     i;
    MATRIX *mtx;

    GM_SetCurrentMap(work->map);

    if (work->timer == 15)
    {
        sub_800790E8();
        GM_GameStatus |= STATE_STUN;
    }

    if (work->timer == 14)
    {
        GM_GameStatus &= ~STATE_STUN;
    }

    work->timer--;

    mtx = &DG_Chanl(0)->eye_inv;
    SetRotMatrix(mtx);
    SetTransMatrix(mtx);
    RotTransPers(&work->pos, (long *)&screen, &interp, &flag);

    for (i = 0; i < N_FLARES; i++)
    {
        UpdateVertex(work, i, screen);
    }

    if (work->timer == work->time - 2)
    {
        GM_SeSet2(0, 63, 186);
    }

    if (work->timer == work->time / 2)
    {
        color1.vx = 0;
        color1.vy = 0;
        color1.vz = 0;
        color2.vx = 255;
        color2.vy = 255;
        color2.vz = 255;
        NewFadeInOut(2, 10);
    }

    if (work->timer <= 0)
    {
        sub_8007913C();
        GV_DestroyActor(&work->actor);
    }
}

static void FreePrims(Work *work, int count)
{
    int i;

    for (i = 0; i < count; i++)
    {
        GM_FreePrim(work->prims[i]);
    }
}

static void Die(Work *work)
{
    FreePrims(work, N_FLARES);
}

static int GetResources(Work *work, MATRIX *world, int time)
{
    DVECTOR  xy;
    int      params[N_FLARES][2];
    long     p;
    long     flag;
    int      i;
    int      val;
    DG_PRIM *prim;
    DG_TEX  *tex;

    work->ready = 0;

    params[0][0] = 8;
    params[0][1] = 8;
    params[1][0] = 34;
    params[1][1] = 11;
    params[2][0] = 6;
    params[2][1] = 20;
    params[3][0] = 25;
    params[3][1] = 33;
    params[4][0] = 12;
    params[4][1] = 37;
    params[5][0] = 70;
    params[5][1] = 50;
    params[6][0] = 11;
    params[6][1] = -7;
    params[7][0] = 50;
    params[7][1] = -9;

    work->map = GM_CurrentMap;
    GM_SetCurrentMap(work->map);

    work->pos.vx = world->t[0];
    work->pos.vy = world->t[1];
    work->pos.vz = world->t[2];

    AN_Stn_G_Sonic(&work->pos);
    AN_Stn_G_Center(&work->pos);

    SetRotMatrix(&DG_Chanl(0)->eye_inv);
    SetTransMatrix(&DG_Chanl(0)->eye_inv);
    RotTransPers(&work->pos, (long *)&xy, &p, &flag);

    for (i = 0; i < N_FLARES; i++)
    {
        val = params[i][0];
        work->rects[i].y = work->rects[i].x = val / 2;
        work->rects[i].h = work->rects[i].w = val;
        work->scales[i] = params[i][1];

        UpdateVertex(work, i, xy);

        prim = GM_MakePrim(DG_PRIM_RECTANGLE | DG_PRIM_ON_CAMERA | DG_PRIM_POLY_FT4, 1, &work->verts[i], &work->rects[i]);
        work->prims[i] = prim;

        if (prim == NULL)
        {
            if (i != 0)
            {
                FreePrims(work, i - 1);
            }

            return -1;
        }

        prim->root = NULL;
        prim->raise = 320;

        tex = DG_GetTexture(GV_StrCode("refrection6"));

        if (tex == NULL)
        {
            if (i != 0)
            {
                FreePrims(work, i - 1);
            }

            return -1;
        }

        InitPacket(prim->packs[0], tex, 30, 30, 30);
        InitPacket(prim->packs[1], tex, 25, 25, 25);
    }

    work->timer = time;
    work->time = time;
    work->ready = 1;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewLensFlare(MATRIX *world, int time)
{
    Work *work;

    if (GM_GameStatus & STATE_STUN)
    {
        return NULL;
    }

    work = GV_NewActor(GV_ACTOR_USER, sizeof(Work));
    if (work)
    {
        GV_SetNamedActor(&work->actor, Act, Die, "lens_fl.c");

        if (GetResources(work, world, time) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }

        stru_800BDF90 = work->pos;
        GM_SetNoise(255, 32, &work->pos);
    }

    return (void *)work;
}
