#include "weapon.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "menu/menuman.h"
#include "chara/snake/sna_init.h"
#include "thing/sgtrect3.h"
#include "thing/sight.h"

extern int              amissile_alive_8009F490;
extern SVECTOR          svector_8009F494;
extern TARGET          *target_800BDF00;

/*---------------------------------------------------------------------------*/
// clang-format off
// TODO: check if these are used elsewhere and move to an appropriate header.

// Similar to the "Set Primitive Screen Points" macros in libgpu.h
// but breaks from SCE's naming convention where
//
//      setXY0() modifies only (p)->x0 and (p)->y0
//      setXY2() modifies 2 dimensions (x0/y0, x1/y1)
//      setXY3() modifies 3 dimensions (x0/y0, x1/y1, x2/y2)
//      setXY4() modifies 4 dimensions (x0/y0, x1/y1, x2/y2, x3/y3)
//
// Our addXY#() macros only operate on one dimension, with the number
// indicating which fields are accessed.
//
//      addXY0() modifies (p)->x0 and (p)->y0
//      addXY1() modifies (p)->x1 and (p)->y1
//      and so on...

#define addXY0(p,_x0,_y0)                                               \
        (p)->x0 += (_x0), (p)->y0 += (_y0)

#define addXY1(p,_x1,_y1)                                               \
        (p)->x1 += (_x1), (p)->y1 += (_y1)

#define addXY2(p,_x2,_y2)                                               \
        (p)->x2 += (_x2), (p)->y2 += (_y2)

#define addXY3(p,_x3,_y3)                                               \
        (p)->x3 += (_x3), (p)->y3 += (_y3)

// clang-format on
/*---------------------------------------------------------------------------*/
// Stinger Sight

#define STINGER_SIGHT   GV_StrCode("stinger")

#define COLOR_DARK_CYAN     MAKE_RGB0( 46, 65, 65)
#define COLOR_BRIGHT_RED    MAKE_RGB0(246, 61, 41)
#define COLOR_LIGHT_GREEN   MAKE_RGB0(135,177,104)
#define COLOR_STONE_GRAY    MAKE_RGB0(114,121,127)

#define COLOR_DARK_CYAN_R   GET_R_FROM_RGBA( COLOR_DARK_CYAN )
#define COLOR_DARK_CYAN_G   GET_B_FROM_RGBA( COLOR_DARK_CYAN )
#define COLOR_DARK_CYAN_B   GET_G_FROM_RGBA( COLOR_DARK_CYAN )

typedef struct _Work
{
    GV_ACT   actor;
    CONTROL *root_ctrl;
    GV_PAD  *pad;
    LINE_F4 *lines1[2];
    LINE_F4 *lines2[2];
    LINE_F4 *lines3[2];
    LINE_F4 *lines4[2];
    TILE_1  *tiles[2];
    POLY_G4 *bg_prim[2];
    int      delay;      //'delay' in the leaks, but they must mean deltay
    int      deltax;
    DVECTOR  pos[9];
    int      sight_time;
    int      lockon_time;
    void    *sight;
    void    *sgtrect;
    int      enable_time;
} Work;

STATIC short word_800AB8EC = 0;

/*---------------------------------------------------------------------------*/

static void addPrimEX( u_long *ot, void *prim )
{
    if (!(GM_PlayerStatus & PLAYER_NOT_SIGHT))
    {
        addPrim(ot, prim);
    }
}

static void stnsight_act_helper_8006837C( Work *work )
{
    int iVar1;

    if (!target_800BDF00)
    {
        work->lockon_time = 0;
        return;
    }

    iVar1 = work->lockon_time++;

    if ((GM_PlayerStatus & PLAYER_NOT_SIGHT) != 0)
    {
        return;
    }

    if (((iVar1 / 8) & 1) != 0)
    {
        return;
    }

    MENU_Color(COLOR_DARK_CYAN_R, COLOR_DARK_CYAN_G, COLOR_DARK_CYAN_B);
#ifdef PAL
    MENU_Locate(180, 18, 0);
#else
    MENU_Locate(180, 16, 0);
#endif
    MENU_Printf("LOCK_ON\n");
    MENU_ResetText();
}

static void stnsight_act_helper_80068420( Work *work, u_long *ot )
{
    u_short  pad_status;
    LINE_F4 *lines;
    LINE_F4 *lines2;
    TILE_1  *tiles;
    int      deltay;

    int v3;
    int v4;
    int v5;
    int v6;
    int v7;

    pad_status = work->pad->status;
    GM_CheckShukanReverse(&pad_status);

    if (GV_PauseLevel || ((GM_PlayerStatus & PLAYER_PAD_OFF) != 0))
    {
        pad_status = 0;
    }

    v3 = -work->root_ctrl->turn.vx;
    v4 = 5 * (v3 / 32 / 5);
#ifdef PAL
    v5 = 16 * (v3 / 32 % 5) / 5 + 128;
#else
    v5 = 16 * (v3 / 32 % 5) / 5 + 112;
#endif

#ifdef PAL
    while (v5 >= 35)
#else
    while (v5 >= 31)
#endif
    {
        v5 -= 16;
        v4 += 5;
    }

    v6 = v5 + 16;
    v7 = v4 - 5;

    if (abs(v3) != 512)
    {
        if (abs(work->delay) < 8)
        {
            if ((pad_status & PAD_UP) != 0)
            {
                work->delay--;
            }
            if ((pad_status & PAD_DOWN) != 0)
            {
                work->delay++;
            }
        }
    }

    if (abs(work->deltax) < 8)
    {
        if ((pad_status & PAD_LEFT) != 0)
        {
            work->deltax--;
        }

        if ((pad_status & PAD_RIGHT) != 0)
        {
            work->deltax++;
        }
    }

    lines = work->lines2[GV_Clock];
    lines2 = work->lines1[GV_Clock];
    tiles = work->tiles[GV_Clock];
    deltay = work->delay;

    MENU_Color(104, 111, 116);

#ifdef PAL
    for (; v6 < 240; v6 += 16, v7 -= 5)
#else
    for (; v6 < 210; v6 += 16, v7 -= 5)
#endif
    {
        MENU_Locate(40, v6 - 2, 1);

        if ((GM_PlayerStatus & PLAYER_NOT_SIGHT) == 0)
        {
            if (abs(v7) < 10)
            {
                if (v7 < 0)
                {
                    MENU_Printf("-0%d", -v7);
                }
                else
                {
                    MENU_Printf("0%d", v7);
                }
            }
            else
            {
                MENU_Printf("%d", v7);
            }
        }

        lines->y0 = v6 - 1;
        lines->y1 = v6 + 1;
        lines->y3 = v6;
        lines->y2 = v6;
        addPrimEX( ot, lines );
        lines++;

        if (v7 != 10 * (v7 / 10))
        {
            continue;
        }

        tiles->y0 = v6 + deltay;

        addPrimEX( ot, tiles );
        tiles++;

#ifdef PAL
        lines2->y0 = (lines2->y1 = v6 + deltay - 4);
        lines2->y2 = (lines2->y3 = v6 + deltay + 4);
#else
        lines2->y1 = v6 + deltay - 4;
        lines2->y0 = v6 + deltay - 4;
        lines2->y3 = v6 + deltay + 4;
        lines2->y2 = v6 + deltay + 4;
#endif
        addPrimEX( ot, lines2 );
        lines2++;

        lines2->y0 = v6 + deltay - 4;
        lines2->y1 = v6 + deltay + 4;
        addPrimEX( ot, lines2 );
        lines2++;
    }
}

static void stnsight_act_helper_80068798( Work *work, u_long *ot )
{
    LINE_F4 *lines = work->lines4[GV_Clock];
    DVECTOR *pos = work->pos;
    int      dy = work->delay;
    int      dx = work->deltax;
    short    dy2 = dx;
#ifdef PAL
    unsigned int buf;
#else
    short    buf;
#endif

    setXY4( lines, pos[0].vx, pos[0].vy, pos[1].vx, pos[1].vy,
           pos[2].vx, pos[2].vy, pos[3].vx, pos[3].vy );
    buf = ( work->delay < 0 ) ? dy : 0;
    addXY0( lines, dy2, buf );
    addXY1( lines, dy2, buf );
    addXY2( lines, dy2, buf );
    addXY3( lines, dy2, buf );
    addPrimEX( ot, lines );
    lines++;

    setXY2( lines, pos[3].vx, pos[3].vy, pos[4].vx, pos[4].vy );
    addXY0( lines, dy2, buf );
    addXY1( lines, dy2, buf );
    addPrimEX( ot, lines );
    lines++;

    setXY4( lines, pos[5].vx, pos[5].vy, pos[6].vx, pos[6].vy,
           pos[7].vx, pos[7].vy, pos[8].vx, pos[8].vy );
    buf = ( work->delay > 0 ) ? dy : 0 ;
    addXY0( lines, -dy2, buf );
    addXY1( lines, -dy2, buf );
    addXY2( lines, -dy2, buf );
    addXY3( lines, -dy2, buf );
    addPrimEX( ot, lines );
}

/* ミサイル照準セット */
#ifdef PAL
#define RECT_Y_TOP  114
#define RECT_Y_BOTTOM 142
#define RECT_TEXT_Y 143
#else
#define RECT_Y_TOP  98
#define RECT_Y_BOTTOM 126
#define RECT_TEXT_Y 127
#endif

static void SetMissileRect( Work *work, u_long *ot )
{
    LINE_F4        *lines;
    DVECTOR         sxy;
    long            p, flag;
    int             x, sx;
    int             y, sy;

    if (amissile_alive_8009F490 != 0)
    {
        if (++work->sight_time < 28)
        {
            return;
        }

        lines = work->lines3[GV_Clock];

        DG_Clip(&DG_Chanl(0)->clip_rect, DG_Chanl(0)->screen);
        SetRotMatrix(&DG_Chanl(0)->eye_inv);
        SetTransMatrix(&DG_Chanl(0)->eye_inv);
        RotTransPers(&svector_8009F494, (long *)&sxy, &p, &flag);

        sx = sxy.vx;
        sy = sxy.vy;

        x = sx + 160;
#ifdef PAL
        y = sy + 128;
#else
        y = sy + 112;
#endif

#ifdef PAL
        if (x >= (unsigned)FRAME_WIDTH || y < 0 || y >= 224)
#else
        if (x >= (unsigned)FRAME_WIDTH || y < 0 || y >= FRAME_HEIGHT)
#endif
        {
            return;
        }

#ifdef PAL
        lines->x0 = lines->x3 = sx + 159;
        lines->x1 = lines->x2 = sx + 141;
        lines->y0 = lines->y1 = sy + RECT_Y_TOP;
        lines->y2 = lines->y3 = sy + RECT_Y_BOTTOM;
#else
        lines->x3 = sx + 159;
        lines->x0 = sx + 159;
        lines->x2 = sx + 141;
        lines->x1 = sx + 141;
        lines->y1 = sy + RECT_Y_TOP;
        lines->y0 = sy + RECT_Y_TOP;
        lines->y3 = sy + RECT_Y_BOTTOM;
        lines->y2 = sy + RECT_Y_BOTTOM;
#endif
        addPrimEX( ot, lines );
        lines++;

#ifdef PAL
        lines->x0 = lines->x3 = sx + 161;
        lines->x1 = lines->x2 = sx + 179;
        lines->y0 = lines->y1 = sy + RECT_Y_TOP;
        lines->y2 = lines->y3 = sy + RECT_Y_BOTTOM;
#else
        lines->x3 = sx + 161;
        lines->x0 = sx + 161;
        lines->x2 = sx + 179;
        lines->x1 = sx + 179;
        lines->y1 = sy + RECT_Y_TOP;
        lines->y0 = sy + RECT_Y_TOP;
        lines->y3 = sy + RECT_Y_BOTTOM;
        lines->y2 = sy + RECT_Y_BOTTOM;
#endif
        addPrimEX( ot, lines );

        MENU_Locate(sx + 141, sy + RECT_TEXT_Y, 0);
        MENU_Color(29, 41, 41);

        if ((GM_PlayerStatus & PLAYER_NOT_SIGHT) == 0)
        {
            MENU_Printf("%d %d\n", ((u_short)svector_8009F494.vx << 16) >> 20,
                        ((u_short)svector_8009F494.vy << 16) >> 20);
        }
    }
    else
    {
        work->sight_time = 0;
    }
}

static void stnsight_act_helper_80068BF4( Work *work, u_long *ot )
{
    int             x;
    int             s0;
    int             s2 = 24;
    int             v1;
    unsigned short *s4 = DG_ChanlTime;
    int             uVar9 = s4[0];
    POLY_G4        *poly = work->bg_prim[GV_Clock]; // s5

    ++s4;
    for (x = N_ChanlPerfMax - 1; x > 0; --x)
    {
        s0 = (*s4++ - uVar9) & 0xffff;

        if (s0 > 0x1ff)
        {
            s0 = 0x1ff;
        }

        s0 /= 10;
        v1 = s2 + s0;

        if (v1 > 240)
        {
            break;
        }

        poly->x0 = poly->x2 = s2;
        poly->x1 = poly->x3 = v1;

        addPrimEX( ot, poly );

        s2 += s0 + 1;
        poly++;
    }
}

static void Act( Work *work )
{
    u_long *ot;
    int     iVar3;
    int     iVar4;
    int     local_20[2];
    u_short pad_status;

    if (work->enable_time > 0)
    {
        if (!GV_PauseLevel)
        {
            work->enable_time--;
        }

        return;
    }

    if (work->sight == 0)
    {
        work->sight = NewSight(STINGER_SIGHT, STINGER_SIGHT, &word_800AB8EC, IT_Scope, NULL);
    }

    if (work->sgtrect == 0)
    {
        local_20[0] = COLOR_DARK_CYAN;
        local_20[1] = COLOR_BRIGHT_RED;
        work->sgtrect = NewSgtRect3(&word_800AB8EC, 1, local_20, 1);
    }

    ot = DG_ChanlOTag(1);

    stnsight_act_helper_80068420(work, ot);
    stnsight_act_helper_80068798(work, ot);
    SetMissileRect(work, ot);
    stnsight_act_helper_80068BF4(work, ot);
    stnsight_act_helper_8006837C(work);
    MENU_ResetText();

    if (GV_PauseLevel != 0)
    {
        return;
    }

    pad_status = work->pad->status;
    GM_CheckShukanReverse(&pad_status);

    iVar3 = work->delay;

    if ((iVar3 != 0) && ((pad_status & (PAD_UP | PAD_DOWN)) == 0))
    {
        iVar4 = iVar3 - 1;

        if (iVar3 < 1)
        {
            iVar4 = iVar3 + 1;
        }

        work->delay = iVar4;
    }

    iVar3 = work->deltax;

    if ((iVar3 != 0) && ((pad_status & (PAD_LEFT | PAD_RIGHT)) == 0))
    {
        iVar4 = iVar3 - 1;

        if (iVar3 < 1)
        {
            iVar4 = iVar3 + 1;
        }

        work->deltax = iVar4;
    }
}

/*---------------------------------------------------------------------------*/

static void Die( Work *work )
{
    if (work->lines1[0])
    {
        GV_DelayedFree(work->lines1[0]);
    }

    if (work->tiles[0])
    {
        GV_DelayedFree(work->tiles[0]);
    }

    if (work->lines3[0])
    {
        GV_DelayedFree(work->lines3[0]);
    }

    if (work->lines4[0])
    {
        GV_DelayedFree(work->lines4[0]);
    }

    if (work->bg_prim[0])
    {
        GV_DelayedFree(work->bg_prim[0]);
    }

    word_800AB8EC = 0;
}

/*---------------------------------------------------------------------------*/

static int stnsight_init_helper_helper_80068F74( Work *work )
{
    LINE_F4 *lines;
    TILE_1  *tiles;
    int      count;

    work->lines1[0] = lines = GV_Malloc(sizeof(LINE_F4) * 56);

    if (!lines)
    {
        return -1;
    }

    work->lines1[1] = lines + 14;
    work->lines2[0] = lines + 28;
    work->lines2[1] = lines + 42;

    work->tiles[0] = tiles = GV_Malloc(sizeof(TILE_1) * 14);

    if (!tiles)
    {
        return -1;
    }

    work->tiles[1] = tiles + 7;

    for (count = 0; count < 14; count++)
    {
        *(int *)&lines->r0 = COLOR_DARK_CYAN;
        lines->x3 = 18;
        lines->x0 = 18;
        lines->x2 = 41;
        lines->x1 = 41;
        setLineF4(lines);
        lines++;

        *(int *)&lines->r0 = COLOR_DARK_CYAN;
        lines->x1 = 18;
        lines->x0 = 18;
        setLineF2(lines);
        lines++;
    }

    for (count = 0; count < 28; count++)
    {
        *(int *)&lines->r0 = COLOR_DARK_CYAN;
        lines->x2 = 42;
        lines->x1 = 42;
        lines->x0 = 42;
        lines->x3 = 45;
        setLineF4(lines);
        lines++;
    }

    tiles = work->tiles[0];

    for (count = 0; count < 14; count++)
    {
        *(int *)&tiles->r0 = COLOR_LIGHT_GREEN;
        tiles->x0 = 47;
        setTile1(tiles);
        tiles++;
    }

    return 0;
}

static int stnsight_init_helper_helper_80069100( Work *work )
{
    LINE_F4 *lines;
    int      count;

    work->lines3[0] = lines = GV_Malloc(sizeof(LINE_F4) * 4);

    if (!lines)
    {
        return -1;
    }

    work->lines3[1] = lines + 2;

    for (count = 0; count < 4; count++)
    {
        *(int *)&lines->r0 = COLOR_DARK_CYAN;
        setLineF4(lines);
        lines++;
    }

    return 0;
}

static int stnsight_init_helper_helper_80069184( Work *work )
{
    LINE_F4 *lines;
    int      count;

    work->lines4[0] = lines = GV_Malloc(sizeof(LINE_F4) * 6);

    if (!lines)
    {
        return -1;
    }

    work->lines4[1] = lines + 3;

    for (count = 0; count < 2; count++)
    {
        *(int *)&lines->r0 = COLOR_STONE_GRAY;
        setLineF4(lines);
        lines++;

        *(int *)&lines->r0 = COLOR_STONE_GRAY;
        setLineF2(lines);
        lines++;

        *(int *)&lines->r0 = COLOR_STONE_GRAY;
        setLineF4(lines);
        lines++;
    }

    return 0;
}

static int stnsight_init_helper_helper_80069234( Work *work )
{
    POLY_G4 *polys;
    int      count;

    work->bg_prim[0] = polys = GV_Malloc(sizeof(POLY_G4) * 64);

    if (!polys)
    {
        return -1;
    }

    work->bg_prim[1] = polys + 32;

    for (count = 0; count < 64; count++)
    {
        *(int *)&polys->r0 = COLOR_DARK_CYAN;
        *(int *)&polys->r1 = COLOR_DARK_CYAN;
        *(int *)&polys->r2 = COLOR_DARK_CYAN;
        *(int *)&polys->r3 = COLOR_DARK_CYAN;
        setPolyG4(polys);
        setSemiTrans(polys, 1);
#ifdef PAL
        polys->y1 = 22;
        polys->y0 = 22;
        polys->y3 = 28;
        polys->y2 = 28;
#else
        polys->y1 = 20;
        polys->y0 = 20;
        polys->y3 = 25;
        polys->y2 = 25;
#endif
        polys++;
    }

    return 0;
}

static int GetResources( Work *work, CONTROL *root_ctrl )
{
    if (stnsight_init_helper_helper_80068F74(work) < 0)
    {
        return -1;
    }

    if (stnsight_init_helper_helper_80069100(work) < 0)
    {
        return -1;
    }

    if (stnsight_init_helper_helper_80069184(work) < 0)
    {
        return -1;
    }

    if (stnsight_init_helper_helper_80069234(work) < 0)
    {
        return -1;
    }

#ifdef PAL
    work->pos[0].vx = 147;
    work->pos[0].vy = 133;
    work->pos[1].vx = 147;
    work->pos[1].vy = 118;
    work->pos[2].vx = 159;
    work->pos[2].vy = 130;
    work->pos[3].vx = 171;
    work->pos[3].vy = 118;
    work->pos[4].vx = 171;
    work->pos[4].vy = 133;
    work->pos[5].vx = 144;
    work->pos[5].vy = 137;
    work->pos[6].vx = 144;
    work->pos[6].vy = 140;
    work->pos[7].vx = 174;
    work->pos[7].vy = 140;
    work->pos[8].vx = 174;
    work->pos[8].vy = 137;
#else
    work->pos[0].vx = 147;
    work->pos[0].vy = 117;
    work->pos[1].vx = 147;
    work->pos[1].vy = 104;
    work->pos[2].vx = 159;
    work->pos[2].vy = 116;
    work->pos[3].vx = 171;
    work->pos[3].vy = 104;
    work->pos[4].vx = 171;
    work->pos[4].vy = 117;
    work->pos[5].vx = 144;
    work->pos[5].vy = 120;
    work->pos[6].vx = 144;
    work->pos[6].vy = 123;
    work->pos[7].vx = 174;
    work->pos[7].vy = 123;
    work->pos[8].vx = 174;
    work->pos[8].vy = 120;
#endif
    work->pad = GV_PadData;
    work->deltax = 0;
    work->delay = 0;
    work->root_ctrl = root_ctrl;
    work->sight_time = 0;
    work->lockon_time = 0;
    work->sight = NULL;
    work->sgtrect = NULL;
    work->enable_time = 8;

    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewStnSight( CONTROL *root_ctrl )
{
    Work *work;

    if (word_800AB8EC != 0)
    {
        return NULL;
    }

    work = GV_NewActor(GV_ACTOR_AFTER2, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, Act, Die, "stnsight.c");

        if (GetResources(work, root_ctrl) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }

        word_800AB8EC = 1;
    }

    return (void *)work;
}
