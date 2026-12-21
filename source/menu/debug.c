#include "menuman.h"

#include "mgstype.h"
#include "radio.h"
#include "game.h"
#include "libgv.h"
#include "libdg.h"
#include "mts.h"

extern M_Sys MemorySystems[ MAX_MEMSYS ];
extern DG_TEX  TexSets[DG_MAX_TEXTURES];

unsigned char SECTION(".sbss") menu_current_debug_screen_800ABB20;
unsigned char SECTION(".sbss") dword_800ABB21;
short         SECTION(".sbss") word_800ABB22;
DG_TEX       *SECTION(".sbss") dword_800ABB24;

STATIC int menu_draw_mem_debug(MenuWork *work, u_long *ot)
{
    M_Sys   *sys;
    LINE_F2 *pLine;
    int     i;
    M_Unit  *unit;
    int     heap_size;
    char    *alloc_start;
    LINE_G4 *pLine2;
    int     alloc_len;
    int     alloc_len2;
    int     used;
    int     n_units;
    int     color;
    int     allocated;
    int     size;
    int     x1;
#ifdef PAL
    int     pad[2];
#endif

    sys = MemorySystems;

    NEW_PRIM(pLine, work);
    setXY2(pLine, 272, 120, 272, 168);

    LSTORE(0xFF0000, &pLine->r0);

    setLineF2(pLine);
    addPrim(ot, pLine);

    used = 1;
    for (i = 0; i < 3; i++, sys++)
    {
        size = sys->end - sys->start;
        unit = sys->units;
        heap_size = size;

        if (heap_size == 0)
        {
            continue;
        }

        allocated = 0;

        for (n_units = sys->n_units; n_units > 0; n_units--, unit++)
        {
            alloc_start = unit->addr;

            if (unit->addr_ptr == FREE_UNIT)
            {
                continue;
            }

            if (unit->addr_ptr == VOID_UNIT)
            {
                color = 0xFFFFFF;

                while (unit[1].addr_ptr == VOID_UNIT && n_units > 2)
                {
                    unit++;
                    n_units--;
                }
            }
            else
            {
                color = 0xFF00;

                while (unit[1].addr_ptr >= USED_UNIT && n_units > 2)
                {
                    unit++;
                    n_units--;
                }
            }

            alloc_len = (alloc_start - (char *)sys->start) * 240;
            alloc_len = (alloc_len / heap_size) + 32;

            x1 = 120 + i * 16;

            size = (char *)unit[1].addr - alloc_start;

            alloc_len2 = ((char *)unit[1].addr - (char *)sys->start) * 240;
            alloc_len2 = (alloc_len2 / heap_size) + 32;

            if (used < 256)
            {
                NEW_PRIM(pLine2, work);
                setXY4(pLine2, alloc_len, x1, alloc_len2, x1, alloc_len2, 134 + i * 16, alloc_len, 134 + i * 16);
                LSTORE(0, &pLine2->r0);
                LSTORE(color, &pLine2->r1);
                LSTORE(color, &pLine2->r2);
                LSTORE(0, &pLine2->r3);

                setLineG4(pLine2);
                addPrim(ot, pLine2);
            }

            allocated += size;
            used++;
        }

        menu_number_draw(work, ot, 300, 168 - ((3 - i) * 12), (allocated * 100) / heap_size, 1);
    }

    return used;
}

STATIC short word_800AB660 = 0;
STATIC short word_800AB662 = 0;
STATIC int   dword_800AB664 = 0;
STATIC int   dword_800AB668 = 0;
STATIC short word_800AB66C = 0;
STATIC short word_800AB66E = 0;
STATIC int   dword_800AB670 = 0;

STATIC int menu_draw_pow_debug(MenuWork *work, u_long *ot)
{
#ifdef PAL
    int             prims_used, right, bottom, idx, i;
#else
    int             prims_used, left, right, bottom, idx, i;
#endif
    unsigned short *pCount;
    unsigned        first_count;
    LINE_G4        *pLine;
    unsigned short  delta;
    LINE_G2        *pLine2;

    prims_used = 0;

    pCount = DG_ChanlTime;
    first_count = *pCount++;

#ifdef PAL
    i = 0;
    bottom = 136;

    for (idx = N_ChanlPerfMax - 1; idx > 0; idx--)
    {
        right = (*pCount++ - first_count) & 0xFFFF;

        if (right > 511)
        {
            right = 511;
        }
        right = right * 240 / 512;

        // Draw top blue bar
        NEW_PRIM(pLine, work);

        setXY4(pLine, i + 32, bottom, right + 32, 136, right + 32, 150, i + 32, bottom + 14);

        LSTORE(0, &pLine->r0);
        LSTORE(0xFF0000, &pLine->r1);
        LSTORE(0xFF0000, &pLine->r2);
        LSTORE(0, &pLine->r3);

        setLineG4(pLine);
        addPrim(ot, pLine);
        prims_used++;

        bottom = 136; // to get a match
        i = right;
    }
#else
    left = 0;
    bottom = 136;

    for (idx = N_ChanlPerfMax - 1; idx > 0; idx--)
    {
        right = (*pCount++ - first_count) & 0xFFFF;

        if (right > 511)
        {
            right = 511;
        }
        right = right * 240 / 512;

        // Draw top blue bar
        NEW_PRIM(pLine, work);

        setXY4(pLine, left + 32, bottom, right + 32, 136, right + 32, 150, left + 32, bottom + 14);

        LSTORE(0, &pLine->r0);
        LSTORE(0xFF0000, &pLine->r1);
        LSTORE(0xFF0000, &pLine->r2);
        LSTORE(0, &pLine->r3);

        setLineG4(pLine);
        addPrim(ot, pLine);
        prims_used++;

        bottom = 136; // to get a match
        left = right;
    }
#endif

    if (GV_PadData[1].press & PAD_L1)
    {
        dword_800AB668 = (dword_800AB668 + 1) % N_ChanlPerfMax;
        dword_800AB664 = 0;
        word_800AB660 = 0;
    }

    if (dword_800AB668 == 0)
    {
        delta = DG_ChanlTime[N_ChanlPerfMax - 1] - DG_ChanlTime[1];
    }
    else
    {
#ifdef PAL
        right = DG_ChanlTime[dword_800AB668];
        delta = right - DG_ChanlTime[dword_800AB668 - 1];
#else
        delta = DG_ChanlTime[dword_800AB668] - DG_ChanlTime[dword_800AB668 - 1];
#endif
        menu_number_draw(work, ot, 270, 168, dword_800AB668, 1);
    }

    dword_800AB664 += delta;
    if (++word_800AB660 >= 128)
    {
        word_800AB662 = dword_800AB664 / word_800AB660;
        word_800AB660 = 0;
        dword_800AB664 = 0;
    }

    menu_number_draw(work, ot, 300, 168, word_800AB662, 1);
    dword_800AB670 += (unsigned short)(DG_ChanlTime[N_ChanlPerfMax - 1] - first_count);

    if (++word_800AB66C >= 128)
    {
        word_800AB66E = dword_800AB670 / word_800AB66C;
        word_800AB66C = 0;
        dword_800AB670 = 0;
    }

    menu_number_draw(work, ot, 240, 168, word_800AB66E, 1);
    menu_number_draw(work, ot, 300, 144,
                     (unsigned short)(DG_ChanlTime[N_ChanlPerfMax - 1] - first_count), 1);

    right = (unsigned short)(DG_EndTime - first_count);
    if (right > 511)
    {
        right = 511;
    }
    right = right * 240 / 512;

    bottom = 152; // to get a match
    i = 32;       // to get a match
    right += 32;

    // Draw bottom red bar
    NEW_PRIM(pLine, work);

#ifdef PAL
    setXY4(pLine, i, bottom, right, bottom, right, 166, i, 166);
#else
    setXY4(pLine, 32, 152, right, 152, right, 166, 32, 166);
#endif

    LSTORE(0, &pLine->r0);
    LSTORE(0xFF, &pLine->r1);
    LSTORE(0xFF, &pLine->r2);
    LSTORE(0, &pLine->r3);

    setLineG4(pLine);
    addPrim(ot, pLine);
    prims_used++;

    menu_number_draw(work, ot, 300, 156, (unsigned short)(DG_EndTime - first_count), 1);

    // Draw vertical bars
    for (i = 0; i <= 240; i += 24)
    {
        NEW_PRIM(pLine2, work);
        bottom = 132; // to get a match

        setXY2(pLine2, i + 32, 132, i + 32, 164);

        // Red for centre bar otherwise green
        if (i == 120)
        {
            LSTORE(0xFF, &pLine2->r0);
        }
        else
        {
            LSTORE(0xFF00, &pLine2->r0);
        }
        LSTORE(0, &pLine2->r1);

        setLineG2(pLine2);
        addPrim(ot, pLine2);
        prims_used++;
    }

    return prims_used;
}

STATIC int menu_draw_ply_debug(MenuWork *work, u_long *ot)
{
    u_long       *chnlOt;
    int           numOTEntries;
    u_long       *otMin;
    u_long       *curPrim;
    int           primCount;
    int           totalprimCount;

    LINE_F2      *lineF2;
    LINE_G4      *lineG4;
    int           x_0_1;
    int           y_0_1;
    int           x_2_3;
    int           y_2_3;

    int           i;

    int           returnVal;

    totalprimCount = 0;
    returnVal = 0;
    y_0_1 = 0xa8;
    y_2_3 = 0xa8;

    chnlOt = DG_Chanl(0)->ot[1 - GV_Clock];
    numOTEntries = DG_Chanl(0)->ot_size - 4;

    NEW_PRIM(lineF2, work);

    setXY2(lineF2, 0x20, 0x76, 0x110, 0x76);
    LSTORE(0x800000, &lineF2->r0);
    setLineF2(lineF2);
    addPrim(ot, lineF2);

    for (i = 0; i < 16; i++)
    {
        otMin = chnlOt + (i << numOTEntries);
        for (curPrim = chnlOt + ((i + 1) << numOTEntries), primCount = 0;
             (otMin < curPrim) || (curPrim < chnlOt); curPrim = nextPrim(curPrim))
        {
            if (getlen(curPrim) != 0)
            {
                primCount++;
            }
        }

        totalprimCount += primCount;
        x_0_1 = i * 15;
        x_2_3 = x_0_1 + 13;
        x_0_1 += 32;
        x_2_3 += 32;

        if (primCount > 0)
        {
            primCount = primCount / 2;

            if (primCount > 176)
            {
                primCount = 176;
            }

            NEW_PRIM(lineG4, work);
            setXY4(lineG4, x_0_1, y_0_1, x_0_1, y_0_1 - primCount, x_2_3, y_2_3 - primCount, x_2_3, y_2_3);
            LSTORE(0, &lineG4->r0);
            LSTORE(0xff00, &lineG4->r1);
            returnVal++;
            LSTORE(0xff00, &lineG4->r2);
            LSTORE(0, &lineG4->r3);
            setLineG4(lineG4);
            addPrim(ot, lineG4);
        }
        else
        {
            NEW_PRIM(lineG4, work);
            setXY4(lineG4, x_0_1, y_0_1, x_0_1, y_0_1, x_2_3, y_2_3, x_2_3, y_2_3);
            LSTORE(0, &lineG4->r0);
            LSTORE(0xff0000, &lineG4->r1);
            LSTORE(0xff0000, &lineG4->r2);
            LSTORE(0, &lineG4->r3);
            setLineG4(lineG4);
            addPrim(ot, lineG4);
        }
    }

    menu_number_draw(work, ot, 0x110, 0x9c, totalprimCount, 1);

    return returnVal;
}

STATIC int menu_draw_obj_debug(MenuWork *work, u_long *ot)
{
    DG_OBJS **ppQueue;
    DG_OBJS  *pObjs;
    DG_OBJ   *pObj;
    LINE_G2  *pLine;
    LINE_G4  *pLine2;
    int       object_count;
    int       num_models;
    int       total;
    int       clip;

    unsigned int color;
    int          lhs;
    int          rhs;
    int          returnVal;
#ifdef PAL
    int          new_var;
#endif
    int          last_color;

    int bottom, top;

    rhs = 0;
    lhs = 0;

    top = 152;
    last_color = 0;
    returnVal = 0;

    clip = 0;
    total = 0;

    object_count = DG_Chanl(0)->objs_index;
    ppQueue = DG_Chanl(0)->queue;

    for (; object_count > 0; object_count--)
    {
        pObjs = *ppQueue++;

        NEW_PRIM(pLine, work);
        setXY2(pLine, rhs + 32, top - 6, rhs + 32, top + 19);

        LSTORE(0xFF0000, &pLine->r0);
        LSTORE(0, &pLine->r1);

        setLineG2(pLine);
        addPrim(ot, pLine);

        pObj = pObjs->objs;
        for (num_models = pObjs->n_models; num_models > 0; num_models--)
        {
            rhs++;

#ifdef PAL
            if (pObj->bound_mode)
            {
                color = 0xFF00;
            }
            else
            {
                color = 0xFF;
                clip++;
            }
#else
            color = 0xFF00;

            if (pObj->bound_mode == 0)
            {
                color = 0xFF;
                clip++;
            }
#endif

            if (last_color == 0)
            {
                last_color = color;
            }

            bottom = 152;

            if (color != last_color)
            {
                NEW_PRIM(pLine2, work);

                setXY4(pLine2, lhs + 32, top, rhs + 32, bottom, rhs + 32, 165, lhs + 32, top + 13);
#ifdef PAL
                top = 152;
#else
                top = bottom;
#endif

                LSTORE(0, &pLine2->r0);
                LSTORE(last_color, &pLine2->r1);
                LSTORE(last_color, &pLine2->r2);
                LSTORE(0, &pLine2->r3);

                setLineG4(pLine2);
                addPrim(ot, pLine2);

                returnVal++;
                lhs = rhs;
                last_color = color;
            }

            pObj++;
            total++;
        }
    }

    bottom = 152;

    if (lhs != rhs)
    {
        NEW_PRIM(pLine2, work);
#ifdef PAL
        new_var = lhs + 32;
        returnVal++;

        setXY4(pLine2, new_var, top, rhs + 32, bottom, rhs + 32, 165, (bottom = new_var), top + 13);
#else
        returnVal++;

        setXY4(pLine2, lhs + 32, top, rhs + 32, bottom, rhs + 32, 165, (bottom = lhs + 32) /* to get a match */,
               top + 13);
#endif

        LSTORE(0, &pLine2->r0);
        LSTORE(last_color, &pLine2->r1);
        LSTORE(last_color, &pLine2->r2);
        LSTORE(0, &pLine2->r3);

        setLineG4(pLine2);
        addPrim(ot, pLine2);
    }

    MENU_Locate(300, 128, 0x1);
    MENU_Printf("TOTAL %d\n", total);
    MENU_Printf("CLIP %d\n", clip);

    return returnVal;
}

STATIC int menu_draw_tex_debug(MenuWork *work, u_long *ot)
{
    const int textureRecsCount = DG_MAX_TEXTURES;
#ifdef PAL
    int       x0, y0;
#else
    short     x0, y0;
#endif
    int       i;
    DG_TEX   *iterTex;
    POLY_FT4 *pPoly;
    int       width, height;
    int       offx, offy;
    int       direction;

    iterTex = dword_800ABB24;
    direction = 0;
    if (GV_PadData[0].status & PAD_RIGHT)
    {
        direction = 1;
    }
    else if (GV_PadData[0].status & PAD_LEFT)
    {
        direction = -1;
    }
    else
    {
        word_800ABB22 = -1;
    }
    if (direction != 0)
    {
        if (word_800ABB22 <= 0)
        {
            for (i = textureRecsCount; i > 0; i--)
            {
                iterTex += direction;
                if (iterTex == &TexSets[textureRecsCount])
                {
                    iterTex -= textureRecsCount;
                }
                if (iterTex < &TexSets[0])
                {
                    iterTex = &TexSets[textureRecsCount - 1];
                }
                if (iterTex->id != 0)
                {
                    break;
                }
            }
            if (word_800ABB22 < 0)
            {
                word_800ABB22 = 10;
            }
            else if (word_800ABB22 == 0)
            {
                word_800ABB22 = 2;
            }
        }
        word_800ABB22--;
    }

    if (iterTex->id == 0)
    {
        return 0;
    }

    dword_800ABB24 = iterTex;

    MENU_Locate(300, 128, 1);
    MENU_Printf("No %d\n", iterTex - TexSets);
    MENU_Printf("ID %d\n", iterTex->id);
    MENU_Printf("COL %d\n", iterTex->col);
    MENU_Printf("x %d y %d\n", iterTex->off_x, iterTex->off_y);
    MENU_Printf("w %d h %d\n", iterTex->w + 1, iterTex->h + 1);

    NEW_PRIM(pPoly, work);

    LSTORE(0x808080, &pPoly->r0);

    setPolyFT4(pPoly);

    pPoly->clut = iterTex->clut;
    pPoly->tpage = iterTex->tpage;

    width = iterTex->w;
    height = iterTex->h;
    offx = iterTex->off_x;
    offy = iterTex->off_y;

    x0 = (319 - width) / 2;
    y0 = (239 - height) / 2;

    pPoly->x0 = x0;
    pPoly->y0 = y0;
    pPoly->y1 = y0;
    pPoly->x1 = x0 + width;
    pPoly->x2 = x0;
    pPoly->y2 = y0 + height;
#ifdef PAL
    pPoly->x3 = x0 + width;
    pPoly->y3 = y0 + height;
#else
    pPoly->y3 = y0 + height;
    pPoly->x3 = x0 + width;
#endif
    setUVWH(pPoly, offx, offy, width, height);

    addPrim(ot, pPoly);
    return 1;
}

typedef int (*TMenuDebugFn)(MenuWork *, u_long *);

TMenuDebugFn menu_debug_screens_8009E730[] = {
    menu_draw_mem_debug,
    menu_draw_pow_debug,
    menu_draw_ply_debug,
    menu_draw_obj_debug,
    menu_draw_tex_debug
};

int MENU_PrimUse = 0;

char *menu_debug_screen_labels_8009E744[] = {
    "",
    "mem",
    "pow",
    "ply",
    "obj",
    "tex",
};

void menu_viewer_act(MenuWork *work, u_long *ot)
{
    mts_read_pad(2);
    if (GM_GameStatus & STATE_VIEW_LOAD)
    {
        menu_draw_pow_debug(work, ot);
        return;
    }
    if (!(GM_PlayerStatus & PLAYER_MENU_DISABLE) && GV_PauseLevel != 0 &&
        (GV_PadData[0].press & PAD_L1))
    {
        if (menu_current_debug_screen_800ABB20 == 5)
        {
            GV_PauseLevel &= ~GV_PAUSE_MENU;
        }
        menu_current_debug_screen_800ABB20++;
        if (menu_current_debug_screen_800ABB20 == 6)
        {
            menu_current_debug_screen_800ABB20 = 0;
        }
        if (menu_current_debug_screen_800ABB20 == 5)
        {
            GV_PauseLevel |= GV_PAUSE_MENU;
        }
    }
    else if (menu_current_debug_screen_800ABB20 != 0)
    {
        MENU_Locate(300, 8, 1);
        menu_draw_num((MENU_PrimUse * 100) / 8192);
        MENU_Locate(300, 112, 1);
        MENU_Printf(menu_debug_screen_labels_8009E744[menu_current_debug_screen_800ABB20]);
        menu_debug_screens_8009E730[menu_current_debug_screen_800ABB20 - 1](work, ot);
    }
}

void menu_viewer_init(MenuWork *work)
{
    menu_current_debug_screen_800ABB20 = 0;
    dword_800ABB24 = TexSets;
    word_800ABB22 = -1;
}

void menu_viewer_kill(MenuWork *work)
{
    menu_current_debug_screen_800ABB20 = 0;
    return;
}
