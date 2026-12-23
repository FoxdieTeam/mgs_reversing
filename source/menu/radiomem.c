#include <stdio.h>
#include "mgstype.h"
#include "menuman.h"
#include "game.h"
#include "menu/radio.h"

typedef struct RadioCodecStru_800ABB98
{
    short       idx;
    short       field_2;
    short       field_4_count;
    short       field_6; // Last pressed button in menu_radio_codec_helper_helper2_8004DF68
    short       field_8;
    short       field_a;
    KCB        *field_c_kcb;
    RadioMemory field_10_array[ RADIO_MEMORY_COUNT ];
} RadioCodecStru_800ABB98;

RadioMemory radio_memory[ RADIO_MEMORY_COUNT ];

RadioCodecStru_800ABB98 *SECTION(".sbss") stru_800ABB98;
short                    SECTION(".sbss") word_800ABB9C;
short                    SECTION(".sbss") gRadioCodecFrequency_800ABB9E;

STATIC int current_call = 0;

MENU_TRI stru_8009EC44 = {155, 125, 160, 120, 165, 125, 0x80808080};
MENU_TRI stru_8009EC54 = {156, 212, 160, 216, 164, 212, 0x80808080};

static RadioMemory *FindEntry( int freq )
{
    RadioMemory *contact;
    int i;

    contact = radio_memory;
    for ( i = 0; i < RADIO_MEMORY_COUNT; i++ )
    {
        if ( contact->freq == freq ) return contact;
        contact++;
    }
    return NULL;
}

static RadioMemory *NextEntry( void )
{
    return FindEntry( 0 ); /* find the next free entry */
}

void menu_radio_compact_free_vars_8004D3D8( void )
{
    RadioMemory *contact, *next;
    int          i, j;

    contact = &radio_memory[ 0 ];
    for ( i = 0; i < RADIO_MEMORY_COUNT; i++, contact++ )
    {
        j = i + 1;
        if ( contact->freq == 0 )
        {
            for ( next = contact + 1; j < RADIO_MEMORY_COUNT; j++, next++ )
            {
                if ( next->freq != 0 )
                {
                    *contact = *next;
                    next->freq = 0;
                    break;
                }
            }
            if ( j == RADIO_MEMORY_COUNT )
            {
                return;
            }
        }
    }
}

void sub_8004D4A0(RadioCodecStru_800ABB98 *pStru)
{
    int  i;
    int  field_2;
    int  param_2, param_3;
    int  count;
    KCB *kcb;

    char pad[32]; // unused stack...

    kcb = pStru->field_c_kcb;
    font_clear(kcb);

    field_2 = pStru->field_2;
    count = pStru->field_4_count - field_2;
    if (count > 8)
    {
        count = 8;
    }

    param_3 = 0;
    param_2 = 0;
    for (i = 0; i < count; i++)
    {
        font_draw_string(kcb, param_2, param_3, pStru->field_10_array[i + field_2].name, 2);

#ifdef PAL
        if (i % 2 == 0)
        {
            param_2 = 96;
        }
        else
        {
            param_2 = 0;
            param_3 = param_3 + 12;
        }
#else
        param_2 = 96;
        if (i % 2)
        {
            param_2 = 0;
            param_3 = param_3 + 12;
        }
#endif
    }

    font_update(kcb);
}

void sub_8004D580(int pressed)
{
    int                      new_idx;
    RadioCodecStru_800ABB98 *pStru;

    if (pressed != 0)
    {
        GM_SeSet2(0, 0x3f, SE_RADIO_CURSOR);
    }

    pStru = stru_800ABB98;
    stru_800ABB98->idx += pressed;
    new_idx = stru_800ABB98->idx;

    if (new_idx < 0 || new_idx >= pStru->field_4_count)
    {
        pStru->idx -= pressed;
    }
    else if (new_idx < pStru->field_2)
    {
        pStru->field_2 -= 2;
    }
    else if (pStru->field_2 + 8 <= new_idx)
    {
        pStru->field_2 += 2;
    }

    sub_8004D4A0(pStru);
}

void menu_radio_draw_mem(MenuWork *work, u_long *ot)
{
    TextConfig config;
    char       buffer[32];

    int count;
    RadioCodecStru_800ABB98 *pCodec;

    MenuPrim *pPrim;

    int x, y;
    int i;
    int yend;

    RadioMemory *pMemory;

    int temp_s0;
    int var_a1;
    int var_a3;

    TILE     *pTile;
    SPRT     *pSprt;
    SPRT     *pSprt2;
    DR_TPAGE *pTpage;
    LINE_F2  *pLine;
    LINE_F4  *pLine2;

    int temp;

    if ( (work->field_212 == 0) && ((GV_Time % 16) >= 5) )
    {
        if (stru_800ABB98->field_2 > 0)
        {
            menu_draw_triangle(work->prim, &stru_8009EC44);
        }

        if ((stru_800ABB98->field_2 + 8) < stru_800ABB98->field_4_count)
        {
            menu_draw_triangle(work->prim, &stru_8009EC54);
        }
    }

    pCodec = stru_800ABB98;
    temp_s0 = stru_800ABB98->field_2;
    count = stru_800ABB98->field_4_count - stru_800ABB98->field_2;
    pPrim = work->prim;

    if (count > 8)
    {
        count = 8;
    }

    y = 0;
    x = 0;

    for (i = 0; i < 8; i++)
    {
        if (i < count)
        {
            config.xpos = x + 26;
            config.ypos = y + 136;
            config.color = 0x643D472E;
            config.flags = 0;

            pMemory = &pCodec->field_10_array[temp_s0 + i];

            sprintf(buffer, "%03d", pMemory->freq / 100);
            _menu_number_draw_string(pPrim, &config, buffer);

            config.xpos = x + 46;

            sprintf(buffer, "%02d", pMemory->freq % 100);
            _menu_number_draw_string(pPrim, &config, buffer);

            _NEW_PRIM(pTile, pPrim);
            LSTORE(config.color, &pTile->r0);
            setXY0(pTile, x + 44, y + 139);
            setWH(pTile, 1, 2);
            setTile(pTile);
            addPrim(pPrim->ot, pTile);

            _NEW_PRIM(pSprt, pPrim);
            LSTORE(0x80808080, &pSprt->r0);
            setUV0(pSprt, (i & 1) ? 96 : 0, ((i / 2) * 12) + 4);
            setWH(pSprt, 96, 12);
            setClut(pSprt, 960, 510);
            setXY0(pSprt, x + 64, y + 133);
            setSprt(pSprt);
            addPrim(ot, pSprt);

            if ((temp_s0 + i) == pCodec->idx)
            {
                LSTORE(0x66C0C0C0, &pSprt->r0);

                for (var_a3 = -1; var_a3 < 2; var_a3++)
                {
                    for (var_a1 = -1; var_a1 < 2; var_a1++)
                    {
                        if ((var_a1 != 0) || (var_a3 != 0))
                        {
                            _NEW_PRIM(pSprt2, pPrim);
                            *pSprt2 = *pSprt;
                            LSTORE(0x66606060, &pSprt2->r0);
                            pSprt2->x0 += var_a1;
                            pSprt2->y0 += var_a3;
                            addPrim(ot, pSprt2);
                        }
                    }
                }
            }

            _NEW_PRIM(pTpage, pPrim);
            setDrawTPage(pTpage, 1, 0, getTPage(0, 1, 960, 256));
            addPrim(ot, pTpage);
        }

        _NEW_PRIM(pTile, pPrim);
        LSTORE(0x1A1F13, &pTile->r0);
        setXY0(pTile, x + 25, y + 134);
        setWH(pTile, 35, 9);
        setTile(pTile);
        addPrim(pPrim->ot, pTile);

        _NEW_PRIM(pLine, pPrim);

#ifdef PAL
        LSTORE(0x1A1F13, &pLine->r0);

        pLine->x0 = x + 23;
        pLine->x1 = x + 159;

        pLine->y1 = pLine->y0 = y + 145;
#else
        pLine->x0 = x + 23;
        pLine->x1 = x + 159;

        pLine->y0 = y + 145;
        pLine->y1 = y + 145;

        LSTORE(0x1A1F13, &pLine->r0);
#endif
        setLineF2(pLine);
        addPrim(pPrim->ot, pLine);

        _NEW_PRIM(pTile, pPrim);
        LSTORE(0, &pTile->r0);
        setXY0(pTile, x + 22, y + 133);
        setWH(pTile, 138, 16);
        setTile(pTile);
        addPrim(pPrim->ot, pTile);

#ifdef PAL
        if (!(i & 1))
        {
            x = 138;
        }
        else
        {
            x = 0;

            if (work->field_212 > 0)
            {
                temp = y + 20;
                y = temp - work->field_212 * 5;
            }
            else
            {
                y += 20;
            }
        }
#else
        x = 138;

        if (i & 1)
        {
            x = 0;

            if (work->field_212 > 0)
            {
                temp = y + 20;
                y = temp - work->field_212 * 5;
            }
            else
            {
                y += 20;
            }
        }
#endif
    }

    yend = y + 136;

    NEW_PRIM(pLine2, work);
    LSTORE(0x1A1F13, &pLine2->r0);

    pLine2->x0 = 75;
    pLine2->y0 = 114;

    pLine2->y1 = 114;
    pLine2->x1 = 16;

    pLine2->x2 = 16;
#ifdef PAL
    pLine2->y3 = pLine2->y2 = yend;
#else
    pLine2->y2 = yend;

    pLine2->y3 = yend;
#endif
    pLine2->x3 = 160;

    setLineF4(pLine2);
    addPrim(ot, pLine2);

    NEW_PRIM(pLine2, work);
    LSTORE(0x1A1F13, &pLine2->r0);

    pLine2->x0 = 244;
    pLine2->y0 = 114;

    pLine2->y1 = 114;
    pLine2->x1 = 304;

    pLine2->x2 = 304;
#ifdef PAL
    pLine2->y3 = pLine2->y2 = yend;
#else
    pLine2->y2 = yend;

    pLine2->y3 = yend;
#endif
    pLine2->x3 = 160;

    setLineF4(pLine2);
    addPrim(ot, pLine2);

    if (word_800ABB9C != 0)
    {
        work->field_212 += word_800ABB9C;

        if ( (work->field_212 < 1) || (work->field_212 > 4) )
        {
            word_800ABB9C = 0;
        }
    }
}

//onwards is definitely radiomem.c
void menu_radio_codec_helper_helper4_8004DE20(MenuWork *work)
{
    RadioCodecStru_800ABB98 *stru_800ABB98_copy;
    RadioMemory             *radioMemoryIter;
    int                      i;
    int                      count;

    init_radio_message_board(work);
    stru_800ABB98 = (RadioCodecStru_800ABB98 *)GV_AllocMemory(GV_PACKET_MEMORY0, sizeof(RadioCodecStru_800ABB98));
    stru_800ABB98_copy = stru_800ABB98;
    count = 0;
    i = 0;
    radioMemoryIter = radio_memory;

#ifdef PAL
    for (; i < RADIO_MEMORY_COUNT; radioMemoryIter++, i++)
#else
    for (; i < RADIO_MEMORY_COUNT; i++, radioMemoryIter++)
#endif
    {
#ifdef PAL
        if (radio_memory[i].freq != 0)
#else
        if (radioMemoryIter->freq != 0)
#endif
        {
            stru_800ABB98_copy->field_10_array[count] = *radioMemoryIter;
            count++;
        }
    }

    stru_800ABB98_copy->field_4_count = count;
    stru_800ABB98_copy->idx = current_call;
    stru_800ABB98->field_2 = 0;
    stru_800ABB98_copy->field_6 = 2;
    stru_800ABB98_copy->field_8 = 14;
    word_800ABB9C = -1;
    stru_800ABB98->field_c_kcb = work->kcb;
    work->field_212 = 4;
    sub_8004D580(0);
    font_set_color(stru_800ABB98->field_c_kcb, 2, 0x1d05, 0);
}

void menu_radio_codec_helper__helper3_sub_8004DF44(void)
{
    GV_FreeMemory(GV_PACKET_MEMORY0, stru_800ABB98);
}

int menu_radio_codec_helper_helper2_8004DF68( MenuWork *work, GV_PAD *pad )
{
    RadioCodecStru_800ABB98 *pStru;
    int status;

    pStru = stru_800ABB98;
    status = 0;

    if ( pad->status & ( PAD_UP | PAD_DOWN ) )
    {
        status = ( pad->status & PAD_UP ) ? -2 : 2;
    }
    else if ( pad->status & ( PAD_LEFT | PAD_RIGHT ) )
    {
        status = ( pad->status & PAD_LEFT ) ? -1 : 1;
    }

    if ( status != 0 )
    {
        if (pStru->field_6 == status)
        {
            pStru->field_8--;
            if (pStru->field_8 < 0)
            {
                sub_8004D580(status);
                pStru->field_8 = 2;
            }
        }
        else
        {
            sub_8004D580(status);
            pStru->field_8 = 10;
            pStru->field_6 = status;
        }
    }
    else
    {
        pStru->field_6 = 0;
    }

    if ( pad->press & PAD_CIRCLE )
    {
#ifdef PAL
        gRadioCodecFrequency_800ABB9E = pStru->field_10_array[pStru->idx].freq;
        current_call = pStru->idx;
#else
        current_call = pStru->idx;
        gRadioCodecFrequency_800ABB9E = pStru->field_10_array[current_call].freq;
#endif
        word_800ABB9C = 1;
        GM_SeSet2(0, 0x3f, SE_RADIO_SELECT);
    }

    if ( pad->press & PAD_CROSS )
    {
        gRadioCodecFrequency_800ABB9E = -1;
        word_800ABB9C = 1;
        GM_SeSet2(0, 0x3f, SE_RADIO_CANCEL);
    }

    if (word_800ABB9C == 0 && work->field_212 > 4)
    {
        return gRadioCodecFrequency_800ABB9E;
    }

    return 0;
}

void MENU_InitRadioMemory( void )
{
    RadioMemory *contact;
    int          i;

    contact = radio_memory;
    for ( i = RADIO_MEMORY_COUNT - 1; i >= 0; i-- )
    {
        contact->freq = 0;
        contact++;
    }
}

void MENU_SetRadioMesg( int freq, char *name )
{
    RadioMemory *contact;

    contact = FindEntry( freq );
    if ( contact == NULL ) contact = NextEntry();

    if ( strcmp( name, "clear" ) == 0 )
    {
        current_call = 0;
        contact->freq = 0;
    }
    else
    {
        contact->freq = freq;
        strcpy( contact->name, name );
    }

    menu_radio_compact_free_vars_8004D3D8();
}

void MENU_SetCallFreq( int freq )
{
    RadioMemory *contact;

    contact = FindEntry( freq );
    if ( contact != NULL ) current_call = contact - radio_memory;
}
