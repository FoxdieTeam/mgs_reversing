#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "mgstype.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "anime/animconv/anime.h"
#include "strcode.h"

const char s19a_dword_800E03AC[] = {
    0x00, 0x07, 0x01, 0x00, 0x05, 0x09, 0x01, 0xf4,
    0x02, 0x00, 0x01, 0x0f
};

ANIMATION s19a_dword_800C3910 = {PCX_M60_FLASH, 2, 2, 3, 1, 300, 1, 800, 800, 128, NULL, (char *)s19a_dword_800E03AC};

void s19a_800DC0D4(MATRIX *world)
{
    PRESCRIPT pre;
    int       n;

    pre.pos.vx = world->t[0];
    pre.pos.vy = world->t[1];
    pre.pos.vz = world->t[2];
    pre.speed = DG_ZeroVector;
    pre.scr_num = 0;
    pre.s_anim = 0;

    n = GV_RandU(16);
    if (n >= 5)
    {
        pre.s_anim = 2;
    }
    else if (n > 0)
    {
        pre.s_anim = 1;
    }
    else
    {
        pre.s_anim = 0;
    }

    s19a_dword_800C3910.pre_script = &pre;
    NewAnime(NULL, 0, &s19a_dword_800C3910);
}

/* ------------------------------------------------------------------ */
/* pk_gate.c                                                           */
/* ------------------------------------------------------------------ */


