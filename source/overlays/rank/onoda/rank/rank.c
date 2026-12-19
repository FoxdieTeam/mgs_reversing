#include <stdio.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

/* Same as everywhere else, though size is different */
typedef struct _TEXT {
    /* 0x00 */ SPRT  sprt[ 2 ];          /* per GV_Clock */
    /* 0x28 */ SPRT  outline[ 2 ][ 4 ];  /* sprt shifted by small offsets, per GV_Clock */
    /* 0xC8 */ char *string;             /* pending string, rendered then cleared */
    /* 0xCC */ short visible;
    /* 0xCE */ short unused;
    /* 0xD0 */ short x;
    /* 0xD2 */ short y;
    /* 0xD4 */ short w;
    /* 0xD6 */ short h;
    /* 0xD8 */ short font_x;
    /* 0xDA */ short font_y;
    /* 0xDC */ short clut_x;
    /* 0xDE */ short clut_y;
} TEXT;

typedef struct _TEXT_LOC {
    int   num;
    short x;
    short y;
    int   color;
} TEXT_LOC;

typedef struct _Work {
    /* 0x000 */ GV_ACT   actor;
    /* 0x020 */ GV_PAD  *pad;
    /* 0x024 */ DG_PRIM *prim;
    /* 0x028 */ DG_PRIM *prim_cur;
    /* 0x02C */ POLY_FT4 pol[ 16 ];
    /* 0x2AC */ POLY_FT4 pol_cur[ 9 ];
    /* 0x414 */ int      end_proc;
    /* 0x418 */ int      time_proc;
    /* 0x41C */ int      z[ 16 ];
    /* 0x45C */ int      z_cur[ 9 ];
    /* 0x480 */ int      time;
    /* 0x484 */ int      state;
    /* 0x488 */ int      play_hours;
    /* 0x48C */ int      play_minutes;
    /* 0x490 */ int      play_seconds;
    /* 0x494 */ int      field_494;
    /* 0x498 */ int      field_498;
    /* 0x49C */ int      field_49C;
    /* 0x4A0 */ int      field_4A0;
    /* 0x4A4 */ int      field_4A4;
    /* 0x4A8 */ int      field_4A8;
    /* 0x4AC */ int      field_4AC;
    /* 0x4B0 */ int      field_4B0;
    /* 0x4B4 */ int      field_4B4;
    /* 0x4B8 */ KCB      kcb[ 1 ];

    /* 0x4E4 */ char     pad4E4[ 0x14 ];
    /* 0x4F8 */ DR_TPAGE tpage;

    /* 0x500 */ TEXT    text[ 1 ];
    /* 0x5E0 */ int     font_x;
    /* 0x5E4 */ int     font_y;
    /* 0x5E8 */ int     clut_x;
    /* 0x5EC */ int     clut_y;
    /* 0x5F0 */ int     select;
    /* 0x5F4 */ int     count;
    /* 0x5F8 */ int     field_5F8;
} Work;

/*---------------------------------------------------------------------------*/

extern TEXT_LOC    rank_dword_800CBA70[];
extern u_char      rank_dword_800CBA7C[];
extern int         rank_dword_800CBAAC[];
extern signed char rank_dword_800CBB6C[];
extern signed char rank_dword_800CBB74[];

const char rank_dword_800E09A0[] = "PLAY TIME /";
const char rank_dword_800E09AC[] = "%d";
const char rank_dword_800E09B0[] = ":";
const char rank_dword_800E09B4[] = "SAVE /";
const char rank_dword_800E09BC[] = "TIMES";
const char rank_dword_800E09C4[] = "CONTINUE /";
const char rank_dword_800E09D0[] = "BEING FOUND /";
const char rank_dword_800E09E0[] = "ENEMIES /";
const char rank_dword_800E09EC[] = "KILLED";
const char rank_dword_800E09F4[] = "RATIONS /";
const char rank_dword_800E0A00[] = "USED";
const char rank_dword_800E0A08[] = "GAME LEVEL /";
const char rank_dword_800E0A18[] = "VERY EASY";
const char rank_dword_800E0A24[] = "EASY";
const char rank_dword_800E0A2C[] = "NORMAL";
const char rank_dword_800E0A34[] = "HARD";
const char rank_dword_800E0A3C[] = "EXTREME";
const char rank_dword_800E0A44[] = "USED ITEM /";
const char rank_dword_800E0A50[] = "STEALTH";
const char rank_dword_800E0A58[] = "BANDANA";
const char rank_dword_800E0A60[] = "USED ITEMS /";
const char rank_dword_800E0A70[] = "CODE NAME";
const char rank_dword_800E0A7C[] = "SPECIAL ITEMS";

/*---------------------------------------------------------------------------*/

void rank_800D4CB8( Work *work, int index )
{
    RECT rect;
    KCB *kcb;

    kcb = &work->kcb[ index ];

    if ( work->font_y + 21 >= 512 )
    {
        work->font_y = 256;
        work->font_x = 960;
        work->clut_y = 276;
        work->clut_x = work->font_x;
    }

    rect.x = work->font_x;
    rect.y = work->font_y;
    rect.w = 64;
    rect.h = 21;

    work->text[ index ].font_x = work->font_x;
    work->text[ index ].font_y = work->font_y;
    work->font_y += 21;

    font_init_kcb( kcb, &rect, work->clut_x, work->clut_y );

    work->text[ index ].clut_x = work->clut_x;
    work->text[ index ].clut_y = work->clut_y;
    work->clut_y += 21;

    font_set_kcb( kcb, -1, -1, 0, 6, 2, 0 );
    font_set_buffer( kcb, GV_AllocMemory( GV_NORMAL_MEMORY, font_get_buffer_size( kcb ) ) );
    font_set_color( kcb, 0, rank_dword_800CBA70[ index ].color, 0 );
    font_clut_update( kcb );
}

void rank_800D4E2C( Work *work, int index )
{
    char     *string;
    KCB      *kcb;
    TEXT_LOC *loc;

    string = work->text[ index ].string;
    if ( string == NULL )
    {
        return;
    }

    kcb = &work->kcb[ index ];
    font_print_string( kcb, string );
    font_update( kcb );
    font_clut_update( kcb );

    work->text[ index ].w = kcb->max_width;
    work->text[ index ].h = kcb->max_height - 1;

    loc = &rank_dword_800CBA70[ index ];
    if ( loc->num == 0 )
    {
        work->text[ index ].x = loc->x;
        work->text[ index ].y = loc->y;
    }
    else if ( loc->num == 1 )
    {
        work->text[ index ].x = loc->x - kcb->max_width / 2;
        work->text[ index ].y = loc->y - kcb->max_height / 2;
    }

    work->text[ index ].string = NULL;
    work->text[ index ].visible = 1;
}

#define RANK_MAX_TEXTS 1

void rank_800D4F70( Work *work, u_long *ot )
{
    int       index;
    int       i, j, k;
    int       found;
    SPRT     *sprt;
    SPRT     *sprt2;
    DR_TPAGE *tpage;
    DR_TPAGE *tpage2;

    index = 0;

    for ( i = 0; i < RANK_MAX_TEXTS / 12; i++ )
    {
        found = 0;

        for ( j = 0; j < 12; j++ )
        {
            if ( work->text[ index ].visible != 1 )
            {
                continue;
            }

            found = 1;

            sprt = &work->text[ index ].sprt[ GV_Clock ];
            LSTORE( 0x00808080, &sprt->r0 );
            LCOPY( &work->text[ index ].x, &sprt->x0 );
            LCOPY( &work->text[ index ].w, &sprt->w );
            setUV0( sprt, 0, work->text[ index ].font_y );
            setClut( sprt, work->text[ index ].clut_x, work->text[ index ].clut_y );
            setSprt( sprt );
            addPrim( ot, sprt );

            sprt2 = work->text[ index ].outline[ GV_Clock ];
            for ( k = 0; k < 8; k += 2 )
            {
                *sprt2 = *sprt;
                LSTORE( 0x64000000, &sprt2->r0 );
                sprt2->x0 += rank_dword_800CBB6C[ k ];
                sprt2->y0 += rank_dword_800CBB6C[ k + 1 ];
                addPrim( ot, sprt2 );
                sprt2++;
            }

            index++;
        }

        if ( found != 0 )
        {
            tpage = &work->tpage + i;
            setDrawTPage( tpage, 1, 0, getTPage( 0, 0, 896 + i * 64, 256 ) );
            addPrim( ot, tpage );
        }
    }

    found = 0;

    for ( j = 0; j < RANK_MAX_TEXTS % 12; j++ )
    {
        if ( work->text[ index ].visible != 1 )
        {
            continue;
        }

        found = 1;

        sprt = &work->text[ index ].sprt[ GV_Clock ];
        LSTORE( 0x00808080, &sprt->r0 );
        LCOPY( &work->text[ index ].x, &sprt->x0 );
        LCOPY( &work->text[ index ].w, &sprt->w );
        setUV0( sprt, 0, work->text[ index ].font_y );
        setClut( sprt, work->text[ index ].clut_x, work->text[ index ].clut_y );
        setSprt( sprt );
        addPrim( ot, sprt );

        sprt2 = work->text[ index ].outline[ GV_Clock ];
        for ( k = 0; k < 8; k += 2 )
        {
            *sprt2 = *sprt;
            LSTORE( 0x64000000, &sprt2->r0 );
            sprt2->x0 += rank_dword_800CBB74[ k ];
            sprt2->y0 += rank_dword_800CBB74[ k + 1 ];
            addPrim( ot, sprt2 );
            sprt2++;
        }

        index++;
    }

    if ( found != 0 )
    {
        tpage2 = &work->tpage + i;
        setDrawTPage( tpage2, 1, 0, getTPage( 0, 0, 896 + i * 64, 256 ) );
        addPrim( ot, tpage2 );
    }
}

void rank_800D51EC( Work *work, int index, int color )
{
    font_set_color( &work->kcb[ index ], 0, color, 0 );
    font_clut_update( &work->kcb[ index ] );
}

void *rank_800D523C( KCB *kcb )
{
    return kcb->cbuffer;
}

void rank_800D5248( Work *work )
{
    POLY_FT4 *src;
    POLY_FT4 *dst;
    int       i;

    src = work->pol;
    dst = (POLY_FT4 *)work->prim->packs[ GV_Clock ];
    for ( i = 0; i < 16; i++ )
    {
        *dst = *src;
        SSTOREL( work->z[ i ], dst );
        src++;
        dst++;
    }

    src = work->pol_cur;
    dst = (POLY_FT4 *)work->prim_cur->packs[ GV_Clock ];
    for ( i = 0; i < 9; i++ )
    {
        *dst = *src;
        SSTOREL( work->z_cur[ i ], dst );
        src++;
        dst++;
    }
}

void rank_800D536C( Work *work )
{
    int minutes;
    int hours;
    int seconds;
    int num;
    int hund;
    int tens;
    int unit;

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 164, 60, 0x11 ); break;
    case 1: MENU_Locate( 164, 57, 0x11 ); break;
    case 2: MENU_Locate( 164, 53, 0x11 ); break;
    case 3: MENU_Locate( 164, 47, 0x11 ); break;
    }
    MENU_Color( 82, 140, 123 );
    MENU_Printf( rank_dword_800E09A0 );

    hours   = work->play_hours;
    minutes = work->play_minutes;
    seconds = work->play_seconds;
    if ( hours >= 100 )
    {
        hours   = 99;
        minutes = 59;
        seconds = 59;
    }

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 172, 60, 0x10 ); break;
    case 1: MENU_Locate( 172, 57, 0x10 ); break;
    case 2: MENU_Locate( 172, 53, 0x10 ); break;
    case 3: MENU_Locate( 172, 47, 0x10 ); break;
    }
    MENU_Color( 140, 181, 181 );
    MENU_Printf( rank_dword_800E09AC, hours / 10 );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 181, 60, 0x10 ); break;
    case 1: MENU_Locate( 181, 57, 0x10 ); break;
    case 2: MENU_Locate( 181, 53, 0x10 ); break;
    case 3: MENU_Locate( 181, 47, 0x10 ); break;
    }
    MENU_Color( 140, 181, 181 );
    MENU_Printf( rank_dword_800E09AC, hours % 10 );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 193, 60, 0x10 ); break;
    case 1: MENU_Locate( 193, 57, 0x10 ); break;
    case 2: MENU_Locate( 193, 53, 0x10 ); break;
    case 3: MENU_Locate( 193, 47, 0x10 ); break;
    }
    MENU_Color( 140, 181, 181 );
    MENU_Printf( rank_dword_800E09B0, hours % 10 );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 199, 60, 0x10 ); break;
    case 1: MENU_Locate( 199, 57, 0x10 ); break;
    case 2: MENU_Locate( 199, 53, 0x10 ); break;
    case 3: MENU_Locate( 199, 47, 0x10 ); break;
    }
    MENU_Color( 140, 181, 181 );
    MENU_Printf( rank_dword_800E09AC, minutes / 10 );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 208, 60, 0x10 ); break;
    case 1: MENU_Locate( 208, 57, 0x10 ); break;
    case 2: MENU_Locate( 208, 53, 0x10 ); break;
    case 3: MENU_Locate( 208, 47, 0x10 ); break;
    }
    MENU_Color( 140, 181, 181 );
    MENU_Printf( rank_dword_800E09AC, minutes % 10 );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 220, 60, 0x10 ); break;
    case 1: MENU_Locate( 220, 57, 0x10 ); break;
    case 2: MENU_Locate( 220, 53, 0x10 ); break;
    case 3: MENU_Locate( 220, 47, 0x10 ); break;
    }
    MENU_Color( 140, 181, 181 );
    MENU_Printf( rank_dword_800E09B0, minutes % 10 );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 226, 60, 0x10 ); break;
    case 1: MENU_Locate( 226, 57, 0x10 ); break;
    case 2: MENU_Locate( 226, 53, 0x10 ); break;
    case 3: MENU_Locate( 226, 47, 0x10 ); break;
    }
    MENU_Color( 140, 181, 181 );
    MENU_Printf( rank_dword_800E09AC, seconds / 10 );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 235, 60, 0x10 ); break;
    case 1: MENU_Locate( 235, 57, 0x10 ); break;
    case 2: MENU_Locate( 235, 53, 0x10 ); break;
    case 3: MENU_Locate( 235, 47, 0x10 ); break;
    }
    MENU_Color( 140, 181, 181 );
    MENU_Printf( rank_dword_800E09AC, seconds % 10 );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 164, 74, 0x11 ); break;
    case 1: MENU_Locate( 164, 68, 0x11 ); break;
    case 2: MENU_Locate( 164, 64, 0x11 ); break;
    case 3: MENU_Locate( 164, 58, 0x11 ); break;
    }
    MENU_Color( 82, 140, 123 );
    MENU_Printf( rank_dword_800E09B4 );

    num = GM_SaveCount;
    if ( num >= 1000 ) num = 999;
    hund = num / 100;
    tens = num % 100 / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 172, 74, 0x10 ); break;
        case 1: MENU_Locate( 172, 68, 0x10 ); break;
        case 2: MENU_Locate( 172, 64, 0x10 ); break;
        case 3: MENU_Locate( 172, 58, 0x10 ); break;
        }
        MENU_Color( 140, 181, 181 );
        MENU_Printf( rank_dword_800E09AC, hund );
    }
    if ( tens != 0 || hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 181, 74, 0x10 ); break;
        case 1: MENU_Locate( 181, 68, 0x10 ); break;
        case 2: MENU_Locate( 181, 64, 0x10 ); break;
        case 3: MENU_Locate( 181, 58, 0x10 ); break;
        }
        MENU_Color( 140, 181, 181 );
        MENU_Printf( rank_dword_800E09AC, tens );
    }
    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 190, 74, 0x10 ); break;
    case 1: MENU_Locate( 190, 68, 0x10 ); break;
    case 2: MENU_Locate( 190, 64, 0x10 ); break;
    case 3: MENU_Locate( 190, 58, 0x10 ); break;
    }
    MENU_Color( 140, 181, 181 );
    MENU_Printf( rank_dword_800E09AC, unit );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 214, 74, 0x10 ); break;
    case 1: MENU_Locate( 214, 68, 0x10 ); break;
    case 2: MENU_Locate( 214, 64, 0x10 ); break;
    case 3: MENU_Locate( 214, 58, 0x10 ); break;
    }
    MENU_Color( 82, 140, 123 );
    MENU_Printf( rank_dword_800E09BC );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 164, 88, 0x11 ); break;
    case 1: MENU_Locate( 164, 79, 0x11 ); break;
    case 2: MENU_Locate( 164, 75, 0x11 ); break;
    case 3: MENU_Locate( 164, 69, 0x11 ); break;
    }
    MENU_Color( 82, 140, 123 );
    MENU_Printf( rank_dword_800E09C4 );

    num = GM_ContinueCount;
    if ( num >= 1000 ) num = 999;
    hund = num / 100;
    tens = num % 100 / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 172, 88, 0x10 ); break;
        case 1: MENU_Locate( 172, 79, 0x10 ); break;
        case 2: MENU_Locate( 172, 75, 0x10 ); break;
        case 3: MENU_Locate( 172, 69, 0x10 ); break;
        }
        MENU_Color( 140, 181, 181 );
        MENU_Printf( rank_dword_800E09AC, hund );
    }
    if ( tens != 0 || hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 181, 88, 0x10 ); break;
        case 1: MENU_Locate( 181, 79, 0x10 ); break;
        case 2: MENU_Locate( 181, 75, 0x10 ); break;
        case 3: MENU_Locate( 181, 69, 0x10 ); break;
        }
        MENU_Color( 140, 181, 181 );
        MENU_Printf( rank_dword_800E09AC, tens );
    }
    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 190, 88, 0x10 ); break;
    case 1: MENU_Locate( 190, 79, 0x10 ); break;
    case 2: MENU_Locate( 190, 75, 0x10 ); break;
    case 3: MENU_Locate( 190, 69, 0x10 ); break;
    }
    MENU_Color( 140, 181, 181 );
    MENU_Printf( rank_dword_800E09AC, unit );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 214, 88, 0x10 ); break;
    case 1: MENU_Locate( 214, 79, 0x10 ); break;
    case 2: MENU_Locate( 214, 75, 0x10 ); break;
    case 3: MENU_Locate( 214, 69, 0x10 ); break;
    }
    MENU_Color( 82, 140, 123 );
    MENU_Printf( rank_dword_800E09BC );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 164, 102, 0x11 ); break;
    case 1: MENU_Locate( 164, 90, 0x11 ); break;
    case 2: MENU_Locate( 164, 86, 0x11 ); break;
    case 3: MENU_Locate( 164, 80, 0x11 ); break;
    }
    MENU_Color( 82, 140, 123 );
    MENU_Printf( rank_dword_800E09D0 );

    num = GM_EnemyWatchCount;
    if ( num >= 1000 ) num = 999;
    hund = num / 100;
    tens = num % 100 / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 172, 102, 0x10 ); break;
        case 1: MENU_Locate( 172, 90, 0x10 ); break;
        case 2: MENU_Locate( 172, 86, 0x10 ); break;
        case 3: MENU_Locate( 172, 80, 0x10 ); break;
        }
        MENU_Color( 140, 181, 181 );
        MENU_Printf( rank_dword_800E09AC, hund );
    }
    if ( tens != 0 || hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 181, 102, 0x10 ); break;
        case 1: MENU_Locate( 181, 90, 0x10 ); break;
        case 2: MENU_Locate( 181, 86, 0x10 ); break;
        case 3: MENU_Locate( 181, 80, 0x10 ); break;
        }
        MENU_Color( 140, 181, 181 );
        MENU_Printf( rank_dword_800E09AC, tens );
    }
    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 190, 102, 0x10 ); break;
    case 1: MENU_Locate( 190, 90, 0x10 ); break;
    case 2: MENU_Locate( 190, 86, 0x10 ); break;
    case 3: MENU_Locate( 190, 80, 0x10 ); break;
    }
    MENU_Color( 140, 181, 181 );
    MENU_Printf( rank_dword_800E09AC, unit );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 214, 102, 0x10 ); break;
    case 1: MENU_Locate( 214, 90, 0x10 ); break;
    case 2: MENU_Locate( 214, 86, 0x10 ); break;
    case 3: MENU_Locate( 214, 80, 0x10 ); break;
    }
    MENU_Color( 82, 140, 123 );
    MENU_Printf( rank_dword_800E09BC );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 164, 116, 0x11 ); break;
    case 1: MENU_Locate( 164, 101, 0x11 ); break;
    case 2: MENU_Locate( 164, 97, 0x11 ); break;
    case 3: MENU_Locate( 164, 91, 0x11 ); break;
    }
    MENU_Color( 82, 140, 123 );
    MENU_Printf( rank_dword_800E09E0 );

    num = GM_EnemyKillCount;
    if ( num >= 1000 ) num = 999;
    hund = num / 100;
    tens = num % 100 / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 172, 116, 0x10 ); break;
        case 1: MENU_Locate( 172, 101, 0x10 ); break;
        case 2: MENU_Locate( 172, 97, 0x10 ); break;
        case 3: MENU_Locate( 172, 91, 0x10 ); break;
        }
        MENU_Color( 140, 181, 181 );
        MENU_Printf( rank_dword_800E09AC, hund );
    }
    if ( tens != 0 || hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 181, 116, 0x10 ); break;
        case 1: MENU_Locate( 181, 101, 0x10 ); break;
        case 2: MENU_Locate( 181, 97, 0x10 ); break;
        case 3: MENU_Locate( 181, 91, 0x10 ); break;
        }
        MENU_Color( 140, 181, 181 );
        MENU_Printf( rank_dword_800E09AC, tens );
    }
    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 190, 116, 0x10 ); break;
    case 1: MENU_Locate( 190, 101, 0x10 ); break;
    case 2: MENU_Locate( 190, 97, 0x10 ); break;
    case 3: MENU_Locate( 190, 91, 0x10 ); break;
    }
    MENU_Color( 140, 181, 181 );
    MENU_Printf( rank_dword_800E09AC, unit );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 214, 116, 0x10 ); break;
    case 1: MENU_Locate( 214, 101, 0x10 ); break;
    case 2: MENU_Locate( 214, 97, 0x10 ); break;
    case 3: MENU_Locate( 214, 91, 0x10 ); break;
    }
    MENU_Color( 82, 140, 123 );
    MENU_Printf( rank_dword_800E09EC );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 164, 130, 0x11 ); break;
    case 1: MENU_Locate( 164, 112, 0x11 ); break;
    case 2: MENU_Locate( 164, 108, 0x11 ); break;
    case 3: MENU_Locate( 164, 102, 0x11 ); break;
    }
    MENU_Color( 82, 140, 123 );
    MENU_Printf( rank_dword_800E09F4 );

    num = GM_RationUseCount;
    if ( num >= 1000 ) num = 999;
    hund = num / 100;
    tens = num % 100 / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 172, 130, 0x10 ); break;
        case 1: MENU_Locate( 172, 112, 0x10 ); break;
        case 2: MENU_Locate( 172, 108, 0x10 ); break;
        case 3: MENU_Locate( 172, 102, 0x10 ); break;
        }
        MENU_Color( 140, 181, 181 );
        MENU_Printf( rank_dword_800E09AC, hund );
    }
    if ( tens != 0 || hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 181, 130, 0x10 ); break;
        case 1: MENU_Locate( 181, 112, 0x10 ); break;
        case 2: MENU_Locate( 181, 108, 0x10 ); break;
        case 3: MENU_Locate( 181, 102, 0x10 ); break;
        }
        MENU_Color( 140, 181, 181 );
        MENU_Printf( rank_dword_800E09AC, tens );
    }
    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 190, 130, 0x10 ); break;
    case 1: MENU_Locate( 190, 112, 0x10 ); break;
    case 2: MENU_Locate( 190, 108, 0x10 ); break;
    case 3: MENU_Locate( 190, 102, 0x10 ); break;
    }
    MENU_Color( 140, 181, 181 );
    MENU_Printf( rank_dword_800E09AC, unit );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 214, 130, 0x10 ); break;
    case 1: MENU_Locate( 214, 112, 0x10 ); break;
    case 2: MENU_Locate( 214, 108, 0x10 ); break;
    case 3: MENU_Locate( 214, 102, 0x10 ); break;
    }
    MENU_Color( 82, 140, 123 );
    MENU_Printf( rank_dword_800E0A00 );

    if ( work->field_498 != 0 )
    {
        if ( work->field_498 == 1 )
        {
            if ( work->field_49C != 0 )
            {
                MENU_Locate( 164, 46, 0x11 );
                MENU_Color( 82, 140, 123 );
                MENU_Printf( rank_dword_800E0A08 );
                MENU_Locate( 172, 46, 0x10 );
                MENU_Color( 140, 181, 181 );
                switch ( (short)( GM_GameLevel + 1 ) )
                {
                case 0: MENU_Printf( rank_dword_800E0A18 ); break;
                case 1: MENU_Printf( rank_dword_800E0A24 ); break;
                case 2: MENU_Printf( rank_dword_800E0A2C ); break;
                case 3: MENU_Printf( rank_dword_800E0A34 ); break;
                case 4: MENU_Printf( rank_dword_800E0A3C ); break;
                }
            }
            else if ( work->field_4A0 != 0 )
            {
                MENU_Locate( 164, 112, 0x11 );
                MENU_Color( 82, 140, 123 );
                MENU_Printf( rank_dword_800E0A44 );
                MENU_Locate( 172, 112, 0x10 );
                MENU_Color( 140, 181, 181 );
                MENU_Printf( rank_dword_800E0A50 );
            }
            else
            {
                MENU_Locate( 164, 112, 0x11 );
                MENU_Color( 82, 140, 123 );
                MENU_Printf( rank_dword_800E0A44 );
                MENU_Locate( 172, 112, 0x10 );
                MENU_Color( 140, 181, 181 );
                MENU_Printf( rank_dword_800E0A58 );
            }
        }
        else if ( work->field_498 == 2 )
        {
            if ( work->field_49C != 0 )
            {
                MENU_Locate( 164, 42, 0x11 );
                MENU_Color( 82, 140, 123 );
                MENU_Printf( rank_dword_800E0A08 );
                MENU_Locate( 172, 42, 0x10 );
                MENU_Color( 140, 181, 181 );
                switch ( (short)( GM_GameLevel + 1 ) )
                {
                case 0: MENU_Printf( rank_dword_800E0A18 ); break;
                case 1: MENU_Printf( rank_dword_800E0A24 ); break;
                case 2: MENU_Printf( rank_dword_800E0A2C ); break;
                case 3: MENU_Printf( rank_dword_800E0A34 ); break;
                case 4: MENU_Printf( rank_dword_800E0A3C ); break;
                }
                if ( work->field_4A0 != 0 )
                {
                    MENU_Locate( 164, 119, 0x11 );
                    MENU_Color( 82, 140, 123 );
                    MENU_Printf( rank_dword_800E0A44 );
                    MENU_Locate( 172, 119, 0x10 );
                    MENU_Color( 140, 181, 181 );
                    MENU_Printf( rank_dword_800E0A50 );
                }
                else
                {
                    MENU_Locate( 164, 119, 0x11 );
                    MENU_Color( 82, 140, 123 );
                    MENU_Printf( rank_dword_800E0A44 );
                    MENU_Locate( 172, 119, 0x10 );
                    MENU_Color( 140, 181, 181 );
                    MENU_Printf( rank_dword_800E0A58 );
                }
            }
            else
            {
                MENU_Locate( 164, 108, 0x11 );
                MENU_Color( 82, 140, 123 );
                MENU_Printf( rank_dword_800E0A60 );
                MENU_Locate( 172, 108, 0x10 );
                MENU_Color( 140, 181, 181 );
                MENU_Printf( rank_dword_800E0A50 );
                MENU_Locate( 172, 119, 0x10 );
                MENU_Color( 140, 181, 181 );
                MENU_Printf( rank_dword_800E0A58 );
            }
        }
        else
        {
            MENU_Locate( 164, 36, 0x11 );
            MENU_Color( 82, 140, 123 );
            MENU_Printf( rank_dword_800E0A08 );
            MENU_Locate( 172, 36, 0x10 );
            MENU_Color( 140, 181, 181 );
            switch ( (short)( GM_GameLevel + 1 ) )
            {
            case 0: MENU_Printf( rank_dword_800E0A18 ); break;
            case 1: MENU_Printf( rank_dword_800E0A24 ); break;
            case 2: MENU_Printf( rank_dword_800E0A2C ); break;
            case 3: MENU_Printf( rank_dword_800E0A34 ); break;
            case 4: MENU_Printf( rank_dword_800E0A3C ); break;
            }

            MENU_Locate( 164, 113, 0x11 );
            MENU_Color( 82, 140, 123 );
            MENU_Printf( rank_dword_800E0A60 );
            MENU_Locate( 172, 113, 0x10 );
            MENU_Color( 140, 181, 181 );
            MENU_Printf( rank_dword_800E0A50 );
            MENU_Locate( 172, 124, 0x10 );
            MENU_Color( 140, 181, 181 );
            MENU_Printf( rank_dword_800E0A58 );
        }
    }

    MENU_Locate( 0x73 - rank_dword_800CBA7C[ work->field_494 ], 0x8F, 0x10 );
    MENU_Color( 82, 140, 123 );
    MENU_Printf( rank_dword_800E0A70 );

    if ( GM_GameLevel != -1 )
    {
        MENU_Locate( 107, 163, 0x10 );
        MENU_Color( 82, 140, 123 );
        MENU_Printf( rank_dword_800E0A7C );
    }
}

void rank_800D705C( Work *work )
{
    int minutes;
    int hours;
    int seconds;
    int num;
    int hund;
    int tens;
    int unit;
    int time;
    int label_r;
    int label_g;
    int label_b;
    int value_r;
    int value_g;
    int value_b;

    time = work->time;
    label_r = 82 - time * 82 / 32;
    label_g = 140 - time * 140 / 32;
    label_b = 123 - time * 123 / 32;
    value_r = 140 - time * 140 / 32;
    value_g = 181 - time * 181 / 32;
    value_b = 181 - time * 181 / 32;

    if ( time >= 0x21 )
    {
        return;
    }

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 164, 60, 0x11 ); break;
    case 1: MENU_Locate( 164, 57, 0x11 ); break;
    case 2: MENU_Locate( 164, 53, 0x11 ); break;
    case 3: MENU_Locate( 164, 47, 0x11 ); break;
    }
    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( rank_dword_800E09A0 );

    hours = work->play_hours;
    minutes = work->play_minutes;
    seconds = work->play_seconds;
    if ( hours >= 100 )
    {
        hours   = 99;
        minutes = 59;
        seconds = 59;
    }

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 172, 60, 0x10 ); break;
    case 1: MENU_Locate( 172, 57, 0x10 ); break;
    case 2: MENU_Locate( 172, 53, 0x10 ); break;
    case 3: MENU_Locate( 172, 47, 0x10 ); break;
    }
    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( rank_dword_800E09AC, hours / 10 );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 181, 60, 0x10 ); break;
    case 1: MENU_Locate( 181, 57, 0x10 ); break;
    case 2: MENU_Locate( 181, 53, 0x10 ); break;
    case 3: MENU_Locate( 181, 47, 0x10 ); break;
    }
    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( rank_dword_800E09AC, hours % 10 );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 193, 60, 0x10 ); break;
    case 1: MENU_Locate( 193, 57, 0x10 ); break;
    case 2: MENU_Locate( 193, 53, 0x10 ); break;
    case 3: MENU_Locate( 193, 47, 0x10 ); break;
    }
    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( rank_dword_800E09B0, hours % 10 );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 199, 60, 0x10 ); break;
    case 1: MENU_Locate( 199, 57, 0x10 ); break;
    case 2: MENU_Locate( 199, 53, 0x10 ); break;
    case 3: MENU_Locate( 199, 47, 0x10 ); break;
    }
    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( rank_dword_800E09AC, minutes / 10 );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 208, 60, 0x10 ); break;
    case 1: MENU_Locate( 208, 57, 0x10 ); break;
    case 2: MENU_Locate( 208, 53, 0x10 ); break;
    case 3: MENU_Locate( 208, 47, 0x10 ); break;
    }
    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( rank_dword_800E09AC, minutes % 10 );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 220, 60, 0x10 ); break;
    case 1: MENU_Locate( 220, 57, 0x10 ); break;
    case 2: MENU_Locate( 220, 53, 0x10 ); break;
    case 3: MENU_Locate( 220, 47, 0x10 ); break;
    }
    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( rank_dword_800E09B0, minutes % 10 );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 226, 60, 0x10 ); break;
    case 1: MENU_Locate( 226, 57, 0x10 ); break;
    case 2: MENU_Locate( 226, 53, 0x10 ); break;
    case 3: MENU_Locate( 226, 47, 0x10 ); break;
    }
    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( rank_dword_800E09AC, seconds / 10 );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 235, 60, 0x10 ); break;
    case 1: MENU_Locate( 235, 57, 0x10 ); break;
    case 2: MENU_Locate( 235, 53, 0x10 ); break;
    case 3: MENU_Locate( 235, 47, 0x10 ); break;
    }
    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( rank_dword_800E09AC, seconds % 10 );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 164, 74, 0x11 ); break;
    case 1: MENU_Locate( 164, 68, 0x11 ); break;
    case 2: MENU_Locate( 164, 64, 0x11 ); break;
    case 3: MENU_Locate( 164, 58, 0x11 ); break;
    }
    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( rank_dword_800E09B4 );

    num = GM_SaveCount;
    if ( num >= 1000 ) num = 999;
    hund = num / 100;
    tens = num % 100 / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 172, 74, 0x10 ); break;
        case 1: MENU_Locate( 172, 68, 0x10 ); break;
        case 2: MENU_Locate( 172, 64, 0x10 ); break;
        case 3: MENU_Locate( 172, 58, 0x10 ); break;
        }
        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( rank_dword_800E09AC, hund );
    }
    if ( tens != 0 || hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 181, 74, 0x10 ); break;
        case 1: MENU_Locate( 181, 68, 0x10 ); break;
        case 2: MENU_Locate( 181, 64, 0x10 ); break;
        case 3: MENU_Locate( 181, 58, 0x10 ); break;
        }
        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( rank_dword_800E09AC, tens );
    }
    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 190, 74, 0x10 ); break;
    case 1: MENU_Locate( 190, 68, 0x10 ); break;
    case 2: MENU_Locate( 190, 64, 0x10 ); break;
    case 3: MENU_Locate( 190, 58, 0x10 ); break;
    }
    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( rank_dword_800E09AC, unit );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 214, 74, 0x10 ); break;
    case 1: MENU_Locate( 214, 68, 0x10 ); break;
    case 2: MENU_Locate( 214, 64, 0x10 ); break;
    case 3: MENU_Locate( 214, 58, 0x10 ); break;
    }
    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( rank_dword_800E09BC );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 164, 88, 0x11 ); break;
    case 1: MENU_Locate( 164, 79, 0x11 ); break;
    case 2: MENU_Locate( 164, 75, 0x11 ); break;
    case 3: MENU_Locate( 164, 69, 0x11 ); break;
    }
    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( rank_dword_800E09C4 );

    num = GM_ContinueCount;
    if ( num >= 1000 ) num = 999;
    hund = num / 100;
    tens = num % 100 / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 172, 88, 0x10 ); break;
        case 1: MENU_Locate( 172, 79, 0x10 ); break;
        case 2: MENU_Locate( 172, 75, 0x10 ); break;
        case 3: MENU_Locate( 172, 69, 0x10 ); break;
        }
        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( rank_dword_800E09AC, hund );
    }
    if ( tens != 0 || hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 181, 88, 0x10 ); break;
        case 1: MENU_Locate( 181, 79, 0x10 ); break;
        case 2: MENU_Locate( 181, 75, 0x10 ); break;
        case 3: MENU_Locate( 181, 69, 0x10 ); break;
        }
        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( rank_dword_800E09AC, tens );
    }
    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 190, 88, 0x10 ); break;
    case 1: MENU_Locate( 190, 79, 0x10 ); break;
    case 2: MENU_Locate( 190, 75, 0x10 ); break;
    case 3: MENU_Locate( 190, 69, 0x10 ); break;
    }
    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( rank_dword_800E09AC, unit );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 214, 88, 0x10 ); break;
    case 1: MENU_Locate( 214, 79, 0x10 ); break;
    case 2: MENU_Locate( 214, 75, 0x10 ); break;
    case 3: MENU_Locate( 214, 69, 0x10 ); break;
    }
    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( rank_dword_800E09BC );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 164, 102, 0x11 ); break;
    case 1: MENU_Locate( 164, 90, 0x11 ); break;
    case 2: MENU_Locate( 164, 86, 0x11 ); break;
    case 3: MENU_Locate( 164, 80, 0x11 ); break;
    }
    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( rank_dword_800E09D0 );

    num = GM_EnemyWatchCount;
    if ( num >= 1000 ) num = 999;
    hund = num / 100;
    tens = num % 100 / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 172, 102, 0x10 ); break;
        case 1: MENU_Locate( 172, 90, 0x10 ); break;
        case 2: MENU_Locate( 172, 86, 0x10 ); break;
        case 3: MENU_Locate( 172, 80, 0x10 ); break;
        }
        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( rank_dword_800E09AC, hund );
    }
    if ( tens != 0 || hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 181, 102, 0x10 ); break;
        case 1: MENU_Locate( 181, 90, 0x10 ); break;
        case 2: MENU_Locate( 181, 86, 0x10 ); break;
        case 3: MENU_Locate( 181, 80, 0x10 ); break;
        }
        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( rank_dword_800E09AC, tens );
    }
    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 190, 102, 0x10 ); break;
    case 1: MENU_Locate( 190, 90, 0x10 ); break;
    case 2: MENU_Locate( 190, 86, 0x10 ); break;
    case 3: MENU_Locate( 190, 80, 0x10 ); break;
    }
    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( rank_dword_800E09AC, unit );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 214, 102, 0x10 ); break;
    case 1: MENU_Locate( 214, 90, 0x10 ); break;
    case 2: MENU_Locate( 214, 86, 0x10 ); break;
    case 3: MENU_Locate( 214, 80, 0x10 ); break;
    }
    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( rank_dword_800E09BC );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 164, 116, 0x11 ); break;
    case 1: MENU_Locate( 164, 101, 0x11 ); break;
    case 2: MENU_Locate( 164, 97, 0x11 ); break;
    case 3: MENU_Locate( 164, 91, 0x11 ); break;
    }
    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( rank_dword_800E09E0 );

    num = GM_EnemyKillCount;
    if ( num >= 1000 ) num = 999;
    hund = num / 100;
    tens = num % 100 / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 172, 116, 0x10 ); break;
        case 1: MENU_Locate( 172, 101, 0x10 ); break;
        case 2: MENU_Locate( 172, 97, 0x10 ); break;
        case 3: MENU_Locate( 172, 91, 0x10 ); break;
        }
        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( rank_dword_800E09AC, hund );
    }
    if ( tens != 0 || hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 181, 116, 0x10 ); break;
        case 1: MENU_Locate( 181, 101, 0x10 ); break;
        case 2: MENU_Locate( 181, 97, 0x10 ); break;
        case 3: MENU_Locate( 181, 91, 0x10 ); break;
        }
        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( rank_dword_800E09AC, tens );
    }
    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 190, 116, 0x10 ); break;
    case 1: MENU_Locate( 190, 101, 0x10 ); break;
    case 2: MENU_Locate( 190, 97, 0x10 ); break;
    case 3: MENU_Locate( 190, 91, 0x10 ); break;
    }
    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( rank_dword_800E09AC, unit );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 214, 116, 0x10 ); break;
    case 1: MENU_Locate( 214, 101, 0x10 ); break;
    case 2: MENU_Locate( 214, 97, 0x10 ); break;
    case 3: MENU_Locate( 214, 91, 0x10 ); break;
    }
    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( rank_dword_800E09EC );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 164, 130, 0x11 ); break;
    case 1: MENU_Locate( 164, 112, 0x11 ); break;
    case 2: MENU_Locate( 164, 108, 0x11 ); break;
    case 3: MENU_Locate( 164, 102, 0x11 ); break;
    }
    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( rank_dword_800E09F4 );

    num = GM_RationUseCount;
    if ( num >= 1000 ) num = 999;
    hund = num / 100;
    tens = num % 100 / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 172, 130, 0x10 ); break;
        case 1: MENU_Locate( 172, 112, 0x10 ); break;
        case 2: MENU_Locate( 172, 108, 0x10 ); break;
        case 3: MENU_Locate( 172, 102, 0x10 ); break;
        }
        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( rank_dword_800E09AC, hund );
    }
    if ( tens != 0 || hund != 0 )
    {
        switch ( work->field_498 )
        {
        case 0: MENU_Locate( 181, 130, 0x10 ); break;
        case 1: MENU_Locate( 181, 112, 0x10 ); break;
        case 2: MENU_Locate( 181, 108, 0x10 ); break;
        case 3: MENU_Locate( 181, 102, 0x10 ); break;
        }
        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( rank_dword_800E09AC, tens );
    }
    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 190, 130, 0x10 ); break;
    case 1: MENU_Locate( 190, 112, 0x10 ); break;
    case 2: MENU_Locate( 190, 108, 0x10 ); break;
    case 3: MENU_Locate( 190, 102, 0x10 ); break;
    }
    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( rank_dword_800E09AC, unit );

    switch ( work->field_498 )
    {
    case 0: MENU_Locate( 214, 130, 0x10 ); break;
    case 1: MENU_Locate( 214, 112, 0x10 ); break;
    case 2: MENU_Locate( 214, 108, 0x10 ); break;
    case 3: MENU_Locate( 214, 102, 0x10 ); break;
    }
    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( rank_dword_800E0A00 );

    if ( work->field_498 != 0 )
    {
        if ( work->field_498 == 1 )
        {
            if ( work->field_49C != 0 )
            {
                MENU_Locate( 164, 46, 0x11 );
                MENU_Color( label_r, label_g, label_b );
                MENU_Printf( rank_dword_800E0A08 );
                MENU_Locate( 172, 46, 0x10 );
                MENU_Color( value_r, value_g, value_b );
                switch ( (short)( GM_GameLevel + 1 ) )
                {
                case 0: MENU_Printf( rank_dword_800E0A18 ); break;
                case 1: MENU_Printf( rank_dword_800E0A24 ); break;
                case 2: MENU_Printf( rank_dword_800E0A2C ); break;
                case 3: MENU_Printf( rank_dword_800E0A34 ); break;
                case 4: MENU_Printf( rank_dword_800E0A3C ); break;
                }
            }
            else if ( work->field_4A0 != 0 )
            {
                MENU_Locate( 164, 112, 0x11 );
                MENU_Color( label_r, label_g, label_b );
                MENU_Printf( rank_dword_800E0A44 );
                MENU_Locate( 172, 112, 0x10 );
                MENU_Color( value_r, value_g, value_b );
                MENU_Printf( rank_dword_800E0A50 );
            }
            else
            {
                MENU_Locate( 164, 112, 0x11 );
                MENU_Color( label_r, label_g, label_b );
                MENU_Printf( rank_dword_800E0A44 );
                MENU_Locate( 172, 112, 0x10 );
                MENU_Color( value_r, value_g, value_b );
                MENU_Printf( rank_dword_800E0A58 );
            }
        }
        else if ( work->field_498 == 2 )
        {
            if ( work->field_49C != 0 )
            {
                MENU_Locate( 164, 42, 0x11 );
                MENU_Color( label_r, label_g, label_b );
                MENU_Printf( rank_dword_800E0A08 );
                MENU_Locate( 172, 42, 0x10 );
                MENU_Color( value_r, value_g, value_b );
                switch ( (short)( GM_GameLevel + 1 ) )
                {
                case 0: MENU_Printf( rank_dword_800E0A18 ); break;
                case 1: MENU_Printf( rank_dword_800E0A24 ); break;
                case 2: MENU_Printf( rank_dword_800E0A2C ); break;
                case 3: MENU_Printf( rank_dword_800E0A34 ); break;
                case 4: MENU_Printf( rank_dword_800E0A3C ); break;
                }
                if ( work->field_4A0 != 0 )
                {
                    MENU_Locate( 164, 119, 0x11 );
                    MENU_Color( label_r, label_g, label_b );
                    MENU_Printf( rank_dword_800E0A44 );
                    MENU_Locate( 172, 119, 0x10 );
                    MENU_Color( value_r, value_g, value_b );
                    MENU_Printf( rank_dword_800E0A50 );
                }
                else
                {
                    MENU_Locate( 164, 119, 0x11 );
                    MENU_Color( label_r, label_g, label_b );
                    MENU_Printf( rank_dword_800E0A44 );
                    MENU_Locate( 172, 119, 0x10 );
                    MENU_Color( value_r, value_g, value_b );
                    MENU_Printf( rank_dword_800E0A58 );
                }
            }
            else
            {
                MENU_Locate( 164, 108, 0x11 );
                MENU_Color( label_r, label_g, label_b );
                MENU_Printf( rank_dword_800E0A60 );
                MENU_Locate( 172, 108, 0x10 );
                MENU_Color( value_r, value_g, value_b );
                MENU_Printf( rank_dword_800E0A50 );
                MENU_Locate( 172, 119, 0x10 );
                MENU_Color( value_r, value_g, value_b );
                MENU_Printf( rank_dword_800E0A58 );
            }
        }
        else
        {
            MENU_Locate( 164, 36, 0x11 );
            MENU_Color( label_r, label_g, label_b );
            MENU_Printf( rank_dword_800E0A08 );
            MENU_Locate( 172, 36, 0x10 );
            MENU_Color( value_r, value_g, value_b );
            switch ( (short)( GM_GameLevel + 1 ) )
            {
            case 0: MENU_Printf( rank_dword_800E0A18 ); break;
            case 1: MENU_Printf( rank_dword_800E0A24 ); break;
            case 2: MENU_Printf( rank_dword_800E0A2C ); break;
            case 3: MENU_Printf( rank_dword_800E0A34 ); break;
            case 4: MENU_Printf( rank_dword_800E0A3C ); break;
            }

            MENU_Locate( 164, 113, 0x11 );
            MENU_Color( label_r, label_g, label_b );
            MENU_Printf( rank_dword_800E0A60 );
            MENU_Locate( 172, 113, 0x10 );
            MENU_Color( value_r, value_g, value_b );
            MENU_Printf( rank_dword_800E0A50 );
            MENU_Locate( 172, 124, 0x10 );
            MENU_Color( value_r, value_g, value_b );
            MENU_Printf( rank_dword_800E0A58 );
        }
    }

    MENU_Locate( 0x73 - rank_dword_800CBA7C[ work->field_494 ], 0x8F, 0x10 );
    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( rank_dword_800E0A70 );

    if ( GM_GameLevel != -1 )
    {
        MENU_Locate( 107, 163, 0x10 );
        MENU_Color( label_r, label_g, label_b );
        MENU_Printf( rank_dword_800E0A7C );
    }
}

void rank_800D8E64( Work *work, int name, POLY_FT4 *poly )
{
    DG_TEX *tex;
    int     x0;
    int     x1;
    int     y0;
    int     y1;

    tex = DG_GetTexture( name );
    x0  = tex->off_x;
    x1  = x0 + tex->w + 1;
    y0  = tex->off_y;
    y1  = y0 + tex->h + 1;
    setUV4( poly, x0, y0, x1, y0, x0, y1, x1, y1 );
    poly->tpage = tex->tpage;
    poly->clut  = tex->clut;
}

void rank_800D8EE4( Work *work )
{
    POLY_FT4 *polys;
    int       kills;
    int       watch;
    int       conts;
    int       rations;
    int       saves;
    int       hours;
    int       minutes;
    int       seconds;
    int       den;
    int       ratio;
    int       ok;

    polys   = work->pol;
    seconds = GM_PlayTimeSeconds;
    kills   = GM_EnemyKillCount;
    hours   = GM_PlayTimeHours;
    saves   = GM_SaveCount;
    watch   = GM_EnemyWatchCount;
    conts   = GM_ContinueCount;
    minutes = (short)( seconds / 60 );

    den = kills - 25;
    rations = GM_RationUseCount;
    if ( den > 0 )
    {
        ratio = watch * 10 / den;
    }
    else
    {
        ratio = 1000;
    }

    ok = 0;

    if ( conts == 0 && watch < 5 && kills < 26 && rations < 2 && hours < 3 )
    {
        switch ( GM_GameLevel )
        {
        case GM_LEVEL_VERYEASY:
        case GM_LEVEL_EASY:    work->field_494 = 0; break;
        case GM_LEVEL_NORMAL:  work->field_494 = 1; break;
        case GM_LEVEL_HARD:    work->field_494 = 2; break;
        case GM_LEVEL_EXTREME: work->field_494 = 3; break;
        }
        ok = 1;
    }

    if ( !ok )
    {
        if ( ( hours == 2 && minutes < 30 ) || hours < 2 )
        {
            switch ( GM_GameLevel )
            {
            case GM_LEVEL_VERYEASY:
            case GM_LEVEL_EASY:    work->field_494 = 4; break;
            case GM_LEVEL_NORMAL:  work->field_494 = 5; break;
            case GM_LEVEL_HARD:    work->field_494 = 6; break;
            case GM_LEVEL_EXTREME: work->field_494 = 7; break;
            }
            ok = 1;
        }
    }

    if ( !ok )
    {
        if ( kills >= 250 )
        {
            switch ( GM_GameLevel )
            {
            case GM_LEVEL_VERYEASY:
            case GM_LEVEL_EASY:    work->field_494 = 8; break;
            case GM_LEVEL_NORMAL:  work->field_494 = 9; break;
            case GM_LEVEL_HARD:    work->field_494 = 10; break;
            case GM_LEVEL_EXTREME: work->field_494 = 11; break;
            }
            ok = 1;
        }
    }

    if ( !ok )
    {
        if ( hours >= 18 && rations >= 130 && saves >= 80 )
        {
            switch ( GM_GameLevel )
            {
            case GM_LEVEL_VERYEASY:
            case GM_LEVEL_EASY:    work->field_494 = 24; break;
            case GM_LEVEL_NORMAL:  work->field_494 = 25; break;
            case GM_LEVEL_HARD:    work->field_494 = 26; break;
            case GM_LEVEL_EXTREME: work->field_494 = 27; break;
            }
            ok = 1;
        }
    }

    if ( !ok )
    {
        if ( rations >= 130 )
        {
            switch ( GM_GameLevel )
            {
            case GM_LEVEL_VERYEASY:
            case GM_LEVEL_EASY:    work->field_494 = 12; break;
            case GM_LEVEL_NORMAL:  work->field_494 = 13; break;
            case GM_LEVEL_HARD:    work->field_494 = 14; break;
            case GM_LEVEL_EXTREME: work->field_494 = 15; break;
            }
            ok = 1;
        }
    }

    if ( !ok )
    {
        if ( saves >= 80 )
        {
            switch ( GM_GameLevel )
            {
            case GM_LEVEL_VERYEASY:
            case GM_LEVEL_EASY:    work->field_494 = 16; break;
            case GM_LEVEL_NORMAL:  work->field_494 = 17; break;
            case GM_LEVEL_HARD:    work->field_494 = 18; break;
            case GM_LEVEL_EXTREME: work->field_494 = 19; break;
            }
            ok = 1;
        }
    }

    if ( !ok )
    {
        if ( hours >= 18 )
        {
            switch ( GM_GameLevel )
            {
            case GM_LEVEL_VERYEASY:
            case GM_LEVEL_EASY:    work->field_494 = 20; break;
            case GM_LEVEL_NORMAL:  work->field_494 = 21; break;
            case GM_LEVEL_HARD:    work->field_494 = 22; break;
            case GM_LEVEL_EXTREME: work->field_494 = 23; break;
            }
            ok = 1;
        }
    }

    if ( !ok )
    {
        if ( watch < 31 )
        {
            if ( ratio < 9 )
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->field_494 = 28; break;
                case GM_LEVEL_NORMAL:  work->field_494 = 29; break;
                case GM_LEVEL_HARD:    work->field_494 = 30; break;
                case GM_LEVEL_EXTREME: work->field_494 = 31; break;
                }
            }
            else if ( ratio < 17 )
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->field_494 = 36; break;
                case GM_LEVEL_NORMAL:  work->field_494 = 37; break;
                case GM_LEVEL_HARD:    work->field_494 = 38; break;
                case GM_LEVEL_EXTREME: work->field_494 = 39; break;
                }
            }
            else
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->field_494 = 40; break;
                case GM_LEVEL_NORMAL:  work->field_494 = 41; break;
                case GM_LEVEL_HARD:    work->field_494 = 42; break;
                case GM_LEVEL_EXTREME: work->field_494 = 43; break;
                }
            }
            ok = 1;
        }
        else if ( watch < 56 )
        {
            if ( ratio < 5 )
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->field_494 = 32; break;
                case GM_LEVEL_NORMAL:  work->field_494 = 33; break;
                case GM_LEVEL_HARD:    work->field_494 = 34; break;
                case GM_LEVEL_EXTREME: work->field_494 = 35; break;
                }
            }
            else if ( ratio < 21 )
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->field_494 = 36; break;
                case GM_LEVEL_NORMAL:  work->field_494 = 37; break;
                case GM_LEVEL_HARD:    work->field_494 = 38; break;
                case GM_LEVEL_EXTREME: work->field_494 = 39; break;
                }
            }
            else
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->field_494 = 44; break;
                case GM_LEVEL_NORMAL:  work->field_494 = 45; break;
                case GM_LEVEL_HARD:    work->field_494 = 46; break;
                case GM_LEVEL_EXTREME: work->field_494 = 47; break;
                }
            }
            ok = 1;
        }
        else
        {
            if ( ratio < 9 )
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->field_494 = 32; break;
                case GM_LEVEL_NORMAL:  work->field_494 = 33; break;
                case GM_LEVEL_HARD:    work->field_494 = 34; break;
                case GM_LEVEL_EXTREME: work->field_494 = 35; break;
                }
            }
            else if ( ratio < 17 )
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->field_494 = 36; break;
                case GM_LEVEL_NORMAL:  work->field_494 = 37; break;
                case GM_LEVEL_HARD:    work->field_494 = 38; break;
                case GM_LEVEL_EXTREME: work->field_494 = 39; break;
                }
            }
            else
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->field_494 = 44; break;
                case GM_LEVEL_NORMAL:  work->field_494 = 45; break;
                case GM_LEVEL_HARD:    work->field_494 = 46; break;
                case GM_LEVEL_EXTREME: work->field_494 = 47; break;
                }
            }
            ok = 1;
        }
    }

    if ( !ok )
    {
        printf( "ERROR!!\n" );
    }

    printf( "Your Rank is %d\n", work->field_494 );
    if ( work->field_494 == 3 )
    {
        rank_800D8E64( work, GV_StrCode( "big_back_l" ), &polys[ 0 ] );
        rank_800D8E64( work, GV_StrCode( "big_back_r" ), &polys[ 1 ] );
    }

    ratio = rank_dword_800CBA7C[ work->field_494 ];
    setXY4( &polys[ 12 ], -ratio + 40, 30, ratio + 40, 30, -ratio + 40, 38, ratio + 40, 38 );
    rank_800D8E64( work, rank_dword_800CBAAC[ work->field_494 ], &polys[ 12 ] );

    work->field_49C = 1;
    work->field_498++;
    if ( GM_StealthFlag > 0 )
    {
        work->field_4A0 = 1;
        work->field_498++;
    }
    if ( GM_BandanaFlag > 0 )
    {
        work->field_4A4 = 1;
        work->field_498++;
    }
    printf( "mc_no = %d\n", work->field_498 );
    printf( "radar stealth mugen = %d %d %d\n", work->field_49C, work->field_4A0, work->field_4A4 );

    if ( GM_GameLevel != GM_LEVEL_VERYEASY )
    {
        if ( GM_CameraFlag >= 0 )
        {
            work->field_4AC = 1;
            work->field_4A8++;
        }
        if ( GM_ClearFlag >= 2 )
        {
            work->field_4B0 = 1;
            work->field_4A8++;
        }
        if ( GM_ClearFlag == 1 || GM_ClearFlag >= 3 )
        {
            work->field_4B4 = 1;
            work->field_4A8++;
        }
    }
    else
    {
        work->field_4AC = 0;
        work->field_4B0 = 0;
        work->field_4B4 = 0;
        work->field_4A8 = 0;
    }

    printf( "spe_no = %d\n", work->field_4A8 );
    printf( "camera stealth mugen = %d %d %d\n", work->field_4AC, work->field_4B0, work->field_4B4 );

    *(u_char *)&GM_PDA_ClearRank = work->field_494;
    GM_Result = work->field_494;
}


void rank_800D98D4( Work *work, int x, int y, int w, int h, int color, int kind )
{
    POLY_FT4 *poly;
    int       i;

    poly = work->pol_cur;
    for ( i = 0; i < 9; i++ )
    {
        work->z_cur[ i ] = 0x200;
        poly[ i ].r0 = color;
        poly[ i ].g0 = color;
        poly[ i ].b0 = color;
    }

    if ( kind == 0 )
    {
        int xa = x - 8;
        int ya = y - 8;
        int xb = x + w;
        int xc = xb + 8;
        int yb = y + h;
        int yc = yb + 8;

        setXY4( poly,     xa, ya, x,  ya, xa, y,  x,  y  );
        setXY4( poly + 1, xb, ya, xc, ya, xb, y,  xc, y  );
        setXY4( poly + 2, xa, yb, x,  yb, xa, yc, x,  yc );
        setXY4( poly + 3, xb, yb, xc, yb, xb, yc, xc, yc );
        setXY4( poly + 4, x,  ya, xb, ya, x,  y,  xb, y  );
        setXY4( poly + 5, x,  yb, xb, yb, x,  yc, xb, yc );
        setXY4( poly + 6, xa, y,  x,  y,  xa, yb, x,  yb );
        setXY4( poly + 7, xb, y,  xc, y,  xb, yb, xc, yb );
        setXY4( poly + 8, x,  y,  xb, y,  x,  yb, xb, yb );
    }
    else if ( kind == 1 )
    {
        int xa2 = x - 6;
        int ya2 = y - 6;
        int x2v = x + 2;
        int y2v = y + 2;
        int xb2 = x + w - 2;
        int xc2 = xb2 + 8;
        int yb2 = y + h - 2;
        int yc2 = yb2 + 8;

        setXY4( poly,     xa2, ya2, x2v, ya2, xa2, y2v, x2v, y2v );
        setXY4( poly + 1, xb2, ya2, xc2, ya2, xb2, y2v, xc2, y2v );
        setXY4( poly + 2, xa2, yb2, x2v, yb2, xa2, yc2, x2v, yc2 );
        setXY4( poly + 3, xb2, yb2, xc2, yb2, xb2, yc2, xc2, yc2 );
        setXY4( poly + 4, x2v, ya2, xb2, ya2, x2v, y2v, xb2, y2v );
        setXY4( poly + 5, x2v, yb2, xb2, yb2, x2v, yc2, xb2, yc2 );
        setXY4( poly + 6, xa2, y2v, x2v, y2v, xa2, yb2, x2v, yb2 );
        setXY4( poly + 7, xb2, y2v, xc2, y2v, xb2, yb2, xc2, yb2 );
        setXY4( poly + 8, x2v, y2v, xb2, y2v, x2v, yb2, xb2, yb2 );
    }
}

void rank_800D9BB8( Work *work )
{
    int time, shade, flag;
    POLY_FT4 *p;

    time = work->time;
    p = work->pol;

    if ( time < 9 )
    {
        int y;

        work->z[ 2 ] = 768;
        work->z[ 3 ] = 768;

        y = 206 - time * 30;
        setXYWH( &p[ 2 ], y, -17, 68, 12 );

        y = time * 30 - 274;
        setXYWH( &p[ 3 ], y, -17, 68, 12 );

        if ( time == 1 ) GM_SeSet2( 0, 63, SE_MENU_RANKING );
    }
    else if ( time < 13 )
    {
        /* do nothing */
    }
    else if ( time < 17 )
    {
        shade = ( time - 12 ) * 255 / 4;
        rank_800D98D4( work, -34, -17, 68, 12, shade, 0 );
    }
    else if ( time < 25 )
    {
        shade = 255;
        rank_800D98D4( work, -34, -17, 68, 12, shade, 0 );
    }
    else if ( time < 29 )
    {
        shade = 255 - ( time - 24 ) * 255 / 4;
        rank_800D98D4( work, -34, -17, 68, 12, shade, 0 );
    }
    else if ( time < 33 )
    {
        int y;

        y = -17 - ( time - 28 ) * 20;
        setXYWH( &p[ 2 ], -34, y, 68, 12 );
        setXYWH( &p[ 3 ], -34, y, 68, 12 );
    }
    else if ( time < 43 )
    {
        int s;

        work->z[ 0 ] = 768;
        work->z[ 1 ] = 768;
        work->z[ 2 ] = 256;
        work->z[ 3 ] = 256;

        setXYWH( &p[ 0 ], -160, -112, 160, 224 );
        setXYWH( &p[ 1 ], 0, -112, 160, 224 );

        s = ( time - 32 ) * 64 / 10;
        setRGB0( &p[ 0 ], s, s, s );
        setRGB0( &p[ 1 ], s, s, s );
    }
    else
    {
        work->state = 1;
        work->z[ 4 ] = 256;
        work->z[ 5 ] = 256;

        switch ( work->field_498 )
        {
        case 0:
            setXYWH( &p[ 4 ], 125, -63, 4, 71 );
            setXYWH( &p[ 5 ], -125, -63, 4, 71 );
            break;
        case 1:
            setXYWH( &p[ 4 ], 125, -63, 4, 68 );
            setXYWH( &p[ 5 ], -125, -63, 4, 68 );
            break;
        case 2:
            setXYWH( &p[ 4 ], 125, -67, 4, 79 );
            setXYWH( &p[ 5 ], -125, -67, 4, 79 );
            break;
        case 3:
            setXYWH( &p[ 4 ], 125, -73, 4, 89 );
            setXYWH( &p[ 5 ], -125, -73, 4, 89 );
            break;
        }

        work->z[ 12 ] = 256;
        {
            int x;

            x = rank_dword_800CBA7C[ work->field_494 ];
            setXY4( &p[ 12 ], -x + 40, 30, x + 40, 30, -x + 40, 38, x + 40, 38 );
        }

        if ( work->field_4A8 == 1 )
        {
            if ( work->field_4AC == 1 )
            {
                work->z[ 13 ] = 256;
                setXYWH( &p[ 13 ], -34, 65, 68, 9 );
            }
            else if ( work->field_4B0 == 1 )
            {
                work->z[ 14 ] = 256;
                setXYWH( &p[ 14 ], -38, 65, 76, 9 );
            }
            else if ( work->field_4B4 == 1 )
            {
                work->z[ 15 ] = 256;
                setXYWH( &p[ 15 ], -38, 75, 76, 9 );
            }
        }
        else if ( work->field_4A8 == 2 )
        {
            flag = 0;

            if ( work->field_4AC == 1 )
            {
                flag = 1;
                work->z[ 13 ] = 256;
                setXYWH( &p[ 13 ], -34, 65, 68, 9 );
            }

            if ( work->field_4B0 == 1 )
            {
                work->z[ 14 ] = 256;

                if ( flag == 0 )
                {
                    setXYWH( &p[ 14 ], -38, 65, 76, 9 );
                }
                else
                {
                    setXYWH( &p[ 14 ], -38, 77, 76, 9 );
                }
            }

            if ( work->field_4B4 == 1 )
            {
                work->z[ 15 ] = 256;
                setXYWH( &p[ 15 ], -38, 77, 76, 9 );
            }
        }
        else if ( work->field_4A8 == 0 )
        {
            work->z[ 13 ] = 0;
            work->z[ 14 ] = 0;
            work->z[ 15 ] = 0;
        }
        else
        {
            work->z[ 13 ] = 256;
            work->z[ 14 ] = 256;
            work->z[ 15 ] = 256;
            setXYWH( &p[ 13 ], -34, 65, 68, 9 );
            setXYWH( &p[ 14 ], -38, 77, 76, 9 );
            setXYWH( &p[ 15 ], -38, 89, 76, 9 );
        }
    }
}

void rank_800DA1DC( Work *work )
{
    if ( work->pad->press )
    {
        work->state = 2;
        work->time = 0;
    }
}

void rank_800DA204( Work *work )
{
    int time, r, g, b, i;
    POLY_FT4 *p;

    time = work->time;
    p = work->pol;

    if ( time <= 32 )
    {
        r = 64 - time * 2;
        g = 64 - time * 2;
        b = 64 - time * 2;
        setRGB0( &p[ 0 ], r, g, b );
        setRGB0( &p[ 1 ], r, g, b );

        r = 46 - time * 46 / 32;
        g = 72 - time * 72 / 32;
        b = 61 - time * 61 / 32;
        setRGB0( &p[ 2 ], r, g, b );
        setRGB0( &p[ 3 ], r, g, b );

        r = 82 - time * 82 / 32;
        g = 140 - time * 140 / 32;
        b = 123 - time * 123 / 32;
        setRGB0( &p[ 4 ], r, g, b );
        setRGB0( &p[ 5 ], r, g, b );

        r = 140 - time * 140 / 32;
        g = 181 - time * 181 / 32;
        b = 181 - time * 181 / 32;
        setRGB0( &p[ 6 ], r, g, b );
        setRGB0( &p[ 7 ], r, g, b );
        setRGB0( &p[ 8 ], r, g, b );
        setRGB0( &p[ 9 ], r, g, b );
        setRGB0( &p[ 10 ], r, g, b );
        setRGB0( &p[ 11 ], r, g, b );

        r = 165 - time * 165 / 32;
        g = 74 - time * 74 / 32;
        b = 74 - time * 74 / 32;
        setRGB0( &p[ 12 ], r, g, b );

        r = 74 - time * 74 / 32;
        g = 107 - time * 107 / 32;
        b = 148 - time * 148 / 32;
        setRGB0( &p[ 13 ], r, g, b );
        setRGB0( &p[ 14 ], r, g, b );
        setRGB0( &p[ 15 ], r, g, b );
    }
    else
    {
        for ( i = 0; i < 16; i++ )
        {
            work->z[ i ] = 0;
        }

        rank_800D51EC( work, 0, 0 );

        work->state = 3;
        work->select = 0;
        work->count = 0;

        if ( GM_GameLevel == GM_LEVEL_VERYEASY )
        {
            GCL_ExecProc( work->time_proc, NULL );
            GV_DestroyActor( work );
        }
    }
}

void rank_800DA504( Work *work )
{
    int i;

    for ( i = 0; i < 9; i++ )
    {
        work->z_cur[ i ] = 0;
    }
}

void DrawSaveDialog( Work *work )
{
    u_long *ot;
    u_short press;

    ot = DG_Chanl( 1 )->ot[ GV_Clock ];
    press = work->pad->press;

    switch ( work->select )
    {
    case 0:
        if ( work->count < 5 )
        {
            MENU_Locate( 45, 90, 0x10 );
            MENU_Color( 86, 137, 116 );
            MENU_Printf( "SAVE COMPLETED MISSION DATA?" );

            rank_800D98D4( work, -115, -27, 230, 15, 255, 1 );
        }
        else if ( work->count < 10 )
        {
            MENU_Locate( 45, 90 - ( work->count - 4 ) * 8, 0x10 );
            MENU_Color( 86, 137, 116 );
            MENU_Printf( "SAVE COMPLETED MISSION DATA?" );

            rank_800D98D4( work, -115, -27, 230, 15, 255, 1 );
        }
        else if ( work->count < 11 )
        {
            MENU_Locate( 45, 50, 0x10 );
            MENU_Color( 86, 137, 116 );
            MENU_Printf( "SAVE COMPLETED MISSION DATA?" );

            MENU_Locate( 100, 105, 0x10 );
            MENU_Color( 192, 192, 192 );
            MENU_Printf( "YES" );

            MENU_Locate( 200, 105, 0x10 );
            MENU_Color( 46, 72, 61 );
            MENU_Printf( "NO" );

            rank_800D98D4( work, -115, -27, 230, 15, 255, 1 );
        }
        else if ( work->count < 14 )
        {
            MENU_Locate( 45, 50, 0x10 );
            MENU_Color( 86, 137, 116 );
            MENU_Printf( "SAVE COMPLETED MISSION DATA?" );

            MENU_Locate( 100, 105, 0x10 );
            MENU_Color( 192, 192, 192 );
            MENU_Printf( "YES" );

            MENU_Locate( 200, 105, 0x10 );
            MENU_Color( 46, 72, 61 );
            MENU_Printf( "NO" );

            rank_800D98D4( work, ( work->count - 10 ) * 47 / 3 - 115, ( work->count - 10 ) * 5 - 27, 230 - ( work->count - 10 ) * 190 / 3, 15, 255, 1 );
        }
        else
        {
            work->select = 1;

            MENU_Locate( 45, 50, 0x10 );
            MENU_Color( 86, 137, 116 );
            MENU_Printf( "SAVE COMPLETED MISSION DATA?" );

            MENU_Locate( 100, 105, 0x10 );
            MENU_Color( 192, 192, 192 );
            MENU_Printf( "YES" );

            MENU_Locate( 200, 105, 0x10 );
            MENU_Color( 46, 72, 61 );
            MENU_Printf( "NO" );

            rank_800D98D4( work, -68, -12, 40, 15, 255, 1 );
            rank_800D51EC( work, 0, 0x6739 );
        }
        break;
    case 1:
        MENU_Locate( 45, 50, 0x10 );
        MENU_Color( 86, 137, 116 );
        MENU_Printf( "SAVE COMPLETED MISSION DATA?" );

        MENU_Locate( 100, 105, 0x10 );
        MENU_Color( 192, 192, 192 );
        MENU_Printf( "YES" );

        MENU_Locate( 200, 105, 0x10 );
        MENU_Color( 46, 72, 61 );
        MENU_Printf( "NO" );

        rank_800D98D4( work, -68, -12, 40, 15, 255, 1 );

        if ( press & PAD_RIGHT )
        {
            work->select = 2;
            GM_SeSet2( 0, 63, SE_MENU_CURSOR );
        }
        else if ( press & PAD_CIRCLE )
        {
            GCL_ExecProc( work->end_proc, NULL );
            GV_DestroyActor( work );
        }
        else if ( press & PAD_CROSS )
        {
            GM_SeSet2( 0, 63, SE_MENU_EXIT );
            work->state = 4;
            work->time = 0;
            rank_800DA504( work );
        }
        break;
    case 2:
        MENU_Locate( 45, 50, 0x10 );
        MENU_Color( 86, 137, 116 );
        MENU_Printf( "SAVE COMPLETED MISSION DATA?" );

        MENU_Locate( 100, 105, 0x10 );
        MENU_Color( 46, 72, 61 );
        MENU_Printf( "YES" );

        MENU_Locate( 200, 105, 0x10 );
        MENU_Color( 192, 192, 192 );
        MENU_Printf( "NO" );

        rank_800D98D4( work, 28, -12, 40, 15, 255, 1 );

        if ( press & PAD_LEFT )
        {
            work->select = 1;
            GM_SeSet2( 0, 63, SE_MENU_CURSOR );
        }
        else if ( press & PAD_CIRCLE )
        {
            GM_SeSet2( 0, 63, SE_MENU_EXIT );
            work->state = 4;
            work->time = 0;
            rank_800DA504( work );
        }
        else if ( press & PAD_CROSS )
        {
            GM_SeSet2( 0, 63, SE_MENU_EXIT );
            work->state = 4;
            work->time = 0;
            rank_800DA504( work );
        }
        break;
    }

    rank_800D4F70( work, ot );
    work->count++;
}

void DrawFadeOut( Work *work )
{
    u_long *ot;
    int shade, color, i;

    ot = DG_Chanl( 1 )->ot[ GV_Clock ];

    shade = 25 - work->time * 25 / 16;
    color = shade << 10 | shade << 5 | shade;

    if ( work->time <= 16 )
    {
        for ( i = 0; i < 1; i++ )
        {
            rank_800D51EC( work, i, color );
        }
    }
    else
    {
        GCL_ExecProc( work->time_proc, NULL );
        GV_DestroyActor( work );
    }

    rank_800D4F70( work, ot );
}

static void Act( Work *work )
{
    switch ( work->state )
    {
    case 0:
        rank_800D9BB8( work );
        break;
    case 1:
        rank_800D536C( work );
        rank_800DA1DC( work );
        break;
    case 2:
        rank_800DA204( work );
        rank_800D705C( work );
        break;
    case 3:
        DrawSaveDialog( work );
        break;
    case 4:
        DrawFadeOut( work );
        break;
    }

    rank_800D5248( work );
    work->time++;
}

static void Die( Work *work )
{
    int i;
    void *buffer;

    GM_FreePrim( work->prim );
    GM_FreePrim( work->prim_cur );

    for ( i = 0; i < 1; i++ )
    {
        buffer = rank_800D523C( &work->kcb[ i ] );
        GV_FreeMemory( GV_NORMAL_MEMORY, buffer );
    }
}

void rank_800DAD08( Work *work, POLY_FT4 *poly, int x0, int y0, int x1, int y1, int semiTrans )
{
    setPolyFT4( poly );
    setRGB0( poly, 0x40, 0x40, 0x40 );
    poly->x0 = x0;
    poly->y0 = y0;
    poly->y1 = y0;
    poly->x2 = x0;
    poly->x1 = x1;
    poly->y2 = y1;
    poly->x3 = x1;
    poly->y3 = y1;
    SetSemiTrans( poly, semiTrans );
}

void rank_800DAD08( Work *work, POLY_FT4 *poly, int x0, int y0, int x1, int y1, int abe );

static inline void InitTex( POLY_FT4 *poly, DG_TEX *tex, int x, int y )
{
    int x0, x1, y0, y1;

    x0 = tex->off_x;
    x1 = x0 + tex->w + x;
    y0 = tex->off_y;
    y1 = y0 + tex->h + y;

    setUV4( poly, x0, y0, x1, y0, x0, y1, x1, y1 );
    poly->tpage = tex->tpage;
    poly->clut = tex->clut;
}

void rank_800DAD78( Work *work, int name, POLY_FT4 *poly, int x0, int y0, int x1, int y1, int abe, int mode )
{
    DG_TEX *tex;

    rank_800DAD08( work, poly, x0, y0, x1, y1, abe );
    tex = DG_GetTexture( name );

    if ( mode == 0 )
    {
        InitTex( poly, tex, 1, 1 );
    }
    else if ( mode == 1 )
    {
        InitTex( poly, tex, 1, 0 );
    }
    else if ( mode == 2 )
    {
        InitTex( poly, tex, 0, 1 );
    }
    else if ( mode == 3 )
    {
        InitTex( poly, tex, 0, 0 );
    }
}

int rank_800DAEFC( Work *work, int map )
{
    POLY_FT4 *po;
    int i;

    GM_CurrentMap = map;

    work->font_x = 896;
    work->font_y = 256;
    work->clut_x = 896;
    work->clut_y = 276;

    work->prim = GM_MakePrim( DG_PRIM_SORTONLY | DG_PRIM_POLY_FT4, 16, NULL, NULL );
    work->prim_cur = GM_MakePrim( DG_PRIM_SORTONLY | DG_PRIM_POLY_FT4, 9, NULL, NULL );

    po = work->pol;
    i = 0;

    rank_800DAD78( work, GV_StrCode( "back_l" ), po, -160, -112, 0, 112, 0, 0 );
    po++;
    work->z[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "back_r" ), po, 0, -112, 160, 112, 0, 0 );
    po++;
    work->z[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "rank_rank" ), po, -34, -94, 34, -82, 1, 0 );
    setRGB0( po, 46, 72, 61 );
    po++;
    work->z[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "rank_rank" ), po, -34, -94, 34, -82, 1, 0 );
    setRGB0( po, 46, 72, 61 );
    po++;
    work->z[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "rank_line1" ), po, 125, -57, 129, 13, 0, 1 );
    setRGB0( po, 82, 140, 123 );
    po++;
    work->z[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "rank_line1" ), po, -125, -57, -121, 13, 0, 1 );
    setRGB0( po, 82, 140, 123 );
    po++;
    work->z[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "rank_line2" ), po, 8, -52, 90, -51, 0, 2 );
    setRGB0( po, 140, 181, 181 );
    po++;
    work->z[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "rank_line2" ), po, 8, -38, 44, -37, 0, 2 );
    setRGB0( po, 140, 181, 181 );
    po++;
    work->z[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "rank_line2" ), po, 8, -24, 44, -23, 0, 2 );
    setRGB0( po, 140, 181, 181 );
    po++;
    work->z[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "rank_line2" ), po, 8, -10, 44, -9, 0, 2 );
    setRGB0( po, 140, 181, 181 );
    po++;
    work->z[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "rank_line2" ), po, 8, 4, 44, 5, 0, 2 );
    setRGB0( po, 140, 181, 181 );
    po++;
    work->z[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "rank_line2" ), po, 8, 18, 44, 19, 0, 2 );
    setRGB0( po, 140, 181, 181 );
    po++;
    work->z[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "rank_fox" ), po, -22, 34, 22, 42, 0, 0 );
    setRGB0( po, 165, 74, 74 );
    po++;
    work->z[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "rank_spe_camera" ), po, -22, 33, 22, 42, 0, 0 );
    setRGB0( po, 74, 107, 148 );
    po++;
    work->z[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "rank_spe_stealth" ), po, -22, 33, 22, 42, 0, 0 );
    setRGB0( po, 74, 107, 148 );
    po++;
    work->z[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "rank_spe_mugen" ), po, -22, 33, 22, 42, 0, 0 );
    setRGB0( po, 74, 107, 148 );
    po++;
    work->z[ i ] = 0;
    i++;

    po = work->pol_cur;
    i = 0;

    rank_800DAD78( work, GV_StrCode( "cur_lu" ), po, 0, 0, 0, 0, 1, 0 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "cur_ru" ), po, 0, 0, 0, 0, 1, 0 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "cur_ld" ), po, 0, 0, 0, 0, 1, 0 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "cur_rd" ), po, 0, 0, 0, 0, 1, 0 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "cur_u" ), po, 0, 0, 0, 0, 1, 2 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "cur_d" ), po, 0, 0, 0, 0, 1, 2 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "cur_l" ), po, 0, 0, 0, 0, 1, 1 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "cur_r" ), po, 0, 0, 0, 0, 1, 1 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    rank_800DAD78( work, GV_StrCode( "cur_c" ), po, 0, 0, 0, 0, 1, 3 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    work->pad = &GV_PadData[ 2 ];

    if ( GCL_GetOption( 'x' ) )
    {
        work->field_5F8 = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        work->field_5F8 = 0;
    }

    if ( GCL_GetOption( 'e' ) )
    {
        work->end_proc = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        work->end_proc = -1;
    }

    if ( GCL_GetOption( 't' ) )
    {
        work->time_proc = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        work->time_proc = -1;
    }

    for ( i = 0; i < 1; i++ )
    {
        work->text[ i ].string = GCL_GetString( GCL_NextStr() );
        work->text[ i ].visible = 0;
        rank_800D4CB8( work, i );
    }

    for ( i = 0; i < 1; i++ )
    {
        rank_800D4E2C( work, i );
        rank_800D51EC( work, i, 0 );
    }

    if ( work->field_5F8 == 0 )
    {
        work->time = 0;
        work->state = 0;

        work->play_hours = GM_PlayTimeHours;
        work->play_minutes = GM_PlayTimeSeconds / 60;
        work->play_seconds = GM_PlayTimeSeconds % 60;

        work->field_498 = 0;
        work->field_49C = 0;
        work->field_4A0 = 0;
        work->field_4A4 = 0;
        work->field_4A8 = 0;
        work->field_4AC = 0;
        work->field_4B0 = 0;
        work->field_4B4 = 0;

        work->count = 0;
        rank_800D8EE4( work );
    }
    else if ( work->field_5F8 == 1 )
    {
        for ( i = 0; i < 16; i++ )
        {
            work->z[ i ] = 0;
        }

        rank_800D51EC( work, 0, 0 );
        work->state = 3;

        work->select = 0;
        work->count = 0;
    }

    rank_800D5248( work );
    return 0;
}

void *NewRanking( int name, int where )
{
    Work *work;

    GM_GameStatus |= STATE_ALL_OFF;

    work = GV_NewActor( GV_ACTOR_MANAGER, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "rank.c" );
        if ( rank_800DAEFC( work, where ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}
