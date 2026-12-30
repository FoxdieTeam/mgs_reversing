#include "mgstype.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"
#include "strcode.h"
#include "takabe/prim.h"

/* s19a_800DE19C.c  —  drumsmke (s17a_800D2500 family) actor slot
 *
 * Stub contains THREE functions:
 *   0x800DE19C  s17a_800D2500  (exec)
 *   0x800DE278  s17a_800D25DC  (destructor)
 *   0x800DE2B4  s17a_800D2618  (initialiser)
 *
 * Field layout (matches source/overlays/s17a/drumsmke.c and the retail
 * displacements: where 0x20, prim 0x24, world 0x2C, parent 0x4C, offset 0x50,
 * flag 0x58, time 0x5C, fade 0x60).
 *
 * 0x800DE56C (s17a_800D28D0) and 0x800DE630 (s17a_800D2994) are drumsmke
 * helpers defined in s19a_800DE3E0.c.
 */


typedef struct _Work
{
    GV_ACT   actor;
    int      where;
    DG_PRIM *prim;
    DG_TEX  *tex;
    MATRIX   world;
    MATRIX  *parent;
    SVECTOR  offset;
    int      flag;
    int      time;
    int      fade;
    int      unk64;
    int      unk68;
    SVECTOR  verts[16];
    SVECTOR  speeds[16];
    DVECTOR  flags[16];
} Work;

static void InitPrim(Work *work);
static void UpdatePrim(Work *work, int mode);

static void Act(Work *work)
{
    GM_CurrentMap = work->where;

    if (work->flag & 1)
    {
        work->world = *work->parent;
    }

    if (work->time > 0)
    {
        UpdatePrim(work, 1);
    }
    else
    {
        UpdatePrim(work, 1);
        if (work->fade == 0)
        {
            GV_DestroyActor(&work->actor);
            return;
        }
        work->fade--;
    }

    work->time--;
}

static void Die(Work *work)
{
    DG_PRIM *prim;

    prim = work->prim;
    if (prim != NULL)
    {
        DG_DequeuePrim(prim);
        DG_FreePrim(prim);
    }
}

static int GetResources(Work *work, MATRIX *mat, int flag, int time)
{
    work->parent = mat;
    work->where = GM_CurrentMap;
    work->world = *mat;
    work->flag = flag;
    work->time = time;
    InitPrim(work);
    work->fade = 80;
    return 0;
}

void *NewDrumSmoke(MATRIX *mat, int flag, int time)
{
    Work *work;

    work = (Work *)GV_NewActor(GV_ACTOR_USER, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, (GV_ACTFUNC)Act, (GV_ACTFUNC)Die, "drumsmke.c");
        if (GetResources(work, mat, flag, time) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }
    return (void *)work;
}

void *NewDrumSmokeOffset(MATRIX *mat, SVECTOR *offset, int flag, int time)
{
    Work *work;

    work = (Work *)GV_NewActor(GV_ACTOR_USER, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, (GV_ACTFUNC)Act, (GV_ACTFUNC)Die, "drumsmke.c");
        if (GetResources(work, mat, flag, time) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
        work->offset = *offset;
    }
    return (void *)work;
}

static void SmkeInitPacks(POLY_FT4 *packs, DG_TEX *tex, int n_packs)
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

        packs->tpage = (packs->tpage & ~0x60) | (2 << 5);

        setRGB0(packs, 0, 0, 0);
        packs++;
    }
}

static void InitPrim(Work *work)
{
    DG_TEX  *tex;
    DG_PRIM *prim;

    work->tex = tex = DG_GetTexture(PCX_SMOKE);
    work->prim = prim = Takabe_MakeIndividualRect3DPrim(16, work->verts);

    SmkeInitPacks(prim->packs[0], tex, 16);
    SmkeInitPacks(prim->packs[1], tex, 16);

    prim->world = DG_ZeroMatrix;
    prim->raise = 500;
}

static void UpdatePrim(Work *work, int mode)
{
    DVECTOR  *flag;
    SVECTOR  *vert;
    POLY_FT4 *packs;
    SVECTOR  *speed;
    int       i;
    int       xs, ys;
    int       x, y, w, h;
    int       shade;

    flag = work->flags;
    vert = work->verts;
    packs = work->prim->packs[GV_Clock];
    speed = work->speeds;

    if (mode != 0)
    {
        if (work->unk64 < 0)
        {
            work->flags[work->unk68].vx = work->fade;
            work->flags[work->unk68].vy = GV_RandU(16);

            DG_SetPos(&work->world);
            DG_PutVector(&work->offset, &work->verts[work->unk68], 1);
            work->verts[work->unk68].pad = 750;

            work->speeds[work->unk68].vx = GV_RandS(8);
            work->speeds[work->unk68].vy = GV_RandS(8) + 30;
            work->speeds[work->unk68].vz = GV_RandS(8);

            work->unk64 = 12;
            work->unk68 = (work->unk68 + 1) & 15;
        }
        else
        {
            work->unk64--;
        }
    }

    for (i = 16; i > 0; i--)
    {
        if (flag->vx != 0)
        {
            vert->pad += 5;

            vert->vx += speed->vx;
            vert->vy += speed->vy;
            vert->vz += speed->vz;

            xs = flag->vy & 7;
            ys = flag->vy / 8;

            x = work->tex->off_x;
            w = work->tex->w + 1;
            packs->u0 = packs->u2 = x + (w * xs) / 8;
            packs->u1 = packs->u3 = x + (w * (xs + 1)) / 8 - 1;

            y = work->tex->off_y;
            h = work->tex->h + 1;
            packs->v0 = packs->v1 = y + (h * ys) / 4;
            packs->v2 = packs->v3 = y + (h * (ys + 1)) / 4 - 1;

            if (++flag->vy >= 30)
            {
                flag->vy = 0;
            }

            shade = MIN(flag->vx * 2, 255);
            setRGB0(packs, shade, shade, shade);
            flag->vx--;
        }
        else
        {
            vert->pad = 0;
            setRGB0(packs, 0, 0, 0);
        }

        vert++;
        speed++;
        flag++;
        packs++;
    }
}

