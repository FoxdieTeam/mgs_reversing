#define __MENU_MENUMAN_C__
#include "menuman.h"

#include <stdio.h>
#include "mgstype.h"
#include "radar.h"
#include "mts.h"        // for fprintf
#include "libgv.h"
#include "libdg.h"
#include "libgcl.h"
#include "game.h"

static u_char SECTION(".bss") PrimBuffer[2][8192];

MenuWork SECTION(".bss") Work;

extern int MENU_PrimUse;

extern GV_PAD *GM_CurrentPadData;
GV_PAD        *GM_CurrentPadData;

void menu_texture_init(MenuWork *work);
void menu_radar_init(MenuWork *work);
void menu_radio_init(MenuWork *work);
void menu_item_init(MenuWork *work);
void menu_weapon_init(MenuWork *work);
void menu_life_init(MenuWork *work);
void menu_number_init(MenuWork *work);
void menu_jimaku_init(MenuWork *work);

TInitKillFn gMenuInitFns_8009E290[] = {
    menu_texture_init,
    menu_radar_init,
    menu_radio_init,
    menu_item_init,
    menu_weapon_init,
    menu_life_init,
    menu_number_init,
    menu_jimaku_init,
    NULL};

void menu_radar_kill(MenuWork *work);
void menu_radio_kill(MenuWork *work);
void menu_item_kill(MenuWork *work);
void menu_weapon_kill(MenuWork *work);
void menu_life_kill(MenuWork *work);
void menu_number_kill(MenuWork *work);

TInitKillFn gMenuKillFns_8009E2B4[] = {
    menu_radar_kill,
    menu_radio_kill,
    menu_item_kill,
    menu_weapon_kill,
    menu_life_kill,
    menu_number_kill,
    NULL};

MenuPrim menu_prim = {0, 0, 0, {0, 0}};
TextConfig gMenuTextConfig_8009E2E4 = {0, 0, 0, 0x64808080};

static void Act(MenuWork *work)
{
    u_long *pOtStart;
    int     idx_as_flag;
    int     flag;
    int     i;

    pOtStart = (&menu_prim)->ot;
    work->pad = &GM_CurrentPadData[2];
    menu_jimaku_act(work, pOtStart);
    if ( ( !(GV_PauseLevel & GV_PAUSE_PAUSE) && (GM_LoadComplete > 0) ) &&
         ( !GM_LoadRequest ) )
    {
#ifndef PAL
        idx_as_flag = 1;
#endif
        if (GM_GameStatus >= 0)
        {
#ifdef PAL
            idx_as_flag = 1;
#endif
            flag = work->flag;
            for (i = 0; i < MENU_MODULE_MAX; i++)
            {
                if ((flag & idx_as_flag) != 0)
                {
                    work->modules[i](work, pOtStart);
                }
                idx_as_flag *= 2;
            }
        }
    }

    addPrim(pOtStart, &work->dr_env[GV_Clock]);
}

static void Die(MenuWork *work)
{
    TInitKillFn *pIter;

    pIter = gMenuKillFns_8009E2B4;
    while (*pIter)
    {
        (*pIter)(work);
        pIter++;
    }

    menu_viewer_kill(work);
}

static void InitWork(MenuWork *work)
{
    TInitKillFn *pIter;
    DRAWENV      drawEnv;

    work->state = MENU_CLOSED;
    work->unused = 0;
    work->flag = 0;

    work->prim = &menu_prim;

    menu_prim.buf[0] = PrimBuffer[0];
    menu_prim.buf[1] = PrimBuffer[1];

    DG_SetDefDrawEnv(&drawEnv, 0, 0, FRAME_WIDTH, FRAME_HEIGHT);
    drawEnv.isbg = 0;
    drawEnv.tpage = 31;
    SetDrawEnv(&work->dr_env[0], &drawEnv);

    DG_SetDefDrawEnv(&drawEnv, 320, 0, FRAME_WIDTH, FRAME_HEIGHT);
    drawEnv.isbg = 0;
    drawEnv.tpage = 31;
    SetDrawEnv(&work->dr_env[1], &drawEnv);

    menu_rpk_init_8003DD1C("item");

    pIter = &gMenuInitFns_8009E290[0];
    while (*pIter)
    {
        (*pIter)(work);
        pIter++;
    }

    menu_viewer_init(work);
}

void menuman_init_80038954(void)
{
    GV_SetNamedActor(&Work.actor, Act, Die, "menuman.c");
    InitWork(&Work);
    MENU_InitRadioTable();
}

void menuman_Reset(void)
{
    MENU_ResetCall();
    MENU_ClearRadioTable();
    MENU_SetRadarScale(4096);
    MENU_SetRadarFunc(NULL);
    Work.radar.prev_mode = 0;
    Work.radar.counter = 0;
    Work.field_2B = 0;
    Work.items.field_12_flashingAnimationFrame = 0;
    Work.weapons.field_12_flashingAnimationFrame = 0;
    menu_life_init(&Work);
}

void MENU_ResetTexture(void)
{
    menu_weapon_unknown_8003DEB0();
}

void MENU_StartDeamon(void)
{
    GV_InitActor(GV_ACTOR_MANAGER, &Work.actor, NULL);
    GV_SetNamedActor(&Work.actor, NULL, NULL, "menuman.c");
}

void menu_radio_update_helper_80038A6C(void)
{
    Work.radar.display_flag = 1;
}

void menu_radio_update_helper2_80038A7C(void)
{
    Work.radar.display_flag = 0;
}

void MENU_ResetSystem(void)
{
    if (menu_prim.next > menu_prim.end)
    {
        fprintf(-1, "!!!! MENU PRIM OVER !!!!\n");
    }

    MENU_PrimUse = menu_prim.next - menu_prim.buf[1 - GV_Clock];

    menu_prim.next = menu_prim.buf[GV_Clock];
    menu_prim.end = menu_prim.next + 0x2000;
    menu_prim.ot = DG_ChanlOTag(1);
    MENU_ResetText();
}

void MENU_Locate(int xpos, int ypos, int flags)
{
    TextConfig *config = &gMenuTextConfig_8009E2E4;

    config->xpos = xpos;
    config->ypos = ypos;
    config->flags = flags;
}

#ifdef PAL
void MENU_Color(int r, int g, int b)
{
    unsigned int color;
    unsigned int code;

    if ((gMenuTextConfig_8009E2E4.flags & TextConfig_Flags_eSemiTransparent_20) != 0)
    {
        color = MAKE_RGB(r, g, b);
        code = ((GPU_CODE_SPRT | GPU_CODE_SEMITRANS) << RGBA_A_SHIFT);
    }
    else
    {
        color = MAKE_RGB(r, g, b);
        code = ((GPU_CODE_SPRT & ~GPU_CODE_SEMITRANS) << RGBA_A_SHIFT);
    }

    gMenuTextConfig_8009E2E4.color = color | code;
}
#else
void MENU_Color(int r, int g, int b)
{
    unsigned int color;
    unsigned int code;
    TextConfig  *config = &gMenuTextConfig_8009E2E4;

    if ((config->flags & TextConfig_Flags_eSemiTransparent_20) != 0)
    {
        color = MAKE_RGB(r, g, b);
        code = ((GPU_CODE_SPRT | GPU_CODE_SEMITRANS) << RGBA_A_SHIFT);
    }
    else
    {
        color = MAKE_RGB(r, g, b);
        code = ((GPU_CODE_SPRT & ~GPU_CODE_SEMITRANS) << RGBA_A_SHIFT);
    }

    config->color = color | code;
}
#endif

void MENU_ResetText(void)
{
    TextConfig *config = &gMenuTextConfig_8009E2E4;
    config->color = MAKE_RGBA(128,128,128, GPU_CODE_SPRT);
    config->flags = 0;
}

void add_tpage(void)
{
    DR_TPAGE *pPrim; // $a0

#ifdef PAL
    /* PAL does not CSE the address of menu_prim between the read and the write of next */
    pPrim = (DR_TPAGE*)menu_prim.next;
    *(u_char **)((char *)&gMenuTextConfig_8009E2E4 - sizeof(MenuPrim)) = (u_char *)pPrim + sizeof(DR_TPAGE);
#else
    pPrim = (DR_TPAGE*)menu_prim.next;
    menu_prim.next += sizeof(DR_TPAGE);
#endif
    setDrawTPage(pPrim, 1, 1, getTPage(0, gMenuTextConfig_8009E2E4.flags >> 8, 960, 256));

    addPrim(menu_prim.ot, pPrim);
}

int MENU_Printf(const char *fmt, const char *str, int param_3, int param_4, int param_5)
{
    int          string_length;
    unsigned int free_space;
    char         string_buffer[64];

    if (menu_prim.next)
    {
        sprintf(string_buffer, (char *)fmt, str, param_3, param_4, param_5);
        free_space = menu_prim.end - menu_prim.next;
        string_length = strlen(string_buffer);
        if (string_length * 0x14 + 0x28U <= free_space)
        {
            if (gMenuTextConfig_8009E2E4.flags & TextConfig_Flags_eLargeFont_10)
            {
                _menu_number_draw_string2(&menu_prim, &gMenuTextConfig_8009E2E4,
                                          string_buffer);
            }
            else
            {
                _menu_number_draw_string(&menu_prim, &gMenuTextConfig_8009E2E4,
                                         string_buffer);
            }
            add_tpage();
        }
    }
    return gMenuTextConfig_8009E2E4.xpos;
}

int menu_draw_num(int number)
{
    if (!menu_prim.next)
    {

        return gMenuTextConfig_8009E2E4.xpos;
    }
    _menu_number_draw(&menu_prim, &gMenuTextConfig_8009E2E4, number);
    add_tpage();
    return gMenuTextConfig_8009E2E4.xpos;
}

MenuPrim *MENU_GetPrimInfo(void)
{
    return &menu_prim;
}

// specifically an enemy life bar
void MENU_DrawBar(int xpos, int ypos, int rest, int now, MENU_BAR_CONF *bconf)
{
    GM_GameStatus |= STATE_SHOW_LIFEBAR;
    draw_life_8003F464(&menu_prim, xpos, ypos, rest, now, 1024, bconf);
    add_tpage();
}

void MENU_DrawBar2(int ypos, int rest, int now, int max, MENU_BAR_CONF *bconf)
{
    draw_life_defaultX_8003F408(&menu_prim, ypos, rest, now, max, bconf);
}
