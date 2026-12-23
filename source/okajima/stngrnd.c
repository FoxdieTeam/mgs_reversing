#include "stngrnd.h"
#include "stgfd_io.h"   // for NewStnFade

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "anime/animconv/anime.h"
#include "strcode.h"

static SVECTOR stru_800BDF90;

/*---------------------------------------------------------------------------*/

typedef struct _Work
{
    GV_ACT      actor;
    RECT        field_20[8];
    DG_PRIM    *field_60_pPrims[8];
    int         field_80_array[8];
    SVECTOR     field_A0_vecs[8];
    SVECTOR     field_E0;
    int         alive_counter;
    int         field_EC;
    int         map;
    int         field_F4;
} Work;

/*---------------------------------------------------------------------------*/

static void stngrnd_80074644(POLY_FT4 *poly, DG_TEX *tex, int r, int g, int b)
{
    setPolyFT4(poly);
    setSemiTrans(poly, 1);
    setRGB0(poly, r, g, b);
    DG_SetPacketTexture4(poly, tex);
}

static void stngrnd_800746B4(Work *work, int idx, DVECTOR vec)
{
    work->field_A0_vecs[idx].vx = vec.vx - (vec.vx * work->field_80_array[idx]) / 16;
    work->field_A0_vecs[idx].vy = vec.vy - (vec.vy * work->field_80_array[idx]) / 16;
    work->field_A0_vecs[idx].vz = 320;
}

static void Act(Work *work)
{
    DVECTOR screenCoords;
    long interp;
    long flag;
    int i;
    MATRIX* mtx;

    GM_SetCurrentMap(work->map);

    if ( work->alive_counter == 15 )
    {
        sub_800790E8();
        GM_GameStatus |= STATE_STUN;
    }

    if ( work->alive_counter == 14 )
    {
        sub_8007913C();
        GM_GameStatus &= ~STATE_STUN;
    }

    --work->alive_counter;

    mtx = &DG_Chanl(0)->eye_inv;
    SetRotMatrix(mtx);
    SetTransMatrix(mtx);
    RotTransPers(&work->field_E0, (u_long *)&screenCoords, &interp, &flag);

    for (i = 0; i < 8; i++)
    {
        stngrnd_800746B4(work, i, screenCoords);
    }

    if ( work->alive_counter <= 0 )
    {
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

static int GetResources(Work *work, MATRIX *world)
{
    DVECTOR xy;
    int sp20[8][2];
    long p;
    long flag;
    int i;
    int val;
    DG_PRIM *prim;
    DG_TEX *tex;

    work->field_F4 = 0;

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

    NewStnFade();

    SetRotMatrix(&DG_Chanl(0)->eye_inv);
    SetTransMatrix(&DG_Chanl(0)->eye_inv);
    RotTransPers(&work->field_E0, (long *)&xy, &p, &flag);

    for (i = 0; i < 8; i++)
    {
        val = sp20[i][0];
#ifdef PAL
        work->field_20[i].x = val / 2;
        work->field_20[i].y = val / 2;
#else
        work->field_20[i].y = work->field_20[i].x = val / 2;
#endif
        work->field_20[i].h = work->field_20[i].w = val;
        work->field_80_array[i] = sp20[i][1];

        stngrnd_800746B4(work, i, xy);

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

        stngrnd_80074644(prim->packs[0], tex, 30, 30, 30);
        stngrnd_80074644(prim->packs[1], tex, 25, 25, 25);
    }

    work->alive_counter = 15;
    work->field_F4 = 1;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewStanBlast(MATRIX *world)
{
    Work *work;

    if (GM_GameStatus & STATE_STUN)
    {
        return NULL;
    }

    work = GV_NewActor(GV_ACTOR_USER, sizeof(Work));
    if ( work )
    {
        GV_SetNamedActor(&work->actor, Act, Die, "stngrnd.c");

        GM_ClaymoreMap = GM_CurrentMap;

        if ( GetResources(work, world) < 0 )
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }

        stru_800BDF90 = work->field_E0;
        GM_SeSet(&work->field_E0, SE_EXPLOSION);

        GM_SetNoise(255, 32, &work->field_E0);
    }
    return (void *)work;
}

/*---------------------------------------------------------------------------*/

static const char anm_stn_g_sonic_form_script[] = {
    0x00,0x1F,0x01,0x00, 0x05,0x01,0x00,0x0C, 0x00,0x04,0x0A,0x01, 0xF4,0x01,0xF4,0x02,
    0x00,0x01,0x0D,0x0C, 0x00,0x07,0x0A,0x01, 0xF4,0x01,0xF4,0x08, 0xF0,0xF0,0xF0,0x02,
    0x00,0x01,0x0D,0x0F
};

static ANIMATION anm_stn_g_sonic_form = {
    PCX_SONIC,                      // tex
    1,                              // texdev_x
    1,                              // texdev_y
    1,                              // n_anime
    1,                              // unit_num
    500,                            // raise
    3,                              // amb
    800,                            // size_w
    800,                            // size_h
    128,                            // v
    NULL,                           // pre_script
    (void *)anm_stn_g_sonic_form_script // script
};

void AN_Stn_G_Sonic( SVECTOR *pos )
{
    ANIMATION *anm;
    PRESCRIPT pre;

    pre.pos = *pos;
    pre.speed = DG_ZeroVector;
    pre.s_anim = 0;
    pre.scr_num = 0;

    anm = &anm_stn_g_sonic_form;
    anm->pre_script = &pre;

    NewAnime( NULL, 0, anm );
}

/*---------------------------------------------------------------------------*/

static const char anm_stun_g_center_form_script[] = {
    0x00,0x1F,0x01,0x00, 0x05,0x01,0x00,0x0C, 0x00,0x05,0x0A,0x02, 0x58,0x02,0x58,0x02,
    0x00,0x01,0x0D,0x0C, 0x00,0x09,0x0A,0x00, 0x1E,0x00,0x1E,0x08, 0xEE,0xEE,0xEE,0x02,
    0x00,0x01,0x0D,0x0F
};

static ANIMATION anm_stun_g_center_form = {
    PCX_LENSE_FLARE1,               // texture_hash
    1,                              //
    1,                              //
    1,                              // n_anime
    1,                              // unit_num
    500,                            //
    3,                              //
    600,                            // xw
    600,                            // yh
    180,                            // rgb
    NULL,                           // pre_script
    (void *)anm_stun_g_center_form_script // ptr
};

void AN_Stn_G_Center( SVECTOR *pos )
{
    ANIMATION *anm;
    PRESCRIPT pre;

    pre.pos = *pos;
    pre.speed = DG_ZeroVector;
    pre.s_anim = 0;
    pre.scr_num = 0;

    anm = &anm_stun_g_center_form;
    anm->pre_script = &pre;

    NewAnime( NULL, 0, anm );
}
