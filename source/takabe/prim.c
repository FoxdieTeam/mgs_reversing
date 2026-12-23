#include "prim.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "mgstype.h"
#include "libdg.h"
#include "game.h"       // for GM_MakePrim

/*---------------------------------------------------------------------------*/

// PAL: the clamped value goes through a short temporary before the stores
#ifdef PAL
#define CLAMP_RESULT val
#else
#define CLAMP_RESULT clamp
#endif

static void *MakeIndividualRect3DPrimHandler(DG_PRIM *prim, POLY_FT4 *packs, int n_packs)
{
    SVECTOR *verts;
    SVECTOR *in;
    int      screen;
    int      zdiv;
    int      range;
    int      x, y;
    int      clamp;
#ifdef PAL
    short    val;
#endif

    verts = prim->pos;
    in = (SVECTOR *)getScratchAddr(0);

    screen = DG_Chanls[1].screen;

    while (--n_packs >= 0)
    {
        zdiv = LLOAD(&in->vz);

        if (zdiv != 0)
        {
            range = (verts->pad * screen) / zdiv;

            SSTOREL(zdiv, &packs->tag);

            x = in->vx;
            y = in->vy;

            clamp = x - range;

            if (clamp > 1023)
            {
                clamp = 1023;
            }
            else if (clamp < -1024)
            {
                clamp = -1024;
            }

#ifdef PAL
            val = clamp;
#endif
            packs->x0 = CLAMP_RESULT;
            packs->x2 = CLAMP_RESULT;

            clamp = x + range;

            if (clamp > 1023)
            {
                clamp = 1023;
            }
            else if (clamp < -1024)
            {
                clamp = -1024;
            }

#ifdef PAL
            val = clamp;
#endif
            packs->x1 = CLAMP_RESULT;
            packs->x3 = CLAMP_RESULT;

            clamp = y - range;

            if (clamp > 1023)
            {
                clamp = 1023;
            }
            else if (clamp < -1024)
            {
                clamp = -1024;
            }

#ifdef PAL
            val = clamp;
#endif
            packs->y0 = CLAMP_RESULT;
            packs->y1 = CLAMP_RESULT;

            clamp = y + range;

            if (clamp > 1023)
            {
                clamp = 1023;
            }
            else if (clamp < -1024)
            {
                clamp = -1024;
            }

#ifdef PAL
            val = clamp;
#endif
            packs->y2 = CLAMP_RESULT;
            packs->y3 = CLAMP_RESULT;
        }
        else
        {
            SSTOREL(0, &packs->tag);
        }

        in++;
        packs++;
        verts++;
    }

    return packs;
}

DG_PRIM *Takabe_MakeIndividualRect3DPrim(int n_prims, SVECTOR *pos)
{
    DG_PRIM *prim = GM_MakePrim(DG_PRIM_FREEPACKS | DG_PRIM_POLY_FT4, n_prims, pos, NULL);

    prim->callback = MakeIndividualRect3DPrimHandler;
    prim->n_prims = n_prims;

    return prim;
}
