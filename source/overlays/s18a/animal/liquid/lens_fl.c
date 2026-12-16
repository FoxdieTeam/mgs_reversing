#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "mgstype.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"
#include "okajima/stngrnd.h"
#include "takabe/fadeio.h"
#include "strcode.h"

extern SVECTOR stru_800BDF90;

typedef struct _Work
{
    GV_ACT   actor;
    RECT     field_20[8];
    DG_PRIM *field_60_pPrims[8];
    int      field_80_array[8];
    SVECTOR  field_A0_vecs[8];
    SVECTOR  field_E0;
    int      alive_counter;
    int      field_EC;
    int      field_F0;
    int      map;
    int      field_F8;
} Work;

static void lens_fl_800D1CCC(POLY_FT4 *poly, DG_TEX *tex, int r, int g, int b)
{
    setPolyFT4(poly);
    setSemiTrans(poly, 1);
    setRGB0(poly, r, g, b);
    DG_SetPacketTexture4(poly, tex);
}

static void lens_fl_800D1D3C(Work *work, int idx, DVECTOR vec)
{
    work->field_A0_vecs[idx].vx = vec.vx - (vec.vx * work->field_80_array[idx]) / 16;
    work->field_A0_vecs[idx].vy = vec.vy - (vec.vy * work->field_80_array[idx]) / 16;
    work->field_A0_vecs[idx].vz = 320;
}

static void Act(Work *work)
{
    DVECTOR screenCoords;
    SVECTOR s1;
    SVECTOR s2;
    long    interp;
    long    flag;
    int     i;
    MATRIX *mtx;

    GM_SetCurrentMap(work->map);

    if (work->alive_counter == 15)
    {
        sub_800790E8();
        GM_GameStatus |= STATE_STUN;
    }

    if (work->alive_counter == 14)
    {
        GM_GameStatus &= ~STATE_STUN;
    }

    --work->alive_counter;

    mtx = &DG_Chanl(0)->eye_inv;
    SetRotMatrix(mtx);
    SetTransMatrix(mtx);
    RotTransPers(&work->field_E0, (u_long *)&screenCoords, &interp, &flag);

    for (i = 0; i < 8; i++)
    {
        lens_fl_800D1D3C(work, i, screenCoords);
    }

    if (work->alive_counter == work->field_F0 - 2)
    {
        GM_SeSet2(0, 63, 0xBA);
    }

    if (work->alive_counter == work->field_F0 / 2)
    {
        s1.vx = 0;
        s1.vy = 0;
        s1.vz = 0;
        s2.vx = 255;
        s2.vy = 255;
        s2.vz = 255;
        NewFadeInOut(FADEIO_MODE_TOWHITE, 10);
    }

    if (work->alive_counter <= 0)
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
        GM_FreePrim(work->field_60_pPrims[i]);
    }
}

static void Die(Work *work)
{
    FreePrims(work, 8);
}

static int GetResources(Work *work, MATRIX *world, int time)
{
    DVECTOR  xy;
    int      sp20[8][2];
    long     p;
    long     flag;
    int      i;
    int      val;
    DG_PRIM *prim;
    DG_TEX  *tex;

    work->field_F8 = 0;

    sp20[0][0] = 8;
    sp20[0][1] = 8;
    sp20[1][0] = 34;
    sp20[1][1] = 11;
    sp20[2][0] = 6;
    sp20[2][1] = 20;
    sp20[3][0] = 25;
    sp20[3][1] = 33;
    sp20[4][0] = 12;
    sp20[4][1] = 37;
    sp20[5][0] = 70;
    sp20[5][1] = 50;
    sp20[6][0] = 11;
    sp20[6][1] = -7;
    sp20[7][0] = 50;
    sp20[7][1] = -9;

    work->map = GM_CurrentMap;
    GM_SetCurrentMap(work->map);

    work->field_E0.vx = world->t[0];
    work->field_E0.vy = world->t[1];
    work->field_E0.vz = world->t[2];

    AN_Stn_G_Sonic(&work->field_E0);
    AN_Stn_G_Center(&work->field_E0);

    SetRotMatrix(&DG_Chanl(0)->eye_inv);
    SetTransMatrix(&DG_Chanl(0)->eye_inv);
    RotTransPers(&work->field_E0, (long *)&xy, &p, &flag);

    for (i = 0; i < 8; i++)
    {
        val = sp20[i][0];
        work->field_20[i].y = work->field_20[i].x = val / 2;
        work->field_20[i].h = work->field_20[i].w = val;
        work->field_80_array[i] = sp20[i][1];

        lens_fl_800D1D3C(work, i, xy);

        prim = GM_MakePrim(DG_PRIM_RECTANGLE | DG_PRIM_ON_CAMERA | DG_PRIM_POLY_FT4, 1, &work->field_A0_vecs[i], &work->field_20[i]);
        work->field_60_pPrims[i] = prim;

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

        lens_fl_800D1CCC(prim->packs[0], tex, 30, 30, 30);
        lens_fl_800D1CCC(prim->packs[1], tex, 25, 25, 25);
    }

    work->alive_counter = time;
    work->field_F0 = time;
    work->field_F8 = 1;
    return 0;
}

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

        stru_800BDF90 = work->field_E0;
        GM_SetNoise(255, 32, &work->field_E0);
    }
    return (void *)work;
}
