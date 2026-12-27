#include "font.h"

#include <stdio.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "mgstype.h"
#include "libgv.h"      // for GV_GetCache, etc.
#include "game.h"       // for GM_Configuration

// This struct describes the structure of
// "rubi.res" file.
//
// Note that 'r' (0x72) can be either a ".rar",
// ".res" or ".rpk" file. It looks like different
// ".res" files could have different data structure,
// for example "rubi.res" file has a different structure
// and it is not the same as ResHeader in menu/.
//
typedef struct RubiRes
{
    char field_0;
    char field_1[9];
} RubiRes;

STATIC unsigned int *hantable = NULL;
STATIC char *handata = NULL;
STATIC int rubi_display_flag = TRUE;
STATIC RubiRes *rubitop = NULL;
STATIC int put_Tdot_flag = 0;
STATIC int font_color = 0;
STATIC int r_flag = 0;
STATIC int rubi_flag = 0;

// Menu-related?

char *SECTION(".sbss") fonttop;
int   SECTION(".sbss") rubi_left_x;
int   SECTION(".sbss") rubi_left_y;
int   SECTION(".sbss") rubi_orikaeshi_xmax;

char *zendata[] = {NULL, NULL, NULL, NULL};

#define HASH_font   0xCA68  // GV_StrCode("font")
#define HASH_rubi   0xE0E3  // GV_StrCode("rubi")

#define PEEK_CHAR( code, m )                     \
    if ( *( m ) < 0x80 )                         \
    {                                            \
        ( code ) = 0x8000 | *( m );              \
    }                                            \
    else                                         \
    {                                            \
        ( code ) = ( *( m ) << 8 ) | *( m + 1 ); \
    }

#define GETNEXTCHAR( code, m )                   \
    if ( *( m ) < 0x80 )                         \
    {                                            \
        ( code ) = 0x8000 | *( m );              \
        ( m )++;                                 \
    }                                            \
    else                                         \
    {                                            \
        ( code ) = ( *( m ) << 8 ) | *( m + 1 ); \
        ( m ) += 2;                              \
    }

#define SKIPNEXTCHAR( m ) \
    if ( *( m ) < 0x80 )  \
    {                     \
        ( m )++;          \
    }                     \
    else                  \
    {                     \
        ( m ) += 2;       \
    }

#define GETCODE( code ) ( ( code ) & ~( TOP_KINSOKU_MASK | BACK_KINSOKU_MASK ) )

void font_load( void )
{
    char *top, *table;

    fonttop = GV_GetCache( GV_CacheID( HASH_font, 'r' ) );
    if ( fonttop != NULL )
    {
        rubitop = GV_GetCache( GV_CacheID( HASH_rubi, 'r' ) );

        top = fonttop;
        LSTORE( ( top[ 0 ] << 24 ) | ( top[ 1 ] << 16 ) | ( top[ 2 ] << 8 ) | top[ 3 ], top );

        top = fonttop;
        LSTORE( ( top[ 4 ] << 24 ) | ( top[ 5 ] << 16 ) | ( top[ 6 ] << 8 ) | top[ 7 ], top + 4 );

        hantable = (unsigned int *)( top + 8 );
        handata = top + LLOAD( top + 0 );
        zendata[ 0 ] = top + LLOAD( top + 4 );

        for ( table = top + 8; table < handata; table += 4 )
        {
            LSTORE( ( table[ 0 ] << 24 ) | ( table[ 1 ] << 16 ) | ( table[ 2 ] << 8 ) | table[ 3 ], table );
        }
    }
}

void font_set_font_addr(int type, void *addr)
{
    zendata[type] = addr;
}

void font_free(void)
{
    return;
}

int font_init_kcb(KCB *kcb, RECT *rect, int x, int y)
{
    memset(kcb, 0, 44);
    kcb->rect_ptr = rect;
    kcb->rect = *rect;
    kcb->crect.w = 16;
    kcb->crect.h = 1;
    kcb->crect.x = x;
    kcb->crect.y = y;
    return font_set_kcb(kcb, -1, -1, 0, 0, 4, 0);
}

// c_skip - space between letters
//                  lower values - letters close to each other
//                  h i g h e r  v a l u e s - letters farther apart
// l_skip - vertical space before a line
// width - if the text is longer than (roughly) width number of characters it will wrap
//                 -1 - no limit
int font_set_kcb(KCB *kcb, int width, int height, int c_skip, int l_skip, int t_skip, int flag)
{
    int w, h;
    int w2;

    if (flag >= 0)
    {
        kcb->flag = flag;
    }

    if (t_skip >= 0)
    {
        kcb->t_skip = t_skip;
    }

    if (c_skip >= 0)
    {
        kcb->c_skip = c_skip;
    }

    if (l_skip >= 0)
    {
        kcb->l_skip = l_skip;
    }

    w = (kcb->rect_ptr->w * 4) / (kcb->c_skip + 12);
    h = kcb->rect_ptr->h / (kcb->l_skip + 12);

    w2 = w + 1;
    if ( !( flag & FONT_NO_KINSOKU ) )
    {
        w2 = w;
    }

    if (width > 0 && width <= w2)
    {
        kcb->c_width = width;
    }
    else if (kcb->c_width == 0 || w2 < kcb->c_width)
    {
        kcb->c_width = w2;
    }

    if (height > 0 && height <= h)
    {
        kcb->c_height = height;
    }
    else if (kcb->c_height == 0 || h < kcb->c_height)
    {
        kcb->c_height = h;
    }

    return 0;
}

void font_set_color(KCB *kcb, int code, int fore, int back)
{
    int             fr, fg, fb;
    int             br, bg, bb;
    int             ir, ig, ib;
    unsigned short *pClut;
    int             i;

    if (code > 3)
    {
        return;
    }

    pClut = (unsigned short *)kcb->cbuffer + code * 4;

    fr = fore & 0x1f;
    fg = (fore >> 5) & 0x1f;
    fb = (fore >> 10) & 0x1f;

    br = back & 0x1f;
    bg = (back >> 5) & 0x1f;
    bb = (back >> 10) & 0x1f;

    ir = (fr + br * 2) / 3;
    ig = (fg + bg * 2) / 3;
    ib = (fb + bb * 2) / 3;
    pClut[0] = back;
    pClut[1] = ir | (ig << 5) | (ib << 10);

    // Dead code that messes up the codegen :)
    ir = (fr * 5 + br * 3) / 8;
    ig = (fg * 5 + bg * 3) / 8;
    ib = (fb * 5 + bb * 3) / 8;

    ir = (fr * 2 + br) / 3;
    ig = (fg * 2 + bg) / 3;
    ib = (fb * 2 + bb) / 3;
    pClut[2] = ir | (ig << 5) | (ib << 10);
    pClut[3] = fore;

    for (i = 0; i < 4; i++)
    {
        if (pClut[i] != 0)
        {
            pClut[i] |= 0x8000;
        }
    }
}

int font_get_buffer_size(KCB *kcb)
{
    short w = (kcb->c_skip + 12) * kcb->c_width - kcb->c_skip;
    int   val_2 = (int)w + 7;
    kcb->width = w;
    if (val_2 < 0)
    {
        val_2 = kcb->width + 14;
    }

    kcb->row = ((val_2 >> 3) << 2);
    kcb->height = (kcb->l_skip + 12) * kcb->c_height + 2;
    kcb->rect.w = kcb->row / 2;
    kcb->rect.h = kcb->height;

    return kcb->row * kcb->height + 32;
}

void font_set_buffer(KCB *kcb, void *buffer)
{
    kcb->cbuffer = buffer;
    kcb->buffer = buffer + 0x20;
}

void *font_get_buffer_ptr(KCB *kcb)
{
    return kcb->cbuffer;
}

static int get_zen_fonttop( int code )
{
    int pos;
    int new_var2;
    int temp_a0;

    code = GETCODE( code );

    if ( code < 0x8200 )
    {
        pos = code - 0x8101 + FONT_HIRA_TOP;
    }
    else if ( code < 0x8300 )
    {
        pos = code - 0x8201 + FONT_KATA_TOP;
    }
    else if ( code < 0x9600 )
    {
        pos = code - 0x9001 + 0x9001 / 256 - code / 256;
        pos = pos + FONT_KIGOU_TOP;
    }
    else if ( code < 0x9A00 )
    {
        pos = code - 0x9601 + 0x9601 / 256 - code / 256;
        pos = pos | 4096;
    }
    else
    {
        int type;

        type = FONT_TYPE( code );
        temp_a0 = code - 0x9A00 - type*512;
        new_var2 = type + 2;
        pos = ( temp_a0 - 1 - ( temp_a0 / 256 ) ) | ( new_var2 * 4096 );
    }

    return pos + 1;
}

static unsigned int get_hantable( int code )
{
    if ( code > 0 )
    {
        if ( code > 0x80 )
        {
            code -= ( 0xa1 - 0x7f );
        }

        code -= 0x20;
    }

    return hantable[ code ];
}

static inline unsigned char *get_han_top( unsigned int hancode )
{
    return handata + ( hancode & 0x00FFFFFF );
}

static inline int get_han_width( unsigned int hancode )
{
    return ( hancode >> 24 ) & 0xF;
}

static inline int get_han_offset( unsigned int hancode )
{
    return ( hancode >> 28 ) & 0xF;
}

#define CONV2TO4HI( c ) ( unsigned char )((((int)(c)&0xc0)>>6)|(((int)(c)&0x30)))
#define CONV2TO4LO( c ) ( unsigned char )((((int)(c)&0x0c)>>2)|(((int)(c)&0x03)<<4))

static inline void put_Tdot( unsigned char *vtop, int x, int y, int row, int color )
{
    unsigned char data;

    data = 0x33 | color;
    *( vtop + x / 2 + y * row ) |= data;
    *( vtop + x / 2 + ( y + 1 ) * row ) |= data;
}

static void put_zenkaku_4bpp( char *vram, int x, int y, int row, char *glyph )
{
    unsigned int i;
    unsigned int color;
    unsigned char *p;

    color = (unsigned char)font_color << 6 | (unsigned char)font_color << 2;

    if ( put_Tdot_flag != 0 )
    {
        int ytop;

        ytop = ( rubi_display_flag ) ? ( y - 4 ) : ( y - 2 );
        put_Tdot( vram, x + 5, ytop - 1, row, color );
    }

    y++;
    vram = vram + ( x / 2 ) + ( y * row );

    p = glyph;
    if ( x % 2 == 0 )
    {
        if ( glyph == NULL )
        {
            for ( i = 0; i < FONT_SIZE_H; i++ )
            {
                *vram++ = color;
                *vram++ = color;
                *vram++ = color;
                *vram++ = color;
                *vram++ = color;
                *vram++ = color;
                vram += row - FONT_SIZE_W / 2;
            }
        }
        else
        {
            for (i = 0; i < FONT_SIZE_H; i++)
            {
                *vram++ = color | CONV2TO4HI( *p );
                *vram++ = color | CONV2TO4LO( *p );
                p++;

                *vram++ = color | CONV2TO4HI( *p );
                *vram++ = color | CONV2TO4LO( *p );
                p++;

                *vram++ = color | CONV2TO4HI( *p );
                *vram++ = color | CONV2TO4LO( *p );
                p++;

                vram += row - FONT_SIZE_W / 2;
            }
        }
    }
    else
    {
        if ( p == NULL )
        {
            for (i = 0; i < FONT_SIZE_H; i++)
            {
                *vram++ = (*vram & 0xF) | (color & 0xF0);
                *vram++ = color;
                *vram++ = color;
                *vram++ = color;
                *vram++ = color;
                *vram++ = color;
                *vram = (*vram & 0xF0) | (color & 0xF);

                vram += row - FONT_SIZE_W / 2;
            }
        }
        else
        {
            int j, cn, cp;
            unsigned char d;
            unsigned char *v;

            color = (unsigned char)font_color << 2;
            cn = 4;
            d = *p;

            for ( i = 0; i < FONT_SIZE_H; i++ )
            {
                cp = ( 1 - x % 2 ) * 4;
                v = vram;

                for ( j = 0; j < FONT_SIZE_H; j++ )
                {
                    unsigned char data;

                    data = color | d >> 6;
                    if ( --cn == 0 )
                    {
                        d = *( ++p );
                        cn = 4;
                    }
                    else
                    {
                        d = d << 2;
                    }

                    *v |= data << ( 4 - cp );

                    if ( cp == 0 )
                    {
                        v++;
                        cp = 4;
                    }
                    else
                    {
                        cp = 0;
                    }
                }

                vram += row;
            }
        }
    }
}

static int put_hankaku_4bpp( char *vtop, int x, int y, int row, unsigned char code )
{
    unsigned char *vram, *v;
    unsigned char *p, d;
    unsigned char color;
    unsigned int han;
    int i, j, width, height;
    int cn, cp;

    vram = vtop + x / 2 + y * row;

    if ( code > 0 && code < 0xff )
    {
        han = get_hantable( code );
        p = get_han_top( han );
        width = get_han_width( han );
        height = FONT_SIZE_H;

        if ( put_Tdot_flag != 0 )
        {
            int w, ytop;

            w = ( width + 1 ) / 2 - 1;
            ytop = ( rubi_display_flag ) ? ( y - 4 ) : ( y - 2 );
            put_Tdot( vtop, x + w, ytop - 1, row, (unsigned char)font_color << 2 | (unsigned char)font_color << 6 );
        }

        vram += row * get_han_offset( han );
        v = vram;

        cn = 4;
        d = *( p++ );
        color = (unsigned char)font_color << 2;

        for ( i = 0; i < height; i++ )
        {
            cp = ( 1 - x % 2 ) * 4;

            for ( j = 0; j < width; j++ )
            {
                unsigned char data;

                data = (unsigned char)d >> 6;

                if ( --cn == 0 )
                {
                    d = *( p++ );
                    cn = 4;
                }
                else
                {
                    d = d << 2;
                }

                *v |= ( color | data ) << ( 4 - cp );

                if ( cp == 0 )
                {
                    v++;
                    cp = 4;
                }
                else
                {
                    cp = 0;
                }
            }

            v = ( vram += row );
        }
    }
    else
    {
        if ( code == 0 )
        {
            int xx, w;
            unsigned char cc;

            cc = 0x33 | (unsigned char)font_color << 6 | (unsigned char)font_color << 2;
            w = FONT_LINE_LEN;
            xx = x % 2;
            vram += row * ( ( FONT_SIZE_H / 2 ) - 1 );

            if ( xx > 0 )
            {
                w = xx + 16;
                *vram++ |= cc >> ( xx * 4 );
            }

            for ( ; w > 1; w -= 2 )
            {
                *vram |= cc;
                vram++;
            }

            if ( w > 0 )
            {
                xx = ( 2 - w ) * 4;
                *vram |= cc << ( 4 - xx );
            }

            width = FONT_LINE_LEN;
        }
        else
        {
            return 0;
        }
    }

    return width;
}

static unsigned int get_font_width( int code )
{
    int han;

    if ( code == 0x8000 )
    {
        return 0;
    }

    if ( IS_HANKAKU( code ) )
    {
        if ( ( code != SP_COMMAND ) && ( (code < 0x8010) || (code > 0x801F) ) )
        {
            han = get_hantable( code & 0xFF );
            return get_han_width( han );
        }
    }

    return FONT_SIZE_W;
}

void font_set_rubi_display_mode( int flag )
{
    rubi_display_flag = flag;
}

static void set_rubi_left_pos( int xmax, int x, int y )
{
    rubi_left_x = x;
    rubi_left_y = y;
    rubi_orikaeshi_xmax = xmax;
}

static void set_rubi_orikaeshi( int xmax )
{
    rubi_orikaeshi_xmax = xmax;
}

static int get_rubi_char_index( int code )
{
    if ( IS_HANKAKU( code ) )
    {
        if ( code >= CODE( '0' ) && code <= CODE( '9' ) )
        {
            return code - 0x7FDF;
        }

        if ( code >= CODE( 'A' ) && code <= CODE( 'Z' ) )
        {
            return code - 0x7FE6;
        }

        if ( code >= CODE( '-' ) && code <= CODE( '.' ) )
        {
            return code - 0x7FB8;
        }

        if ( code == CODE( '\x7f' ) ) // DEL
        {
            return 0x76;
        }

        if ( code == CODE( '-' ) )
        {
            return 0x75;
        }

        if ( code == CODE( ' ' ) )
        {
            return 0;
        }
    }
    else
    {
        if ( code >= 0x8201 && code <= 0x824D ) // Katakana character ( 'ァ' ... 'ロ' )
        {
            return code - 0x8200;
        }

        if ( code == 0x824F ) // 'ワ'
        {
            return 0x4E;
        }

        if ( code == 0x8252 ) // 'ヲ'
        {
            return 0x4F;
        }

        if ( code == 0x8253 ) // 'ン'
        {
            return 0x50;
        }

        if ( code == 0x9006 ) // 'ー'
        {
            return 0x75;
        }

        if ( code == 0x9001 ) // '　'
        {
            return 0;
        }
    }

    return -1;
}

static int get_rubi_width( int *count, const char *string )
{
    RubiRes    *res;
    const char *m;
    int         n, w;

    res = rubitop;

    w = 0;
    n = 0;
    m = string;

    for ( ;; )
    {
        int code, rubi;

        GETNEXTCHAR( code, m );
        code = GETCODE( code );

        if ( code == CODE( '}' ) )
        {
            break;
        }

        rubi = get_rubi_char_index( code );
        if ( rubi < 0 )
        {
            printf("Wrong rubi code %x\n", code);
            rubi = 0;
        }

        if ( rubi == 0 )
        {
            w += 4;
        }
        else
        {
            w += res[rubi - 1].field_0;
        }

        n++;
    }

    *count = n;
    return w;
}

static int put_rubi(char *buffer, int x, int y, int width, int arg4)
{
    int          oddIter, var_a1, j, var_t3, i, var_v0_2, rubiField0, var_t0;
    unsigned int var_v0;
    RubiRes     *rubiRes;
    char        *buffer_iter1, *rubiRes_iter, *rubiResPtr, *buffer_iter2;

    i = 0;
    rubiRes = &rubitop[arg4];
    rubiResPtr = &rubiRes->field_0;
    rubiField0 = *rubiResPtr;

    y++;
    buffer_iter1 = buffer + x / 2 + y * width;
    buffer_iter2 = buffer_iter1;
    rubiResPtr = rubiRes->field_1;

    for (; i < 6; buffer_iter1 += width, buffer_iter2 = buffer_iter1, i++)
    {
        rubiRes_iter = &rubiResPtr[i / 2 * 3];
        oddIter = i & 1;
        var_t3 = (1 - x % 2) * 4;

        if (oddIter)
        {
            rubiRes_iter++;
            var_t0 = *rubiRes_iter;
            rubiRes_iter++;
        }
        else
        {
            var_t0 = *rubiRes_iter;
            rubiRes_iter++;
        }

        if (oddIter)
        {
            var_t0 *= 16;
            var_a1 = 2;
        }
        else
        {
            var_a1 = 4;
        }

        for (j = 0; j < rubiField0; j++)
        {
            var_v0 = var_t0 & 0xFF;
            do
            {
                var_a1 -= 1;
            } while (0);

            var_v0_2 = var_v0 >> 6;
            if (var_a1 == 0)
            {
                var_t0 = *rubiRes_iter;
                rubiRes_iter++;
                var_a1 = 4;
            }
            else
            {
                var_t0 *= 4;
            }

            *buffer_iter2 |= var_v0_2 << (4 - var_t3);
            if (var_t3 == 0)
            {
                buffer_iter2++;
                var_t3 = 4;
            }
            else
            {
                var_t3 = 0;
            }
        }
    }
    return rubiField0;
}

static void draw_rubi_string(char *buffer, int x, int y, int width, const char *arg4)
{
    int         iterCount;
    int         len;
    int         rubiCode, pos_y_2;
    int         pos_x;
    int         pos_x_2;
    int         x_offset;
    int         pos_y;
    int         rubiIndex;
    const char *str;
    str = arg4;
    if (buffer == 0)
    {
        return;
    }
    len = get_rubi_width(&iterCount, str);
    pos_y_2 = y;

    if (rubi_left_y < pos_y_2)
    {
        pos_x = rubi_orikaeshi_xmax - rubi_left_x;
        pos_y = rubi_left_y;
        if (x / 2 >= pos_x)
        {
            do
            {
                pos_y = y;
            } while (0);
            pos_x = x;
            rubi_left_x = 0;
        }
    }
    else
    {
        pos_y = pos_y_2;
        pos_x = x - rubi_left_x;
    }

    x_offset = 1;
    iterCount--;
    if (iterCount > 0 && (len - pos_x) < 0)
    {
        x_offset = (pos_x - len) / iterCount;
        if (x_offset >= 5)
        {
            x_offset = 4;
        }
        if (x_offset <= 0)
        {
            x_offset = 1;
        }
    }
    len += x_offset * iterCount;
    pos_x = rubi_left_x + (pos_x - len) / 2;
    if (rubi_orikaeshi_xmax < pos_x + len)
    {
        pos_x = rubi_orikaeshi_xmax - len;
    }
    if (pos_x < 0)
    {
        pos_x = 0;
    }
    pos_x_2 = pos_x;
    while (1)
    {
        if (str[0] < 128)
        {
            do
            {
                rubiCode = str[0] | 0x8000;
                str += 1;
            } while (0);
        }
        else
        {
            rubiCode = (str[0] << 8) | str[1];
            str += 2;
        }
        rubiCode &= ~0x6000;
        if (rubiCode == 0x807D)
        {
            break;
        }
        rubiIndex = get_rubi_char_index(rubiCode);
        if (rubiIndex < 0)
        {
            printf("Wrong rubi code %x\n", rubiCode);
            rubiIndex = 0;
        }
        if (rubiIndex == 0)
        {
            pos_x_2 += 4 + x_offset;
        }
        else
        {
            pos_x_2 += put_rubi(buffer, pos_x_2, pos_y - 6, width, rubiIndex - 1) + x_offset;
        }
    }
}

long font_draw_string(KCB *kcb, long xtop, long ytop, const char *string, long color)
{
    void *font_buffer;
    int   x, y;

    const char *m2;

    int flag1, counter1;
    int buf_width;
    int height, width_info;
    int result;

    const char *m;

    int cr_flag;

    int next_width;
    int next_mdata;

    int   dx;
    int   mdata;
    int   coord;
    short character_mask = 0x9FFF;
    int   d;

    int idx1;
    int next_code;
    int ascii_closing_bracket = CODE('}');

    char *ptr;

    // Return if font.res hasn't been loaded
    if ( fonttop == NULL )
    {
        return 0;
    }

    counter1 = 0;
    put_Tdot_flag = 0;
    buf_width = kcb->width;
    font_buffer = kcb->buffer;
    height = kcb->height;

    if (!(kcb->flag & FONT_NO_KINSOKU))
    {
        buf_width -= 12;
    }

    x = xtop;
    m = string;

    result = 0;
    flag1 = 0;
    font_color = color;
    kcb->max_height = kcb->l_skip + 14;
    kcb->flag &= ~FONT_CLEAN;
    kcb->max_width = 0;
    cr_flag = 0;
    width_info = kcb->row;
    y = ytop;

    while (*m)
    {
        // Fetch byte code and convert ASCII to an unused part of the SJIS map
        // 0x80xx is unused by SJIS
        PEEK_CHAR(mdata, m);

        // 0x8000 - 0x807F represents the standard ASCII range now
        // Character codes are either 8xxx or 9xxx from this point on.
        // This leaves two unused bits (0x2000 and 0x4000) that are used
        // as flags below. The logic below uses character_mask (0x9FFF)
        // in order to get the character code without flags.
        next_mdata = mdata & character_mask;

        // If character is an ASCII control code with no flags set,
        // consume it and move on to the next step.
        if (mdata < CODE(' '))
        {
            GETNEXTCHAR(mdata, m);
        }
        else if (next_mdata == CODE('#'))
        {
            SKIPNEXTCHAR(m); // skip '#'

            GETNEXTCHAR(d, m); // consume "command" char
            d &= character_mask;

            switch (d)
            {
            case CODE('1'):
                next_mdata = CODE('@');
                goto block_136;

            case CODE('N'):
                mdata = CODE('\n');
                break;

            case CODE('R'):
                m += 2;
                // fallthrough
            case CODE('{'):
                r_flag = 1;

                if (rubi_display_flag)
                {
                    rubi_flag = 1;
                    set_rubi_left_pos(buf_width, x, y);

                    PEEK_CHAR(d, m);
                    d &= character_mask;

                    if (d == CODE('!'))
                    {
                        m += 2;
                    }
                }
                else
                {
                    PEEK_CHAR(d, m);
                    d &= character_mask;

                    if (d == CODE('!'))
                    {
                        while (1)
                        {
                            if (d == 0x9002)
                            {
                                break;
                            }

                            GETNEXTCHAR(d, m);
                            d &= character_mask;

                            if (d == CODE(','))
                            {
                                goto block_110;
                            }
                        }
                    }
                }
                break;

            case CODE('-'):
            case 0x9006:
                dx = put_hankaku_4bpp(font_buffer, x, y, width_info, 0);
                goto block_155;

            case CODE('S'):
                mdata = 0x8009;
                break;

            case CODE('W'):
                if (kcb->max_width < x)
                {
                    kcb->max_width = x;
                }
                dx = 0;
                if (flag1)
                {
                    goto OVER;
                }
                goto block_155;

            case CODE('T'):
                m += 2;
                if (kcb->l_skip >= 3)
                {
                    put_Tdot_flag = 1;
                }

                r_flag = 1;
                break;

            case CODE('2'):
                next_mdata = CODE('~'); // This represents the overline character in SJIS
                goto block_136;

            case 0x901D:
                next_mdata = (GM_Configuration & GM_CONFIG_BUTTON_MASK) == GM_CONFIG_BUTTON_TYPE_C ? 0x9024 : 0x901D;
                goto block_136;

            case 0x901E:
            case 0x9024:
                switch (GM_Configuration & GM_CONFIG_BUTTON_MASK)
                {
                case GM_CONFIG_BUTTON_TYPE_A:
                    next_mdata = d;
                    break;
                case GM_CONFIG_BUTTON_TYPE_B:
                    next_mdata = 0x9018;
                    break;
                case GM_CONFIG_BUTTON_TYPE_C:
                    next_mdata = 0x901D;
                    break;
                }
                goto block_136;
            default:
                // go back 4 bytes, but if '#' was one byte then '#X' is at most
                // 3 bytes (if 'X' is 2-byte). Bug?
                m -= 4;
                break;
            }
        }
        else if (r_flag &&
                 (next_mdata == 0x9002 || next_mdata == 0x9004 || next_mdata == ascii_closing_bracket))
        {
            if (rubi_flag == 1 && (next_mdata == 0x9002 || next_mdata == 0x9004))
            {
                draw_rubi_string(font_buffer, x, y, width_info, m + 2);
            }

            rubi_flag = 0;

            do
            {
                GETNEXTCHAR(next_mdata, m);
                next_mdata &= character_mask;
            } while (next_mdata != ascii_closing_bracket);

            PEEK_CHAR(next_mdata, m);
            if (next_mdata == CODE('#'))
            {
                SKIPNEXTCHAR(m);
            }

            put_Tdot_flag = 0;
            r_flag = 0;
            dx = 0;
            goto block_155;
        }
        else if (next_mdata == CODE('|'))
        {
            SKIPNEXTCHAR(m);
            mdata = CODE('\n');
        }

    block_110:
        // is it an ASCII control character?
        if (mdata < CODE(' '))
        {
            switch (mdata)
            {
            case CODE('\n'):
                if (cr_flag == FALSE)
                {
                    /* goto DO_CR; */
                    if (kcb->max_width < x)
                    {
                        kcb->max_width = x;
                    }
                    x = xtop;
                    coord = kcb->l_skip + 12;
                    y += coord;
                    coord = y + 14;
                    counter1 += 1;
                    kcb->max_height = y + 14;
                    if (height <= y + 11)
                    {
                        goto OVER;
                    }

                    if (kcb->flag & FONT_NO_ORIKAESHI)
                    {
                        goto OVER;
                    }
                    if (counter1 >= kcb->c_height)
                    {
                        goto OVER;
                    }
                    break;
                }
                cr_flag = 0;
                break;

            case CODE('\t'):
                coord = kcb->c_skip + 12;
                next_width = coord * kcb->t_skip;
                if (next_width > 0)
                {
                    x = (x / next_width + 1) * next_width;
                }
                break;

            case CODE('\f'):
                GETNEXTCHAR(mdata, m);
                font_color = mdata - CODE('0');
                break;
            }
            continue;
        }

        m2 = m;
        GETNEXTCHAR(mdata, m);
        next_mdata = mdata & character_mask;

    block_136:
        // is it an ASCII character?
        if (next_mdata <= CODE(0xFF))
        {
            dx = put_hankaku_4bpp(font_buffer, x, y, width_info, next_mdata & 0xFF);
            dx += kcb->c_skip;
            if (next_mdata == CODE('!') || next_mdata == CODE('?'))
            {
                PEEK_CHAR(next_mdata, m);
                next_mdata = next_mdata & character_mask;
                if (next_mdata != CODE('!') && next_mdata != CODE('?'))
                {
                    if (next_mdata != CODE('(') && next_mdata != CODE(')') &&
                        (next_mdata < 0x9009 || next_mdata > 0x900E) && next_mdata != 0x9015)
                    {
                        dx += 8;
                    }
                    else
                    {
                        dx += 2;
                    }
                }
            }
        }
        else
        {
            idx1 = get_zen_fonttop(next_mdata);
            if (idx1 > 0)
            {
                ptr = zendata[idx1 >> 12] + ((idx1 & 0xFFF) - 1) * 36;
            }
            else
            {
                ptr = 0;
            }
            put_zenkaku_4bpp(font_buffer, x, y, width_info, ptr);
            coord = kcb->c_skip;
            dx = coord + 0xC;
        }

        flag1 = 1;

    block_155:
        PEEK_CHAR(next_mdata, m);
        next_code = next_mdata & character_mask;

        next_width = get_font_width(next_code);
        if ( next_width > 0
             && ( x + dx + next_width + kcb->c_skip - 1 ) >= buf_width )
        {
            if (!(kcb->flag & FONT_NO_KINSOKU))
            {
                if (mdata & BACK_KINSOKU_MASK)
                {
                    put_zenkaku_4bpp(font_buffer, x, y, width_info, 0);
                    m = m2;
                    dx = 0;
                }
                else if (next_mdata & TOP_KINSOKU_MASK)
                {
                    mdata = next_code;
                    if (r_flag && (mdata == 0x9002 || mdata == 0x9004 || mdata == ascii_closing_bracket))
                    {
                        goto NO_KINSOKU;
                    }
                    else
                    {
                        PEEK_CHAR(d, m + 2);
                        if (mdata == 0x9003 || !(d & TOP_KINSOKU_MASK) || (d & character_mask) == 0x8123)
                        {
                            GETNEXTCHAR(mdata, m);
                            next_mdata = mdata & character_mask;

                            if ( IS_HANKAKU( next_mdata ) )
                            {
                                dx += put_hankaku_4bpp(font_buffer, x + dx, y, width_info, next_mdata & 0xFF);
                            }
                            else
                            {
                                idx1 = get_zen_fonttop(next_mdata);
                                if (idx1 > 0)
                                {
                                    ptr = zendata[idx1 >> 12] + ((idx1 & 0xFFF) - 1) * 36;
                                }
                                else
                                {
                                    ptr = 0;
                                }

                                put_zenkaku_4bpp(font_buffer, x + dx, y, width_info, ptr);
                                dx += 12;
                            }
                        }
                    }
                }
            }

            if (rubi_flag)
            {
                set_rubi_orikaeshi(x + dx);
            }

            result = 1;
            cr_flag = 1;

            if (x + dx > kcb->max_width)
            {
                kcb->max_width = x + dx;
            }

            x = xtop;

            coord = kcb->l_skip + 12;
            y += coord;

            counter1 += 1;
            kcb->max_height = y + 14;

            if (kcb->flag & FONT_NO_ORIKAESHI || y + 12 - 1 >= height || counter1 >= kcb->c_height)
            {
                if (rubi_flag)
                {
                    rubi_flag = 2;
                }

                if (*m)
                {
                    goto OVER;
                }

                return 0;
            }
        }
        else
        {
NO_KINSOKU:
            x += dx;
            cr_flag = 0;
        }

        if ( kcb->max_width < x )
        {
            kcb->max_width = x;
        }
    }

    return result;

OVER:
    if (kcb->max_width < x)
    {
        kcb->max_width = x;
    }

    // return the position where the error happened, with MSB set to signal error.
    return 0x80000000 | (m - string);
}

void font_clear( KCB *kcb )
{
    int *data;
    int i;

    if ( !(kcb->flag & FONT_CLEAN) )
    {
        data = kcb->buffer;

        for ( i = (unsigned int)( kcb->row * kcb->height ) / 4; i > 0; i-- )
        {
            *data++ = 0;
        }

        kcb->flag |= FONT_CLEAN;
    }
}

void font_update( KCB *kcb )
{
    LoadImage( &kcb->rect, kcb->buffer );
}

void font_clut_update( KCB *kcb )
{
    LoadImage( &kcb->crect, kcb->cbuffer );
}

void font_print_string( KCB *kcb, const char *string )
{
    font_clear( kcb );
    font_draw_string( kcb, 0, kcb->l_skip, string, kcb->color );
}
