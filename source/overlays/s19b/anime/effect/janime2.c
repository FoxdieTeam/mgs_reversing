#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "strcode.h"
#include "anime/animconv/anime.h"

typedef struct _JEEP_SYSTEM
{
    char     pad1[0x4];
    CONTROL *control;
    char     pad2[0x10];
    SVECTOR  pos;
    char     pad3[0x40];
    OBJECT  *body;
    char     pad4[0x1C];
    MATRIX   world;
} JEEP_SYSTEM;

extern JEEP_SYSTEM Takabe_JeepSystem;

extern ANIMATION anm_blast_mini_form;

/*---------------------------------------------------------------------------*/

const char s19b_dword_800DDA3C[] = {
    0x00,0x8b,0x03,0x00, 0x09,0x00,0x34,0x00, 0x64,0x01,0xfe,0x02, 0x00,0x01,0x0c,0x00,
    0x08,0x01,0xff,0x06, 0x00,0x00,0xff,0xf6, 0x00,0x00,0x02,0x00, 0x01,0x0d,0x0c,0x00,
    0x04,0x01,0xff,0x06, 0x00,0x00,0xff,0xf6, 0x00,0x00,0x0a,0xff, 0xfb,0xff,0xfb,0x02,
    0x00,0x01,0x0d,0x0f, 0x01,0xfe,0x0a,0xff, 0xfb,0xff,0xfb,0x02, 0x00,0x01,0x0c,0x00,
    0x10,0x01,0xff,0x06, 0x00,0x00,0xff,0xf6, 0x00,0x00,0x02,0x00, 0x01,0x0d,0x0c,0x00,
    0x04,0x01,0xff,0x06, 0x00,0x00,0xff,0xf6, 0x00,0x00,0x0a,0xff, 0xfb,0xff,0xfb,0x02,
    0x00,0x01,0x0d,0x0f, 0x01,0xfe,0x0a,0x00, 0x0f,0x00,0x0f,0x02, 0x00,0x01,0x0c,0x00,
    0x10,0x01,0xff,0x06, 0x00,0x00,0xff,0xf6, 0x00,0x00,0x02,0x00, 0x01,0x0d,0x0c,0x00,
    0x04,0x01,0xff,0x06, 0x00,0x00,0xff,0xf6, 0x00,0x00,0x0a,0xff, 0xfb,0xff,0xfb,0x02,
    0x00,0x01,0x0d,0x0f
};

ANIMATION s19b_dword_800C33E0 = {
    PCX_WT_SUD11,               // tex
    2,                          // texdev_x
    2,                          // texdev_y
    4,                          // n_anime
    1,                          // unit_num
    0,                          // raise
    5,                          // amb
    25,                         // size_w
    25,                         // size_h
    250,                        // v
    NULL,                       // pre_script
    (char *)s19b_dword_800DDA3C // script
};

const char s19b_dword_800DDAD0[] = {
    0x00,0x83,0x04,0x00, 0x0b,0x00,0x33,0x00, 0x5a,0x00,0x74,0x01, 0xfe,0x01,0xff,0x08,
    0x01,0x01,0x01,0x0c, 0x00,0x05,0x08,0x02, 0x02,0x02,0x01,0xff, 0x02,0x00,0x01,0x0d,
    0x0c,0x00,0x14,0x01, 0xff,0x0a,0x00,0x0f, 0x00,0x0f,0x08,0xfe, 0xfe,0xfe,0x02,0x00,
    0x01,0x0d,0x0f,0x01, 0xfe,0x0a,0xff,0x6a, 0xff,0x6a,0x0c,0x00, 0x05,0x08,0x02,0x02,
    0x02,0x01,0xff,0x02, 0x00,0x01,0x0d,0x0c, 0x00,0x14,0x01,0xff, 0x0a,0x00,0x0f,0x00,
    0x0f,0x08,0xfe,0xfe, 0xfe,0x02,0x00,0x01, 0x0d,0x0f,0x01,0xfe, 0x0a,0xff,0xce,0xff,
    0xce,0x0c,0x00,0x0e, 0x0a,0xff,0xff,0xff, 0xff,0x08,0xfe,0xfe, 0xfe,0x01,0xff,0x02,
    0x00,0x01,0x0d,0x0f, 0x01,0xfe,0x0a,0x00, 0xfa,0x00,0xfa,0x0c, 0x00,0x1d,0x0a,0x00,
    0x0a,0x00,0x0a,0x08, 0xff,0xff,0xff,0x01, 0xff,0x02,0x00,0x01, 0x0d,0x0f
};

ANIMATION s19b_dword_800C33FC = {
    PCX_SMOKE,                  // tex
    8,                          // texdev_x
    4,                          // texdev_y
    30,                         // n_anime
    1,                          // unit_num
    300,                        // raise
    1,                          // amb
    200,                        // size_w
    200,                        // size_h
    32,                         // v
    NULL,                       // pre_script
    (char *)s19b_dword_800DDAD0 // script
};

const char s19b_dword_800DDB60[] = {
    0x00,0x07,0x01,0x00, 0x05,0x09,0x01,0xf4, 0x02,0x00,0x01,0x0f
};

ANIMATION s19b_dword_800C3418 = {
    PCX_FA_FL10,                // tex
    2,                          // texdev_x
    2,                          // texdev_y
    3,                          // n_anime
    1,                          // unit_num
    300,                        // raise
    1,                          // amb
    300,                        // size_w
    300,                        // size_h
    100,                        // v
    NULL,                       // pre_script
    (char *)s19b_dword_800DDB60 // script
};
ANIMATION s19b_dword_800C3434 = {
    PCX_M60_FLASH,              // tex
    2,                          // texdev_x
    2,                          // texdev_y
    3,                          // n_anime
    1,                          // unit_num
    300,                        // raise
    1,                          // amb
    400,                        // size_w
    400,                        // size_h
    128,                        // v
    NULL,                       // pre_script
    (char *)s19b_dword_800DDB60 // script
};

const char s19b_dword_800DDB6C[] = {
    0x00,0x2a,0x01,0x00, 0x05,0x01,0xfe,0x02, 0x00,0x01,0x08,0x00, 0xb0,0xb0,0x0c,0x00,
    0x05,0x01,0xff,0x0a, 0x00,0x32,0x00,0x32, 0x02,0x00,0x01,0x0d, 0x0c,0x00,0x05,0x01,
    0xff,0x0a,0x00,0x0f, 0x00,0x0f,0x08,0xe8, 0xf8,0xf8,0x02,0x00, 0x01,0x0d,0x0f
};

ANIMATION s19b_dword_800C3450 = {
    PCX_BLOOD_2,                // tex
    1,                          // texdev_x
    1,                          // texdev_y
    1,                          // n_anime
    1,                          // unit_num
    500,                        // raise
    3,                          // amb
    150,                        // size_w
    150,                        // size_h
    200,                        // v
    NULL,                       // pre_script
    (char *)s19b_dword_800DDB6C // script
};

const char s19b_dword_800DDB9C[] = {
    0x00,0x83,0x04,0x00, 0x0b,0x00,0x33,0x00, 0x5a,0x00,0x74,0x01, 0xfe,0x01,0xff,0x08,
    0x01,0x01,0x01,0x0c, 0x00,0x05,0x08,0x01, 0x01,0x01,0x01,0xff, 0x02,0x00,0x01,0x0d,
    0x0c,0x00,0x14,0x01, 0xff,0x0a,0x00,0x0f, 0x00,0x0f,0x08,0xff, 0xff,0xff,0x02,0x00,
    0x01,0x0d,0x0f,0x01, 0xfe,0x0a,0xff,0x6a, 0xff,0x6a,0x0c,0x00, 0x05,0x08,0x02,0x02,
    0x02,0x01,0xff,0x02, 0x00,0x01,0x0d,0x0c, 0x00,0x14,0x01,0xff, 0x0a,0x00,0x0f,0x00,
    0x0f,0x08,0xfe,0xfe, 0xfe,0x02,0x00,0x01, 0x0d,0x0f,0x01,0xfe, 0x0a,0xff,0xce,0xff,
    0xce,0x0c,0x00,0x0e, 0x0a,0xff,0xff,0xff, 0xff,0x08,0xfe,0xfe, 0xfe,0x01,0xff,0x02,
    0x00,0x01,0x0d,0x0f, 0x01,0xfe,0x0a,0x00, 0xfa,0x00,0xfa,0x0c, 0x00,0x1d,0x0a,0x00,
    0x0a,0x00,0x0a,0x08, 0xff,0xff,0xff,0x01, 0xff,0x02,0x00,0x01, 0x0d,0x0f
};

ANIMATION s19b_dword_800C346C = {
    PCX_SMOKE,                  // tex
    8,                          // texdev_x
    4,                          // texdev_y
    30,                         // n_anime
    1,                          // unit_num
    300,                        // raise
    1,                          // amb
    300,                        // size_w
    300,                        // size_h
    16,                         // v
    NULL,                       // pre_script
    (char *)s19b_dword_800DDB9C // script
};

/*---------------------------------------------------------------------------*/

int s19b_dword_800C3488 = 0;

void s19b_jblood_800C7FB8(MATRIX *world)
{
    PRESCRIPT  pre;
    ANIMATION *anm;
    int        rnd;

    pre.pos.vx = world->t[0];
    pre.pos.vy = world->t[1];
    pre.pos.vz = world->t[2];

    pre.speed = DG_ZeroVector;

    pre.scr_num = 0;
    pre.s_anim = 0;

    rnd = GV_RandU(16);
    if (rnd > 4)
    {
        pre.s_anim = 2;
    }
    else if (rnd > 0)
    {
        pre.s_anim = 1;
    }
    else
    {
        pre.s_anim = 0;
    }

    anm = &s19b_dword_800C3418;
    anm->pre_script = &pre;

    NewAnime( NULL, 0, anm );
}

void s19b_jblood_800C8070(MATRIX *world)
{
    PRESCRIPT  pre;
    ANIMATION *anm;
    int        rnd;

    pre.pos.vx = world->t[0];
    pre.pos.vy = world->t[1];
    pre.pos.vz = world->t[2];

    pre.speed = DG_ZeroVector;

    pre.scr_num = 0;
    pre.s_anim = 0;

    rnd = GV_RandU(16);
    if (rnd > 4)
    {
        pre.s_anim = 2;
    }
    else if (rnd > 0)
    {
        pre.s_anim = 1;
    }
    else
    {
        pre.s_anim = 0;
    }

    anm = &s19b_dword_800C3434;
    anm->pre_script = &pre;

    NewAnime( NULL, 0, anm );
}

void s19b_jblood_800C8128(MATRIX *world, int arg1)
{
    PRESCRIPT  pre;
    MATRIX     mat;
    SVECTOR    vec;
    int        mod1, mod2;
    SVECTOR   *pos;
    SVECTOR   *speed;
    ANIMATION *anm;

    mod1 = 3;
    mod2 = 5;

    pos = &pre.pos;
    speed = &pre.speed;

    pos->vx = world->t[0];
    pos->vy = world->t[1];
    pos->vz = world->t[2];

    if (((s19b_dword_800C3488 % mod1) == 0) || (arg1 != 0))
    {
        vec.vx = GV_RandU(32) - 100;
        vec.vy = GV_RandU(16) - 10;
        vec.vz = GV_RandU(16) + 40;
        DG_SetPos(world);
        DG_MovePos(&vec);
        ReadRotMatrix(&mat);
        speed->vx = (mat.t[0] - world->t[0]) / 2;
        speed->vy = (mat.t[1] - world->t[1]) / 2;
        speed->vz = (mat.t[2] - world->t[2]) / 2;

        pre.scr_num = 0;
        pre.s_anim = 0;

        anm = &s19b_dword_800C33E0;
        anm->pre_script = &pre;

        NewAnime( NULL, 0, anm );
    }

    if (((GV_RandU(8) > 3) && (GM_PlayerStatus == (PLAYER_MOVE | PLAYER_ATTACK))) ||
        ((((s19b_dword_800C3488 % mod2) == 0) || (arg1 != 0)) && (GM_PlayerStatus != (PLAYER_MOVE | PLAYER_ATTACK))))
    {
        vec.vx = 0;
        vec.vy = 0;
        vec.vz = 0;
        pos = &pre.pos;
        DG_SetPos(world);
        DG_MovePos(&vec);
        ReadRotMatrix(&mat);
        pos->vx = mat.t[0];
        pos->vy = mat.t[1];
        pos->vz = mat.t[2];

        vec.vx = 0;
        vec.vy = -10;
        vec.vz = GV_RandU(8);
        speed = &pre.speed;
        DG_MovePos(&vec);
        ReadRotMatrix(&mat);
        speed->vx = (mat.t[0] - pos->vx) / 2;
        speed->vy = (mat.t[1] - pos->vy) / 2;
        speed->vz = (mat.t[2] - pos->vz) / 2;

        pre.scr_num = 0;
        pre.s_anim = 0;

        anm = &s19b_dword_800C33FC;
        anm->pre_script = &pre;

        NewAnime( NULL, 0, anm );
    }

    if (s19b_dword_800C3488++ >= (mod2 * mod1 - 1))
    {
        s19b_dword_800C3488 = 0;
    }
}

void s19b_jblood_800C8448(SVECTOR *pos, SVECTOR *speed, MATRIX *world)
{
    PRESCRIPT  pre;
    ANIMATION *anm;
    SVECTOR   *pre_speed;

    pre_speed = &pre.speed;

    pre.pos.vx = pos->vx;
    pre.pos.vy = pos->vy;
    pre.pos.vz = pos->vz;

    pre_speed->vx = speed->vx / 2;
    pre_speed->vy = speed->vy / 2;
    pre_speed->vz = speed->vz / 2;

    pre.scr_num = 0;
    pre.s_anim = 0;

    anm = &s19b_dword_800C3450;
    anm->pre_script = &pre;

    pre.scr_num = 0;

    NewAnime( world, 0, anm );
}

void s19b_jblood_800C850C(MATRIX *world, MATRIX *world2)
{
    PRESCRIPT  pre;
    SVECTOR    vec;
    ANIMATION *anm;
    SVECTOR   *pos;
    SVECTOR   *speed;

    pos = &pre.pos;
    speed = &pre.speed;

    vec.vx = 0;
    vec.vy = -175;
    vec.vz = -175;
    DG_SetPos(world2);
    DG_RotVector(&vec, pos, 1);

    pos->vx += world->t[0] - Takabe_JeepSystem.world.t[0];
    pos->vy += world->t[1] - Takabe_JeepSystem.world.t[1];
    pos->vz += world->t[2] - Takabe_JeepSystem.world.t[2];

    vec.vx = 0;
    vec.vy = 10;
    vec.vz = ~GV_RandU(8);
    DG_RotVector(&vec, speed, 1);

    pre.scr_num = 0;
    pre.s_anim = 0;

    anm = &s19b_dword_800C346C;
    anm->pre_script = &pre;

    NewAnime( &Takabe_JeepSystem.world, 0, anm );
}

void s19b_jblood_800C8610(SVECTOR *pos)
{
    PRESCRIPT  pre;
    ANIMATION *anm;

    pre.pos.vx = pos->vx - Takabe_JeepSystem.world.t[0];
    pre.pos.vy = pos->vy - Takabe_JeepSystem.world.t[1];
    pre.pos.vz = pos->vz - Takabe_JeepSystem.world.t[2];

    pre.speed = DG_ZeroVector;

    pre.s_anim = 0;
    pre.scr_num = 0;

    anm = &anm_blast_mini_form;
    anm->pre_script = &pre;

    NewAnime( &Takabe_JeepSystem.world, 0, anm );
}
