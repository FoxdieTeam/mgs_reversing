#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "mgstype.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"
#include "strcode.h"

extern DG_PRIM *Takabe_MakeIndividualRect3DPrim(int n_prims, SVECTOR *pos);

/* --- drumfire ---------------------------------------------------------- */

typedef struct _DrumFireWork
{
    GV_ACT   actor;
    int      map;
    DG_PRIM *prim;
    DG_TEX  *tex;
    MATRIX   world;
    MATRIX  *root;
    int      field_50;
    int      field_54;
    int      field_58;
    int      field_5C;
    int      field_60;
    SVECTOR  vertices[16];
    SVECTOR  speeds[16];
} DrumFireWork;

static void FireInitPrim(DrumFireWork *work);
static void FireUpdatePrim(DrumFireWork *work, int arg);

static void FireAct(DrumFireWork *work)
{
    GM_CurrentMap = work->map;

    if (work->field_50 & 1)
    {
        work->world = *work->root;
    }

    if (work->field_54 > 0)
    {
        FireUpdatePrim(work, 1);
    }
    else
    {
        FireUpdatePrim(work, 0);

        if (work->field_58 == 0)
        {
            GV_DestroyActor(&work->actor);
            return;
        }

        work->field_58--;
    }

    work->field_54--;
}

static void FireDie(DrumFireWork *work)
{
    GM_FreePrim(work->prim);
}

static int FireGetResources(DrumFireWork *work, MATRIX *world, int arg2, int arg3)
{
    work->root = world;
    work->map = GM_CurrentMap;
    work->world = *world;

    work->field_50 = arg2;
    work->field_54 = arg3;

    FireInitPrim(work);
    work->field_58 = 40;
    return 0;
}

void *s17a_800D2E68(MATRIX *world, int arg1, int arg2)
{
    DrumFireWork *work;

    work = (DrumFireWork *)GV_NewActor(5, sizeof(DrumFireWork));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, (void *)FireAct, (void *)FireDie,
                         "drumfire.c");

        if (FireGetResources(work, world, arg1, arg2) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }

    return (void *)work;
}

static void FireInitPacks(POLY_FT4 *packs, DG_TEX *tex, int n_packs)
{
    int x, y, w, h;

    while (--n_packs != -1)
    {
        setPolyFT4(packs);
        setSemiTrans(packs, 1);

        x = tex->off_x;
        w = tex->w;
        packs->u0 = packs->u2 = x;
        packs->u1 = packs->u3 = x + (w + 1) / 4 - 1;

        y = tex->off_y;
        h = tex->h;
        packs->v0 = packs->v1 = y;
        packs->v2 = packs->v3 = y + (h + 1) / 4 - 1;

        packs->tpage = tex->tpage;
        packs->clut = tex->clut;

        packs->tpage |= (3 << 5);

        setRGB0(packs, 0, 0, 0);
        packs++;
    }
}

static void FireInitPrim(DrumFireWork *work)
{
    DG_TEX  *tex;
    DG_PRIM *prim;

    tex = work->tex = DG_GetTexture(PCX_FIRE2);
    prim = work->prim = Takabe_MakeIndividualRect3DPrim(16, work->vertices);

    FireInitPacks(prim->packs[0], tex, 16);
    FireInitPacks(prim->packs[1], tex, 16);

    prim->world = DG_ZeroMatrix;
    prim->raise = 1000;
}

static void FireUpdatePrim(DrumFireWork *work, int arg)
{
    SVECTOR  *speed;
    SVECTOR  *vert;
    POLY_FT4 *poly;
    int       i;
    int       b;
    int       t;
    int       x, y, w, h;

    if (arg != 0)
    {
        if (work->field_5C < 0)
        {
            speed = &work->speeds[work->field_60];

            speed->vx = work->field_58;
            speed->vy = 0xFF;
            speed->vz = GV_RandU(0x10);

            vert = &work->vertices[work->field_60];

            vert->vx = work->world.t[0] + GV_RandS(0x100) / 2;
            vert->vz = work->world.t[2] + GV_RandS(0x100) / 2;

            vert->pad = work->field_58 * 20;
            if (vert->pad < 400)
            {
                vert->pad = 400;
            }
            vert->vy = work->world.t[1] + vert->pad;

            work->field_5C = 0xC;
            work->field_60 = (work->field_60 + 1) & 0xF;
        }
        else
        {
            work->field_5C--;
        }
    }

    vert = work->vertices;
    speed = work->speeds;
    poly = work->prim->packs[GV_Clock];

    for (i = 16; i > 0; vert++, speed++, poly++, i--)
    {
        if (speed->vx != 0)
        {
            short f = speed->vz;
            int   c = f & 3;

            t = f / 4;

            x = work->tex->off_x;
            w = work->tex->w + 1;
            poly->u0 = poly->u2 = x + (w * c) / 4;
            poly->u1 = poly->u3 = x + (w * (c + 1)) / 4 - 1;

            y = work->tex->off_y;
            h = work->tex->h + 1;
            poly->v0 = poly->v1 = y + (h * t) / 4;
            poly->v2 = poly->v3 = y + (h * (t + 1)) / 4 - 1;

            if (++speed->vz >= 0x10)
            {
                speed->vz = 0;
            }

            b = speed->vx * 16;
            if (b >= 0x100)
            {
                b = 0xFF;
            }

            if (speed->vy > 0)
            {
                b -= speed->vy;
                if (b < 0)
                {
                    b = 0;
                }
                speed->vy /= 2;
            }

            setRGB0(poly, b, b, b);

            vert->pad -= 0xA;
            if (vert->pad < 400)
            {
                vert->pad = 400;
            }
            if (vert->pad != 400)
            {
                vert->vy -= 0xA;
            }

            speed->vx--;
        }
        else
        {
            vert->pad = 0;
            setRGB0(poly, 0, 0, 0);
        }
    }
}

