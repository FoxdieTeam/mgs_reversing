#ifndef __MGS_FMT_TEX_H__
#define __MGS_FMT_TEX_H__

#include <sys/types.h>

/*----------------------------------------------------------------*/
/* PlayStation TIM format */

#define TIM_ID          0x10
#define TIM_VERSION     0x00
#define TIM_IDVER       ((TIM_ID)|((TIM_VERSION)<<8))

#define TIM_PMODE_4BIT_CLUT     0       /*  16 colors */
#define TIM_PMODE_8BIT_CLUT     1       /* 256 colors */
#define TIM_PMODE_16BIT_DIRECT  2       /* 15-bit color */
#define TIM_PMODE_24BIT_DIRECT  3       /* 24-bit color */
#define TIM_PMODE_MIXED         4

#define TIM_NOCLUT_FLAG         (0 << 3)
#define TIM_CLUT_FLAG           (1 << 3)

#define TIM_PMODE_MASK          (0x7 << 0)
#define TIM_CLUT_MASK           (0x1 << 3)

typedef struct {
    u_long  bnum;       /* CLUT data length */
    u_short dx;         /* frame buffer X coordinate */
    u_short dy;         /* frame buffer Y coordinate */
    u_short w;          /* number of colors (16 or 256) */
    u_short h;          /* number of CLUTs (always one?) */
    u_short data[0];    /* CLUT entries (A1B5G5R5 format) */
} TIM_CLUT;

typedef struct {
    u_long  bnum;       /* pixel data length */
    u_short dx;         /* frame buffer X coordinate */
    u_short dy;         /* frame buffer Y coordinate */
    u_short w;          /* width (in 16-bit units) */
    u_short h;          /* height */
    u_short data[0];    /* frame buffer data
                         *  4-bit mode: 4 pixels per unit
                         *  8-bit mode: 2 pixels per unit
                         * 16-bit mode: 1 pixel per unit (A1B5G5R5)
                         * 24-bit mode: 2 pixels per 3 units (R8G8B8)
                         */
} TIM_PIXEL;

typedef struct {
    u_long      id;
    u_long      flag;
    TIM_CLUT    clut;
    u_short     clut_data[16];
    TIM_PIXEL   pixel;
} TIM_4BIT;

typedef struct {
    u_long      id;
    u_long      flag;
    TIM_CLUT    clut;
    u_short     clut_data[256];
    TIM_PIXEL   pixel;
} TIM_8BIT;

typedef struct {
    u_long      id;
    u_long      flag;
    TIM_PIXEL   pixel;
} TIM_NOCLUT;

/*----------------------------------------------------------------*/

#define PCXINFO_STAMP   (12345)

typedef struct {
    u_short         stamp;      /* always 12345 */
    u_short         flag;
    u_short         px, py;     /* pixel X/Y coordinates */
    u_short         cx, cy;     /* CLUT  X/Y coordinates */
    u_short         n_colors;
} PCXINFO;

#define PCX_STAMP       (10)    /* "ZSoft PCX" */
#define PCX_VERSION     ( 5)    /* 24-bit color */

#define PCX_RLE_CODE    (0x3 << 6)

// NOTE: PCXDATA originally had a zero-length PCXINFO array clobbering
// the PCX header's padding section. Zero-length arrays (especially in
// the middle of structs) are a non-standard GCC extension.
//
//    PCXINFO         info[ 0 ] ;
//    unsigned char   pad[ 54 ] ;
//} PCXDATA ;
//
// There's only ever one PCXINFO, so we changed this to a single member
// and the padding field was shrunk by the sizeof(PCXINFO).

typedef struct {
    unsigned char   manufacturer ;
    unsigned char   version ;
    unsigned char   encoding ;
    unsigned char   bits_per_pixel ;
/***** BEGIN MEMLEAK *****/
    unsigned short  min_x, min_y ;
    unsigned short  max_x, max_y ;
    unsigned short  dpi_x, dpi_y ;
    unsigned char   header_palette[ 48 ] ;
    unsigned char   reserved ;
    unsigned char   n_planes ;
    unsigned short  bytes_per_line ;
    unsigned short  header_palette_class ;
    unsigned short  screen_width, screen_height ;
    PCXINFO         info ;
    unsigned char   pad[ 54 - sizeof( PCXINFO ) ] ;
    unsigned char   data[ 0 ] ; /* image data */
} PCXDATA ;

/*----------------------------------------------------------------*/

typedef struct {
    u_char mode;
    u_char bit;
    u_short color;
    u_short width;
    u_short height;
    u_short flag;
    u_short px, py;
    u_short cx, cy;
    u_short n_data;
} PLL_HEADER;

/***** END MEMLEAK *****/

#endif // __MGS_FMT_TEX_H__
