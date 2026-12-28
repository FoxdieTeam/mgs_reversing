#include <stdio.h>
#include <string.h>

#include "game.h"
#include "menu/radio.h"
#include "pocket.h"

/*---------------------------------------------------------------------------*/

#define N_TEXT 24

typedef struct _TEXT {
    /* 0x00 */ SPRT  sprt[ 2 ];
    /* 0x28 */ SPRT  outline[ 2 ][ 4 ];
    /* 0xC8 */ char *string;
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
    int   align;
    short x;
    short y;
    int   color;
} TEXT_LOC;

typedef struct PKT_FONT {
    int      font_x;
    int      font_y;
    int      clut_x;
    int      clut_y;
    KCB      kcb[ N_TEXT ];
    int      n_texts;
    TEXT     text[ N_TEXT ];
    DR_TPAGE tpage[ 3 ];
} PKT_FONT;

typedef struct _KEY_ENTRY {
    const char *label;
    short       x;
    short       y;
    short       w;
    short       h;
    int         next[ 4 ];
} KEY_ENTRY;

typedef struct _Work {
    GV_ACT      actor;
    int         time;
    int         state;
    int         field_28;
    int         field_2C;
    PKT_FONT    font;
    char        unused[ 20 ];
    DG_PRIM    *prim_ft4;
    DG_PRIM    *prim_gt4;
    int         n_requests;
    PKT_REQUEST requests[ PKT_MAX_REQUESTS ];
    GV_PAD     *pad;
    u_int       flags;
    int         field_19C4;
    int         procs[ 4 ];
    int         end_proc; /* unused */
    char        name[ 12 ];
    int         name_len;
    int         cursor;
    int         max_len;
    int         field_19F4;
    int         field_19F8;
    int         field_19FC;
} Work;

/*---------------------------------------------------------------------------*/

extern char GM_PDA_Name[]; /* in gamed.c */

extern int rank_800CC104( int port );
extern void rank_800CBD14( int arg0, int arg1, char *name );

char rank_dword_800CB438[] = {
    '.', 2,
    '@', 2,
    ':', 2,
    '_', 4,
    '!', 2,
    '?', 6,
    '+', 6,
    '-', 6,
    '/', 6,
    '*', 6,
    '{', 3,
    '}', 3,
    '\0'
};

MENU_TRI rank_dword_800CB454 = {
    275, 212,
    283, 212,
    279, 216,
    0x80808080
};

TEXT_LOC rank_dword_800CB464[] = {
    {1, 160, 186, 0x6739},
    {1, 160, 206, 0x6739},
    {1, 160, 194, 0x6739},
    {1, 160, 194, 0x6739},
    {0, 40, 180, 0x6739},
    {0, 200, 196, 0x6739},
    {1, 160, 186, 0x6739},
    {1, 160, 206, 0x6739},
    {1, 160, 186, 0x6739},
    {1, 164, 206, 0x6739},
    {1, 160, 186, 0x6739},
    {1, 160, 206, 0x6739},
    {1, 160, 186, 0x6739},
    {1, 160, 206, 0x6739},
    {1, 160, 186, 0x6739},
    {1, 160, 186, 0x6739},
};

u_char rank_dword_800CB524[] = {
    0x03, 0x02, 0x01, 0x00, 0x07, 0x06, 0x05, 0x04,
    0x1F, 0x1E, 0x1D, 0x1C, 0x23, 0x22, 0x21, 0x20,
    0x27, 0x26, 0x25, 0x24, 0x2B, 0x2A, 0x29, 0x28,
    0x2F, 0x2E, 0x2D, 0x2C, 0x0B, 0x0A, 0x09, 0x08,
    0x0F, 0x0E, 0x0D, 0x0C, 0x13, 0x12, 0x11, 0x10,
    0x17, 0x16, 0x15, 0x14, 0x1B, 0x1A, 0x19, 0x18
};

signed char rank_dword_800CB554[] = {
    -1, 0, 1, 0, 0, 1, 0, -1
};

signed char rank_dword_800CB55C[] = {
    -1, 0, 1, 0, 0, 1, 0, -1
};

KEY_ENTRY rank_dword_800CB564[] = {
    {"A", 0, 0, -1, -1, {26, 13, 43, 1}},
    {"B", 1, 0, -1, -1, {27, 14, 0, 2}},
    {"C", 2, 0, -1, -1, {28, 15, 1, 3}},
    {"D", 3, 0, -1, -1, {29, 16, 2, 4}},
    {"E", 4, 0, -1, -1, {30, 17, 3, 5}},
    {"F", 5, 0, -1, -1, {31, 18, 4, 6}},
    {"G", 6, 0, -1, -1, {32, 19, 5, 7}},
    {"H", 7, 0, -1, -1, {33, 20, 6, 8}},
    {"I", 8, 0, -1, -1, {34, 21, 7, 9}},
    {"J", 9, 0, -1, -1, {35, 22, 8, 10}},
    {"K", 10, 0, -1, -1, {36, 23, 9, 11}},
    {"L", 11, 0, -1, -1, {37, 24, 10, 12}},
    {"M", 12, 0, -1, -1, {38, 25, 11, 39}},
    {"N", 0, 1, -1, -1, {0, 26, 44, 14}},
    {"O", 1, 1, -1, -1, {1, 27, 13, 15}},
    {"P", 2, 1, -1, -1, {2, 28, 14, 16}},
    {"Q", 3, 1, -1, -1, {3, 29, 15, 17}},
    {"R", 4, 1, -1, -1, {4, 30, 16, 18}},
    {"S", 5, 1, -1, -1, {5, 31, 17, 19}},
    {"T", 6, 1, -1, -1, {6, 32, 18, 20}},
    {"U", 7, 1, -1, -1, {7, 33, 19, 21}},
    {"V", 8, 1, -1, -1, {8, 34, 20, 22}},
    {"W", 9, 1, -1, -1, {9, 35, 21, 23}},
    {"X", 10, 1, -1, -1, {10, 36, 22, 24}},
    {"Y", 11, 1, -1, -1, {11, 37, 23, 25}},
    {"Z", 12, 1, -1, -1, {12, 38, 24, 40}},
    {"0", 0, 2, -1, -1, {13, 0, 45, 27}},
    {"1", 1, 2, -1, -1, {14, 1, 26, 28}},
    {"2", 2, 2, -1, -1, {15, 2, 27, 29}},
    {"3", 3, 2, -1, -1, {16, 3, 28, 30}},
    {"4", 4, 2, -1, -1, {17, 4, 29, 31}},
    {"5", 5, 2, -1, -1, {18, 5, 30, 32}},
    {"6", 6, 2, -1, -1, {19, 6, 31, 33}},
    {"7", 7, 2, -1, -1, {20, 7, 32, 34}},
    {"8", 8, 2, -1, -1, {21, 8, 33, 35}},
    {"9", 9, 2, -1, -1, {22, 9, 34, 36}},
    {":", 10, 2, -1, -1, {23, 10, 35, 37}},
    {"[", 11, 2, -1, -1, {24, 11, 36, 38}},
    {"]", 12, 2, -1, -1, {25, 12, 37, 45}},
    {"!", 13, 0, -1, -1, {45, 40, 12, 41}},
    {"?", 13, 1, -1, -1, {39, 45, 25, 44}},
    {" ", 14, 0, -1, -1, {45, 44, 39, 42}},
    {"", 225, 18, 9, 8, {45, 44, 41, 43}},
    {"", 239, 18, 9, 8, {45, 44, 42, 0}},
    {"", 202, 29, 46, 8, {42, 45, 40, 13}},
    {"", 192, 40, 56, 8, {44, 42, 38, 26}},
};

MenuPrim   SECTION(".bss") rank_dword_800E1978;
int        SECTION(".bss") rank_dword_800E198C;
int        SECTION(".bss") rank_dword_800E1990;
int        SECTION(".bss") rank_dword_800E1994;
TextConfig SECTION(".bss") rank_dword_800E1998;
u_char     SECTION(".bss") rank_dword_800E19A8[2][0x2000];
SPRT       SECTION(".bss") rank_dword_800E59A8;
int        SECTION(".bss") rank_dword_800E59BC;
int        SECTION(".bss") rank_dword_800E59C0;
int        SECTION(".bss") rank_dword_800E59C4;
POLY_FT4   SECTION(".bss") rank_dword_800E59C8;
int        SECTION(".bss") rank_dword_800E59F0;
PKT_JOB *  SECTION(".bss") rank_dword_800E59F4;

/*---------------------------------------------------------------------------*/

void rank_800D0E4C( TextConfig *config )
{
    MenuPrim *prim;
    DR_TPAGE *tpage;

    prim = &rank_dword_800E1978;
    _NEW_PRIM( tpage, prim );
    setDrawTPage( tpage, 1, 1, ( ( config->flags >> 3 ) & 0x60 ) | 0x1F );
    addPrim( prim->ot, tpage );
}

void rank_800D0ECC( char *str, int flag )
{
    char       *p;
    MenuPrim   *prim;
    TextConfig *config;
    int         x;
    u_long     *ot;
    int         clut;
    int         c;
    int         u;
    int         v;
    int         w;
    int         idx;
    char       *tbl;
    SPRT       *sprt;
    POLY_FT4   *poly;

    p      = str;
    prim   = &rank_dword_800E1978;
    config = &rank_dword_800E1998;
    x      = config->xpos;
    ot     = prim->ot;
    clut   = config->color;

    for ( ; *p; p++ )
    {
        c = *p | 0x20;
        if ( (unsigned)( c - '0' ) < 10 )
        {
            u = ( c - '0' ) * 8;
            v = 0xF8;
            w = 9;
        }
        else if ( (unsigned)( c - 'a' ) < 26 )
        {
            if ( c == 'i' )
            {
                x += ( flag + 1 ) * 3;
                u = 0x40;
                v = 0xF2;
                w = 6;
            }
            else
            {
                u = ( c - 'a' ) * 8;
                v = 0xF2;
                w = 9;
            }
        }
        else if ( c == ' ' )
        {
            x += ( flag + 1 ) * 9;
            continue;
        }
        else
        {
            idx = 0;
            for ( tbl = rank_dword_800CB438; ; tbl += 2, idx += 8 )
            {
                if ( *tbl == c )
                {
                    if ( c == '!' || c == ':' || c == '[' || c == ']' )
                    {
                        x += ( flag + 1 ) * 3;
                        u = idx + 0x50;
                        v = 0xF8;
                        w = 6;
                    }
                    else
                    {
                        u = idx + 0x50;
                        v = 0xF8;
                        w = 9;
                    }
                    break;
                }
            }
        }

        if ( flag == 0 )
        {
            _NEW_PRIM( sprt, prim );
            *sprt = rank_dword_800E59A8;
            LSTORE( clut, &sprt->r0 );
            sprt->x0 = x;
            sprt->y0 = config->ypos;
            sprt->u0 = u;
            sprt->v0 = v;
            x += w;
            addPrim( ot, sprt );
        }
        else
        {
            _NEW_PRIM( poly, prim );
            *poly = rank_dword_800E59C8;
            LSTORE( clut, &poly->r0 );
            poly->x0 = x;
            poly->y0 = config->ypos;
            poly->x1 = x + 17;
            poly->y1 = config->ypos;
            poly->x2 = x;
            poly->y2 = config->ypos + 12;
            poly->x3 = x + 17;
            poly->y3 = config->ypos + 12;
            poly->u0 = u;
            poly->v0 = v;
            poly->u1 = u + 7;
            poly->v1 = v;
            poly->u2 = u;
            poly->v2 = v + 5;
            poly->u3 = u + 7;
            poly->v3 = v + 5;
            poly->tpage = ( ( config->flags >> 3 ) & 0x60 ) | 0x1F;
            x += w * 2;
            addPrim( ot, poly );
        }
    }
}

void rank_800D11EC( void )
{
    menu_draw_triangle( &rank_dword_800E1978, &rank_dword_800CB454 );
}

void rank_800D1218( int x, int y, int flags )
{
    TextConfig *config;

    config = &rank_dword_800E1998;
    config->xpos = x;
    config->ypos = y;
    config->flags = flags;
}

void rank_800D1230( char *fmt, int flag )
{
    char        buf[ 64 ];
    TextConfig *config;

    sprintf( buf, fmt );
    config = &rank_dword_800E1998;
    rank_800D0ECC( buf, flag );
    if ( flag == 0 )
    {
        rank_800D0E4C( config );
    }
}

void rank_800D128C( int r, int g, int b, int a3 )
{
    TextConfig *config;
    int         packed;
    int         code;

    config = &rank_dword_800E1998;

    if ( a3 == 0 )
    {
        packed = r | ( g << 8 ) | ( b << 16 );
        code = 0x64000000;
    }
    else
    {
        packed = r | ( g << 8 ) | ( b << 16 );
        code = 0x2C000000;
    }

    config->color = packed | code;
}

void rank_800D12D0( void )
{
    RECT      rect; /* set up but never used */
    SPRT     *sprt;
    POLY_FT4 *poly;
    MenuPrim *prim;

    rect.x = 976;
    rect.y = 511;
    rect.w = 16;
    rect.h = 1;

    sprt = &rank_dword_800E59A8;
    sprt->v0 = 0xF2;
    sprt->w = 8;
    sprt->h = 6;
    setlen( sprt, 4 );
    LSTORE( 0x80808080, &sprt->r0 );
    sprt->u0 = 0;
    setcode( sprt, 0x64 );
    sprt->clut = 0x7FFD;

    poly = &rank_dword_800E59C8;
    setlen( poly, 9 );
    LSTORE( 0x80808080, &poly->r0 );
    setcode( poly, 0x2C );
    poly->clut = 0x7FFD;

    prim = &rank_dword_800E1978;
    prim->buf[ 0 ] = rank_dword_800E19A8[ 0 ];
    prim->buf[ 1 ] = rank_dword_800E19A8[ 1 ];
}

void rank_800D1380( void )
{
    MenuPrim *prim;

    prim = &rank_dword_800E1978;
    prim->ot = DG_Chanl( 1 )->ot[ GV_Clock ];
    prim->next = prim->buf[ GV_Clock ];
}

void rank_800D13B8( PKT_FONT *font, int index )
{
    RECT rect;
    KCB *kcb;

    kcb = &font->kcb[ index ];

    if ( font->font_y + 21 >= 512 )
    {
        font->font_y = 256;
        font->font_x = 896;
        font->clut_y = 276;
        font->clut_x = font->font_x;
    }

    rect.x = font->font_x;
    rect.y = font->font_y;
    rect.w = 64;
    rect.h = 21;

    font->text[ index ].font_x = font->font_x;
    font->text[ index ].font_y = font->font_y;
    font->font_y += 21;

    font_init_kcb( kcb, &rect, font->clut_x, font->clut_y );

    font->text[ index ].clut_x = font->clut_x;
    font->text[ index ].clut_y = font->clut_y;
    font->clut_y += 21;

    font_set_kcb( kcb, -1, -1, 0, 6, 2, 0 );
    font_set_buffer( kcb, GV_AllocMemory( GV_NORMAL_MEMORY, font_get_buffer_size( kcb ) ) );
    font_set_color( kcb, 0, rank_dword_800CB464[ index ].color, 0 );
    font_clut_update( kcb );
}

void rank_800D152C( PKT_FONT *font, int index )
{
    char     *string;
    KCB      *kcb;
    TEXT_LOC *loc;

    string = font->text[ index ].string;
    if ( string == NULL )
    {
        return;
    }

    kcb = &font->kcb[ index ];
    font_print_string( kcb, string );
    font_update( kcb );
    font_clut_update( kcb );

    font->text[ index ].w = kcb->max_width;
    font->text[ index ].h = kcb->max_height - 1;

    loc = &rank_dword_800CB464[ index ];
    if ( loc->align == 0 )
    {
        font->text[ index ].x = loc->x;
        font->text[ index ].y = loc->y;
    }
    else if ( loc->align == 1 )
    {
        font->text[ index ].x = loc->x - kcb->max_width / 2;
        font->text[ index ].y = loc->y - kcb->max_height / 2;
    }

    font->text[ index ].string = NULL;
    font->text[ index ].visible = 1;
}

void rank_800D1670( PKT_FONT *font, u_long *ot )
{
    int       index;
    int       i, j, k;
    int       found;
    SPRT     *sprt;
    SPRT     *sprt2;
    DR_TPAGE *tpage;
    DR_TPAGE *tpage2;

    index = 0;

    for ( i = 0; i < N_TEXT / 12; i++ )
    {
        found = 0;

        for ( j = 0; j < 12; j++ )
        {
            if ( font->text[ index ].visible != 1 )
            {
                continue;
            }

            found = 1;

            sprt = &font->text[ index ].sprt[ GV_Clock ];
            LSTORE( 0x00808080, &sprt->r0 );
            LCOPY( &font->text[ index ].x, &sprt->x0 );
            LCOPY( &font->text[ index ].w, &sprt->w );
            setUV0( sprt, 0, font->text[ index ].font_y );
            setClut( sprt, font->text[ index ].clut_x, font->text[ index ].clut_y );
            setSprt( sprt );
            addPrim( ot, sprt );

            sprt2 = font->text[ index ].outline[ GV_Clock ];
            for ( k = 0; k < 8; k += 2 )
            {
                *sprt2 = *sprt;
                LSTORE( 0x64000000, &sprt2->r0 );
                sprt2->x0 += rank_dword_800CB554[ k ];
                sprt2->y0 += rank_dword_800CB554[ k + 1 ];
                addPrim( ot, sprt2 );
                sprt2++;
            }

            index++;
        }

        if ( found != 0 )
        {
            tpage = &font->tpage[ i ];
            setDrawTPage( tpage, 1, 0, getTPage( 0, 0, 832 + i * 64, 256 ) );
            addPrim( ot, tpage );
        }
    }

    found = 0;

    for ( j = 0; j < N_TEXT % 12; j++ )
    {
        if ( font->text[ index ].visible != 1 )
        {
            continue;
        }

        found = 1;

        sprt = &font->text[ index ].sprt[ GV_Clock ];
        LSTORE( 0x00808080, &sprt->r0 );
        LCOPY( &font->text[ index ].x, &sprt->x0 );
        LCOPY( &font->text[ index ].w, &sprt->w );
        setUV0( sprt, 0, font->text[ index ].font_y );
        setClut( sprt, font->text[ index ].clut_x, font->text[ index ].clut_y );
        setSprt( sprt );
        addPrim( ot, sprt );

        sprt2 = font->text[ index ].outline[ GV_Clock ];
        for ( k = 0; k < 8; k += 2 )
        {
            *sprt2 = *sprt;
            LSTORE( 0x64000000, &sprt2->r0 );
            sprt2->x0 += rank_dword_800CB55C[ k ];
            sprt2->y0 += rank_dword_800CB55C[ k + 1 ];
            addPrim( ot, sprt2 );
            sprt2++;
        }

        index++;
    }

    if ( found != 0 )
    {
        tpage2 = &font->tpage[ i ];
        setDrawTPage( tpage2, 1, 0, getTPage( 0, 0, 832 + i * 64, 256 ) );
        addPrim( ot, tpage2 );
    }
}

void rank_800D1988( PKT_FONT *font, int index, int color )
{
    KCB *kcb;

    kcb = &font->kcb[ index ];
    font_set_color( kcb, 0, color, 0 );
    font_clut_update( kcb );
}

void *rank_800D19D8( KCB *kcb )
{
    return kcb->cbuffer;
}

void rank_800D19E4( PKT_FONT *font )
{
    int i;

    for ( i = 0; i < font->n_texts; i++ )
    {
        rank_800D1988( font, i, 0 );
    }
}

void rank_800D1A40( Work *work, int index )
{
    rank_800D1988( &work->font, index, 0x6739 );
}

void rank_800D1A64( void *prim, int gouraud, int x, int y )
{
    int dx;
    int dy;
    int x1;
    int y1;

    if ( gouraud == 0 )
    {
        POLY_FT4 *poly = prim;

        dx = poly->x3 - poly->x0;
        dy = poly->y3 - poly->y0;
        x1 = x + dx;
        y1 = y + dy;
        setXY4( poly, x, y, x1, y, x, y1, x1, y1 );
    }
    else
    {
        POLY_GT4 *poly = prim;

        dx = poly->x3 - poly->x0;
        dy = poly->y3 - poly->y0;
        x1 = x + dx;
        y1 = y + dy;
        setXY4( poly, x, y, x1, y, x, y1, x1, y1 );
    }
}

PKT_JOB *rank_800D1AF4( int id )
{
    PKT_JOB *job;
    PKT_JOB *old;

    if ( rank_dword_800E59F0 == 8 )
    {
        return NULL;
    }

    job = GV_Malloc( sizeof( PKT_JOB ) );
    if ( job == NULL )
    {
        return NULL;
    }

    GV_ZeroMemory( job, sizeof( PKT_JOB ) );

    job->next = NULL;
    job->prev = NULL;

    old = rank_dword_800E59F4;
    rank_dword_800E59F4 = job;
    job->next = old;
    old->prev = job;
    rank_dword_800E59F0++;

    return job;
}

void rank_800D1B78( PKT_JOB *job )
{
    PKT_JOB *next;

    if ( job == rank_dword_800E59F4 )
    {
        next = job->next;
        rank_dword_800E59F4 = next;
        next->prev = NULL;
    }
    else
    {
        job->prev->next = job->next;
        job->next->prev = job->prev;
    }

    if ( job->id < 128 )
    {
        GV_DelayedFree( job->prims );
    }
    GV_DelayedFree( job );
    rank_dword_800E59F0--;
}

void *rank_800D1C10( int count, int flag )
{
    int size;

    size = sizeof( POLY_GT4 );
    if ( flag == 0 )
    {
        size = sizeof( POLY_FT4 );
    }

    return GV_Malloc( count * size );
}

static inline void set_tex_ft4( POLY_FT4 *poly, DG_TEX *tex )
{
    int u, v, w, h;

    u = tex->off_x;
    w = tex->w;
    v = tex->off_y;
    h = tex->h;
    setUV4( poly, u, v, u + w + 1, v, u, v + h + 1, u + w + 1, v + h + 1 );
    poly->tpage = tex->tpage;
    poly->clut = tex->clut;
}

static inline void set_tex_gt4( POLY_GT4 *poly, DG_TEX *tex )
{
    int u, v, w, h;

    u = tex->off_x;
    w = tex->w;
    v = tex->off_y;
    h = tex->h;
    setUV4( poly, u, v, u + w + 1, v, u, v + h + 1, u + w + 1, v + h + 1 );
    poly->tpage = tex->tpage;
    poly->clut = tex->clut;
}

int rank_800D1C44( void *prim, int gouraud, int tex_id, int x, int y, int abe )
{
    DG_TEX *tex;
    int     x1;
    int     y1;

    tex = DG_GetTexture( (u_short)tex_id );
    if ( tex == NULL )
    {
        return -1;
    }

    x1 = x + tex->w + 1;
    y1 = y + tex->h + 1;

    if ( gouraud == 0 )
    {
        POLY_FT4 *poly = prim;

        setPolyFT4( poly );
        set_tex_ft4( poly, tex );
        setXY4( poly, x, y, x1, y, x, y1, x1, y1 );
        setSemiTrans( poly, abe );
    }
    else
    {
        POLY_GT4 *poly = prim;

        setPolyGT4( poly );
        set_tex_gt4( poly, tex );
        setXY4( poly, x, y, x1, y, x, y1, x1, y1 );
        setSemiTrans( poly, abe );
    }

    return 0;
}

int rank_800D1E00( void *prim, int gouraud, int tex_id, int y, int abe )
{
    DG_TEX *tex;
    int     x0;
    int     x1;
    int     y1;

    tex = DG_GetTexture( (u_short)tex_id );
    x0 = -( tex->w / 2 );
    x1 = x0 + tex->w + 1;
    y1 = y + tex->h + 1;

    if ( tex == NULL )
    {
        return -1;
    }

    if ( gouraud == 0 )
    {
        POLY_FT4 *poly = prim;

        setPolyFT4( poly );
        set_tex_ft4( poly, tex );
        setXY4( poly, x0, y, x1, y, x0, y1, x1, y1 );
        setSemiTrans( poly, abe );
    }
    else
    {
        POLY_GT4 *poly = prim;

        setPolyGT4( poly );
        set_tex_gt4( poly, tex );
        setXY4( poly, x0, y, x1, y, x0, y1, x1, y1 );
        setSemiTrans( poly, abe );
    }

    return 0;
}
void rank_800D1FC0( Work *work, int id, int state )
{
    if ( work->n_requests != PKT_MAX_REQUESTS )
    {
        work->requests[ work->n_requests ].id = id;
        work->requests[ work->n_requests ].state = state;
        work->n_requests++;
    }
}

void rank_800D2004( Work *work )
{
    PKT_REQUEST *request;
    PKT_JOB     *job;
    int          i;

    request = work->requests;
    i = 0;
    if ( work->n_requests > 0 )
    {
        do
        {
            for ( job = rank_dword_800E59F4; job; job = job->next )
            {
                if ( job->id == request->id )
                {
                    job->state = request->state;
                    break;
                }
            }
            request++;
        } while ( work->n_requests > ++i );
    }
    work->n_requests = 0;
}

int rank_800D2078( int proc_id, long *argv, int argc )
{
    GCL_ARGS  args;
    GCL_ARGS *pArgs;

    pArgs = NULL;
    if ( argc )
    {
        pArgs = &args;
        args.argc = argc;
        args.argv = argv;
    }

    return GCL_ExecProc( proc_id, pArgs );
}

PKT_JOB *rank_800D20B0( int id, int count, int flag, int a3 )
{
    PKT_JOB *job;
    void    *buf;

    job = rank_800D1AF4( id );
    if ( !job )
    {
        return 0;
    }

    job->n_prims = count;
    job->gouraud = flag;
    job->field_1C = a3;

    if ( count > 0 )
    {
        buf = rank_800D1C10( count, flag );
        if ( !buf )
        {
            return 0;
        }

        job->prims = buf;
    }

    job->id = id;
    return job;
}

PKT_JOB *rank_800D2144( int id )
{
    PKT_JOB *job;

    for ( job = rank_dword_800E59F4; job; job = job->next )
    {
        if ( job->id == id )
        {
            return job;
        }
    }

    return 0;
}

void rank_800D2188( int id, int mask )
{
    rank_800D2144( id )->flags |= mask;
}

/* Set the color of a POLY_FT4, keeping its semi-transparency bit */
void rank_800D21BC( POLY_FT4 *poly, unsigned int color )
{
    unsigned int code;

    code = poly->code;
    code &= 2;
    code |= 0x2C;
    code <<= 24;
    color |= code;
    LSTORE( color, &poly->r0 );
}

void rank_800D21DC( Work *work )
{
    long argv[ 1 ];

    argv[ 0 ] = 0;
    rank_800D2078( work->end_proc, argv, 1 );
    GV_DestroyActor( work );
}

void rank_800D2218( POLY_FT4 *poly, int tex_id, int abe, int rot )
{
    DG_TEX *tex;

    tex = DG_GetTexture( tex_id );
    if ( !tex )
    {
        printf( "texture %d not found\n", tex_id );
        return;
    }

    setPolyFT4( poly );

    switch ( rot )
    {
    case 0:
        set_tex_ft4( poly, tex );
        break;

    case 1:
    {
        int u, v, w, h;
        u = tex->off_x;
        w = tex->w;
        v = tex->off_y;
        h = tex->h;
        setUV4( poly, u, v, u + w + 1, v, u, v + h, u + w + 1, v + h );
        poly->tpage = tex->tpage;
        poly->clut = tex->clut;
        break;
    }

    case 2:
    {
        int u, v, w, h;
        u = tex->off_x;
        w = tex->w;
        v = tex->off_y;
        h = tex->h;
        setUV4( poly, u, v, u + w, v, u, v + h + 1, u + w, v + h + 1 );
        poly->tpage = tex->tpage;
        poly->clut = tex->clut;
        break;
    }

    case 3:
        DG_SetPacketTexture4( poly, tex );
        break;
    }

    setSemiTrans( poly, abe );
}

void rank_800D23F0( void )
{
    /* do nothing */
}

void rank_800D23F8( Work *work )
{
    if ( work->state == 0 )
    {
        rank_800D2188( 0, 4 );
    }
}

void rank_800D2428( Work *work )
{
    if ( work->state == 0 )
    {
        rank_800D2188( 0, 1 );
    }
}

void rank_800D2458( Work *work, int status, int press )
{
    if ( work->state != 0 )
    {
        return;
    }
    if ( press & PAD_UP )
    {
        work->field_28 = 0;
        work->field_2C = 4;
        return;
    }
    if ( press & PAD_DOWN )
    {
        work->field_28 = 1;
        work->field_2C = 4;
        return;
    }
    if ( press & PAD_LEFT )
    {
        work->field_28 = 2;
        work->field_2C = 4;
        return;
    }
    if ( press & PAD_RIGHT )
    {
        work->field_28 = 3;
        work->field_2C = 4;
        return;
    }
    if ( status & PAD_UP )
    {
        if ( work->field_28 == 0 )
        {
            work->field_2C += 1;
            return;
        }
    }
    if ( status & PAD_DOWN )
    {
        if ( work->field_28 == 1 )
        {
            work->field_2C += 1;
            return;
        }
    }
    if ( status & PAD_LEFT )
    {
        if ( work->field_28 == 2 )
        {
            work->field_2C += 1;
            return;
        }
    }
    if ( status & PAD_RIGHT )
    {
        if ( work->field_28 == 3 )
        {
            work->field_2C += 1;
            return;
        }
    }
    work->field_28 = -1;
    work->field_2C = 0;
}

void rank_800D2544( Work *work )
{
    if ( work->state == 0 )
    {
        rank_800D2188( 0, 2 );
    }
}

void rank_800D2574( Work *work )
{
    int status;
    int press;

    if ( work->flags & 0x1000 )
    {
        return;
    }

    status = work->pad->status;
    press = work->pad->press;

    if ( status != 0 )
    {
        rank_800D23F0();
    }
    if ( press & PAD_START )
    {
        rank_800D23F8( work );
        return;
    }
    if ( status & PAD_UDLR )
    {
        rank_800D2458( work, status, press );
        return;
    }
    if ( press & PAD_CIRCLE )
    {
        rank_800D2428( work );
        return;
    }
    if ( press & PAD_CROSS )
    {
        rank_800D2544( work );
    }
}

void rank_800D263C( void )
{
    /* do nothing */
}

void rank_800D2644( int cx, int cy, int w, int h, int color, int flag )
{
    POLY_FT4 *poly;
    int       i;
    int       inner;
    int       outer;
    int       x0, y0, x1, y1, x2, y2, x3, y3;

    poly = rank_800D2144( 1 )->prims;
    outer = 8;
    inner = 0;

    if ( flag == 1 )
    {
        outer = 6;
        inner = 2;
    }

    x0 = cx - outer;
    y0 = cy - outer;
    x1 = cx + inner;
    y1 = cy + inner;

    x2 = cx + w - inner;
    x3 = cx + w + outer;
    y2 = cy + h - inner;
    y3 = cy + h + outer;

    setXY4( &poly[ 0 ], x0, y0, x1, y0, x0, y1, x1, y1 );
    setXY4( &poly[ 1 ], x2, y0, x3, y0, x2, y1, x3, y1 );
    setXY4( &poly[ 2 ], x0, y2, x1, y2, x0, y3, x1, y3 );
    setXY4( &poly[ 3 ], x2, y2, x3, y2, x2, y3, x3, y3 );
    setXY4( &poly[ 4 ], x1, y0, x2, y0, x1, y1, x2, y1 );
    setXY4( &poly[ 5 ], x1, y2, x2, y2, x1, y3, x2, y3 );
    setXY4( &poly[ 6 ], x0, y1, x1, y1, x0, y2, x1, y2 );
    setXY4( &poly[ 7 ], x2, y1, x3, y1, x2, y2, x3, y2 );
    setXY4( &poly[ 8 ], x1, y1, x2, y1, x1, y2, x2, y2 );

    for ( i = 0; i < 9; i++ )
    {
        setRGB0( &poly[ i ], color, color, color );
    }
}

void rank_800D2830( int arg0 )
{
    PKT_JOB *job;

    job = rank_800D2144( 1 );
    job->field_13 = 1;
    job->field_1C = arg0;
}

void rank_800D2864( void )
{
    PKT_JOB *job;

    job = rank_800D2144( 1 );
    job->field_13 = 0;
}

int rank_800D2888( u_char *str, int n )
{
    int i;
    int found;

    if ( n == 0 )
    {
        return 0;
    }

    found = 0;
    for ( i = 0; i < n; i++ )
    {
        if ( str[ i ] != ' ' )
        {
            found = 1;
        }
    }

    return found;
}

void rank_800D28D4( Work *work, PKT_JOB *job )
{
    int        sel;
    int        time;
    POLY_FT4  *prims;
    KEY_ENTRY *key;
    int        y;
    int        pad;

    sel = job->field_28;
    job->field_13 = 1;
    time = job->time;
    job->time++;
    prims = job->prims;
    job->time2++;

    switch ( job->field_14 )
    {
    case 0:
        if ( time == 0 )
        {
            rank_800D1C44( &prims[ 0 ], 0, GV_StrCode( "cam_name_entry_l" ), -128, 12, 1 );
            rank_800D1C44( &prims[ 1 ], 0, GV_StrCode( "cam_name_entry_r" ), 0, 12, 1 );
            rank_800D1C44( &prims[ 2 ], 0, GV_StrCode( "cam_name" ), -128, -81, 1 );
            rank_800D21BC( &prims[ 0 ], 0 );
            rank_800D21BC( &prims[ 1 ], 0 );
            rank_800D21BC( &prims[ 2 ], 0 );
            rank_800D1E00( &prims[ 3 ], 0, GV_StrCode( "d3_sp_Pocke_head" ), -40, 0 );

            if ( work->field_19F8 == 0 )
            {
                rank_800D21BC( &prims[ 3 ], 0x748956 );
                GM_PDA_ClearRank = rank_dword_800CB524[ GM_PDA_ClearRank ];
                GM_SeSet2( 0, 63, 32 );
                job->field_28 = 0;
            }
            else
            {
                rank_800D21BC( &prims[ 3 ], 0 );
                job->field_28 = 0;
            }
        }

        if ( time < 9 )
        {
            rank_800D1A64( &prims[ 3 ], 0, -72, -40 - ( ( time - 8 ) * -84 ) / 8 );
        }

        if ( time == 8 )
        {
            job->field_14 = 1;
            job->time = 0;
        }
        break;

    case 1:
        if ( time == 0 )
        {
            work->field_19F4 = 1;
            if ( work->field_19F8 == 1 || work->field_19FC == 1 )
            {
                rank_800D2830( 2 );
                rank_800D2644( 35, 90, 27, 14, 255, 1 );
            }
            work->field_28 = -1;
        }

        if ( work->field_19F8 == 0 )
        {
            if ( GM_PDA_ClearRank == 0 )
            {
                rank_800D1A40( work, 14 );
            }
            else
            {
                rank_800D1A40( work, 10 );
            }

            if ( work->field_19FC == 0 )
            {
                rank_800D1A40( work, 1 );
            }
            else
            {
                rank_800D1A40( work, 11 );
            }
        }
        else
        {
            rank_800D1A40( work, 15 );
            rank_800D1A40( work, 11 );
        }

        if ( job->flags & 1 )
        {
            if ( work->field_19F4 == 0 )
            {
                GM_SeSet2( 0, 63, 33 );
                GCL_ExecProc( work->procs[ 1 ], NULL );
                GV_DestroyActor( work );
                break;
            }

            GM_SeSet2( 0, 63, 32 );
            rank_800D2864();

            if ( work->field_19F8 != 0 )
            {
                GCL_ExecProc( work->procs[ 3 ], NULL );
                GV_DestroyActor( work );
                return;
            }

            work->field_19F8 = 0;
            work->field_19FC = 1;

            if ( rank_800CC104( 0 ) || rank_800CC104( 1 ) )
            {
                job->field_14 = 4;
                job->time = 0;
            }
            else
            {
                job->field_14 = 2;
                job->time = 0;
            }
            break;
        }

        {
            int dir = work->field_28;

            if ( dir == 3 )
            {
                if ( work->field_19F8 != 0 || work->field_19FC != 0 )
                {
                    if ( work->field_19F4 == 1 )
                    {
                        GM_SeSet2( 0, 63, 31 );
                    }
                    work->field_19F4 = 0;
                    rank_800D2644( 72, 90, 38, 14, 255, 1 );
                    break;
                }
            }
            if ( dir == 2 )
            {
                if ( work->field_19F8 != 0 || work->field_19FC != 0 )
                {
                    if ( work->field_19F4 == 0 )
                    {
                        GM_SeSet2( 0, 63, 31 );
                    }
                    work->field_19F4 = 1;
                    rank_800D2644( 35, 90, 27, 14, 255, 1 );
                }
            }
        }
        break;

    case 2:
        rank_800D2864();
        rank_800D1A40( work, 6 );
        rank_800D1A40( work, 7 );

        if ( job->flags & 1 )
        {
            GM_SeSet2( 0, 63, 32 );
            if ( rank_800CC104( 0 ) || rank_800CC104( 1 ) )
            {
                job->field_14 = 4;
                job->time = 0;
            }
            else
            {
                job->field_14 = 3;
                job->time = 0;
            }
        }
        break;

    case 3:
        rank_800D1A40( work, 12 );
        rank_800D1A40( work, 13 );

        if ( time == 64 )
        {
            job->field_14 = 1;
            job->time = 0;
        }
        break;

    case 4:
        if ( time < 9 )
        {
            rank_800D1A64( &prims[ 3 ], 0, -72, -40 - ( -time * -84 ) / 8 );
        }

        if ( time == 8 )
        {
            rank_800D21BC( &prims[ 0 ], 0x748956 );
            rank_800D21BC( &prims[ 1 ], 0x748956 );
            rank_800D21BC( &prims[ 2 ], 0x748956 );
            rank_800D21BC( &prims[ 3 ], 0 );
        }

        if ( time >= 8 && time < 17 )
        {
            y = 12 - ( ( time - 16 ) * 100 ) / 8;
            rank_800D1A64( &prims[ 0 ], 0, -128, y );
            rank_800D1A64( &prims[ 1 ], 0, 0, y );
            rank_800D1A64( &prims[ 2 ], 0, -128, -81 - ( ( time - 16 ) * -43 ) / 8 );
        }

        if ( time == 16 )
        {
            job->field_14 = 5;
            job->time = 0;
        }
        break;

    case 5:
        if ( time == 0 )
        {
            rank_800D2830( 2 );
            rank_800D2644( -122, 30, 10, 8, 255, 1 );
        }

        rank_800D1A40( work, 2 );
        key = &rank_dword_800CB564[ sel ];
        {
            int pad5 = job->flags;
            int dir5 = work->field_28;

            if ( ( pad5 & 4 ) && sel != 44 )
            {
                sel = 44;
            }
            else if ( ( pad5 & 4 ) || ( ( pad5 & 2 ) && ( sel = 42 ) ) || ( ( pad5 & 1 ) && key->label == "" ) )
            {
                switch ( sel )
                {
                case 42:
                    work->cursor--;
                    if ( work->cursor < 0 )
                    {
                        work->cursor = 0;
                    }
                    break;

                case 43:
                    work->cursor++;
                    if ( work->cursor >= 8 )
                    {
                        work->cursor = 7;
                    }
                    if ( work->cursor > work->name_len )
                    {
                        work->cursor = work->name_len;
                    }
                    break;

                case 44:
                    if ( rank_800D2888( (u_char *)work->name, work->name_len ) )
                    {
                        GM_SeSet2( 0, 63, 32 );
                        job->field_14 = 6;
                        job->time = 0;
                    }
                    break;

                case 45:
                    GM_SeSet2( 0, 63, 33 );
                    job->field_14 = 7;
                    job->time = 0;
                    break;
                }
                break;
            }
            else if ( pad5 & 1 )
            {
                int at_end;

                GM_SeSet2( 0, 63, 178 );
                work->name[ work->cursor ] = key->label[ 0 ];
                at_end = 0;

                if ( work->cursor == work->name_len )
                {
                    work->max_len++;
                    if ( work->max_len >= 9 )
                    {
                        work->max_len = 8;
                    }
                }

                if ( work->cursor < 7 )
                {
                    work->cursor++;
                }
                else
                {
                    at_end = 1;
                }

                if ( work->max_len > work->name_len )
                {
                    work->name_len = work->max_len;
                    work->name[ work->max_len ] = 0;
                }

                if ( !at_end )
                {
                    break;
                }
                sel = 44;
            }
            else
            {
                if ( dir5 < 0 || work->field_2C != 4 )
                {
                    break;
                }
                sel = key->next[ dir5 ];
                GM_SeSet2( 0, 63, 103 );
            }
        }

        {
            int cx, cw, ch;

            key = &rank_dword_800CB564[ sel ];
            cw = key->w;
            if ( cw < 0 )
            {
                cw = 10;
                ch = 8;
                cx = key->x * 14 - 122;
                y = key->y * 11 + 30;
            }
            else
            {
                ch = key->h;
                cx = key->x - 128;
                y = key->y + 12;
            }
            rank_800D2644( cx, y, cw, ch, 255, 1 );
            job->field_28 = sel;
            work->field_2C = 0;
        }
        break;

    case 6:
        if ( time == 0 )
        {
            work->field_19F4 = 1;
            rank_800D2644( 16, 78, 27, 14, 255, 1 );
            work->field_28 = -1;
        }

        rank_800D1A40( work, 3 );

        pad = job->flags;
        if ( ( pad & 2 ) ? ( work->field_19F4 = 0, job->flags |= 1, 1 ) : ( pad & 1 ) )
        {
            if ( work->field_19F4 == 0 )
            {
                job->field_14 = 5;
                job->time = 0;
                job->field_28 = 0;
                rank_800D2644( -122, 30, 10, 8, 255, 1 );
                work->cursor = 0;
                GM_SeSet2( 0, 63, 33 );
            }
            else
            {
                job->field_14 = 8;
                job->time = 0;
            }
            break;
        }

        {
            int dir = work->field_28;

            if ( dir == 3 )
            {
                if ( work->field_19F4 == 1 )
                {
                    GM_SeSet2( 0, 63, 31 );
                }
                work->field_19F4 = 0;
                rank_800D2644( 52, 78, 38, 14, 255, 1 );
            }
            else if ( dir == 2 )
            {
                if ( work->field_19F4 == 0 )
                {
                    GM_SeSet2( 0, 63, 31 );
                }
                work->field_19F4 = 1;
                rank_800D2644( 16, 78, 27, 14, 255, 1 );
            }
        }
        break;

    case 7:
        if ( time == 0 )
        {
            work->field_19F4 = 0;
            rank_800D2644( 75, 89, 38, 14, 255, 1 );
            work->field_28 = -1;
        }

        rank_800D1A40( work, 4 );
        rank_800D1A40( work, 5 );

        if ( job->flags & 1 )
        {
            if ( work->field_19F4 == 0 )
            {
                job->field_14 = 5;
                job->time = 0;
                job->field_28 = 0;
                rank_800D2644( -122, 30, 10, 8, 255, 1 );
                work->cursor = 0;
                GM_SeSet2( 0, 63, 33 );
            }
            else
            {
                GM_SeSet2( 0, 63, 32 );
                GCL_ExecProc( work->procs[ 1 ], NULL );
                GV_DestroyActor( work );
            }
            break;
        }

        {
            int dir = work->field_28;

            if ( dir == 3 )
            {
                if ( work->field_19F4 == 1 )
                {
                    GM_SeSet2( 0, 63, 31 );
                }
                work->field_19F4 = 0;
                rank_800D2644( 75, 89, 38, 14, 255, 1 );
            }
            else if ( dir == 2 )
            {
                if ( work->field_19F4 == 0 )
                {
                    GM_SeSet2( 0, 63, 31 );
                }
                work->field_19F4 = 1;
                rank_800D2644( 38, 89, 27, 14, 255, 1 );
            }
        }
        break;

    case 8:
        if ( time == 0 )
        {
            strcpy( GM_PDA_Name, work->name );
            rank_800CBD14( GM_GameClearCount, GM_PDA_ClearRank, GM_PDA_Name );
            GCL_ExecProc( work->procs[ 2 ], NULL );
            job->field_14 = 9;
            job->time = 0;
            GM_Result = -1;
        }
        break;

    case 9:
        if ( GM_Result >= 0 )
        {
            if ( GM_Result == 0 )
            {
                GCL_ExecProc( work->procs[ 0 ], NULL );
                GV_DestroyActor( work );
            }
            else
            {
                rank_800D2830( 2 );
                job->field_14 = 7;
                job->time = 0;
            }
        }
        break;
    }

    if ( job->field_14 >= 5 )
    {
        if ( work->max_len > 0 )
        {
            rank_800D1218( 44, 127, 16 );
            rank_800D128C( 112, 192, 128, 0 );
            rank_800D1230( work->name, 0 );
            rank_800D1218( 88, 74, 16 );
            rank_800D128C( 112, 192, 128, 1 );
            rank_800D1230( work->name, 1 );
        }

        MENU_Locate( work->cursor * 9 + 44, 132, 16 );
        MENU_Color( 112, 192, 128 );
        MENU_Printf( "-" );

        MENU_Locate( 44, 132, 16 );
        MENU_Color( 54, 105, 84 );
        MENU_Printf( "--------" );

        rank_800D1218( work->cursor * 18 + 88, 84, 16 );
        rank_800D128C( 112, 192, 128, 1 );
        rank_800D1230( "-", 1 );

        rank_800D1218( 88, 84, 16 );
        rank_800D128C( 54, 105, 84, 1 );
        rank_800D1230( "--------", 1 );
    }

    job->flags &= ~7;
}

void rank_800D369C( Work *work )
{
    int time;
    int state;

    time = work->time;
    state = work->state;

    if ( time <= 999999 )
    {
        work->time = time + 1;
    }

    if ( state == 0 && time == 0 )
    {
        rank_800D1FC0( work, 0, 1 );
        rank_800D1FC0( work, 1, 1 );
    }
}

void rank_800D3708( Work *work )
{
    PKT_JOB  *job;
    POLY_FT4 *ft4;
    POLY_GT4 *gt4;
    POLY_FT4 *out_ft4;
    POLY_GT4 *out_gt4;
    int       no_sort;
    int       z;
    int       zz;
    int       i;
    int       flag;

    job     = rank_dword_800E59F4;
    out_ft4 = work->prim_ft4->packs[ GV_Clock ];
    out_gt4 = work->prim_gt4->packs[ GV_Clock ];
    flag    = work->flags & 0x100;
    no_sort = ( flag != 0 );

    if ( job == NULL )
    {
        return;
    }

    do
    {
        if ( job->id < 128 )
        {
            if ( job->gouraud == 0 )
            {
                ft4 = job->prims;
                z = 0;
                if ( job->field_13 && !no_sort )
                {
                    z = job->field_1C << 8;
                }
                for ( i = 0; i < job->n_prims; i++ )
                {
                    zz = z;
                    if ( ( LLOAD( &ft4->r0 ) & 0xFFFFFF ) == 0 )
                    {
                        zz = 0;
                    }
                    SSTOREL( zz, &ft4->tag );
                    *out_ft4++ = *ft4++;
                }
            }
            else
            {
                gt4 = job->prims;
                z = 0;
                if ( job->field_13 && !no_sort )
                {
                    z = job->field_1C << 8;
                }
                for ( i = 0; i < job->n_prims; i++ )
                {
                    SSTOREL( z, &gt4->tag );
                    *out_gt4++ = *gt4++;
                }
            }
        }
        job = job->next;
    } while ( job != NULL );
}

void rank_800D38D8( Work *work )
{
    PKT_FONT *font;
    PKT_JOB  *job;

    if ( work->flags & 1 )
    {
        rank_800D21DC( work );
        return;
    }

    font = &work->font;
    rank_800D1380();
    rank_800D19E4( font );
    rank_800D2574( work );
    rank_800D369C( work );
    rank_800D2004( work );

    job = rank_dword_800E59F4;
    while ( job != NULL )
    {
        if ( job->state == 1 )
        {
            job->func( work, job );

            if ( job->time >= 0x7531 )
            {
                job->time = 0x2710;
            }
            if ( job->time2 >= 0x7531 )
            {
                job->time2 = 0x2710;
            }
        }
        job = job->next;
    }

    rank_800D3708( work );

    if ( work->flags & 0x10100 )
    {
        rank_800D19E4( font );
    }

    rank_800D1670( font, (u_long *)DG_ChanlOTag( 1 ) );
}

void rank_800D3A28( Work *work )
{
    DG_PRIM *prim;
    int      i;

    if ( rank_dword_800E59F0 > 0 )
    {
        do
        {
            rank_800D1B78( rank_dword_800E59F4 );
        } while ( rank_dword_800E59F0 > 0 );
    }

    prim = work->prim_ft4;
    if ( prim )
    {
        DG_DequeuePrim( prim );
        DG_FreePrim( prim );
    }

    prim = work->prim_gt4;
    if ( prim )
    {
        DG_DequeuePrim( prim );
        DG_FreePrim( prim );
    }

    for ( i = 0; i < work->font.n_texts; i++ )
    {
        GV_FreeMemory( 2, rank_800D19D8( &work->font.kcb[ i ] ) );
    }
}

void rank_800D3B04( Work *work )
{
    int   i;
    char *str;
    int  *dst;

    if ( GCL_GetOption( 'p' ) )
    {
        i = 0;
        dst = work->procs;

        for ( ;; )
        {
            str = GCL_NextStr();

            if ( !str )
            {
                break;
            }

            if ( i == 4 )
            {
                break;
            }

            *dst++ = GCL_StrToInt( str );
            i++;
        }
    }
}

int rank_800D3B7C( Work *work )
{
    PKT_FONT *font;
    TEXT     *text;
    int       i;
    char     *str;

    i = 0;
    font = &work->font;
    font->font_x = 0x340;
    font->font_y = 0x100;
    font->clut_x = 0x340;
    font->clut_y = 0x114;

    GCL_GetOption( 't' );

    text = font->text;
    do
    {
        str = GCL_NextStr();
        if ( str == NULL )
        {
            break;
        }
        text->string = GCL_GetString( str );
        text->visible = 0;
        rank_800D13B8( font, i );
        rank_800D152C( font, i );
        rank_800D1988( font, i, 0 );
        i++;
        text++;
    } while ( i != N_TEXT );

    font->n_texts = i;
    return 0;
}

void rank_800D28D4( Work *work, PKT_JOB *job );

int rank_800D3C44( Work *work )
{
    PKT_JOB *job;

    job = rank_800D20B0( 0, 4, 0, 2 );
    if ( !job )
    {
        return -1;
    }

    job->func = (PKT_JOB_FUNC)rank_800D28D4;
    work->field_28 = -1;
    work->field_2C = 0;
    return 0;
}

int rank_800D3CA4( Work *work )
{
    PKT_JOB  *job;
    POLY_FT4 *prims;

    job = rank_800D20B0( 1, 9, 0, 2 );
    if ( job == NULL )
    {
        return -1;
    }

    prims = job->prims;
    job->func = (PKT_JOB_FUNC)rank_800D263C;

    rank_800D2218( &prims[ 0 ], GV_StrCode( "cur_lu" ), 1, 0 );
    rank_800D2218( &prims[ 1 ], GV_StrCode( "cur_ru" ), 1, 0 );
    rank_800D2218( &prims[ 2 ], GV_StrCode( "cur_ld" ), 1, 0 );
    rank_800D2218( &prims[ 3 ], GV_StrCode( "cur_rd" ), 1, 0 );
    rank_800D2218( &prims[ 4 ], GV_StrCode( "cur_u" ), 1, 2 );
    rank_800D2218( &prims[ 5 ], GV_StrCode( "cur_d" ), 1, 2 );
    rank_800D2218( &prims[ 6 ], GV_StrCode( "cur_l" ), 1, 1 );
    rank_800D2218( &prims[ 7 ], GV_StrCode( "cur_r" ), 1, 1 );
    rank_800D2218( &prims[ 8 ], GV_StrCode( "cur_c" ), 1, 3 );
    return 0;
}

int rank_800D3E18( Work *work )
{
    PKT_JOB *job;
    int      n_ft4, n_gt4;
    DG_PRIM *prim;
    DG_PRIM *prim_ft4;
    DG_PRIM *prim_gt4;

    n_ft4 = n_gt4 = 0;
    for ( job = rank_dword_800E59F4; job; job = job->next )
    {
        if ( job->id < 128 )
        {
            if ( job->gouraud == 0 )
            {
                n_ft4 += job->n_prims;
            }
            else
            {
                n_gt4 += job->n_prims;
            }
        }
    }

    prim_ft4 = prim_gt4 = NULL;
    if ( n_ft4 != 0 )
    {
        prim = DG_MakePrim( DG_PRIM_SORTONLY | DG_PRIM_POLY_FT4, n_ft4, 0, NULL, NULL );
        if ( prim != NULL )
        {
            DG_QueuePrim( prim );
            DG_GroupPrim( prim, GM_CurrentMap );
        }
        work->prim_ft4 = prim_ft4 = prim;
    }
    if ( n_gt4 != 0 )
    {
        prim = DG_MakePrim( DG_PRIM_SORTONLY | DG_PRIM_POLY_GT4, n_gt4, 0, NULL, NULL );
        if ( prim != NULL )
        {
            DG_QueuePrim( prim );
            DG_GroupPrim( prim, GM_CurrentMap );
        }
        work->prim_gt4 = prim_gt4 = prim;
    }

    if ( n_ft4 != 0 && prim_ft4 == NULL )
    {
        return -1;
    }
    if ( n_gt4 != 0 && prim_gt4 == NULL )
    {
        return -1;
    }
    printf( "ft4 = %d, gt4 = %d\n", n_ft4, n_gt4 );
    return 0;
}

int rank_800D3F94( Work *work, int map )
{
    GM_CurrentMap = map;
    rank_800D3B04( work );

    if ( rank_800D3B7C( work ) < 0 )
    {
        return -1;
    }
    if ( rank_800D3C44( work ) < 0 )
    {
        return -1;
    }
    if ( rank_800D3CA4( work ) < 0 )
    {
        return -1;
    }
    if ( rank_800D3E18( work ) < 0 )
    {
        return -1;
    }

    work->pad = &GV_PadData[ 2 ];
    if ( GCL_GetOption( 'f' ) )
    {
        work->field_19F8 = GCL_GetNextInt();
    }
    rank_800D12D0();
    work->state = 0;
    rank_800D38D8( work );
    return 0;
}

void *NewPocketEntry( int name, int where )
{
    Work *work;

    GM_GameStatus |= STATE_ALL_OFF;

    rank_dword_800E59F0 = 0;
    rank_dword_800E59F4 = 0;

    work = GV_NewActor( GV_ACTOR_AFTER, sizeof( Work ) );
    if ( work )
    {
        GV_SetNamedActor( work, rank_800D38D8, rank_800D3A28, "entry.c" );

        if ( rank_800D3F94( work, where ) < 0 )
        {
            GV_DestroyActor( work );
            return 0;
        }
    }

    return work;
}
