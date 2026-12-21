#include <stdio.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "mgstype.h"
#include "menuman.h"
#include "libgv.h"
#include "libgcl.h"
#include "game.h"
#include "menu/radio.h"

// TODO: Move to correct header
// Functions of signature TMenuItemUnknownFn:
void panel_move_minus(Menu_Item_Unknown *a1, int a2);
void panel_move_plus(Menu_Item_Unknown *a1, int a2);

// menu related?

STATIC PANEL_CONF *dword_800AB584 = NULL;

extern int dword_8009E544[];

u_long     SECTION(".sbss") tex_used_flag;
u_long     SECTION(".sbss") tex_current_flag;
int        SECTION(".sbss") zoom_rate;
RPK_ITEM **SECTION(".sbss") tpk_data;
int        SECTION(".sbss") dword_800ABAE8;

#ifdef PAL
PANEL_CONF SECTION(".data") stru_8009E544[2] = {
    {16, 216, 1, 24576, 36864, sub_8003D64C, pos_conv_up, NULL},
    {256, 216, 2, 12288, 49152, pos_conv_up, pos_conv_left, NULL}
};
#else
PANEL_CONF SECTION(".data") stru_8009E544[2] = {
    {16, 184, 1, 24576, 36864, sub_8003D64C, pos_conv_up, NULL},
    {256, 184, 2, 12288, 49152, pos_conv_up, pos_conv_left, NULL}
};
#endif

#define OffsetToPointer(offset, valueToAdd) *((unsigned int *)offset) = (int)valueToAdd + *((unsigned int *)offset);

/* menu/weapon.obj */
static array_800BD748_child SECTION(".bss") array_800BD748[ 9 ];
char                        SECTION(".bss") gap_800BD820[ 8 ]; // TODO
static array_800BD748_child SECTION(".bss") current_texture[ 4 ];
static PANEL_TEXTURE        SECTION(".bss") gMenuRightItems_800BD888[ MENU_WEAPON_COUNT ];

void menu_texture_init(MenuWork *work)
{
    int                   i, uloop, vloop;
    int                   cy, cy2;
    int                   t1, t2;
    int                   u, v;
    array_800BD748_child *pArr;

    pArr = array_800BD748;
    i = 0;
    v = 384;
    for (vloop = 0; vloop < 3; vloop++)
    {
        u = 64;
        for (uloop = 0; uloop < 3; uloop++)
        {
            pArr->field_0_u = u;
            pArr->field_1_v = v;

            cy = (i + 4) % 8 + 480;

            pArr->field_2_clut = getClut(((i + 4) / 8 * 16 + 960), cy);

            t2 = i / 3 * 3;
            t1 = i % 3;
            pArr->field_8_rect1.x = t1 * 16 + 976;
            pArr->field_8_rect1.y = t2 * 8 + 384;

            pArr->field_8_rect1.w = 16;
            pArr->field_8_rect1.h = 24;

            pArr->field_10_rect2.x = (i + 4) / 8 * 16 + 960;
            i++;
            pArr->field_10_rect2.y = cy;
            pArr->field_10_rect2.w = 16;
            pArr->field_10_rect2.h = 1;
            pArr->field_4_panelTexture = 0;
            pArr++;
            u += 64;
        }
        v += 24;
    }
    tex_used_flag = 0;
    tex_current_flag = 0;

    pArr = current_texture;
    v = 384;
    for (i = 0; i < 4; i++)
    {
        pArr->field_0_u = 0;
        pArr->field_1_v = v;
        cy = i % 8 + 480;
        cy2 = cy;
        pArr->field_2_clut = getClut((i / 8) * 16 + 960, cy);
        pArr->field_8_rect1.x = 960;
        pArr->field_8_rect1.y = 384 + i * 24;
        pArr->field_8_rect1.w = 16;
        pArr->field_8_rect1.h = 24;
        pArr->field_10_rect2.x = (i / 8) * 16 + 960;
        pArr->field_10_rect2.y = cy2;
        pArr->field_10_rect2.w = 16;
        pArr->field_10_rect2.h = 1;
        pArr->field_4_panelTexture = 0;
        pArr++;
        v += 24;
    }
}

void sub_8003CE40(PANEL_TEXTURE *items, int count)
{
    int i;

    for (i = 0; i < count; i++)
    {
        items->bufid = -1;
        items->uvclut = 0;
        items++;
    }

    tex_used_flag = 0;
    tex_current_flag = 0;
}

void sub_8003CE78(void)
{
    tex_current_flag = 0;
}

void menu_panel_free_garbage(void)
{
    int i;
    int bit;
    int bitmask;
#ifdef PAL
    array_800BD748_child *iter;
#endif

    bitmask = tex_used_flag & ~tex_current_flag;
#ifdef PAL
    for (bit = 1, i = 0; i < 9; bit <<= 1, i++)
    {
        if (bitmask & bit)
        {
            iter = &array_800BD748[i];
            iter->field_4_panelTexture->uvclut = 0;
            iter->field_4_panelTexture->bufid = -1;
            iter->field_4_panelTexture = NULL;
            tex_used_flag &= ~bit;
        }
    }
#else
    for (bit = 1, i = 0; i < 9; bit <<= 1, i++)
    {
        if (bitmask & bit)
        {
            array_800BD748[i].field_4_panelTexture->uvclut = 0;
            array_800BD748[i].field_4_panelTexture->bufid = -1;
            array_800BD748[i].field_4_panelTexture = NULL;
            tex_used_flag &= ~bit;
        }
    }
#endif
}
/**
 * @brief Draw the item/weapon panel

 * @param pPanelTex
 */
void menu_draw_texture_8003CEF8(PANEL_TEXTURE *pPanelTex)
{
    int                   i;
    int                   bit;
    int                   bitmask;
    array_800BD748_child *iter;

    if (pPanelTex->uvclut == 0)
    {
        bit = 1;
        bitmask = tex_used_flag;

        for (i = 0; i < 9; bit <<= 1, i++)
        {
            if (!(bitmask & bit))
            {
                iter = &array_800BD748[i];

                iter->field_4_panelTexture = pPanelTex;

                pPanelTex->bufid = i;
                pPanelTex->uvclut = LLOAD(&iter->field_0_u);

                tex_used_flag |= bit;

                iter->field_8_rect1.w = pPanelTex->w / 4;
                iter->field_8_rect1.h = pPanelTex->h;
                LoadImage(&iter->field_8_rect1, pPanelTex->tex);
                LoadImage(&iter->field_10_rect2, pPanelTex->clut);

                break;
            }
        }
    }

    if (pPanelTex->bufid >= 0)
    {
        tex_current_flag |= 1 << pPanelTex->bufid;
    }
}

void menu_panel_set(PANEL_TEXTURE *pPanelTex, int index)
{
    array_800BD748_child *elem;
    elem = &current_texture[index];

    pPanelTex->bufid = 31 - index;
    pPanelTex->uvclut = LLOAD(&elem->field_0_u);
    elem->field_8_rect1.w = pPanelTex->w / 4;
    elem->field_8_rect1.h = pPanelTex->h;
    LoadImage(&elem->field_8_rect1, pPanelTex->tex);
    LoadImage(&elem->field_10_rect2, pPanelTex->clut);
}

void sub_8003D070(PANEL_TEXTURE *pPanelTex, TIM *tim)
{
    TIM_DATA *pixel;

    // The first CLUT entry must be transparent
    tim->clut_data[0] = 0;

    pixel = &tim->pixel;

    pPanelTex->xofs = pixel->rect.x;
    pPanelTex->yofs = pixel->rect.y;
    pPanelTex->w = pixel->rect.w << 2;
    pPanelTex->h = pixel->rect.h;
    pPanelTex->clut = (u_long *)tim->clut_data;
    pPanelTex->tex = (u_long *)&tim->clut_data[tim->clut.bnum >> 1];
}

void menu_panel_init_sprite(SPRT *pPrim, PANEL_TEXTURE *pPanelTex, int offset_x, int offset_y)
{
    pPrim->x0 = pPanelTex->xofs + offset_x;
    pPrim->y0 = pPanelTex->yofs + offset_y;
    LSTORE(pPanelTex->uvclut, &pPrim->u0);
    pPrim->w = pPanelTex->w;
    pPrim->h = pPanelTex->h;
}

Menu_Item_Unknown *menu_alloc_panel_8003D124(int count)
{
    const int          totalLen = (sizeof(PANEL) * count) + sizeof(Menu_Item_Unknown_Main);
    Menu_Item_Unknown *pUnknown = (Menu_Item_Unknown *)GV_Malloc(totalLen);
    if (pUnknown)
    {
        GV_ZeroMemory(pUnknown, totalLen);
        pUnknown->field_0_main.field_0_array_count = count;
        pUnknown->field_0_main.field_10 = 0;
    }
    return pUnknown;
}

void menu_panel_free_8003D184(Menu_Item_Unknown *pPanel)
{
    if (pPanel)
    {
        GV_Free(pPanel);
    }
}

void AssignXY_8003D1A8(PANEL *pPanel, int idx, short amount)
{
    pPanel->id = idx;
    pPanel->num = amount;
    pPanel->current = 0;
}

void AssignXYFromVec_8003D1B8(PANEL *pPanel, PANEL *pPanel2)
{
    pPanel->id = pPanel2->id;
    pPanel->num = pPanel2->num;
    pPanel->current = 1;
    pPanel->pos = 0;
}

void sub_8003D1DC(Menu_Item_Unknown *pMenuItem)
{
    int array_count, array_half_count;
    int i;

    array_count = pMenuItem->field_0_main.field_0_array_count;
    array_half_count = array_count / 2;

    pMenuItem->field_20_array[pMenuItem->field_0_main.field_4_selected_idx].pos = 0;
    pMenuItem->field_0_main.field_8 = array_half_count * 256 + 128;
    for (i = 1; i <= array_half_count; i++)
    {
        int idx = pMenuItem->field_0_main.field_4_selected_idx + i;
        if (idx >= pMenuItem->field_0_main.field_0_array_count)
        {
            idx -= pMenuItem->field_0_main.field_0_array_count;
        }

        // TODO: pMenuItem->field_20_array[idx] did not match
#ifdef PAL
        {
            PANEL *pp = &pMenuItem->field_20_array[idx];
            pp->pos = i * 256;
        }
#else
        (idx + pMenuItem->field_20_array)->pos = i * 256;
#endif
    }

    array_half_count = array_count - (array_half_count + 1);
    pMenuItem->field_0_main.field_C = -(array_half_count * 256 + 128);
    for (i = -1; i >= -array_half_count; i--)
    {
        int idx = pMenuItem->field_0_main.field_4_selected_idx + i;
        if (idx < 0)
        {
            idx += pMenuItem->field_0_main.field_0_array_count;
        }

        // TODO: pMenuItem->field_20_array[idx] did not match
#ifdef PAL
        {
            PANEL *pp = &pMenuItem->field_20_array[idx];
            pp->pos = i * 256;
        }
#else
        (idx + pMenuItem->field_20_array)->pos = i * 256;
#endif
    }
}

int menu_panel_8003D2BC(Menu_Item_Unknown *pMenu, int itemId)
{
    int i; // $v1

    i = pMenu->field_0_main.field_0_array_count - 1;
    pMenu->field_0_main.field_4_selected_idx = -1;

    while (i >= 0)
    {
        if (pMenu->field_20_array[i].id == itemId)
        {
            pMenu->field_0_main.field_4_selected_idx = i;
        }
        i--;
    }

    if (pMenu->field_0_main.field_4_selected_idx < 0)
    {
        printf("PANEL MAKE Error\n");
        pMenu->field_0_main.field_4_selected_idx = 0;
    }

    pMenu->field_0_main.field_18 = -1;
    sub_8003D1DC(pMenu);
    return 1;
}

void panel_move_plus(Menu_Item_Unknown *pItem, int a2)
{
    int    count;
    int    l_8;
    PANEL *pIter;
    int    tmp;

    count = pItem->field_0_main.field_0_array_count;
    l_8 = pItem->field_0_main.field_8;
    pIter = &pItem->field_20_array[0];
    while (count > 0)
    {
        pIter->pos += a2;
        if (pIter->pos >= l_8)
        {
            tmp = (pIter->pos - l_8);
            pIter->pos = pItem->field_0_main.field_C + tmp;
        }
        --count;
        pIter++;
    }
}

void panel_move_minus(Menu_Item_Unknown *pItem, int a2)
{
    int    count;
    int    l_8;
    PANEL *pIter;
    int    tmp;

    count = pItem->field_0_main.field_0_array_count;
    l_8 = pItem->field_0_main.field_C;
    pIter = &pItem->field_20_array[0];
    while (count > 0)
    {
        pIter->pos += a2;
        if (l_8 >= pIter->pos)
        {
            tmp = (pIter->pos - l_8);
            pIter->pos = pItem->field_0_main.field_8 + tmp;
        }
        --count;
        pIter++;
    }
}

void set_current(Menu_Item_Unknown *pMenu, int a2)
{
    int v3;
    int count;

    count = pMenu->field_0_main.field_0_array_count;
    if (a2 > 0)
    {
        v3 = count - 1;
    }
    else
    {
        v3 = count + 1;
    }
    pMenu->field_0_main.field_4_selected_idx =
        (pMenu->field_0_main.field_4_selected_idx + v3) % pMenu->field_0_main.field_0_array_count;
}

void sub_8003D44C(Menu_Item_Unknown *pMenu, int a2, int a3)
{
    TMenuItemUnknownFn pFn;

    pMenu->field_0_main.field_10 = a3;
    pMenu->field_0_main.field_14_fn_ctx = (a2 << 8) / a3;
#ifdef PAL
    if (a2 > 0)
    {
        pMenu->field_0_main.field_1C_fn = panel_move_plus;
    }
    else
    {
        pMenu->field_0_main.field_1C_fn = panel_move_minus;
    }
#else
    if (a2 > 0)
    {
        pFn = panel_move_plus;
    }
    else
    {
        pFn = panel_move_minus;
    }
    pMenu->field_0_main.field_1C_fn = pFn;
#endif
    set_current(pMenu, a2);
    GM_SeSet2(0, 63, SE_ITEM_SELECT);
}

int panel_do_move(Menu_Item_Unknown *pMenuItem)
{
    if (pMenuItem->field_0_main.field_10 > 0)
    {
        pMenuItem->field_0_main.field_10--;
        if (pMenuItem->field_0_main.field_10 != 0)
        {
            pMenuItem->field_0_main.field_1C_fn(pMenuItem, pMenuItem->field_0_main.field_14_fn_ctx);
            return 1;
        }
        sub_8003D1DC(pMenuItem);
    }
    return 0;
}

void sub_8003D520(void)
{
    zoom_rate = 0;
    return;
}

int sub_8003D52C(void)
{
    return zoom_rate;
}

int menu_8003D538(void)
{
    zoom_rate += 0x40;
    if (zoom_rate >= 0x100)
    {
        zoom_rate = 0x100;
        return 1;
    }

    return 0;
}

int sub_8003D568(void)
{
    zoom_rate -= 0x40;

    if (zoom_rate < 1)
    {
        zoom_rate = 0;
        return 1;
    }

    return 0;
}

void pos_conv_up(PANEL_CONF *pPanelConf, int pos, int *xoff, int *yoff)
{
    int y1;
    int x1;
    int temp_lo;
    int temp_v1;
    int var_v0;

    x1 = pPanelConf->field_0_xOffset;
    y1 = pPanelConf->field_2_yOffset;
    if (pos == 0)
    {
        *xoff = x1;
        *yoff = y1;
        return;
    }

    *xoff = x1;
#ifdef PAL
    temp_v1 = zoom_rate * 0x2C;
#else
    temp_v1 = zoom_rate * 0x28;
#endif
    temp_lo = pos * temp_v1;
    var_v0 = temp_lo / 65536;

    *yoff = y1 - var_v0;
}

void pos_conv_left(PANEL_CONF *pPanelConf, int pos, int *xoff, int *yoff)
{
    int y1;
    int x1;
    int temp_lo;
    int temp_v1;
    int var_v0;

    x1 = pPanelConf->field_0_xOffset;
    y1 = pPanelConf->field_2_yOffset;
    if (pos == 0)
    {
        *xoff = x1;
        *yoff = y1;
        return;
    }

    temp_v1 = zoom_rate * 0x38;
    temp_lo = pos * temp_v1;
    var_v0 = temp_lo / 65536;

    *xoff = x1 - var_v0;
    *yoff = y1;
}

void sub_8003D64C(PANEL_CONF *pPanelConf, int pos, int *xoff, int *yoff)
{
    int y1;
    int x1;
    int temp_lo;
    int temp_v1;
    int var_v0;

    x1 = pPanelConf->field_0_xOffset;
    y1 = pPanelConf->field_2_yOffset;
    if (pos == 0)
    {
        *xoff = x1;
        *yoff = y1;
        return;
    }

    temp_v1 = zoom_rate * 0x38;
    temp_lo = pos * temp_v1;
    var_v0 = temp_lo / 65536;

    *xoff = x1 + var_v0;
    *yoff = y1;
}

/**
 * @brief Sets the panel configuration for a menu inventory.
 *
 * This function assigns a panel configuration to the specified menu inventory
 * and sets the update function for the panel.
 *
 * @param window Pointer to the WINDOW_T structure to be configured.
 * @param index Index of the panel (0 left item menu, 1 right weapon menu).
 * @param func Pointer to the update function.
 */
void menu_set_panel_config_8003D6A8( WINDOW_T *window, int index, void *func )
{
    PANEL_CONF *conf;

    conf = &stru_8009E544[ index ];
    window->panel_conf = conf;
    conf->field_18_pFnUpdate = func;
}

/**
 * @brief Updates the menu inventory based on the input from the game pad.
 *
 * This function handles the navigation and selection of items in the menu inventory
 * based on the input from the game pad. It updates the current item and its state.
 *
 * @param window Pointer to the WINDOW_T structure containing the menu items.
 * @param pPad Pointer to the GV_PAD structure containing the game pad input.
 */
void menu_navigation_8003D6CC(WINDOW_T *window, GV_PAD *pPad)
{
    int                bVar1;
    int                arg2_1;
    int                arg2_2;
    Menu_Item_Unknown *pMenuItem;
    PANEL_CONF        *pPanelConf;

    pMenuItem = window->field_C_alloc;
    pPanelConf = window->panel_conf;
    bVar1 = panel_do_move(pMenuItem);
    if (pPad->press & (pPanelConf->field_8 | pPanelConf->field_C))
    {
        arg2_1 = -1;
        if (pPad->press & pPanelConf->field_8)
        {
            arg2_1 = 1;
        }
        if (!bVar1)
        {
            sub_8003D44C(pMenuItem, arg2_1, 6);
            pMenuItem->field_0_main.field_18 = 10;
        }
        else if (pMenuItem->field_0_main.field_18 > 0)
        {
            pMenuItem->field_0_main.field_18 = 0;
        }
    }
    if (pMenuItem->field_0_main.field_18 >= 0)
    {
        if (pPad->status & (pPanelConf->field_8 | pPanelConf->field_C))
        {
            arg2_2 = -1;
            if (pPad->status & pPanelConf->field_8)
            {
                arg2_2 = 1;
            }
            if (!bVar1)
            {
                pMenuItem->field_0_main.field_18--;
                if (pMenuItem->field_0_main.field_18 < 0)
                {
                    sub_8003D44C(pMenuItem, arg2_2, 4);
                    pMenuItem->field_0_main.field_18 = 0;
                }
            }
        }
        else
        {
            pMenuItem->field_0_main.field_18 = 10;
        }
    }
}

void menu_8003D7DC(MenuWork *work, u_long *ot, WINDOW_T *window)
{
    int                field_8, pos, field_C;
    PANEL_CONF        *pPanelConf;
    Menu_Item_Unknown *pItem;
    PANEL             *pPanel;
    int                array_count;
    int                i;
    int                xoff, yoff;
    int                xoff_2, yoff_2;
    int                xoff_3, yoff_3;

    sub_8003CE78();
    pItem = window->field_C_alloc;
    pPanel = &pItem->field_20_array[pItem->field_0_main.field_4_selected_idx];
    pPanelConf = window->panel_conf;

    pos = pPanel->pos;
    array_count = pItem->field_0_main.field_0_array_count;
    if (pos >= 0)
    {
        pPanelConf->field_10_pFn2(pPanelConf, pos, &xoff, &yoff);
    }
    else
    {
        pos = -pos;
        pPanelConf->field_14_pFn2(pPanelConf, pos, &xoff, &yoff);
    }
    pPanelConf->field_18_pFnUpdate(work, ot, xoff, yoff, pPanel);

    array_count--;
    field_8 = pItem->field_0_main.field_8;
    if (1024 < field_8)
    {
        field_8 = 1152;
    }
    for (i = 1; 0 < array_count; i++, array_count--)
    {
        int    array_count_2, idx, pos_2;
        PANEL *pPanel_2;
        array_count_2 = pItem->field_0_main.field_0_array_count;
        idx = pItem->field_0_main.field_4_selected_idx + i;
        if (array_count_2 <= idx)
        {
            idx = idx - array_count_2;
        }
        pPanel_2 = &pItem->field_20_array[idx];
        pos_2 = pPanel_2->pos;
        if (pos_2 < 0 || pos_2 > field_8)
        {
            break;
        }
        pPanelConf->field_10_pFn2(pPanelConf, pos_2, &xoff_2, &yoff_2);
        pPanelConf->field_18_pFnUpdate(work, ot, xoff_2, yoff_2, pPanel_2);
    }

    field_C = pItem->field_0_main.field_C;
    if (1024 < -field_C)
    {
        field_C = -1152;
    }

    for (i = -1; 0 < array_count; i--, array_count--)
    {
        int    idx, pos_2;
        PANEL *pPanel_2;
        idx = pItem->field_0_main.field_4_selected_idx + i;
        if (idx < 0)
        {
            idx = idx + pItem->field_0_main.field_0_array_count;
        }
        pPanel_2 = &pItem->field_20_array[idx];
        pos_2 = pPanel_2->pos;
        if (0 < pos_2 || pos_2 < field_C)
        {
            break;
        }
        pPanelConf->field_14_pFn2(pPanelConf, -pos_2, &xoff_3, &yoff_3);
        pPanelConf->field_18_pFnUpdate(work, ot, xoff_3, yoff_3, pPanel_2);
    }
    menu_panel_free_garbage();
}

void menu_sub_menu_update_8003DA0C( MenuWork *work, u_long *ot, WINDOW_T *window )
{
    PANEL_CONF *conf;
    int x, y;

    if ( ( GM_GameStatus & (STATE_VOX_STREAM | STATE_VOX_MENU) ) != STATE_VOX_STREAM )
    {
        conf = window->panel_conf;
        x = conf->field_0_xOffset;
        y = conf->field_2_yOffset;
        conf->field_18_pFnUpdate( work, ot, x, y, &window->current );
    }
}

void sub_8003DA60( MenuWork *work, u_long *ot, WINDOW_T *window, int xofs, int yofs )
{
    PANEL_CONF *conf;
    int x, y;

    conf = window->panel_conf;
    x = conf->field_0_xOffset + xofs;
    y = conf->field_2_yOffset + yofs;
    conf->field_18_pFnUpdate( work, ot, x, y, &window->current );
}

#ifdef PAL
int menu_8003DA9C(WINDOW_T *window, GV_PAD *pPad)
{
    PANEL_CONF *pPanelConf;

    if (GM_Camera.flag & 0x101)
    {
        return 0;
    }

    if ((GM_GameStatus & (STATE_VOX_STREAM | STATE_VOX_MENU)) == STATE_VOX_STREAM)
    {
        return 0;
    }

    pPanelConf = window->panel_conf;

    if (pPad->status & pPanelConf->field_4_input)
    {
        dword_800AB584 = pPanelConf;
        return 1;
    }

    return 0;
}
#else
int menu_8003DA9C(WINDOW_T *window, GV_PAD *pPad)
{
    PANEL_CONF *pPanelConf; // $a0

    if ((GM_Camera.flag & 0x101) != 0)
    {
    ret_zero:
        return 0;
    }

    if ((GM_GameStatus & (STATE_VOX_STREAM | STATE_VOX_MENU)) == STATE_VOX_STREAM)
    {
        // TODO: probably a fake match, every return 0
        // is supposed to point to ret_zero but
        // the last one doesn't without a goto.
        goto ret_zero;
    }

    pPanelConf = window->panel_conf;

    if (!(pPad->status & pPanelConf->field_4_input))
    {
        goto ret_zero;
    }
    dword_800AB584 = pPanelConf;

    return 1;
}
#endif

int sub_8003DAFC(WINDOW_T *window, GV_PAD *pPad)
{
    if (!(pPad->status & window->panel_conf->field_4_input))
    {
        dword_800AB584 = NULL;
        return 1;
    }
    return 0;
}

TILE *menu_render_rect_8003DB2C(MenuPrim *prim, int x, int y, int w, int h, int rgb)
{
    TILE *pTile; // $v0

    _NEW_PRIM(pTile, prim);

    LSTORE(rgb, &pTile->r0);

    setXY0(pTile, x, y);
    setWH(pTile, w, h);

    setTile(pTile);

    addPrim(prim->ot, pTile);
    return pTile;
}

/**
 * @brief Renders the frame rectangles for a menu item.
 *
 * This function draws several rectangles to form the frame around a menu item.
 * It also applies a semi-transparent tile if the specified parameter is non-zero.
 *
 * @param pGlue Pointer to the MenuPrim structure containing the primitive buffer.
 * @param x The x-coordinate where the frame should be drawn.
 * @param y The y-coordinate where the frame should be drawn.
 * @param transparent If non-zero, a semi-transparent tile is applied to the frame.
 */
void Menu_item_render_frame_rects_8003DBAC(MenuPrim *pGlue, int x, int y, int transparent)
{
    TILE     *tile;
    DR_TPAGE *tpage;

    // Draw the top horizontal rectangle
    menu_render_rect_8003DB2C(pGlue, x, y, 47, 1, 0);
    // Draw the left vertical rectangle
    menu_render_rect_8003DB2C(pGlue, x - 4, y, 14, 20, 0);
    // Draw the right vertical rectangle
    menu_render_rect_8003DB2C(pGlue, x + 45, y + 1, 2, 19, 0);
    // Draw the bottom horizontal rectangle
    menu_render_rect_8003DB2C(pGlue, x - 4, y + 20, 51, 9, 0);

    // Draw the main tile with optional semi-transparency
    tile = menu_render_rect_8003DB2C(pGlue, x + 10, y + 1, 35, 19, (transparent != 0 ?: 0) << 23);
    setSemiTrans(tile, 1);

    _NEW_PRIM(tpage, pGlue);

    setDrawTPage(tpage, 1, 0, 0x1f);
    addPrim(pGlue->ot, tpage);
}

RPK_ITEM **menu_rpk_init_8003DD1C(const char *pFileName)
{
    RPK       *rpk;
    int        count;
    RPK_ITEM  *data;
    RPK_ITEM **item;
    int        i;

    // At the start of the game, "item.rpk" file is loaded (5d43.r)
    rpk = GV_GetCache(GV_CacheID2(pFileName, 'r'));
    if (!rpk)
    {
        return NULL;
    }

    count = rpk->palettes + rpk->images;
    data = (RPK_ITEM *)(rpk->items + count);

    tpk_data = rpk->items;

    // Offset the item table pointers by the data section start
    item = rpk->items;
    for (i = 0; i < count; i++)
    {
        OffsetToPointer(item, data);
        item++;
    }

    return tpk_data;
}

RPK_ITEM *menu_rpk_get_pal_8003DD9C(int id)
{
    return tpk_data[id];
}

RPK_ITEM *menu_rpk_get_img_8003DDB4(int id)
{
    return tpk_data[id];
}

void menu_panel_init(PANEL_TEXTURE *pPanelTex, int imgIdx, int palIdx)
{
    RPK_ITEM *pPal;
    RPK_ITEM *pImg;

    pPal = menu_rpk_get_pal_8003DD9C(palIdx);
    pImg = menu_rpk_get_img_8003DDB4(imgIdx);
    pPanelTex->xofs = pImg->x - 2;
    pPanelTex->yofs = pImg->y - 2;
    pPanelTex->w = pImg->w * 4;
    pPanelTex->h = pImg->h;
    pPanelTex->tex = &pImg->data[0];
    pPanelTex->clut = &pPal->data[0];
}

void menu_inventory_right_init_items_8003DE50(void)
{
    int i = 0;
    while (i < MENU_WEAPON_COUNT)
    {
        const int imgIdx = i + 1;
        menu_panel_init(&gMenuRightItems_800BD888[i], imgIdx, 0);
        i++;
    }
}

void menu_weapon_unknown_8003DEB0(void)
{
    sub_8003CE40(gMenuRightItems_800BD888, MENU_WEAPON_COUNT);
}

menu_weapon_rpk_info SECTION(".data") gMenuWeaponRpkInfo_8009E57C[] = {
    { "SOCOM", 1 },
    { "FA-MAS", 3 },
    { "GRENADE", 5 },
    { "NIKITA", 10 },
    { "STINGER", 9 },
    { "CLAYMORE", 8 },
    { "C4", 7 },
    { "STUN.G", 6 },
    { "CHAFF.G", 11 },
    { "PSG1", 4 }
};

PANEL_TEXTURE *menu_weapon_get_weapon_rpk_info_8003DED8(int weaponIdx)
{
    int rpkIdx;
    if (weaponIdx == WP_Socom && !GM_SilencerFlag)
    {
        rpkIdx = 2;
    }
    else
    {
        rpkIdx = gMenuWeaponRpkInfo_8009E57C[weaponIdx].field_4_rpk_idx;
    }
    rpkIdx--;
    return gMenuRightItems_800BD888 + rpkIdx;
}

extern int              dword_8009F46C;

int menu_weapon_isWeaponDisabled_8003DF30(int weaponId)
{
    if (((GM_ItemTypes[GM_Item + 1] & 1) && (GM_WeaponTypes[weaponId + 1] & 0x200)))
    {
        return TRUE;
    }
    if ((GM_PlayerStatus & PLAYER_CAUTION) && weaponId == WP_Rifle)
    {
        return TRUE;
    }
    if ((GM_PlayerStatus & PLAYER_GROUND) && weaponId == WP_Stinger)
    {
        return TRUE;
    }

    if ((GM_GameStatus & (STATE_CHAFF | STATE_JAMMING)) && weaponId == WP_Nikita)
    {
        return TRUE;
    }

    if (dword_8009F46C && (weaponId == WP_Stinger || weaponId == WP_Rifle))
    {
        return TRUE;
    }

    return (GM_DisableWeapon & (1 << weaponId)) > 0;
}

// Also see dword_8009E3E4, dword_8009E444.
// Those strings are passed to font_draw_string().

#ifdef PAL
char *wpn_descriptions_8009E5CC[] = {
    /* WP_Socom */
    (char[]){0xB0,0x14,0x53,0x4F,0x43,0x4F,0x4D,0xD0,0x15,0x80,0x7C,0x50,0x69,0x73,0x74,0x6F,
             0x6C,0x61,0x20,0x73,0x65,0x6D,0x69,0x61,0x75,0x74,0x6F,0x6D,0x1F,0x08,0x74,0x69,
             0x63,0x61,0x80,0x7C,0x50,0x75,0x6C,0x73,0x61,0x72,0x20,0x80,0x23,0x90,0x1D,0x20,
             0x70,0x61,0x72,0x61,0x20,0x61,0x70,0x75,0x6E,0x74,0x61,0x72,0x2E,0x80,0x7C,0x53,
             0x6F,0x6C,0x74,0x61,0x72,0x20,0x70,0x61,0x72,0x61,0x20,0x64,0x69,0x73,0x70,0x61,
             0x72,0x61,0x72,0x2E,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
             0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
             0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
             0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
             0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
             0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
             0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,},
    /* WP_Famas */
    (char[]){0xB0,0x14,0x46,0x41,0x2D,0x4D,0x41,0x53,0xD0,0x15,0x80,0x7C,0x52,0x69,0x66,0x6C,
             0x65,0x20,0x64,0x65,0x20,0x61,0x73,0x61,0x6C,0x74,0x6F,0x2E,0x20,0x50,0x75,0x6C,
             0x73,0x61,0x72,0x20,0x80,0x23,0x90,0x1D,0x80,0x7C,0x70,0x61,0x72,0x61,0x20,0x64,
             0x69,0x73,0x70,0x61,0x72,0x61,0x72,0x2E,0x20,0x4D,0x61,0x6E,0x74,0x65,0x6E,0x65,
             0x72,0x80,0x7C,0x70,0x75,0x6C,0x73,0x61,0x64,0x6F,0x20,0x80,0x23,0x90,0x1D,0x20,
             0x70,0x61,0x72,0x61,0x20,0x61,0x75,0x74,0x6F,0x6D,0x1F,0x08,0x74,0x69,0x63,0x6F,
             0x2E,0x00,0x00,0x00,},
    /* WP_Grenade */
    (char[]){0xB0,0x14,0x47,0x72,0x61,0x6E,0x61,0x64,0x61,0xD0,0x15,0x80,0x7C,0x47,0x72,0x61,
             0x6E,0x61,0x64,0x61,0x20,0x46,0x72,0x61,0x67,0x2E,0x20,0x50,0x75,0x6C,0x73,0x61,
             0x72,0x20,0x80,0x23,0x90,0x1D,0x80,0x7C,0x70,0x61,0x72,0x61,0x20,0x65,0x78,0x74,
             0x72,0x61,0x65,0x72,0x20,0x61,0x6E,0x69,0x6C,0x6C,0x61,0x2E,0x20,0x80,0x7C,0x53,
             0x6F,0x6C,0x74,0x61,0x72,0x20,0x70,0x61,0x72,0x61,0x20,0x6C,0x61,0x6E,0x7A,0x61,
             0x72,0x2E,0x00,0x00,},
    /* WP_Nikita */
    (char[]){0xB0,0x14,0x4D,0x69,0x73,0x69,0x6C,0x20,0x70,0x6F,0x72,0x20,0x43,0x6F,0x6E,0x74,
             0x72,0x6F,0x6C,0x20,0x52,0x65,0x6D,0x6F,0x74,0x6F,0xD0,0x15,0x80,0x7C,0x50,0x75,
             0x6C,0x73,0x61,0x72,0x20,0x80,0x23,0x90,0x1D,0x20,0x70,0x61,0x72,0x61,0x20,0x64,
             0x69,0x73,0x70,0x61,0x72,0x61,0x72,0x2E,0x80,0x7C,0x55,0x73,0x61,0x72,0x20,0x62,
             0x6F,0x74,0x6F,0x6E,0x65,0x73,0x20,0x64,0x69,0x72,0x65,0x63,0x63,0x69,0x6F,0x6E,
             0x61,0x6C,0x65,0x73,0x80,0x7C,0x70,0x61,0x72,0x61,0x20,0x63,0x6F,0x6E,0x74,0x72,
             0x6F,0x6C,0x61,0x72,0x2E,0x00,0x00,0x00,},
    /* WP_Stinger */
    (char[]){0xB0,0x14,0x4D,0x69,0x73,0x69,0x6C,0x20,0x53,0x74,0x69,0x6E,0x67,0x65,0x72,0xD0,
             0x15,0x80,0x7C,0x53,0x41,0x4D,0x20,0x50,0x6F,0x72,0x74,0x1F,0x08,0x74,0x69,0x6C,
             0x2E,0x20,0x41,0x70,0x75,0x6E,0x74,0x61,0x72,0x20,0x63,0x6F,0x6E,0x80,0x7C,0x62,
             0x6F,0x74,0x6F,0x6E,0x65,0x73,0x20,0x64,0x69,0x72,0x65,0x63,0x63,0x69,0x6F,0x6E,
             0x61,0x6C,0x65,0x73,0x20,0x79,0x80,0x7C,0x70,0x75,0x6C,0x73,0x61,0x72,0x20,0x80,
             0x23,0x90,0x1D,0x20,0x70,0x61,0x72,0x61,0x20,0x64,0x69,0x73,0x70,0x61,0x72,0x61,
             0x72,0x2E,0x00,0x00,},
    /* WP_Claymore */
    (char[]){0xB0,0x14,0x43,0x6C,0x61,0x79,0x6D,0x6F,0x72,0x65,0xD0,0x15,0x80,0x7C,0x50,0x75,
             0x6C,0x73,0x61,0x72,0x20,0x80,0x23,0x90,0x1D,0x20,0x70,0x61,0x72,0x61,0x20,0x70,
             0x6C,0x61,0x6E,0x74,0x61,0x72,0x6C,0x61,0x2E,0x80,0x7C,0x45,0x78,0x70,0x6C,0x6F,
             0x74,0x61,0x20,0x63,0x75,0x61,0x6E,0x64,0x6F,0x20,0x65,0x6C,0x20,0x6F,0x62,0x6A,
             0x65,0x74,0x6F,0x80,0x7C,0x65,0x73,0x74,0x1F,0x08,0x20,0x61,0x20,0x74,0x69,0x72,
             0x6F,0x2E,0x00,0x00,},
    /* WP_C4 */
    (char[]){0xB0,0x14,0x43,0x34,0xD0,0x15,0x80,0x7C,0x45,0x78,0x70,0x6C,0x6F,0x73,0x69,0x76,
             0x6F,0x20,0x70,0x6C,0x1F,0x08,0x73,0x74,0x69,0x63,0x6F,0x2E,0x80,0x7C,0x50,0x75,
             0x6C,0x73,0x61,0x72,0x20,0x80,0x23,0x90,0x1D,0x20,0x70,0x61,0x72,0x61,0x20,0x70,
             0x6C,0x61,0x6E,0x74,0x61,0x72,0x6C,0x6F,0x2C,0x80,0x7C,0x80,0x23,0x90,0x24,0x20,
             0x70,0x61,0x72,0x61,0x20,0x64,0x65,0x74,0x6F,0x6E,0x61,0x72,0x6C,0x6F,0x2E,0x00,},
    /* WP_StunGrenade */
    (char[]){0xB0,0x14,0x47,0x72,0x61,0x6E,0x61,0x64,0x61,0x20,0x44,0x65,0x74,0x6F,0x6E,0x61,
             0x64,0x6F,0x72,0x61,0xD0,0x15,0x80,0x7C,0x49,0x6E,0x63,0x61,0x70,0x61,0x63,0x69,
             0x74,0x61,0x20,0x61,0x20,0x6C,0x6F,0x73,0x20,0x65,0x6E,0x65,0x6D,0x69,0x67,0x6F,
             0x73,0x2E,0x80,0x7C,0x80,0x23,0x90,0x1D,0x20,0x70,0x61,0x72,0x61,0x20,0x65,0x78,
             0x74,0x72,0x61,0x65,0x72,0x20,0x61,0x6E,0x69,0x6C,0x6C,0x61,0x2E,0x80,0x7C,0x53,
             0x6F,0x6C,0x74,0x61,0x72,0x20,0x70,0x61,0x72,0x61,0x20,0x6C,0x61,0x6E,0x7A,0x61,
             0x72,0x2E,0x00,0x00,},
    /* WP_ChaffGrenade */
    (char[]){0xB0,0x14,0x47,0x72,0x61,0x6E,0x61,0x64,0x61,0x20,0x43,0x68,0x61,0x66,0x66,0xD0,
             0x15,0x80,0x7C,0x49,0x6E,0x75,0x74,0x69,0x6C,0x69,0x7A,0x61,0x20,0x6C,0x61,0x20,
             0x65,0x6C,0x65,0x63,0x74,0x72,0x1F,0x18,0x6E,0x69,0x63,0x61,0x2E,0x80,0x7C,0x50,
             0x75,0x6C,0x73,0x61,0x72,0x20,0x80,0x23,0x90,0x1D,0x20,0x70,0x61,0x72,0x61,0x20,
             0x65,0x78,0x74,0x72,0x61,0x65,0x72,0x80,0x7C,0x61,0x6E,0x69,0x6C,0x6C,0x61,0x2E,
             0x20,0x53,0x6F,0x6C,0x74,0x61,0x72,0x20,0x70,0x61,0x72,0x61,0x20,0x6C,0x61,0x6E,
             0x7A,0x61,0x72,0x2E,0x00,0x00,0x00,0x00,},
    /* WP_Rifle */
    (char[]){0xB0,0x14,0x50,0x53,0x47,0x31,0xD0,0x15,0x80,0x7C,0x52,0x69,0x66,0x6C,0x65,0x20,
             0x63,0x6F,0x6E,0x20,0x6D,0x69,0x72,0x61,0x20,0x74,0x65,0x6C,0x65,0x73,0x63,0x1F,
             0x18,0x70,0x69,0x63,0x61,0x2E,0x80,0x7C,0x41,0x70,0x75,0x6E,0x74,0x61,0x72,0x20,
             0x63,0x6F,0x6E,0x20,0x62,0x6F,0x74,0x6F,0x6E,0x65,0x73,0x20,0x64,0x69,0x72,0x65,
             0x63,0x2D,0x80,0x7C,0x63,0x69,0x6F,0x6E,0x61,0x6C,0x65,0x73,0x2C,0x20,0x80,0x23,
             0x90,0x1D,0x20,0x70,0x61,0x72,0x61,0x20,0x64,0x69,0x73,0x70,0x61,0x72,0x61,0x72,
             0x2E,0x00,0x00,0x00,},
};
#else
char *wpn_descriptions_8009E5CC[] = {
    /* WP_Socom */
    (char[]){0xB0,0x14,0x82,0x1D,0xD0,0x06,0x82,0x13,0x82,0x40,0x82,0x34,0x82,0x19,0x82,0x28,
             0x82,0x4B,0xD0,0x15,0x80,0x7C,0x90,0x42,0x91,0x0C,0x90,0x98,0x91,0x0D,0x91,0x0E,
             0xD0,0x03,0x82,0x4C,0xD0,0x06,0x82,0x16,0xD0,0x06,0x90,0x95,0x90,0x96,0x90,0xC1,
             0x90,0x93,0x90,0x94,0xD0,0x03,0x80,0x23,0x90,0x1D,0x82,0x3C,0x82,0x1F,0x82,0x53,
             0x81,0x52,0x90,0x7B,0x81,0x19,0x81,0x28,0x82,0x4D,0xC2,0x23,0x82,0x0F,0x82,0x0A,
             0x82,0x53,0xD0,0x02,0x90,0x7D,0x81,0x19,0x81,0x28,0x90,0x7E,0x90,0x7F,0xD0,0x03,
             0x82,0x15,0x82,0x37,0x82,0x4C,0xC2,0x23,0x82,0x15,0xD0,0x06,0x90,0x93,0x90,0x94,
             0x90,0xB6,0x91,0x0F,0xD0,0x03,0x00,0x00},
    /* WP_Famas */
    (char[]){0xB0,0x14,0x82,0x35,0xC2,0x01,0x82,0x3E,0x82,0x19,0xD0,0x15,0x80,0x7C,0x82,0x02,
             0x82,0x15,0x82,0x4B,0x82,0x28,0x82,0x49,0x82,0x04,0x82,0x35,0x82,0x4B,0xD0,0x03,
             0x80,0x23,0x90,0x1D,0x82,0x3C,0x82,0x1F,0x82,0x53,0x81,0x52,0x90,0x7B,0x81,0x19,
             0x81,0x28,0x90,0x7E,0x90,0x7F,0xD0,0x03,0x90,0x7B,0x81,0x17,0x81,0x24,0x81,0x25,
             0x81,0x11,0x81,0x4B,0x81,0x28,0xD0,0x02,0x82,0x35,0x82,0x4B,0x82,0x0A,0xD0,0x06,
             0x82,0x28,0x90,0x80,0x90,0x8C,0xD0,0x03,0x00,0x00,0x00,0x00},
    /* WP_Grenade */
    (char[]){0xB0,0x14,0x82,0x10,0x82,0x4C,0x82,0x2D,0xD0,0x06,0x82,0x29,0xD0,0x15,0x80,0x7C,
             0x90,0x82,0x90,0x83,0x90,0x5E,0x90,0x84,0x90,0x85,0xD0,0x03,0x80,0x23,0x90,0x1D,
             0x82,0x3C,0x82,0x1F,0x82,0x53,0x81,0x52,0x90,0x7B,0x81,0x19,0x81,0x28,0x90,0x5B,
             0x90,0xF8,0x82,0x34,0x82,0x53,0x81,0x52,0x90,0xF9,0x81,0x0D,0xD0,0x02,0x90,0x7D,
             0x81,0x19,0x81,0x28,0x90,0x88,0x81,0x12,0x81,0x4B,0xD0,0x03,0x82,0x34,0x82,0x53,
             0x81,0x52,0x90,0xF9,0x81,0x04,0x81,0x26,0x81,0x0B,0x81,0x49,0x90,0xFA,0x80,0x35,
             0x90,0xFB,0x90,0xFC,0x81,0x2B,0x90,0xA2,0x90,0x7E,0xD0,0x03,0x00,0x00,0x00,0x00},
    /* WP_Nikita */
    (char[]){0xB0,0x14,0x82,0x4A,0x82,0x42,0x82,0x13,0x82,0x53,0x82,0x3F,0x82,0x15,0x82,0x04,
             0x82,0x4B,0xD0,0x15,0x80,0x7C,0x90,0x89,0x90,0x37,0x90,0x8A,0x90,0x8B,0x82,0x3F,
             0x82,0x15,0x82,0x04,0x82,0x4B,0xD0,0x03,0x80,0x23,0x90,0x1D,0x82,0x3C,0x82,0x1F,
             0x82,0x53,0x81,0x52,0x90,0x7B,0x81,0x19,0x81,0x28,0x90,0x7E,0x90,0x8C,0xD0,0x03,
             0x90,0x7E,0x90,0x8C,0x90,0xFC,0xD0,0x02,0x90,0x87,0x90,0x9B,0x82,0x0D,0xD0,0x06,
             0x81,0x27,0x82,0x3F,0x82,0x15,0x82,0x04,0x82,0x4B,0x81,0x52,0x90,0x8F,0x90,0x90,
             0x81,0x27,0x81,0x0D,0x81,0x4B,0xD0,0x03,0x00,0x00,0x00,0x00},
    /* WP_Stinger */
    (char[]){0xB0,0x14,0x82,0x19,0x82,0x26,0xC2,0x03,0x82,0x53,0x82,0x0C,0xD0,0x06,0xC0,0x7F,
             0x82,0x3F,0x82,0x15,0x82,0x04,0x82,0x4B,0xD0,0x15,0x80,0x7C,0x90,0x6A,0x90,0x91,
             0x90,0x92,0x82,0x3F,0x82,0x15,0x82,0x04,0x82,0x4B,0xD0,0x03,0x90,0x93,0x90,0x94,
             0x81,0x19,0x81,0x4B,0x81,0x28,0x90,0x95,0x90,0x96,0x82,0x42,0xD0,0x06,0x82,0x29,
             0x81,0x2B,0x90,0xAC,0x81,0x4B,0xD0,0x03,0x90,0x87,0x90,0x9B,0x82,0x0D,0xD0,0x06,
             0x81,0x27,0x90,0x95,0x90,0x96,0x90,0x97,0x90,0x98,0xD0,0x02,0x80,0x23,0x90,0x1D,
             0x82,0x3C,0x82,0x1F,0x82,0x53,0x81,0x52,0x90,0x7B,0x81,0x19,0x81,0x28,0x90,0x7E,
             0x90,0x8C,0xD0,0x03,0x00,0x00,0x00,0x00},
    /* WP_Claymore */
    (char[]){0xB0,0x14,0x82,0x0F,0x82,0x4C,0x82,0x04,0x82,0x42,0x82,0x02,0xD0,0x15,0x80,0x7C,
             0x90,0x91,0x90,0x99,0x90,0x9A,0x90,0x9B,0x90,0x9C,0x90,0x6A,0x90,0x6B,0xD0,0x03,
             0x80,0x23,0x90,0x1D,0x82,0x3C,0x82,0x1F,0x82,0x53,0x81,0x27,0x90,0x9D,0x90,0x9E,
             0xD0,0x03,0x90,0x9D,0x90,0x9E,0x90,0xDC,0x81,0x2B,0x90,0xED,0x90,0xEE,0x81,0x15,
             0x81,0x4C,0x81,0x4B,0x90,0xA2,0x90,0x7E,0x90,0xFD,0x90,0xC8,0x81,0x2B,0x90,0xAC,
             0x81,0x4B,0x81,0x28,0x90,0xA2,0x90,0x7E,0x81,0x19,0x81,0x4B,0xD0,0x03,0x00,0x00},
    /* WP_C4 */
    (char[]){0xB0,0x14,0x43,0x80,0x34,0x90,0xA2,0x90,0x85,0xD0,0x15,0x80,0x7C,0x82,0x37,0x82,
             0x49,0x82,0x19,0x82,0x21,0xC2,0x23,0x82,0x0F,0x90,0xA2,0x90,0x85,0xD0,0x03,0x80,
             0x23,0x90,0x1D,0x82,0x3C,0x82,0x1F,0x82,0x53,0x81,0x27,0x90,0x9D,0x90,0x9E,0xD0,
             0x02,0x80,0x23,0x90,0x24,0x82,0x3C,0x82,0x1F,0x82,0x53,0x81,0x27,0x90,0xA2,0x90,
             0x82,0xD0,0x03,0x00},
    /* WP_StunGrenade */
    (char[]){0xB0,0x14,0x82,0x19,0x82,0x1F,0x82,0x53,0xC0,0x7F,0x82,0x10,0x82,0x4C,0x82,0x2D,
             0xD0,0x06,0x82,0x29,0xD0,0x15,0x80,0x7C,0x90,0xFE,0x90,0xFF,0x90,0xA3,0x90,0x4A,
             0x90,0x5E,0x90,0x84,0x90,0x85,0xD0,0x03,0x80,0x23,0x90,0x1D,0x82,0x3C,0x82,0x1F,
             0x82,0x53,0x81,0x52,0x90,0x7B,0x81,0x19,0x81,0x28,0x90,0x7C,0x81,0x08,0xD0,0x02,
             0x90,0x7D,0x81,0x19,0x81,0x28,0x90,0x88,0x81,0x12,0x81,0x4B,0xD0,0x03,0x90,0xA2,
             0x90,0x7E,0x81,0x19,0x81,0x4B,0x81,0x28,0xD0,0x02,0x90,0xE3,0x90,0x5C,0x90,0xDC,
             0x90,0xE4,0x90,0x9F,0x81,0x52,0x91,0x01,0x91,0x02,0x81,0x15,0x81,0x1B,0x81,0x4B,
             0xD0,0x03,0x00,0x00},
    /* WP_ChaffGrenade */
    (char[]){0xB0,0x14,0x82,0x21,0xC2,0x43,0x82,0x35,0xC0,0x7F,0x82,0x10,0x82,0x4C,0x82,0x2D,
             0xD0,0x06,0x82,0x29,0xD0,0x15,0x80,0x7C,0x90,0xA6,0x90,0xA7,0x90,0xA8,0x90,0xA9,
             0x90,0x5E,0x90,0x84,0x90,0x85,0xD0,0x03,0x80,0x23,0x90,0x1D,0x82,0x3C,0x82,0x1F,
             0x82,0x53,0x81,0x52,0x90,0x7B,0x81,0x19,0x81,0x28,0x90,0x7C,0x81,0x08,0xD0,0x02,
             0x90,0x7D,0x81,0x19,0x81,0x28,0x90,0x88,0x81,0x12,0x81,0x4B,0xD0,0x03,0x91,0x03,
             0x91,0x04,0x90,0x83,0x81,0x52,0x91,0x05,0x91,0x06,0x81,0x17,0xD0,0x02,0x90,0xA6,
             0x90,0xA7,0x90,0x93,0x90,0x9E,0x81,0x52,0x90,0xA8,0x90,0xA9,0x81,0x19,0x81,0x4B,
             0xD0,0x03,0x00,0x00},
    /* WP_Rifle */
    (char[]){0xB0,0x14,0x80,0x50,0x80,0x53,0x80,0x47,0x80,0x31,0xD0,0x15,0x80,0x7C,0x90,0xAA,
             0x90,0xAB,0x90,0x49,0x82,0x49,0x82,0x04,0x82,0x35,0x82,0x4B,0xD0,0x03,0x90,0x93,
             0x90,0x94,0x81,0x19,0x81,0x4B,0x81,0x28,0x90,0x95,0x90,0x96,0x82,0x42,0xD0,0x06,
             0x82,0x29,0x81,0x2B,0x90,0xAC,0x81,0x4B,0xD0,0x03,0x90,0x87,0x90,0x9B,0x82,0x0D,
             0xD0,0x06,0x81,0x27,0x90,0x95,0x90,0x96,0x90,0x97,0x90,0x98,0xD0,0x02,0x80,0x23,
             0x90,0x1D,0x82,0x3C,0x82,0x1F,0x82,0x53,0x81,0x52,0x90,0x7B,0x81,0x19,0x81,0x28,
             0x90,0x7E,0x90,0x7F,0xD0,0x03,0x00,0x00},
};
#endif

#ifndef PAL
// TODO: how to specify table size as 1 to keep in sdata?
// (The PAL compiler (4.3) doesn't support the compound literal)
const char WP_MP5_80011B04[] =
#ifndef PAL
    (const char[])
#endif
    {
    0xB0,0x14,0x4D,0x50,0x20,0x35,0x20,0x53,0x44,0xD0,0x15,0x80,0x7C,0x82,0x15,0x82,
    0x36,0x82,0x3E,0x82,0x17,0x82,0x53,0x82,0x0C,0x82,0x53,0xD0,0x03,0x80,0x23,0x90,
    0x1D,0x82,0x3C,0x82,0x1F,0x82,0x53,0x81,0x52,0x90,0x7B,0x81,0x19,0x81,0x28,0x90,
    0x7E,0x90,0x7F,0xD0,0x03,0x90,0x7B,0x81,0x17,0x81,0x24,0x81,0x25,0x81,0x11,0x81,
    0x4B,0x81,0x28,0xD0,0x02,0x82,0x35,0x82,0x4B,0x82,0x0A,0xD0,0x06,0x82,0x28,0x90,
    0x80,0x90,0x8C,0xD0,0x03,0x82,0x15,0x82,0x37,0x82,0x4C,0xC2,0x23,0x82,0x15,0xD0,
    0x06,0x90,0x93,0x90,0x94,0xD0,0x03,0x00};

STATIC char *wpn_mp5_description_800AB5CC = (char *)WP_MP5_80011B04;
#endif

#ifdef PAL
void menu_weapon_printDescription_8003E030(int wpn_id)
{
    menu_printDescription_8003F97C(wpn_descriptions_8009E5CC[wpn_id]);
}
#else
void menu_weapon_printDescription_8003E030(int wpn_id)
{
    char *weaponDescription;

    weaponDescription = wpn_descriptions_8009E5CC[wpn_id];
    if (wpn_id == WP_Socom)
    {
        if (GM_SilencerFlag == 0)
        {
            wpn_descriptions_8009E5CC[WP_Socom][0x70] = 0xd0;
            wpn_descriptions_8009E5CC[WP_Socom][0x71] = 0x03;
            wpn_descriptions_8009E5CC[WP_Socom][0x72] = 0x00;
        }
        else
        {
            wpn_descriptions_8009E5CC[WP_Socom][0x70] = 0x90;
            wpn_descriptions_8009E5CC[WP_Socom][0x71] = 0xb6;
            wpn_descriptions_8009E5CC[WP_Socom][0x72] = 0x91;
        }
    }
    else if (GM_GameLevel == GM_LEVEL_VERYEASY && wpn_id == WP_Famas)
    {
        weaponDescription = wpn_mp5_description_800AB5CC;
    }
    menu_printDescription_8003F97C(weaponDescription);
}
#endif

void draw_weapon(MenuWork *work, u_long *ot, int off_x, int off_y, PANEL *pPanel)
{
    PANEL_TEXTURE        *pTexture;
    const char           *str;
    int                   weaponIdx, weaponIdxCopy;
    int                   pSubCnt2;
    SPRT                 *pPrim;
    int                   offset_x;
    menu_weapon_rpk_info *weaponRpkInfo;

    weaponIdx = pPanel->id;
    offset_x = off_x;
    offset_x += 4;

    if (weaponIdx >= 0)
    {
        weaponIdxCopy = weaponIdx;
        if (menu_weapon_isWeaponDisabled_8003DF30(weaponIdxCopy))
        {
            menu_draw_nouse(work->prim, offset_x, off_y);
        }

        if (pPanel->num >= 0 && pPanel->num < 10000)
        {
            menu_number_draw_number2(work, offset_x, off_y + 11, pPanel->num,
                                     GM_WeaponsMax[pPanel->id]);
        }

        weaponRpkInfo = &gMenuWeaponRpkInfo_8009E57C[weaponIdxCopy];
        pTexture = menu_weapon_get_weapon_rpk_info_8003DED8(weaponIdxCopy);

        if (pPanel->current == 0)
        {
            menu_draw_texture_8003CEF8(pTexture);
        }

        else if (pTexture->bufid < 16)
        {
            menu_panel_set(pTexture, 1);
        }

        if (pTexture->uvclut != 0)
        {
            NEW_PRIM(pPrim, work);

            LSTORE(pPanel->pos == 0 ? 0x808080 : 0x404040, &pPrim->r0);
            menu_panel_init_sprite(pPrim, pTexture, offset_x, off_y);
            setSprt(pPrim);
            addPrim(ot, pPrim);
        }

#ifdef PAL
        if (!pPanel->current)
        {
            menu_number_draw_string(work, ot, offset_x + 46, off_y + 22, weaponRpkInfo->field_0_weapon_name, 1);
        }
        else if (GM_MagazineMax > 0)
        {
            pSubCnt2 = (GM_Weapon == WP_Famas ? 3 : 0);
            menu_number_draw_magazine(work, ot, offset_x + 45, off_y + 20, GM_Magazine,
                                      GM_MagazineMax, pSubCnt2);
        }
        else
        {
            menu_number_draw_string(work, ot, offset_x + 46, off_y + 22, weaponRpkInfo->field_0_weapon_name, 1);
        }
#else
        if (pPanel->current && GM_MagazineMax > 0)
        {
            pSubCnt2 = (GM_Weapon == WP_Famas ? 3 : 0);
            menu_number_draw_magazine(work, ot, offset_x + 45, off_y + 20, GM_Magazine,
                                      GM_MagazineMax, pSubCnt2);
        }
        else
        {
            if (weaponIdxCopy == WP_Famas && GM_GameLevel == GM_LEVEL_VERYEASY)
            {
                str = "MP 5 SD";
            }

            else
            {
                str = weaponRpkInfo->field_0_weapon_name;
            }
            menu_number_draw_string(work, ot, offset_x + 46, off_y + 22, str, 1);
        }
#endif
    }
    else
    {
        menu_number_draw_string(work, ot, offset_x + 46, off_y + 22, "NO ITEM", 1);
    }

    Menu_item_render_frame_rects_8003DBAC(work->prim, offset_x, off_y,
                                          (pPanel->pos == 0 && pPanel->current == 0));
}

void menu_weapon_update_helper2_helper2_8003E3B0(MenuWork *work)
{
    Menu_Item_Unknown *pItemUnknown;
    int                id;
    short             *varbuf;

    pItemUnknown = work->weapons.field_C_alloc;
    work->weapons.field_10_state = 0;

    AssignXYFromVec_8003D1B8(&work->weapons.current,
                             &pItemUnknown->field_20_array[pItemUnknown->field_0_main.field_4_selected_idx]);

    id = work->weapons.current.id;
#ifdef PAL
    varbuf = &GM_Weapon;

    if (id >= 0 && !menu_weapon_isWeaponDisabled_8003DF30(id))
    {
        *varbuf = work->weapons.current.id;
        GM_WeaponChanged = 1;
        if (*varbuf >= 0)
        {
            menu_panel_set(
                menu_weapon_get_weapon_rpk_info_8003DED8(work->weapons.current.id), 1);
        }
        work->weapons.field_11 = *varbuf;
    }
#else
    varbuf = linkvarbuf;

    if (id >= 0 && !menu_weapon_isWeaponDisabled_8003DF30(id))
    {
        GM_Weapon = work->weapons.current.id;
        GM_WeaponChanged = 1;
        if (GM_Weapon >= 0)
        {
            menu_panel_set(
                menu_weapon_get_weapon_rpk_info_8003DED8(work->weapons.current.id), 1);
        }
        work->weapons.field_11 = varbuf[14]; // GM_Weapon would not match...
    }
#endif
    else
    {
        if (id != WP_None)
        {
            dword_800ABAE8 = id;
            work->weapons.field_11 = id;
        }
        GM_Weapon = -1;
        work->weapons.current.id = -1;
        GM_WeaponChanged = 1;
    }

    work->weapons.field_12_flashingAnimationFrame = 10;
    menu_panel_free_8003D184(work->weapons.field_C_alloc);
    menu_font_kill_8003FC0C();
    GM_SeSet2(0, 0x3f, SE_ITEM_EQUIP);
}

STATIC int dword_800AB5E0 = 0;
STATIC int dword_800AB5E4 = 0;

int menu_weapon_update_helper_8003E4B8(MenuWork *work)
{
    Menu_Item_Unknown *pPanel;
    int                i;
    int                panelCount, currentPanel;

    if (!(GM_GameStatus & STATE_EQUIP_OFF))
    {
        panelCount = 0;

        for (i = 0; i < 10; i++)
        {

            if (GM_Weapons[i] >= 0)
            {
                panelCount++;
            }
        }

        pPanel = menu_alloc_panel_8003D124(panelCount + 1);
        work->weapons.field_C_alloc = pPanel;

        if (!pPanel)
        {
            return 0;
        }

        if (GM_Weapon != -1)
        {
            dword_800ABAE8 = GM_Weapon;
        }
        else if (dword_800ABAE8 < 0)
        {
            dword_800ABAE8 = 0;
        }

        currentPanel = 0;

        for (i = 0; i < 10; i++)
        {
            if (i == dword_800ABAE8)
            {
                AssignXY_8003D1A8(&pPanel->field_20_array[currentPanel], -1, 1);
                currentPanel++;
            }

            if (GM_Weapons[i] >= 0)
            {
                AssignXY_8003D1A8(&pPanel->field_20_array[currentPanel], i, GM_Weapons[i]);
                currentPanel++;
            }
        }
    }
    else
    {
        pPanel = menu_alloc_panel_8003D124(1);
        work->weapons.field_C_alloc = pPanel;

        if (!pPanel)
        {
            return 0;
        }

        AssignXY_8003D1A8(&pPanel->field_20_array[0], -1, 1);
    }

    if (!sub_8003F84C(1))
    {
        menu_panel_free_8003D184(pPanel);
        return 0;
    }

    dword_800AB5E4 = 0;
    dword_800AB5E0 = 0;
    work->weapons.field_10_state = 2;
    sub_8003D520();
    sub_8003CE40(gMenuRightItems_800BD888, 11);
    menu_panel_8003D2BC(work->weapons.field_C_alloc,
                        work->weapons.current.id);
    GM_SeSet2(0, 0x3f, SE_ITEM_OPENWINDOW);
    return 1;
}

void menu_weapon_update_helper2_8003E674(MenuWork *work, u_long *ot)
{
    unsigned short     anim_frame;
    int                anim_frame2;
    int                switched_weapon;
    int                last_id;
    Menu_Item_Unknown *pAlloc;
    PANEL             *pPanel;

    switch (work->weapons.field_10_state)
    {
    case 0:
        anim_frame = work->weapons.field_12_flashingAnimationFrame & 0xffff;
        anim_frame2 = anim_frame & 0xffff;

        if (anim_frame2 != 0)
        {
            work->weapons.field_12_flashingAnimationFrame--;

            if ((anim_frame2 & 3) > 1)
            {
                menu_sub_menu_update_8003DA0C(work, ot, &work->weapons);

                if (((anim_frame2 & 3) == 3) &&
                    (GM_Weapon != work->weapons.current.id) &&
                    menu_weapon_isWeaponDisabled_8003DF30(work->weapons.current.id) &&
                    (DG_UnDrawFrameCount == 0))
                {
                    GM_SeSet2(0, 63, SE_ITEM_CURSOR);
                    break;
                }
            }
        }
        else
        {
            switched_weapon = 0;

            if (menu_weapon_isWeaponDisabled_8003DF30(GM_Weapon))
            {
                last_id = GM_Weapon;
#ifdef PAL
                GM_WeaponChanged = 1;
                GM_Weapon = WP_None;
#else
                GM_Weapon = WP_None;
                GM_WeaponChanged = 1;
#endif
                work->weapons.field_12_flashingAnimationFrame = 19;
                dword_800ABAE8 = last_id;
                break;
            }

            if (GM_Weapon != work->weapons.current.id)
            {
                switched_weapon = 1;
                GM_WeaponChanged = 1;
                printf("HERE %d\n", work->weapons.current.id);

                if (work->weapons.current.id != -1)
                {
                    dword_800ABAE8 = work->weapons.current.id;
                }

                work->weapons.current.id = GM_Weapon;
            }

            if (GM_Weapon >= 0)
            {
                if (switched_weapon != 0)
                {
                    menu_panel_set(menu_weapon_get_weapon_rpk_info_8003DED8(GM_Weapon), 1);
                    work->weapons.field_11 = GM_Weapon;
                }

                work->weapons.current.num = GM_Weapons[GM_Weapon];
                menu_sub_menu_update_8003DA0C(work, ot, &work->weapons);
            }
        }
        break;

    case 2:
        if (menu_8003D538())
        {
            work->weapons.field_10_state = 1;
        }

    case 1:
        pAlloc = work->weapons.field_C_alloc;
        pPanel = &pAlloc->field_20_array[pAlloc->field_0_main.field_4_selected_idx];

        if ((pPanel->pos == 0) && (pPanel->id >= 0))
        {
            if (dword_800AB5E4 == 0)
            {
                if (++dword_800AB5E0 == 4)
                {
                    menu_weapon_printDescription_8003E030(pPanel->id);
                    dword_800AB5E4 = 1;
                }
            }
        }
        else
        {
            dword_800AB5E4 = 0;
            dword_800AB5E0 = 0;
        }

        if (dword_800AB5E4 != 0)
        {
            menu_drawDescriptionPanel_8003F9B4(work, ot, "WEAPON");
        }

        menu_8003D7DC(work, ot, &work->weapons);
        break;

    case 3:
        if (sub_8003D568() != 0)
        {
            work->state = MENU_CLOSED;
            GV_PauseLevel &= ~GV_PAUSE_MENU;
            menu_weapon_update_helper2_helper2_8003E3B0(work);
        }
        else
        {
            menu_8003D7DC(work, ot, &work->weapons);
        }
        break;
    }
}

void menu_weapon_act(MenuWork *work, u_long *ot)
{
    GV_PAD *pPad;
    WINDOW_T *window;
    int selected_id, weapon_id, xoffset;

    pPad = work->pad;

    if (work->state == MENU_CLOSED)
    {
        if (GM_GameStatus & (STATE_TAKING_PHOTO | STATE_MENU_DISABLE))
        {
            return;
        }

        if (!(GM_PlayerStatus & (PLAYER_MENU_DISABLE | PLAYER_WEAPON_DISABLE | PLAYER_PAD_OFF)))
        {
            if (menu_8003DA9C(&work->weapons, pPad))
            {
                if (menu_weapon_update_helper_8003E4B8(work))
                {
                    work->state = MENU_RIGHT_OPEN;
                    GV_PauseLevel |= GV_PAUSE_MENU;
                    sub_8003D520();
                }
            }
            else if ((!(GM_GameStatus & STATE_EQUIP_OFF)) && (pPad->press & PAD_R1))
            {
                weapon_id = GM_Weapon;

                if (GM_Weapon > WP_None)
                {
                    GM_Weapon = WP_None;
                }
                else if (!menu_weapon_isWeaponDisabled_8003DF30(work->weapons.field_11))
                {
                    selected_id = work->weapons.field_11;

                    if (GM_Weapons[selected_id] > WP_None)
                    {
                        GM_Weapon = selected_id;
                    }
                }

                if (weapon_id != GM_Weapon)
                {
                    GM_WeaponChanged = 1;
                    GM_SeSet2(0, 63, SE_ITEM_EQUIP);
                }
            }
        }
    }
    else if (work->state == MENU_RIGHT_OPEN)
    {
        window = &work->weapons;

        if (sub_8003DAFC(window, pPad))
        {
            work->weapons.field_10_state = 3;
        }
        else if (sub_8003D52C() > 255)
        {
            menu_navigation_8003D6CC(window, pPad);

            if (work->weapons.field_10_state == 3)
            {
                work->weapons.field_10_state = 2;
            }
        }
    }
    else if (work->state == MENU_CODEC_OPEN)
    {
        return;
    }
    else
    {
        if (GM_Weapon > WP_None)
        {
            xoffset = sub_8003D52C();

            if (xoffset < 255)
            {
                sub_8003DA60(work, ot, &work->weapons, xoffset / 4, 0);
                work->weapons.field_12_flashingAnimationFrame = 0;
            }
        }
        else
        {
            work->weapons.field_12_flashingAnimationFrame = 0;
        }

        return;
    }

    menu_weapon_update_helper2_8003E674(work, ot);
}

void sub_8003EBDC(MenuWork *work)
{
    PANEL_TEXTURE *pPanelTex;
    int            weapon_index;

    weapon_index = work->weapons.current.id;
    if (weapon_index != -1 || (weapon_index = work->weapons.field_11) != -1)
    {
        pPanelTex = menu_weapon_get_weapon_rpk_info_8003DED8(weapon_index);
        menu_panel_set(pPanelTex, 1);
    }
}

void menu_weapon_init(MenuWork *work)
{
    work->modules[MENU_WEAPON] = menu_weapon_act;
    work->weapons.current.id = -1;
    work->weapons.field_10_state = 0;
    work->weapons.field_12_flashingAnimationFrame = 0;
    work->weapons.current.pos = 0;
    work->weapons.current.current = 1;
    work->weapons.field_11 = -1;
    work->flag |= 2;
    dword_800ABAE8 = 0;
    menu_set_panel_config_8003D6A8(&work->weapons, 1, draw_weapon);
    menu_inventory_right_init_items_8003DE50();
    sub_8003EBDC(work);
}

void menu_weapon_kill(MenuWork *work)
{
    work->flag &= ~0x2;
}

void MENU_ResetWeaponPos(void)
{
    dword_800ABAE8 = 0;
}
