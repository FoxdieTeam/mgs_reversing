#include "game/game.h"
#include "libgcl/libgcl.h"
#include "menu/radar.h"
#include "menu/radio.h"
#include "strcode.h"

RadioUnknown s19b_dword_800C3258 =
{
    {{1, 0, 7, 2}, {0, 1, 2, 7}, {7, 1, 2, 7}, {1, 7, 7, 2}, {0, 9, 2, 6}, {7, 9, 2, 6}, {1, 14, 7, 2}},
    0x182589,
    0x818
};

RadioUnknown s19b_dword_800C327C =
{
    {{1, 0, 5, 2}, {0, 1, 2, 5}, {5, 1, 2, 5}, {1, 5, 5, 2}, {0, 7, 2, 5}, {5, 7, 2, 5}, {1, 11, 5, 2}},
    0x182589,
    0x818
};

u_char s19b_dword_800C32A0[] = {0x03, 0x0D, 0x1B, 0x25, 0x33, 0x3B};
u_char s19b_dword_800C32A8[] = {0x20, 0x20, 0x20, 0x20, 0x23, 0x23};
u_char s19b_dword_800C32B0[] = {0x18, 0x24, 0x18, 0x2B, 0x30, 0x25, 0x30, 0x2C};
u_char s19b_dword_800C32B8[] = {0x01, 0x1D, 0x43, 0x01};
u_char s19b_dword_800C32BC[] = {0x01, 0x32, 0x43, 0x01}; /* unused; also present in s18a */

int     SECTION(".bss") countdown_time;
int     SECTION(".bss") countdown_proc;
DG_TEX *SECTION(".bss") warn1_texture;
DG_TEX *SECTION(".bss") warn2_texture;

#define EXEC_LEVEL GV_ACTOR_USER

STATIC void draw_image(MenuPrim *prim, int x, int y, int shade, DG_TEX *tex)
{
    POLY_FT4 *poly;

    _NEW_PRIM(poly, prim);
    DG_SetPacketTexture4(poly, tex);
    setRGB0(poly, shade, shade, shade);
    setXYWH(poly, x, y, tex->w, tex->h);

    setPolyFT4(poly);
    setSemiTrans(poly, 1);

    addPrim(prim->ot, poly);
}

static void exec_countdown_proc(void)
{
    GCL_ARGS args;
    long     data;

    if (countdown_proc >= 0)
    {
        args.argc = 1;
        args.argv = &data;

        data = countdown_time / 30;

        GCL_ForceExecProc(countdown_proc, &args);
        countdown_proc = -1;
    }
}

void s19b_countdwn_800C3C90(MenuWork *work, u_long *ot)
{
    RadioUnknown *tbl;
    int           countdown;
    int           quot;
    int           rem;
    int           digit_tens;
    int           digit_ones;
    int           divisor;
    int           alpha;
    u_char       *ptr_uv;
    int           i;
    int           j;
    u_long        color;

    countdown = countdown_time * 100 / 30;
    if (countdown_time > 0)
    {
        countdown_time--;
        if (countdown_time == 0)
        {
            exec_countdown_proc();
        }
    }

    for (i = 0; i < 8; i += 2)
    {
        TILE *tile;

        tile = (TILE *)work->prim->next;
        work->prim->next += sizeof(TILE);
        tile->x0 = s19b_dword_800C32B0[i] - 0x22;
        tile->y0 = s19b_dword_800C32B0[i + 1] - 0x1A;
        tile->w = 1;
        tile->h = 2;
        color = 0x182589;
        if (countdown % 100 < 50)
        {
            color = 0x818;
        }
        setlen(tile, 3);
        *(u_long *)&tile->r0 = color;
        setcode(tile, 0x62);
        addPrim(ot, tile);
    }

    tbl = &s19b_dword_800C327C;
    divisor = 100;
    i = 5;
    while (i >= 0)
    {
        quot = countdown / divisor;
        rem = countdown % divisor;
        digit_tens = rem / 10;
        digit_ones = rem % 10;
        sub_8003FD50(work->prim, s19b_dword_800C32A0[i] - 0x22, s19b_dword_800C32A8[i] - 0x1A, digit_ones, tbl, 1);
        sub_8003FD50(work->prim, s19b_dword_800C32A0[j = i - 1] - 0x22, s19b_dword_800C32A8[j] - 0x1A, digit_tens, tbl, 1);
        i -= 2;
        countdown = quot;
        tbl = &s19b_dword_800C3258;
        divisor = 60;
    }

    ptr_uv = s19b_dword_800C32B8;
    for (i = 2; i > 0; i--, ptr_uv += 4)
    {
        TILE *tile;

        tile = (TILE *)work->prim->next;
        work->prim->next += sizeof(TILE);
        tile->x0 = ptr_uv[0] - 0x22;
        tile->y0 = ptr_uv[1] - 0x1A;
        *(u_long *)&tile->r0 = 0x182589;
        tile->w = ptr_uv[2];
        tile->h = ptr_uv[3];
        setlen(tile, 3);
        setcode(tile, 0x62);
        addPrim(ot, tile);
    }

    {
        DR_TPAGE *tpage;

        tpage = (DR_TPAGE *)work->prim->next;
        work->prim->next += sizeof(DR_TPAGE);
        setDrawTPage(tpage, 1, 0, 0x5F);
        addPrim(ot, tpage);
    }

    alpha = GV_Time % 16;
    if (alpha < 8)
    {
        alpha = 0x80 - (alpha << 4);
    }
    else
    {
        alpha = 0x80;
    }

    draw_image(work->prim, -0x22, -0x19, alpha, warn1_texture);
    draw_image(work->prim, -0x21, -0xD, 0x80, warn2_texture);

    {
        TILE *tile;

        tile = (TILE *)work->prim->next;
        work->prim->next += sizeof(TILE);
        tile->x0 = -0x22;
        tile->w = 0x45;
        tile->y0 = -0x1A;
        tile->h = 0x34;
        *(u_long *)&tile->r0 = 0xDE;
        setlen(tile, 3);
        setcode(tile, 0x62);
        addPrim(ot, tile);
    }

    {
        DR_TPAGE *tpage;

        tpage = (DR_TPAGE *)work->prim->next;
        work->prim->next += sizeof(DR_TPAGE);
        setDrawTPage(tpage, 1, 0, 0x1F);
        addPrim(ot, tpage);
    }
}

int GetCountdownTime(void)
{
    return countdown_time;
}

void SetCountdownTime(int time)
{
    countdown_time = time;
}

static void Die(GV_ACT *work)
{
    MENU_SetRadarFunc(NULL);
    exec_countdown_proc();
}

static void Act(GV_ACT *work)
{
    /* do nothing */
}

void *NewCountdown(int time, int proc)
{
    GV_ACT *work;

    countdown_time = time;
    countdown_proc = proc;

    warn1_texture = DG_GetTexture(PCX_CD_WARN);
    warn2_texture = DG_GetTexture(PCX_CD_KEIKOKU);

    work = GV_NewActor(EXEC_LEVEL, sizeof(GV_ACT));
    if (work)
    {
        GV_SetNamedActor(work, Act, Die, "countdwn.c");
        MENU_SetRadarFunc(s19b_countdwn_800C3C90);
    }

    return work;
}

void NewCountdownGcl(void)
{
    int time;
    int proc;

    time = 10000;
    proc = -1;

    if (GCL_GetOption('t'))
    {
        time = GCL_GetNextInt() * 30;
    }

    if (GCL_GetOption('p'))
    {
        proc = GCL_GetNextInt();
    }

    NewCountdown(time, proc);
}

