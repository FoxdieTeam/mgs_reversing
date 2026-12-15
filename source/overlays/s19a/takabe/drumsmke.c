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


struct _DrumSmkeWork;
void s17a_800D28D0(struct _DrumSmkeWork *work);
void s17a_800D2994(struct _DrumSmkeWork *work, int mode);

typedef struct _DrumSmkeWork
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
} DrumSmkeWork;

void s17a_800D2500(DrumSmkeWork *work)
{
    GM_CurrentMap = work->where;

    if (work->flag & 1)
    {
        work->world = *work->parent;
    }

    if (work->time > 0)
    {
        s17a_800D2994(work, 1);
    }
    else
    {
        s17a_800D2994(work, 1);
        if (work->fade == 0)
        {
            GV_DestroyActor(&work->actor);
            return;
        }
        work->fade--;
    }

    work->time--;
}

void s17a_800D25DC(DrumSmkeWork *work)
{
    DG_PRIM *prim;

    prim = work->prim;
    if (prim != NULL)
    {
        DG_DequeuePrim(prim);
        DG_FreePrim(prim);
    }
}

int s17a_800D2618(DrumSmkeWork *work, MATRIX *mat, int flag, int time)
{
    work->parent = mat;
    work->where = GM_CurrentMap;
    work->world = *mat;
    work->flag = flag;
    work->time = time;
    s17a_800D28D0(work);
    work->fade = 80;
    return 0;
}



/* also used by the drumsmke.c constructor in s19a_800DE3E0.c */
const char s19a_aDrumsmke_800E0410[] = "drumsmke.c";

void *s08b_bunsin2_800D594C(void *a0, int a1, int a2)
{
    GV_ACT *work;

    work = GV_NewActor(5, 0x1AC);
    if (work != NULL)
    {
        GV_SetNamedActor(work, (GV_ACTFUNC)s17a_800D2500, (GV_ACTFUNC)s17a_800D25DC, s19a_aDrumsmke_800E0410);
        if (s17a_800D2618((DrumSmkeWork *)work, a0, a1, a2) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }
    return (void *)work;
}

/* s19a_800DE3E0.c  —  drumsmke / drumfire (s19a stub s19a_800DE3E0.s, 801
 * insns, eleven functions)
 *
 *   0x800DE3E0  s17a_800D2744   drumsmke creator (takes an offset)  [xdef]
 *   0x800DE4AC  <static>        drumsmke InitPacks
 *   0x800DE56C  s17a_800D28D0   drumsmke InitPrim
 *   0x800DE630  s17a_800D2994   drumsmke UpdatePrim
 *   0x800DE964  <static>        drumfire Act
 *   0x800DEA40  <static>        drumfire Die
 *   0x800DEA7C  <static>        drumfire GetResources
 *   0x800DEB04  s17a_800D2E68   drumfire creator
 *   0x800DEBA8  <static>        drumfire InitPacks
 *   0x800DEC60  <static>        drumfire InitPrim
 *   0x800DED24  <static>        drumfire UpdatePrim
 *
 * The drumsmke act / destructor / resource functions live one stub earlier
 * (0x800DE19C / 0x800DE278 / 0x800DE2B4) in source/overlays/s19a/s19a_800DE19C.c;
 * the offset-less drumsmke creator (0x800DE33C) is in s19a_800DE33C.c.
 *
 * Struct layouts (retail displacements):
 *   DrumSmkeWork: actor 0x00, where 0x20, prim 0x24, tex 0x28, world 0x2C,
 *                 parent 0x4C, offset 0x50, flag 0x58, time 0x5C, fade 0x60,
 *                 unk64 0x64, unk68 0x68, verts 0x6C, speeds 0xEC, flags 0x16C
 *                 sizeof == 0x1AC  (GV_NewActor(5, 0x1AC))
 *   DrumFireWork: actor 0x00, map 0x20, prim 0x24, tex 0x28, world 0x2C,
 *                 root 0x4C, field_50 0x50, field_54 0x54, field_58 0x58,
 *                 field_5C 0x5C, field_60 0x60, vertices 0x64, speeds 0xE4
 *                 sizeof == 0x164  (GV_NewActor(5, 0x164))
 *
 * Both blobs are the same code as source/overlays/s17a/drumsmke.c and
 * source/overlays/s17a/drumfire.c (instruction identical), only the function
 * emission order differs: s19a emits the drumsmke creator/InitPacks/InitPrim/
 * UpdatePrim first because s19a_800DE19C.s holds the drumsmke act heads.
 */



/* --- drumsmke ---------------------------------------------------------- */





void *s17a_800D2744(MATRIX *mat, SVECTOR *offset, int flag, int time)
{
    DrumSmkeWork *work;

    work = (DrumSmkeWork *)GV_NewActor(5, sizeof(DrumSmkeWork));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, (void *)s17a_800D2500,
                         (void *)s17a_800D25DC, s19a_aDrumsmke_800E0410);
        if (s17a_800D2618(work, mat, flag, time) < 0)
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

void s17a_800D28D0(DrumSmkeWork *work)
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

void s17a_800D2994(DrumSmkeWork *work, int mode)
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

