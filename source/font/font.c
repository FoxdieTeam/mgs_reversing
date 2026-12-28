#include "font.h"

#include <stdio.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "mgstype.h"
#include "libgv.h"      // for GV_GetCache, etc.
#include "game.h"       // for GM_Configuration

STATIC unsigned int *hantable = NULL;
STATIC char *handata = NULL;
STATIC int rubi_display_flag = TRUE;
STATIC char *rubitop = NULL;
STATIC int put_Tdot_flag = 0;
STATIC int font_color = 0;
STATIC int r_flag = 0;
STATIC int rubi_flag = 0;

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

int font_init_kcb( KCB *kcb, RECT *rect, int x, int y )
{
    memset( kcb, 0, sizeof( KCB ) );
    kcb->rect_ptr = rect;
    kcb->rect = *rect;
    kcb->crect.w = 16;
    kcb->crect.h = 1;
    kcb->crect.x = x;
    kcb->crect.y = y;
    return font_set_kcb( kcb, -1, -1, 0, 0, 4, 0 );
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

    w = (kcb->rect_ptr->w * 4) / (kcb->c_skip + FONT_SIZE_W);
    h = kcb->rect_ptr->h / (kcb->l_skip + FONT_SIZE_H);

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

int font_get_buffer_size( KCB *kcb )
{
    kcb->width = ( kcb->c_skip + FONT_SIZE_W ) * kcb->c_width - kcb->c_skip;
    kcb->row = ( kcb->width + 7 ) / 8 * 4;
    kcb->height = ( kcb->l_skip + FONT_SIZE_H ) * kcb->c_height + 2;
    kcb->rect.w = kcb->row / 2;
    kcb->rect.h = kcb->height;
    return kcb->row * kcb->height + 32;
}

void font_set_buffer( KCB *kcb, void *buffer )
{
    kcb->cbuffer = buffer;
    kcb->buffer = buffer + 0x20;
}

void *font_get_buffer_ptr( KCB *kcb )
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

static inline void put_Tdot( unsigned char *out, int x, int y, int row, int color )
{
    unsigned char data;

    data = 0x33 | color;
    *( out + x / 2 + y * row ) |= data;
    *( out + x / 2 + ( y + 1 ) * row ) |= data;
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

static int put_hankaku_4bpp( char *out, int x, int y, int row, unsigned char code )
{
    unsigned char *vram, *v;
    unsigned char *p, d;
    unsigned char color;
    unsigned int han;
    int i, j, width, height;
    int cn, cp;

    vram = out + x / 2 + y * row;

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
            put_Tdot( out, x + w, ytop - 1, row, (unsigned char)font_color << 2 | (unsigned char)font_color << 6 );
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

static int get_rubi_width( int *count, const unsigned char *string )
{
    char *top;
    const unsigned char *m;
    int n, w;
    int code, index;

    top = rubitop;
    w = 0;
    n = 0;
    m = string;

    for ( ;; )
    {
        GETNEXTCHAR( code, m );
        code = GETCODE( code );

        if ( code == CODE( '}' ) )
        {
            break;
        }

        index = get_rubi_char_index( code );
        if ( index < 0 )
        {
            printf( "Wrong rubi code %x\n", code );
            index = 0;
        }

        if ( index == 0 )
        {
            w += 4;
        }
        else
        {
            w += top[ ( index - 1 ) * 10 ];
        }

        n++;
    }

    *count = n;
    return w;
}

static int put_rubi( char *out, int x, int y, int row, int index )
{
    unsigned char *top, *vram, *v;
    unsigned char *p, d, data;
    int i, j, width, yy;
    int cn, cp;

    top = &rubitop[ index * 10 ];
    width = *( top++ );

    y++;
    vram = out + ( x / 2 ) + y * row;
    v = vram;

    for ( i = 0; i < RUBI_SIZE_H; i++ )
    {
        cp = ( 1 - x % 2 ) * 4;
        yy = i % 2 != 0;
        p = &top[ i / 2 * 3 ];

        if ( yy )
        {
            p++;
            d = *( p++ );
        }
        else
        {
            d = *( p++ );
        }

        if ( yy )
        {
            d = d << 4;
            cn = 2;
        }
        else
        {
            cn = 4;
        }

        for ( j = 0; j < width; j++ )
        {
            /* FIXME */
            cn -= 1;
            cn += 1;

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
        v = vram;
    }

    return width;
}

static void draw_rubi_string( char *out, int x, int y, int row, const char *string )
{
    int width;
    int count;
    int basewidth, basey;
    int dx, top;
    int code, index;
    const unsigned char *m;

    if ( out == NULL ) return;

    width = get_rubi_width( &count, string );
    if ( y > rubi_left_y )
    {
        if ( rubi_orikaeshi_xmax - rubi_left_x <= x / 2 )
        {
            basey = y;
            basewidth = x;
            rubi_left_x = 0;
        }
        else
        {
            basewidth = rubi_orikaeshi_xmax - rubi_left_x;
            basey = rubi_left_y;
        }
    }
    else
    {
        basewidth = x - rubi_left_x;
        basey = y;
    }

    dx = 1;
    count--;

    if ( count > 0 && width - basewidth < 0 )
    {
        dx = ( basewidth - width ) / count;
        if ( dx > 4 ) dx = 4;
        if ( dx < 1 ) dx = 1;
    }

    width += dx * count;

    top = rubi_left_x + ( basewidth - width ) / 2;
    if (top + width > rubi_orikaeshi_xmax)
    {
        top = rubi_orikaeshi_xmax - width;
    }
    if ( top < 0 ) top = 0;

    x = top;

    for ( m = string; ; )
    {
        GETNEXTCHAR( code, m );
        code = GETCODE( code );

        if ( code == CODE( '}' ) )
        {
            break;
        }

        index = get_rubi_char_index( code );
        if ( index < 0 )
        {
            printf( "Wrong rubi code %x\n", code );
            index = 0;
        }

        if ( index == 0 )
        {
            x += dx + 4;
        }
        else
        {
            x += put_rubi( out, x, basey - 6, row, index - 1 ) + dx;
        }
    }
}

static inline unsigned char *get_zen_top( int zencode )
{
    int top;

    top = get_zen_fonttop( zencode );
    if ( top > 0 )
    {
        return zendata[ top >> 12 ] + ( ( top & 0xFFF ) - 1 ) * FONT_ONE_SIZE;
    }
    else
    {
        return NULL;
    }
}

long font_draw_string( KCB *kcb, long xtop, long ytop, const char *string, long color )
{
    const unsigned char *m;
    int x, y;
    int dx;
    void *vram;
    const unsigned char *prev_char;
    int flag1, yc;
    int width, height, row;
    int result;
    int cr_flag;
    int mdata, code;
    int d;
    int y_step;
    int next_width;
    int next_mdata, next_code;
    int nn_mdata;

    if ( fonttop == NULL )
    {
        return 0;
    }

    yc = 0;
    put_Tdot_flag = 0;
    width = kcb->width;
    vram = kcb->buffer;
    height = kcb->height;

    if ( !(kcb->flag & FONT_NO_KINSOKU) )
    {
        width -= FONT_SIZE_W;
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
    row = kcb->row;
    y = ytop;

    for ( ;; )
    {
        if ( *m == '\0' )
        {
            break;
        }

        PEEK_CHAR( mdata, m );
        code = GETCODE( mdata );

        if ( mdata < CODE( 0x20 ) )
        {
            GETNEXTCHAR( mdata, m );
        }
        else
        {
            if ( code == SP_COMMAND )
            {
                SKIPNEXTCHAR( m );
                GETNEXTCHAR( d, m );
                d = GETCODE( d );

                switch ( d )
                {
                case CODE( '1' ):
                    code = CODE( '@' );
                    goto DRAW;
                case CODE( 'N' ):
                    mdata = CODE( '\n' );
                    break;
                case CODE( 'R' ):
                    m += 2;
                    /* fallthrough */
                case CODE( '{' ):
                    r_flag = 1;
                    if ( rubi_display_flag )
                    {
                        rubi_flag = 1;
                        set_rubi_left_pos( width, x, y );

                        PEEK_CHAR( d, m );
                        d = GETCODE( d );

                        if ( d == CODE( '!' ) )
                        {
                            m += 2;
                        }
                    }
                    else
                    {
                        PEEK_CHAR( d, m );
                        d = GETCODE( d );

                        if ( d == CODE( '!' ) )
                        {
                            while ( d != CODE( ',' ) && d != SP_JTEN )
                            {
                                GETNEXTCHAR( d, m );
                                d = GETCODE( d );
                            }
                        }
                    }
                    break;
                case CODE( '-' ):
                case SP_MACRON:
                    dx = put_hankaku_4bpp( vram, x, y, row, 0 );
                    goto NEXT;
                case CODE( 'S' ):
                    mdata = CODE( '\t' );
                    break;
                case CODE( 'W' ):
                    if ( kcb->max_width < x )
                    {
                        kcb->max_width = x;
                    }

                    dx = 0;

                    if ( flag1 )
                    {
                        goto OVER;
                    }

                    goto NEXT;
                case CODE( 'T' ):
                    m += 2;

                    if ( kcb->l_skip > 2 )
                    {
                        put_Tdot_flag = 1;
                    }

                    r_flag = 1;
                    break;
                case CODE( '2' ):
                    code = CODE( '~' );
                    goto DRAW;
                case SP_SQUARE:
                    code = ( GM_Configuration & GM_CONFIG_BUTTON_MASK ) == GM_CONFIG_BUTTON_TYPE_C ? SP_CIRCLE : SP_SQUARE;
                    goto DRAW;
                case SP_TRIANGLE:
                case SP_CIRCLE:
                    switch ( GM_Configuration & GM_CONFIG_BUTTON_MASK )
                    {
                    case GM_CONFIG_BUTTON_TYPE_A:
                        code = d;
                        break;
                    case GM_CONFIG_BUTTON_TYPE_B:
                        code = SP_CROSS;
                        break;
                    case GM_CONFIG_BUTTON_TYPE_C:
                        code = SP_SQUARE;
                        break;
                    }
                    goto DRAW;
                default:
                    m -= 4;
                    break;
                }
            }
            else if ( r_flag && IS_BLOCK_END_CODE( code ) )
            {
                if ( rubi_flag == 1 && ( code == SP_JTEN || code == SP_JTOUTEN ) )
                {
                    draw_rubi_string(vram, x, y, row, m + 2);
                }

                rubi_flag = 0;

                do
                {
                    GETNEXTCHAR( code, m );
                    code = GETCODE( code );
                } while ( code != CODE( '}' ) );

                PEEK_CHAR( code, m );
                if ( code == SP_COMMAND )
                {
                    SKIPNEXTCHAR( m );
                }

                put_Tdot_flag = 0;
                r_flag = 0;
                dx = 0;
                goto NEXT;
            }
            else if ( code == CODE( '|' ) )
            {
                SKIPNEXTCHAR( m );
                mdata = CODE( '\n' );
            }
        }

        if ( mdata < CODE( 0x20 ) )
        {
            switch ( mdata )
            {
            case CODE( '\n' ):
                if ( !cr_flag )
                {
                    if ( kcb->max_width < x )
                    {
                        kcb->max_width = x;
                    }

                    x = xtop;
                    y_step = kcb->l_skip + FONT_SIZE_H;
                    y += y_step;
                    kcb->max_height = y + FONT_SIZE_H + 2;
                    yc++;

                    if ( y + FONT_SIZE_H - 1 >= height
                         || (kcb->flag & FONT_NO_ORIKAESHI)
                         || yc >= kcb->c_height )
                    {
                        goto OVER;
                    }

                    break;
                }
                cr_flag = 0;
                break;
            case CODE( '\t' ):
                next_width = ( kcb->c_skip + FONT_SIZE_W ) * kcb->t_skip;
                if ( next_width > 0 )
                {
                    x = ( x / next_width + 1 ) * next_width;
                }
                break;
            case CODE( '\f' ):
                GETNEXTCHAR( mdata, m );
                font_color = mdata - CODE( '0' );
                break;
            }
            continue;
        }

        prev_char = m;
        GETNEXTCHAR( mdata, m );
        code = GETCODE( mdata );

DRAW:
        if ( IS_HANKAKU( code ) )
        {
            dx = put_hankaku_4bpp( vram, x, y, row, code );
            dx += kcb->c_skip;

            if ( code == CODE( '!' ) || code == CODE( '?' ) )
            {
                PEEK_CHAR( code, m );
                code = GETCODE( code );

                if ( code != CODE( '!' ) && code != CODE( '?' ) )
                {
                    if ( code != CODE( '(' ) && code != CODE( ')' ) && !IS_BRACKET_CODE( code ) )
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
            put_zenkaku_4bpp( vram, x, y, row, get_zen_top( code ) );
            dx = kcb->c_skip + FONT_SIZE_W;
        }

        flag1 = 1;

NEXT:
        PEEK_CHAR( next_mdata, m );
        next_code = GETCODE( next_mdata );
        next_width = get_font_width( next_code );

        if ( next_width > 0
             && ( x + dx + next_width + kcb->c_skip - 1 ) >= width )
        {
            if ( !(kcb->flag & FONT_NO_KINSOKU) )
            {
                if ( mdata & BACK_KINSOKU_MASK )
                {
                    put_zenkaku_4bpp( vram, x, y, row, 0 );
                    m = prev_char;
                    dx = 0;
                }
                else if ( next_mdata & TOP_KINSOKU_MASK )
                {
                    mdata = next_code;

                    if ( r_flag && IS_BLOCK_END_CODE( next_code ) )
                    {
                        goto NO_KINSOKU;
                    }
                    else
                    {
                        PEEK_CHAR( nn_mdata, m + 2 );
                        if ( mdata == SP_JMARU || !(nn_mdata & TOP_KINSOKU_MASK) || GETCODE( nn_mdata ) == SP_SOUKON )
                        {
                            GETNEXTCHAR( mdata, m );
                            code = GETCODE( mdata );

                            if ( IS_HANKAKU( code ) )
                            {
                                dx += put_hankaku_4bpp( vram, x + dx, y, row, code );
                            }
                            else
                            {
                                put_zenkaku_4bpp( vram, x + dx, y, row, get_zen_top( code ) );
                                dx += FONT_SIZE_W;
                            }
                        }
                    }
                }
            }

            if ( rubi_flag )
            {
                set_rubi_orikaeshi( x + dx );
            }

            result = 1;
            cr_flag = 1;

            if ( x + dx > kcb->max_width )
            {
                kcb->max_width = x + dx;
            }

            x = xtop;
            y_step = kcb->l_skip + FONT_SIZE_H;
            y = y + y_step;
            yc++;
            kcb->max_height = y + FONT_SIZE_H + 2;

            if ( (kcb->flag & FONT_NO_ORIKAESHI)
                 || y + FONT_SIZE_H - 1 >= height
                 || yc >= kcb->c_height )
            {
                if ( rubi_flag != 0 )
                {
                    rubi_flag = 2;
                }

                if ( *m != '\0' )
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
    if ( kcb->max_width < x )
    {
        kcb->max_width = x;
    }

    return 0x80000000 | ( (char *)m - string );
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
