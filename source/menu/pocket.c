#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libpad.h>

#include <libmcx.h>
#undef ERROR

#include "mts.h"
#include "taskid.h"
#include "game.h"
#include "menu/radio.h"
#include "menu/menuman.h"
#include "main/mgs.h"   // for MGS_MemoryCardName

extern GV_PAD *GM_CurrentPadData; /* in gvd.c */

/*---------------------------------------------------------------------------*/

typedef struct _CheckWork {
    GV_ACT actor;
    int    proc_id;
} CheckWork;

typedef struct _Work {
    GV_ACT    actor;
    KCB       kcb;
    int       proc_id;
    int       mode;
    MenuPrim *prim_ptr;
    MenuPrim  prim;
    char      primbuf[2][0x2000];
} Work;

typedef struct _RankPocketOut {
    int           count;
    unsigned char name[ 12 ];
    unsigned char f10;
    unsigned char f11;
    unsigned char f12;
    unsigned char pad;
    int           f14;
    unsigned char pad2[ 8 ];
    struct
    {
        unsigned char name[ 12 ];
        unsigned char f0C;
        unsigned char f0D;
        unsigned char pad[ 6 ];
    } entries[ 7 ];
    unsigned char pad3[ 16 ];
} RankPocketOut;

void rank_800CC19C( char *dst );
void rank_800CDFC8( MenuPrim *prim, SELECT_INFO *info );

/* FIXME: inline */
const char rank_dword_800E0448[];
const char rank_dword_800E0470[];
const char rank_dword_800E049C[];
const char rank_dword_800E04B8[];
const char rank_dword_800E04DC[];
const char rank_dword_800E04F4[];
const char rank_dword_800E0518[];
const char rank_dword_800E0538[];
const char rank_dword_800E0550[];
const char rank_dword_800E0578[];
const char rank_dword_800E0594[];
const char rank_dword_800E05AC[];
const char rank_dword_800E05CC[];
const char rank_dword_800E05EC[];
const char rank_dword_800E05F0[];
const char rank_dword_800E0604[];
const char rank_dword_800E0618[];
const char rank_dword_800E0634[];
const char rank_dword_800E0650[];
const char rank_dword_800E066C[];
const char rank_dword_800E0684[];
const char rank_dword_800E06A0[];
const char rank_dword_800E06AC[];
const char rank_dword_800E06BC[];
const char rank_dword_800E06C4[];
const char rank_dword_800E06F8[];
const char rank_dword_800E0708[];
const char rank_dword_800E076C[];
const char rank_dword_800E0770[];
const char rank_dword_800E06D0[];
const char rank_dword_800E06E4[];

char rank_dword_800C3260[] = "BISLPM-99999        ";

int rank_dword_800C3278 = 0;
int rank_dword_800C327C = -1;
int rank_dword_800C3280 = 0;
int rank_dword_800C3284 = 0;
int rank_dword_800C3288 = 0;

/* FIXME: inline */
char *rank_dword_800C328C[] = {
    (char *)rank_dword_800E05EC,
    (char *)rank_dword_800E05CC,
    (char *)rank_dword_800E05AC,
    (char *)rank_dword_800E0594,
    (char *)rank_dword_800E0578,
    (char *)rank_dword_800E0550,
    (char *)rank_dword_800E0538,
    (char *)rank_dword_800E0518,
    (char *)rank_dword_800E04F4,
    (char *)rank_dword_800E04DC,
    (char *)rank_dword_800E04B8,
    (char *)rank_dword_800E049C,
    (char *)rank_dword_800E0470,
    (char *)rank_dword_800E0448
};

/* FIXME: inline */
char *rank_dword_800C32C4[] = {
    (char *)rank_dword_800E05EC,
    (char *)rank_dword_800E0650,
    (char *)rank_dword_800E0634,
    (char *)rank_dword_800E0594,
    (char *)rank_dword_800E0618,
    (char *)rank_dword_800E0550,
    (char *)rank_dword_800E0604,
    (char *)rank_dword_800E0518,
    (char *)rank_dword_800E04F4,
    (char *)rank_dword_800E05F0,
    (char *)rank_dword_800E04B8,
    (char *)rank_dword_800E049C
};

/* FIXME: inline */
char *rank_dword_800C32F4[] = {
    (char *)rank_dword_800E0684,
    (char *)rank_dword_800E066C
};

/* FIXME: inline */
char *rank_dword_800C32FC[] = {
    (char *)rank_dword_800E06AC,
    (char *)rank_dword_800E06A0
};

RECT rank_dword_800C3304 = {960, 260, 63, 76};

/* FIXME: inline */
char *rank_dword_800C330C[] = {
    NULL,
    NULL,
    (char *)rank_dword_800E06C4,
    NULL,
    (char *)rank_dword_800E06BC
};

/* FIXME: inline */
char *rank_dword_800C3320[] = {
    (char *)rank_dword_800E0708,
    (char *)rank_dword_800E06F8
};

/* FIXME: inline */
char *rank_dword_800C3328[] = {
    (char *)rank_dword_800E0770,
    (char *)rank_dword_800E076C
};

#include "pkt_img.h"

u_char rank_dword_800CB334[] = {
    0x40, 0x5C, 0x03, 0x03, 0x00, 0xDE, 0x1C, 0x02,
    0xA0, 0xA5, 0x3A, 0x00, 0xE0, 0x80, 0x30, 0x06,
    0x80, 0x01, 0xA0, 0x04, 0x80, 0x00, 0xA0, 0x07,
    0x30, 0x00, 0xA0, 0x0E, 0xD0, 0x01, 0x90, 0x0D,
    0xF0, 0x00, 0x90, 0x03, 0xF0, 0x00, 0x90, 0x0F,
    0x70, 0x0F, 0x78, 0x0F, 0x50, 0x70, 0x2E, 0x0F,
    0x70, 0x1F, 0xFA, 0x0E, 0x70, 0x3D, 0xFC, 0x0E,
    0x50, 0x0C, 0x30, 0x0A, 0x40, 0x00, 0x00, 0x02,
    0x60, 0x00, 0x00, 0x06, 0xE0, 0x00, 0x00, 0x07,
    0xA0, 0x00, 0x01, 0x07, 0xA0, 0x80, 0x03, 0x07,
    0xA0, 0x01, 0x83, 0x0F, 0x80, 0x01, 0x80, 0x0D,
    0x80, 0xE3, 0xC7, 0x0D, 0x90, 0x47, 0xE3, 0x19,
    0x10, 0x0F, 0xF0, 0x19, 0x08, 0x17, 0xD8, 0x32,
    0x24, 0x66, 0xCE, 0x35, 0x34, 0xCE, 0xB7, 0x73,
    0x32, 0xF6, 0xAF, 0xF3, 0x32, 0x2F, 0xA9, 0xF7,
    0x12, 0x1F, 0x29, 0xF7, 0xD4, 0x17, 0x88, 0xF6,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x00, 0x00, 0x00, 0x00, 0x8C, 0xBD, 0xE7, 0x0C,
    0xDC, 0x0D, 0xB3, 0x0D, 0xFC, 0x3D, 0xF3, 0x0D,
    0xAC, 0x0D, 0xB3, 0x0D, 0x8C, 0x3D, 0xB3, 0x3D,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xE0, 0x3D, 0xE7, 0x01, 0x30, 0x8C, 0x6D, 0x03,
    0xB0, 0xBD, 0xEF, 0x01, 0xB0, 0x8D, 0x6D, 0x03,
    0xE0, 0xBD, 0x6D, 0x03, 0x00, 0x00, 0x00, 0x00,
    0xFF, 0xFF, 0xFF, 0xFF, 0xCF, 0x7B, 0xDF, 0xF9,
    0xF7, 0x75, 0xDF, 0xF5, 0xC7, 0x75, 0xDF, 0xF5,
    0xDF, 0x75, 0xDF, 0xF5, 0xE7, 0x7B, 0xDC, 0xF9,
    0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00,
    0x54, 0x77, 0x36, 0x12, 0x74, 0x12, 0x51, 0x15,
    0x74, 0x72, 0x37, 0x17, 0x74, 0x12, 0x35, 0x15,
    0x54, 0x72, 0x56, 0x75, 0x00, 0x00, 0x00, 0x00,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

int           SECTION(".bss") rank_dword_800E0F60;
int           SECTION(".bss") rank_dword_800E0F64[579];
int           SECTION(".bss") rank_dword_800E1870;
int           SECTION(".bss") rank_dword_800E1874;
int           SECTION(".bss") rank_dword_800E1878;
int           SECTION(".bss") rank_dword_800E187C;
int           SECTION(".bss") rank_dword_800E1880[2];
MEMCARD      *SECTION(".bss") rank_dword_800E1888[2];
SELECT_INFO  *SECTION(".bss") rank_dword_800E1890;
SELECT_INFO  *SECTION(".bss") rank_dword_800E1894;
SELECT_INFO  *SECTION(".bss") rank_dword_800E1898;
MENU_OBJBUF  *SECTION(".bss") pocket_objbuf;
int           SECTION(".bss") rank_dword_800E18A0;
int           SECTION(".bss") rank_dword_800E18A4;
SELECT_INFO  *SECTION(".bss") rank_dword_800E18A8;
int           SECTION(".bss") rank_dword_800E18AC;
RankPocketOut SECTION(".bss") rank_dword_800E18B0;
int           SECTION(".bss") rank_dword_800E196C;

/*---------------------------------------------------------------------------*/

void rank_800CBD14( unsigned char arg0, unsigned char arg1, unsigned char *name )
{
    int           *p;
    int           *base;
    int            i;
    int            j;
    int            w;
    int            lo;
    int            cnt;
    unsigned char  c;

    w = 0;
    p = (int *)( pocket_image + pocket_image_size - 128 ) - 96;
    for ( i = 0; i < 128; i++ )
    {
        *p++ = w;
    }

    p = (int *)( pocket_image + pocket_image_size - 128 ) - 96;
    for ( i = 0; i < 64; i++ )
    {
        w = 0;
        for ( j = 0; j < 4; j++ )
        {
            w <<= 8;
            w |= rank_dword_800CB334[ i * 4 + 3 - j ];
        }
        *p++ = w;
    }

    cnt = 0;
    for ( i = 0; i < 8; i++ )
    {
        c = name[ i ];
        if ( c >= 'A' && c <= 'Z' )
        {
            name[ i ] = c - 0x21;
        }
        else if ( c >= '0' && c <= '9' )
        {
            cnt++;
            name[ i ] = c - '0';
        }
        else if ( c == '!' )
        {
            name[ i ] = 0x3A;
        }
        else if ( c == '?' )
        {
            name[ i ] = 0x3B;
        }
        else if ( c == ':' )
        {
            name[ i ] = 0x0F;
        }
        else if ( c == '[' )
        {
            name[ i ] = 0x3D;
        }
        else if ( c == ']' )
        {
            name[ i ] = 0x3E;
        }
        else
        {
            name[ i ] = 0x1F;
        }
        name[ i ] &= 0x3F;
    }

    if ( cnt == 8 )
    {
        rank_dword_800E196C = 0;
        for ( i = 0; i < 8; i++ )
        {
            rank_dword_800E196C = rank_dword_800E196C * 10 + name[ i ];
        }
        printf( "id::%d\n", rank_dword_800E196C );
    }

    lo = ( arg0 << 6 ) | arg1;
    w = name[ 4 ] | 0x80;
    w <<= 6;
    w |= name[ 3 ];
    w <<= 6;
    w |= name[ 2 ];
    w <<= 6;
    w |= name[ 1 ];
    w <<= 6;
    w |= name[ 0 ];
    lo <<= 6;
    lo |= name[ 7 ];
    lo <<= 6;
    lo |= name[ 6 ];
    lo <<= 6;
    lo |= name[ 5 ];

    base = (int *)( pocket_image + pocket_image_size - 128 );
    *( base - 30 ) = 0x00093A80;
    *( base - 26 ) = 0x00093A80;
    *( base - 25 ) = 0;
    *( base - 28 ) = w;
    *( base - 27 ) = lo;
    p = base;
    *( p + 1 ) = w;
    *( p + 2 ) = lo;
    p -= 4;

    rank_800CC19C( rank_dword_800C3260 );
    for ( i = 0; i < 4; i++ )
    {
        w = 0;
        for ( j = 0; j < 4; j++ )
        {
            w <<= 8;
            w |= ( (unsigned char *)rank_dword_800C3260 )[ i * 4 + 3 - j ];
        }
        *p++ = w;
    }
}

void rank_800CC014( int port )
{
    u_long serial;
    long cmd;
    long result;
    int flags;
    int *base;

    McxGetSerial( port, &serial );
    McxSync( 0, &cmd, &result );

    printf( "------------\n" );
    printf( "SERIAL:0x%08x=%d(10)\n", (u_int)serial, (u_int)serial );
    printf( "------------\n" );

    base = (int *)( pocket_image + pocket_image_size - 128 );
    *( base - 29 ) = serial;

    if ( rank_dword_800E196C == ( serial & 0xFFFFFF ) )
    {
        int *p;

        printf( "------------CHANGE BIGBOSS\n" );
        p = (int *)( pocket_image + pocket_image_size - 128 );
        printf( "------------%08x\n", *( p - 27 ) );
        flags = *( p - 27 ) & 0xFF03FFFF;
        *( p - 27 ) = flags;
        base = (int *)( pocket_image + pocket_image_size - 128 );
        *( base + 2 ) = flags;
    }
}
int rank_800CC104( int port )
{
    long cmd;
    long result;
    int retries;

    retries = 4;
    do
    {
        McxCardType( port << 4 );
        for ( ;; )
        {
            if ( McxSync( 1, &cmd, &result ) != 0 )
            {
                break;
            }
            mts_wait_vbl( 1 );
        }
        if ( result != 2 )
        {
            break;
        }
        retries--;
    } while ( retries > 0 );

    if ( result == 0 || result == 3 )
    {
        return 1;
    }
    return 0;
}

void rank_800CC19C( char *dst )
{
    strcpy( dst, MGS_MemoryCardName );
    dst[ 6 ] = 'P';
    dst[ 12 ] = 'Q';
    dst[ 13 ] = '0';
}

int rank_800CC1E0( MEMCARD *card, char *name )
{
    int i;

    i = 0;
    if ( card->file_count == 0 )
    {
        return -1;
    }

    do
    {
        if ( strncmp( card->files[ i ].name, name, 13 ) == 0 )
        {
            return i;
        }
        i++;
    } while ( i < card->file_count );

    return -1;
}

int rank_800CC260( MEMCARD *card )
{
    long cmd;
    long result;
    int port;

    port = card->port << 4;
    rank_800CC014( port );
    McxShowTrans( port, 1, 10 );
    McxSync( 0, &cmd, &result );
    if ( result != 0 )
    {
        return 0;
    }

    memcard_write( card->port, rank_dword_800C3260, 0, (char *)pocket_image, pocket_image_size );

    while ( memcard_get_status() > 0 )
    {
        rank_dword_800E0F60 = ( pocket_image_size - memcard_get_status() ) * 100 / pocket_image_size;
        mts_wait_vbl( 2 );
    }

    if ( memcard_get_status() != 0 )
    {
        return 0;
    }

    rank_dword_800E0F60 = 100;
    mts_wait_vbl( 2 );
    mts_wait_vbl( 30 );
    McxHideTrans( port );
    McxSync( 0, &cmd, &result );
    return !result;
}

int rank_800CC3D4( void )
{
    unsigned char buf[ 8 ][ 12 ];
    unsigned char sp60[ 8 ];
    unsigned char sp68[ 16 ];
    int          *p;
    int           w, t, c, i, j, n;
    unsigned int  d;

    p = &rank_dword_800E0F64[ 3 ];
    p += 0x21;
    t = 0;
    // BUG: loop bound is 10, but buf/sp60/sp68 and RankPocketOut.entries[7] only have room for 8 records
    for ( i = 0; i < 10; i++ )
    {
        w = p[ 0 ];
        t = (int)( w & 0x80000000 );
        if ( !t )
            break;
        t = w;
        buf[ i ][ 0 ] = t & 0x3F;
        t >>= 6; buf[ i ][ 1 ] = t & 0x3F;
        t >>= 6; buf[ i ][ 2 ] = t & 0x3F;
        t >>= 6; buf[ i ][ 3 ] = t & 0x3F;
        t >>= 6; buf[ i ][ 4 ] = t & 0x3F;
        p++;
        t = *p++;
        p++;
        buf[ i ][ 5 ] = t & 0x3F;
        t >>= 6; buf[ i ][ 6 ] = t & 0x3F;
        t >>= 6; buf[ i ][ 7 ] = t & 0x3F;
        t >>= 6; sp68[ i ] = t & 0x3F;
        t >>= 6; sp60[ i ] = t;
    }
    n = i;
    if ( n <= 0 )
        return 0;
    for ( i = 0; i < n; i++ )
    {
        for ( j = 0; j < 8; j++ )
        {
            c = buf[ i ][ j ];
            if ( (unsigned)( c - 0x20 ) < 0x1A )
                buf[ i ][ j ] = c + 0x21;
            else if ( ( d = c & 0xFF ) < 10 )
                buf[ i ][ j ] = c + 0x30;
            else if ( d == 0x3A )
                buf[ i ][ j ] = 0x21;
            else if ( d == 0x3B )
                buf[ i ][ j ] = 0x3F;
            else if ( d == 0xF )
                buf[ i ][ j ] = 0x3A;
            else if ( d == 0x3D )
                buf[ i ][ j ] = 0x5B;
            else if ( d == 0x3E )
                buf[ i ][ j ] = 0x5D;
            else
                buf[ i ][ j ] = 0x20;
        }
        buf[ i ][ 8 ] = 0;
    }
    for ( i = 0; i < 0xC; i++ )
        rank_dword_800E18B0.name[ i ] = buf[ 0 ][ i ];

    p = &rank_dword_800E18B0.count;
    do {} while ( 0 ); // Force a match

    p = rank_dword_800E0F64;
    rank_dword_800E18B0.count = n;
    rank_dword_800E18B0.f12 = 0;
    rank_dword_800E18B0.f10 = sp60[ 0 ];
    rank_dword_800E18B0.f11 = sp68[ 0 ];
    t = p[ 5 ] & 0x3FFFFF;
    rank_dword_800E18B0.f14 = t;
    for ( i = 1; i < n; i++ )
    {
        for ( j = 0; j < 0xC; j++ )
            rank_dword_800E18B0.entries[ i - 1 ].name[ j ] = buf[ i ][ j ];
        rank_dword_800E18B0.entries[ i - 1 ].f0C = sp60[ i ];
        rank_dword_800E18B0.entries[ i - 1 ].f0D = sp68[ i ];
    }
    return 1;
}

int rank_800CC658( MEMCARD *card, char *name )
{
    printf( "-----------------------------\n" );
    printf( "-----------------------------\n" );
    printf( "-----------------------------\n" );

    memcard_read( card->port, name, pocket_image_size - 256, (char *)&rank_dword_800E0F64[ 3 ], 256 );

    while ( memcard_get_status() > 0 )
    {
        mts_wait_vbl( 2 );
    }

    if ( memcard_get_status() == 0 )
    {
        return rank_800CC3D4();
    }
    return 0;
}

int pocket_cardman_send_result( int arg0 )
{
    rank_dword_800E1874 = arg0;
    mts_slp_tsk();
    return rank_dword_800E1878;
}

void rank_800CC738( void )
{
    int mask;
    int i;

    mask = 0;
    for ( i = 0; i < 2; i++ )
    {
        if ( rank_800CC104( i ) )
        {
            mask |= 1 << i;
        }
    }

    rank_dword_800E1878 = mask;
}

static inline int rank_TestBit( int flags, int n )
{
    return flags & ( 1 << n );
}

void rank_800CC798( int mode )
{
    int       temp_a0;
    int       temp_a0_2;
    int       temp_s0;
    int       err;
    int       temp_v0;
    int       temp_v0_2;
    int       fidx;
    int       temp_v1;
    int       temp_v1_2;
    int       port;
    int       var_s2;
    MEMCARD  *pMem;
    MEMCARD  *pMemcard;
    int       s6;
    char     *s4;

    s6 = mode;

loop_3:
    rank_dword_800C327C = -1;
    pocket_cardman_send_result( 0x0100000A );

    temp_a0 = rank_dword_800C327C;
    var_s2 = 0;

    if ( temp_a0 == -1 )
    {
        rank_dword_800C3278 = 0;

        for ( port = 0; port < 2; port++ )
        {
            temp_v0 = memcard_check( port );
            temp_v1 = temp_v0 & 0xFF;
            rank_dword_800E1880[ port ] = temp_v1;

            if ( ( temp_v0 & 0x1000000 ) && rank_dword_800C3280 == port )
            {
                rank_dword_800C3280 = -1;
            }

            if ( temp_v1 != 3 )
            {
                if ( rank_800CC104( port ) )
                {
                    var_s2 += 1;
                    rank_dword_800C3278 |= 1 << port;
                }
                else
                {
                    memcard_get_files( port );
                }
            }
        }

        if ( var_s2 == 0 )
        {
            pocket_cardman_send_result( 0x41000008 );

            for ( port = 0; port < 2; port++ )
            {
                if ( memcard_check( port ) & 0x1000000 )
                {
                    goto loop_3;
                }
            }

            rank_dword_800C3280 = -1;
            goto block_72;
        }

        rank_dword_800E1878 = -2;
        rank_dword_800E1874 = 0x20000001;
        rank_dword_800C3278 &= ~0x80;

        do
        {
            for ( port = 0; port < 2; port++ )
            {
                temp_a0_2 = memcard_check( port ) & 0xFF;
                if ( temp_a0_2 != rank_dword_800E1880[ port ] )
                {
                    rank_dword_800E1880[ port ] = temp_a0_2;
                    if ( temp_a0_2 == 3 )
                    {
                        rank_dword_800C3278 &= ~( 1 << port );
                        if ( rank_dword_800C3280 == port )
                        {
                            rank_dword_800C3280 = -1;
                        }
                    }
                    else if ( temp_a0_2 != 0x80000000 )
                    {
                        if ( rank_800CC104( port ) )
                        {
                            rank_dword_800C3278 |= ( 1 << port );
                        }
                    }
                    rank_dword_800C3278 |= 0x80;
                }
            }

            temp_v1_2 = rank_dword_800E1878;

            if ( temp_v1_2 >= 0 )
            {
                if ( ( rank_dword_800C3278 == 0 ) || !rank_TestBit( rank_dword_800C3278, temp_v1_2 ) )
                {
                    rank_dword_800C327C = -1;
                    rank_dword_800C3280 = -1;
                    goto loop_3;
                }
                rank_dword_800C327C = temp_v1_2;
                if ( rank_dword_800C3280 != temp_v1_2 )
                {
                    rank_dword_800C3284 = -1;
                }
                rank_dword_800C3280 = temp_v1_2;
            }
            else if ( temp_v1_2 == -1 )
            {
                goto exit_cancel;
            }
        }
        while ( temp_v1_2 == -2 );
    }
    else
    {
        temp_v0_2 = memcard_check( temp_a0 );
        if ( temp_v0_2 & 0x1000000 )
        {
            rank_dword_800C3284 = -1;
        }
        temp_v0_2 &= 0xFF;

        rank_dword_800E1880[ rank_dword_800C327C ] = temp_v0_2;
        if ( temp_v0_2 == 3 )
        {
            rank_dword_800C327C = -1;
            rank_dword_800C3284 = -1;
            goto loop_3;
        }
    }

    temp_s0 = rank_dword_800E1880[ rank_dword_800C327C ];
    if ( temp_s0 != 0x80000000 )
    {
        if ( temp_s0 == 1 )
        {
            pocket_cardman_send_result( 0x43000005 );
            if ( s6 == 0 )
            {
                if ( pocket_cardman_send_result( 0x10000001 ) == 0 )
                {
                    err = memcard_check( rank_dword_800C327C ) & 0xFF;
                    if ( err != temp_s0 )
                    {
                        pocket_cardman_send_result( 0x45000003 );
                        goto loop_3;
                    }

                    pocket_cardman_send_result( 0x0100000B );

                    if ( !memcard_format( rank_dword_800C327C ) )
                    {
                        rank_dword_800C327C = -1;
                        pocket_cardman_send_result( 0x45000007 );
                        goto block_72;
                    }

                    rank_dword_800E1880[ rank_dword_800C327C ] = memcard_check( rank_dword_800C327C ) & 0xFF;

                    if ( rank_dword_800E1880[ rank_dword_800C327C ] == 0 )
                    {
                        rank_dword_800C3288 = err;
                        goto block_51;
                    }
                    else
                    {
                        pocket_cardman_send_result( 0x45000003 );
                        goto block_72;
                    }
                }
                else
                {
                    rank_dword_800C327C = -1;
                    goto loop_3;
                }
            }
            else
            {
                rank_dword_800C327C = -1;
                goto loop_3;
            }
        }

block_51:
        pMem = memcard_get_files( rank_dword_800C327C );
        pMemcard = pMem;
        rank_dword_800E1888[ rank_dword_800C327C ] = pMem;

        if ( pMem == NULL )
        {
            pocket_cardman_send_result( 0x45000003 );
            goto loop_3;
        }

        s4 = rank_dword_800C3260;
        rank_800CC19C( s4 );

        if ( s6 == 0 )
        {
            fidx = rank_800CC1E0( pMem, s4 );

            if ( fidx >= 0 )
            {
                pocket_cardman_send_result( 0x4300000C );
                pocket_cardman_send_result( 0x4300000D );

                if ( pocket_cardman_send_result( 0x10000000 ) != 0 )
                {
                    goto loop_3;
                }

                if ( memcard_check( rank_dword_800C327C ) != 0 )
                {
                    pocket_cardman_send_result( 0x45000003 );
                    rank_dword_800C327C = -1;
                    goto loop_3;
                }

                if ( memcard_delete( rank_dword_800C327C, pMem->files[ fidx ].name ) == 0 )
                {
                    pocket_cardman_send_result( 0x45000003 );
                    goto block_72;
                }

                pMemcard = memcard_get_files( rank_dword_800C327C );
                rank_dword_800E1888[ rank_dword_800C327C ] = pMemcard;
            }

            if ( pMemcard->free_blocks < 4 )
            {
                pocket_cardman_send_result( 0x43200004 );
                goto block_72;
            }

            rank_dword_800E0F60 = 0;
            pocket_cardman_send_result( 0x01000009 );

            GM_PadResetDisable = 1;

            if ( rank_800CC260( pMemcard ) == 0 )
            {
                goto block_71;
            }
            goto block_75;
        }
        else
        {
            fidx = rank_800CC1E0( pMem, s4 );

            if ( fidx < 0 )
            {
                pocket_cardman_send_result( 0x43200004 );
                goto block_72;
            }

            pocket_cardman_send_result( 0x01000009 );
            strcpy( s4, pMem->files[ fidx ].name );
            GM_PadResetDisable = 1;

            if ( rank_800CC658( pMem, s4 ) != 0 )
            {
                goto block_75;
            }
        }
    }
    else
    {
        goto block_71_4500;
    }

block_71:
    pocket_cardman_send_result( 0x010000FF );
block_71_4500:
    pocket_cardman_send_result( 0x45000003 );
    goto block_72;

block_75:
    pocket_cardman_send_result( 0x010000FF );
    GM_PadResetDisable = 0;
    rank_dword_800E1870 = 0;
    pocket_cardman_send_result( 0xC1000001 );
    return;

exit_cancel:
    pocket_cardman_send_result( 0x80000000 );
    rank_dword_800E1870 = 1;
    return;

block_72:
    GM_PadResetDisable = 0;
    rank_dword_800E1870 = 5;
    pocket_cardman_send_result( 0xC5000002 );
}

void rank_800CCDC4( void )
{
    mts_set_vsync_task();
    mts_wait_vbl( 1 );
    PadStopCom();
    McxStartCom();
    mts_wait_vbl( 1 );
    PadStartCom();

    while ( rank_dword_800E187C != -1 )
    {
        mts_slp_tsk();
        switch ( rank_dword_800E187C )
        {
        case 1:
            rank_800CC738();
            break;
        case 2:
            rank_800CC798( 0 );
            break;
        case 3:
            rank_800CC798( 1 );
            break;
        }
    }

    mts_wait_vbl( 1 );
    PadStopCom();
    McxStopCom();
    mts_wait_vbl( 1 );
    PadStartCom();
}

int NewPocketTaskSync( void )
{
    rank_dword_800E187C = -1;
    mts_wup_tsk( 8 );
    while ( mts_get_task_status( 8 ) )
    {
        mts_wait_vbl( 2 );
    }
    return 1;
}

int NewPocketTask( void )
{
    rank_dword_800E187C = 0;
    mts_set_stack_check( 8, (void *)&rank_dword_800E1870, 2048 );
    mts_sta_tsk( 8, rank_800CCDC4, (void *)&rank_dword_800E1870 );
    return 1;
}

/*---------------------------------------------------------------------------*/

static void CheckAct( CheckWork *work )
{
    GCL_ARGS args;
    long data[ 1 ];

    if ( rank_dword_800E1878 >= 0 )
    {
        if ( work->proc_id >= 0 )
        {
            data[ 0 ] = rank_dword_800E1878;

            args.argc = 1;
            args.argv = data;
            GCL_ExecProc( work->proc_id, &args );
        }

        GV_DestroyActor( work );
    }
}

void *NewPocketCheck( void )
{
    CheckWork *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof( CheckWork ) );

    if ( GCL_GetOption( 'p' ) != NULL )
    {
        work->proc_id = GCL_GetNextInt();
    }
    else
    {
        work->proc_id = -1;
    }

    if ( work != NULL )
    {
        GV_SetNamedActor( work, CheckAct, NULL, "pocket.c" );
    }

    while ( mts_get_task_status( MTSID_POCKET ) == 0 )
    {
        mts_wait_vbl( 2 );
    }

    rank_dword_800E187C = 1;
    rank_dword_800E1878 = -1;

    mts_wup_tsk( MTSID_POCKET );
    return work;
}

/*---------------------------------------------------------------------------*/

static void init_kcb( Work *work )
{
    KCB  *kcb;
    void *buffer;

    kcb = &work->kcb;
    GV_ZeroMemory( kcb, sizeof( KCB ) );
    ClearImage( &rank_dword_800C3304, 0, 0, 0 );
    font_init_kcb( kcb, &rank_dword_800C3304, 960, 510 );
    font_set_kcb( kcb, -1, -1, 0, 6, 2, 0 );
    buffer = GV_AllocMemory( 0, font_get_buffer_size( kcb ) );
    font_set_buffer( kcb, buffer );
    font_set_color( kcb, 0, 0x6739, 0 );
    font_set_color( kcb, 1, 0x3BEF, 0 );
    font_set_color( kcb, 2, 0x3A4B, 0 );
    font_set_color( kcb, 3, 0x1094, 0 );
    font_clut_update( kcb );
}

static void move_coord( int *coord, int num )
{
    int i;

    for ( i = 0; i < num; i++, coord += 2 )
    {
        coord[ 0 ] += coord[ 1 ];
    }
}

void pocket_do_obj_moji( MenuPrim *prim, MENU_OBJENT *obj )
{
    TextConfig config;
    MOJI_OBJ *moji;

    moji = obj->data;

    if ( obj->state == 1 )
    {
        move_coord( &moji->x, 2 );
        moji->color = 0x3d482e;
    }

    config.xpos = moji->x >> 16;
    config.ypos = moji->y >> 16;
    config.flags = 0x12;
    config.color = moji->color | 0x66000000;
    _menu_number_draw_string2( prim, &config, moji->message );
}

void pocket_do_obj_line( MenuPrim *prim, MENU_OBJENT *obj )
{
    LINE_OBJ *line;
    LINE_F2 *pack;

    line = obj->data;

    if ( obj->state == 1 )
    {
        move_coord( &line->x0, 4 );
    }

    if ( line->x0 != line->x1 || line->y0 != line->y1 )
    {
        _NEW_PRIM( pack, prim );
        LSTORE( line->color, &pack->r0 );
        pack->x0 = line->x0 >> 16;
        pack->y0 = line->y0 >> 16;
        pack->x1 = line->x1 >> 16;
        pack->y1 = line->y1 >> 16;
        setLineF2( pack );
        addPrim( prim->ot, pack );
    }
}

void pocket_do_cursor( MenuPrim *prim, MENU_OBJENT *obj )
{
    CURSOR_OBJ *cursor;
    int x, y, w, h;
    TILE *pack;

    cursor = obj->data;

    if ( obj->state == 1 )
    {
        move_coord( &cursor->x, 4 );
    }

    x = cursor->x >> 16;
    y = cursor->y >> 16;
    w = cursor->w >> 16;
    h = cursor->h >> 16;

    x -= w / 2;
    y -= h / 2;

    _NEW_PRIM( pack, prim );
    LSTORE( 0x72A452, &pack->r0 );
    setTile( pack );
    setXY0( pack, x, y );
    setWH( pack, w, h );
    setSemiTrans( pack, 0 );
    addPrim( prim->ot, pack );

    radio_draw_face_frame( prim, x, y, w, h );
    radio_draw_face_frame( prim, x, y, w, h );
}

void pocket_do_obj_menu( MenuPrim *prim, MENU_OBJENT *obj )
{
    MENU_OBJ *menu;

    menu = obj->data;

    if ( obj->state == 1 )
    {
        move_coord( &menu->x, 2 );
    }

    menu->info->xofs = menu->x >> 16;
    menu->info->yofs = menu->y >> 16;
    rank_800CDFC8( prim, menu->info );
}

void pocket_init_objects( void )
{
    int i;

    pocket_objbuf = GV_AllocMemory( GV_PACKET_MEMORY0, sizeof(MENU_OBJBUF) );
    if ( pocket_objbuf == NULL )
    {
        printf( (char *)rank_dword_800E06D0 );
    }

    for ( i = 0; i < 12; i++ )
    {
        pocket_objbuf->obj[ i ].state = 0;
    }
}

void pocket_close_objects( void )
{
    GV_FreeMemory( GV_PACKET_MEMORY0, pocket_objbuf );
}

void pocket_set_moji_obj( int index, int x, int y, int time, int message )
{
    MENU_OBJENT *obj;
    MOJI_OBJ *moji;

    obj = &pocket_objbuf->obj[ index ];
    moji = &pocket_objbuf->moji[ index ];

    moji->message = rank_dword_800C330C[ message ];

    obj->func = pocket_do_obj_moji;
    obj->data = moji;

    if ( message < 0 )
    {
        obj->state = 0;
        return;
    }

    if ( time <= 0 )
    {
        moji->x = x << 16;
        moji->y = y << 16;
        obj->state = 2;
    }
    else
    {
        moji->dx = ( ( x << 16 ) - moji->x ) / time;
        moji->dy = ( ( y << 16 ) - moji->y ) / time;
        obj->state = 1;
    }

    moji->color = 0x748956;
    obj->time = time;
}

void pocket_set_menu_obj( int index, int x, int y, int time, SELECT_INFO *info )
{
    MENU_OBJENT *obj;
    MENU_OBJ *menu;

    obj = &pocket_objbuf->obj[ index ];
    menu = &pocket_objbuf->menu;

    obj->func = pocket_do_obj_menu;
    obj->data = menu;

    if ( time <= 0 )
    {
        menu->x = x << 16;
        menu->y = y << 16;
        obj->state = 2;
    }
    else
    {
        menu->dx = ( ( x << 16 ) - menu->x ) / time;
        menu->dy = ( ( y << 16 ) - menu->y ) / time;
        obj->state = 1;
    }

    menu->info = info;
    obj->time = time;
}

void pocket_set_line_obj( int index, int x0, int y0, int x1, int y1, int time )
{
    MENU_OBJENT *obj;
    LINE_OBJ *line;

    obj = &pocket_objbuf->obj[ index ];
    line = &pocket_objbuf->line[ index - 5 ];

    obj->func = pocket_do_obj_line;
    obj->data = line;

    if ( time <= 0 )
    {
        line->x0 = x0 << 16;
        line->y0 = y0 << 16;
        line->x1 = x1 << 16;
        line->y1 = y1 << 16;
        obj->state = 2;
    }
    else
    {
        line->dx0 = ( ( x0 << 16 ) - line->x0 ) / time;
        line->dy0 = ( ( y0 << 16 ) - line->y0 ) / time;
        line->dx1 = ( ( x1 << 16 ) - line->x1 ) / time;
        line->dy1 = ( ( y1 << 16 ) - line->y1 ) / time;
        obj->state = 1;
    }

    line->color = 0x3d482e;
    obj->time = time;
}

void pocket_set_obj_off( int index )
{
    pocket_objbuf->obj[ index ].state = 0;
}

void pocket_set_cursor( int x, int y, int w, int h, int time )
{
    MENU_OBJENT *obj;
    CURSOR_OBJ *cursor;

    obj = &pocket_objbuf->obj[ 11 ];
    cursor = &pocket_objbuf->cursor;

    obj->func = pocket_do_cursor;
    obj->data = cursor;

    if ( time <= 0 )
    {
        cursor->x = x << 16;
        cursor->y = y << 16;
        cursor->w = w << 16;
        cursor->h = h << 16;
        obj->state = 2;
    }
    else
    {
        cursor->dx = ( ( x << 16 ) - cursor->x ) / time;
        cursor->dy = ( ( y << 16 ) - cursor->y ) / time;
        cursor->dw = ( ( w << 16 ) - cursor->w ) / time;
        cursor->dh = ( ( h << 16 ) - cursor->h ) / time;
        obj->state = 1;
    }

    obj->time = time;
}

void pocket_do_objects( void *prim )
{
    MENU_OBJENT *obj;
    int i;

    obj = pocket_objbuf->obj;

    for ( i = 0; i < 12; i++, obj++ )
    {
        if ( obj->state == 0 ) continue;

        if ( obj->time < 0 )
        {
            obj->time++;
        }
        else
        {
            obj->func( prim, obj );
            if ( obj->state == 1 && --obj->time == 0 ) obj->state = 2;
        }
    }
}

void pocket_set_sprt_default( SPRT *sprt )
{
    LSTORE( 0x80808080, &sprt->r0 );
    setSprt( sprt );
    setClut( sprt, 960, 510 );
}

void pocket_draw_string( Work *work, char *string )
{
    KCB *kcb;
    int height;

    kcb = &work->kcb;

    height = kcb->height;
    kcb->height = 14;
    font_clear( kcb );
    kcb->height = height;

    font_draw_string( kcb, 0, 0, string, 0 );
    font_update( kcb );
}

void pocket_show_message( Work *work, u_long *ot, SELECT_INFO *info )
{
    KCB *kcb;
    SPRT *sprt;

    kcb = &work->kcb;
    _NEW_PRIM( sprt, work->prim_ptr );
    pocket_set_sprt_default( sprt );
    setXY0( sprt, 160 - kcb->max_width / 2, 200 );
    setUV0( sprt, 0, 4 );
    setWH( sprt, 252, 14 );
    addPrim( ot, sprt );
}

void pocket_close_select_info( SELECT_INFO *info )
{
    if ( info != NULL )
    {
        GV_FreeMemory( GV_PACKET_MEMORY0, info );
    }
}

void pocket_alloc_select_info( SELECT_INFO **info, int num )
{
    if ( *info == NULL )
    {
        *info = GV_AllocMemory( GV_PACKET_MEMORY0, sizeof(SELECT_INFO) + num * sizeof(MENU_CURPOS) );
        if ( *info == NULL )
        {
            printf( (char *)rank_dword_800E06E4 );
        }
    }
}

/* FIXME: inline */
const char rank_dword_800E0448[] = {0x91, 0xb, 0x90, '\''};
const char rank_dword_800E044C[] = {0x81, 0xd, 0x81, 0x19};
const char rank_dword_800E0450[] = {0x81, 'K', 0x81, '('};
const char rank_dword_800E0454[] = {'F', 'O', 'X', 'D'};
const char rank_dword_800E0458[] = {'I', 'E', 0x81, '/'};
const char rank_dword_800E045C[] = {0x91, 0x10, 0x91, 0x11};
const char rank_dword_800E0460[] = {0x90, 'd', 0x81, 0x15};
const char rank_dword_800E0464[] = {0x81, 'L', 0x81, '>'};
const char rank_dword_800E0468[] = {0x81, 0x19, 0xd0, 0x3};
const char rank_dword_800E046C[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E0470[] = {0x81, 0x19, 0x81, '\''};
const char rank_dword_800E0474[] = {0x81, '+', 'F', 'O'};
const char rank_dword_800E0478[] = {'X', 'D', 'I', 'E'};
const char rank_dword_800E047C[] = {0x81, 0xc, 0x82, ' '};
const char rank_dword_800E0480[] = {0x82, 0x6, 0x82, 'S'};
const char rank_dword_800E0484[] = {0x82, 'M', 0xd0, 0x6};
const char rank_dword_800E0488[] = {0x82, ')', 0x81, 0x15};
const char rank_dword_800E048C[] = {0x81, 'L', 0x81, '&'};
const char rank_dword_800E0490[] = {0x81, 0x4, 0x81, '>'};
const char rank_dword_800E0494[] = {0x81, 0x19, 0xd0, 0x3};
const char rank_dword_800E0498[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E049C[] = {0x82, '5', 0xc2, 0x9};
const char rank_dword_800E04A0[] = {0xd0, 0x6, 0x82, '>'};
const char rank_dword_800E04A4[] = {0xc2, '#', 0x82, '('};
const char rank_dword_800E04A8[] = {0x81, 0x17, 0x81, '&'};
const char rank_dword_800E04AC[] = {0x81, 0x4, 0x81, '>'};
const char rank_dword_800E04B0[] = {0x81, 0x19, 0xd0, 0x3};
const char rank_dword_800E04B4[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E04B8[] = {'P', 'o', 'c', 'k'};
const char rank_dword_800E04BC[] = {'e', 't', 'S', 't'};
const char rank_dword_800E04C0[] = {'a', 't', 'i', 'o'};
const char rank_dword_800E04C4[] = {'n', 0x81, 'R', 0x82};
const char rank_dword_800E04C8[] = {'!', 0xc2, 0x7, 0xc2};
const char rank_dword_800E04CC[] = {'#', 0x82, 0xf, 0x81};
const char rank_dword_800E04D0[] = {0x17, 0x81, '&', 0x81};
const char rank_dword_800E04D4[] = {0x4, 0x81, '>', 0x81};
const char rank_dword_800E04D8[] = {0x19, 0xd0, 0x3, 0x0};
const char rank_dword_800E04DC[] = {0x82, ' ', 0x82, 0x6};
const char rank_dword_800E04E0[] = {0x82, 'S', 0x82, 'M'};
const char rank_dword_800E04E4[] = {0xd0, 0x6, 0x82, ')'};
const char rank_dword_800E04E8[] = {0x90, 0xcd, 0x81, '\''};
const char rank_dword_800E04EC[] = {0x81, 0x19, 0xd0, 0x3};
const char rank_dword_800E04F0[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E04F4[] = {'P', 'o', 'c', 'k'};
const char rank_dword_800E04F8[] = {'e', 't', 'S', 't'};
const char rank_dword_800E04FC[] = {'a', 't', 'i', 'o'};
const char rank_dword_800E0500[] = {'n', 0x81, 0xc, 0x81};
const char rank_dword_800E0504[] = {0x15, 0x81, 0x15, 0x81};
const char rank_dword_800E0508[] = {'L', 0x81, '&', 0x81};
const char rank_dword_800E050C[] = {0x4, 0x81, '>', 0x81};
const char rank_dword_800E0510[] = {0x1b, 0x81, 'S', 0xd0};
const char rank_dword_800E0514[] = {0x3, 0x0, 0x0, 0x0};
const char rank_dword_800E0518[] = {0x82, '5', 0xc2, 0x9};
const char rank_dword_800E051C[] = {0xd0, 0x6, 0x82, '>'};
const char rank_dword_800E0520[] = {0xc2, '#', 0x82, '('};
const char rank_dword_800E0524[] = {0x81, '+', 0x91, 0x9};
const char rank_dword_800E0528[] = {0x91, '\n', 0x81, 0x17};
const char rank_dword_800E052C[] = {0x81, '>', 0x81, 0x17};
const char rank_dword_800E0530[] = {0x81, 0x1f, 0xd0, 0x3};
const char rank_dword_800E0534[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E0538[] = {0x82, ' ', 0x82, 0x6};
const char rank_dword_800E053C[] = {0x82, 'S', 0x82, 'M'};
const char rank_dword_800E0540[] = {0xd0, 0x6, 0x82, ')'};
const char rank_dword_800E0544[] = {0x81, 0x17, 0x81, '>'};
const char rank_dword_800E0548[] = {0x81, 0x17, 0x81, 0x1f};
const char rank_dword_800E054C[] = {0xd0, 0x3, 0x0, 0x0};
const char rank_dword_800E0550[] = {'P', 'o', 'c', 'k'};
const char rank_dword_800E0554[] = {'e', 't', 'S', 't'};
const char rank_dword_800E0558[] = {'a', 't', 'i', 'o'};
const char rank_dword_800E055C[] = {'n', 0x81, 0xc, 0x91};
const char rank_dword_800E0560[] = {0x10, 0x91, 0x11, 0x90};
const char rank_dword_800E0564[] = {'d', 0x81, 0x15, 0x81};
const char rank_dword_800E0568[] = {'L', 0x81, '&', 0x81};
const char rank_dword_800E056C[] = {0x4, 0x81, '>', 0x81};
const char rank_dword_800E0570[] = {0x1b, 0x81, 'S', 0xd0};
const char rank_dword_800E0574[] = {0x3, 0x0, 0x0, 0x0};
const char rank_dword_800E0578[] = {0x90, 0x92, 0x81, 0xd};
const char rank_dword_800E057C[] = {0x82, '6', 0x82, 'M'};
const char rank_dword_800E0580[] = {0xc2, '#', 0x82, 0xf};
const char rank_dword_800E0584[] = {0x81, 0xc, 0x81, 0x1f};
const char rank_dword_800E0588[] = {0x81, 'J', 0x81, '>'};
const char rank_dword_800E058C[] = {0x81, 0x1b, 0x81, 'S'};
const char rank_dword_800E0590[] = {0xd0, 0x3, 0x0, 0x0};
const char rank_dword_800E0594[] = {0x82, 0x8, 0x82, 'I'};
const char rank_dword_800E0598[] = {0xd0, 0x6, 0x81, 0xc};
const char rank_dword_800E059C[] = {0x90, '~', 0x90, 0xca};
const char rank_dword_800E05A0[] = {0x81, 0x17, 0x81, '>'};
const char rank_dword_800E05A4[] = {0x81, 0x17, 0x81, 0x1f};
const char rank_dword_800E05A8[] = {0xd0, 0x3, 0x0, 0x0};
const char rank_dword_800E05AC[] = {0x82, ' ', 0x82, 0x6};
const char rank_dword_800E05B0[] = {0x82, 'S', 0x82, 'M'};
const char rank_dword_800E05B4[] = {0xd0, 0x6, 0x82, ')'};
const char rank_dword_800E05B8[] = {0x81, '\'', 0x81, 0xd};
const char rank_dword_800E05BC[] = {0x81, '>', 0x81, 0x1b};
const char rank_dword_800E05C0[] = {0x81, 'S', 0x81, '\''};
const char rank_dword_800E05C4[] = {0x81, 0x17, 0x81, 0x1f};
const char rank_dword_800E05C8[] = {0xd0, 0x3, 0x0, 0x0};
const char rank_dword_800E05CC[] = {0x82, ' ', 0x82, 0x6};
const char rank_dword_800E05D0[] = {0x82, 'S', 0x82, 'M'};
const char rank_dword_800E05D4[] = {0xd0, 0x6, 0x82, ')'};
const char rank_dword_800E05D8[] = {0x81, 0xc, 0x91, 0x7};
const char rank_dword_800E05DC[] = {0x91, 0x8, 0x81, 0x17};
const char rank_dword_800E05E0[] = {0x81, '>', 0x81, 0x17};
const char rank_dword_800E05E4[] = {0x81, 0x1f, 0xd0, 0x3};
const char rank_dword_800E05E8[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E05EC[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E05F0[] = {0x82, '!', 0xc2, 0x7};
const char rank_dword_800E05F4[] = {0xc2, '#', 0x82, 0xf};
const char rank_dword_800E05F8[] = {0x90, 0xcd, 0x81, '\''};
const char rank_dword_800E05FC[] = {0x81, 0x19, 0xd0, 0x3};
const char rank_dword_800E0600[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E0604[] = {0x82, '!', 0xc2, 0x7};
const char rank_dword_800E0608[] = {0xc2, '#', 0x82, 0xf};
const char rank_dword_800E060C[] = {0x81, 0x17, 0x81, '>'};
const char rank_dword_800E0610[] = {0x81, 0x17, 0x81, 0x1f};
const char rank_dword_800E0614[] = {0xd0, 0x3, 0x0, 0x0};
const char rank_dword_800E0618[] = {'F', 'O', 'X', 'D'};
const char rank_dword_800E061C[] = {'I', 'E', 0x81, 0xc};
const char rank_dword_800E0620[] = {0x81, '?', 0x81, '$'};
const char rank_dword_800E0624[] = {0x81, 0xb, 0x81, 'J'};
const char rank_dword_800E0628[] = {0x81, '>', 0x81, 0x1b};
const char rank_dword_800E062C[] = {0x81, 'S', 0xd0, 0x3};
const char rank_dword_800E0630[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E0634[] = {0x82, '!', 0xc2, 0x7};
const char rank_dword_800E0638[] = {0xc2, '#', 0x82, 0xf};
const char rank_dword_800E063C[] = {0x81, '\'', 0x81, 0xd};
const char rank_dword_800E0640[] = {0x81, '>', 0x81, 0x1b};
const char rank_dword_800E0644[] = {0x81, 'S', 0x81, '\''};
const char rank_dword_800E0648[] = {0x81, 0x17, 0x81, 0x1f};
const char rank_dword_800E064C[] = {0xd0, 0x3, 0x0, 0x0};
const char rank_dword_800E0650[] = {0x82, '!', 0xc2, 0x7};
const char rank_dword_800E0654[] = {0xc2, '#', 0x82, 0xf};
const char rank_dword_800E0658[] = {0x81, 0xc, 0x91, 0x7};
const char rank_dword_800E065C[] = {0x91, 0x8, 0x81, 0x17};
const char rank_dword_800E0660[] = {0x81, '>', 0x81, 0x17};
const char rank_dword_800E0664[] = {0x81, 0x1f, 0xd0, 0x3};
const char rank_dword_800E0668[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E066C[] = {0x82, '5', 0xc2, 0x9};
const char rank_dword_800E0670[] = {0xd0, 0x6, 0x82, '>'};
const char rank_dword_800E0674[] = {0xc2, '#', 0x82, '('};
const char rank_dword_800E0678[] = {0x81, 0x17, 0x81, '>'};
const char rank_dword_800E067C[] = {0x81, 0x19, 0x81, 0xb};
const char rank_dword_800E0680[] = {0xc0, '?', 0x0, 0x0};
const char rank_dword_800E0684[] = {0x91, 0xb, 0x90, '\''};
const char rank_dword_800E0688[] = {0x81, 0xd, 0x81, 0x17};
const char rank_dword_800E068C[] = {0x81, '&', 0x81, 'H'};
const char rank_dword_800E0690[] = {0x81, 'M', 0x81, 0x17};
const char rank_dword_800E0694[] = {0x81, 0x4, 0x81, '\''};
const char rank_dword_800E0698[] = {0x81, 0x19, 0x81, 0xb};
const char rank_dword_800E069C[] = {0xc0, '?', 0x0, 0x0};
const char rank_dword_800E06A0[] = "FORMAT OK?";
const char rank_dword_800E06AC[] = "OVERWRITE OK?";
const char rank_dword_800E06BC[] = "ERROR";
const char rank_dword_800E06C4[] = "COMPLETE";
const char rank_dword_800E06D0[] = "NO MEMORY FOR OBJ\n";
const char rank_dword_800E06E4[] = "NO MEMORY FOR INFO\n";
const char rank_dword_800E06F8[] = "MEMORY CARD 2";
const char rank_dword_800E0708[] = "MEMORY CARD 1";
const char rank_dword_800E0718[] = "NO CARD";
const char rank_dword_800E0720[] = "DOWNLOAD";
const char rank_dword_800E072C[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E0730[] = "NO SPACE";
const char rank_dword_800E073C[] = "FOXDIE";
const char rank_dword_800E0744[] = "CHECKING";
const char rank_dword_800E0750[] = "NO FILE";
const char rank_dword_800E0758[] = "SELECT MEMORY CARD";
const char rank_dword_800E076C[] = "NO";
const char rank_dword_800E0770[] = "YES";

void rank_800CDCF4( Work *work, const char *message, SELECT_INFO *info )
{
    MENU_CURPOS *menu;
    int          idx, idx_copy;
    int          port;
    int          found;
    int          minusOne;

    menu = info->menu;
    idx = -1;
    for ( port = 0; port < 2; port++ )
    {
        found = rank_dword_800C3278 & ( 1 << port );
        if ( found )
        {
            strcpy( menu->mes, rank_dword_800C3320[ port ] );
            menu->num = port;
            if ( port == rank_dword_800C3280 )
            {
                idx = menu - info->menu;
            }
            menu++;
        }
    }

    idx_copy = idx;
    if ( menu == info->menu )
    {
        memcpy( &info->menu[0].mes, rank_dword_800E0718, 8 );
        menu->num = 2;
        menu = &info->menu[1];
    }

    info->kcb = &work->kcb;
    info->max_num = menu - info->menu;

    if ( idx_copy < 0 )
    {
        idx_copy = 0;
        minusOne = -1;
    }
    else
    {
        minusOne = -1;
    }

    info->xofs = 160;
    info->yofs = 100;
    info->current = idx_copy;
    info->top = 0;
    info->message = message;
    info->field_E = minusOne;
    info->width = 128;
    info->field_18 = minusOne;
    info->open_count = 4;
    info->height = 128;
    info->enable = 1;
    info->move_dir = 0;
}


void rank_800CDEB8( Work *work, char **mes, int menu_num, int initial, char *message, SELECT_INFO *info )
{
    MENU_CURPOS *menu;
    int i;

    menu = info->menu;
    for ( i = 0; i < menu_num; i++ )
    {
        strcpy( menu->mes, mes[ i ] );
        menu->num = i;
        menu++;
    }

    info->kcb = &work->kcb;
    info->max_num = menu - info->menu;
    info->current = initial;
    info->top = 0;
    info->message = message;
    info->field_E = 1;
    info->xofs = 160;
    info->yofs = 128;
    info->width = 64;
    info->height = 32;
    info->move_dir = 0;
    info->enable = 1;
}

void rank_800CDFC8( MenuPrim *prim, SELECT_INFO *info )
{
    int        i;
    int        xpos, ypos;
    TextConfig config;

    config.flags = 0x12;
    if ( info->enable != 0 )
    {
        config.color = 0x66748956;
    }
    else
    {
        config.color = 0x663d482e;
    }
    config.xpos = info->xofs;
    config.ypos = info->yofs;
    _menu_number_draw_string2( prim, &config, info->message );

    if ( info->max_num == 1 )
    {
        xpos = info->xofs;
    }
    else
    {
        xpos = info->xofs - info->width / 2;
    }

    for ( i = 0; i < info->max_num; i++, xpos += info->width )
    {
        config.xpos = xpos;
        ypos = info->yofs;
        config.ypos = ypos + 12;

        if ( i == info->current )
        {
            config.color = 0x66748956;
            if ( info->enable != 0 )
            {
                ypos += 16;
                pocket_set_cursor( config.xpos, ypos, info->height, 12, 2 );
            }
        }
        else
        {
            config.color = 0x663d482e;
        }
        _menu_number_draw_string2( prim, &config, info->menu[ i ].mes );
    }
}

int rank_800CE148( GV_PAD *pad, int *res, SELECT_INFO *info )
{
    u_short status;

    status = pad->status;
    if ( info->max_num > 1 )
    {
        if ( status & PAD_LEFT )
        {
            if ( info->current != 0 )
            {
                GM_SeSet2( 0, 63, SE_MENU_CURSOR );
                info->current = 0;
            }
        }
        else if ( status & PAD_RIGHT )
        {
            if ( info->current == 0 )
            {
                GM_SeSet2( 0, 63, SE_MENU_CURSOR );
                info->current = 1;
            }
        }
    }

    if ( pad->press & PAD_CIRCLE )
    {
        *res = info->menu[ info->current ].num;
        GM_SeSet2( 0, 63, SE_MENU_SELECT );
        return 1;
    }

    if ( pad->press & PAD_CROSS )
    {
        GM_SeSet2( 0, 63, SE_MENU_EXIT );
        *res = info->field_E;
        return 1;
    }

    return 0;
}

void rank_800CE260( MenuPrim *prim, u_long *ot )
{
    POLY_F3 *poly;

    if ( ( GV_Time % 16 ) >= 4 )
    {
        _NEW_PRIM( poly, prim );

        poly->x1 = 288;
        poly->y1 = 210;
        poly->x0 = poly->x1 - 4;
        poly->x2 = poly->x1 + 4;
        poly->y2 = poly->y1 - 4;
        poly->y0 = poly->y2;

        LSTORE( 0x80808080, &poly->r0 );
        setPolyF3( poly );
        addPrim( ot, poly );
    }
}

int rank_800CE330( Work *work, GV_PAD *pad, int mode )
{
    TextConfig    config;
    u_long       *ot;
    char        **captions;
    unsigned int  flags;
    int           card;
    int           answer;
    int           divisor;
    int           initial;
    DR_TPAGE     *tpage;
    char          progress[ 32 ];

    ot = work->prim_ptr->ot;
    if ( mode == 0 )
    {
        captions = rank_dword_800C328C;
        rank_dword_800C330C[ 0 ] = (char *)rank_dword_800E0720;
        rank_dword_800C330C[ 1 ] = (char *)rank_dword_800E072C;
        rank_dword_800C330C[ 3 ] = (char *)rank_dword_800E0730;
    }
    else
    {
        captions = rank_dword_800C32C4;
        rank_dword_800C330C[ 0 ] = (char *)rank_dword_800E073C;
        rank_dword_800C330C[ 1 ] = (char *)rank_dword_800E0744;
        rank_dword_800C330C[ 3 ] = (char *)rank_dword_800E0750;
    }
    switch ( rank_dword_800E18A0 )
    {
    case 0:
        sub_80048124();
        rank_dword_800E18A4 = 0;
        font_set_color( &work->kcb, 1, 0x19F2, 0 );
        font_clut_update( &work->kcb );
        rank_dword_800E18A0 = 1;
        rank_dword_800E18A8 = 0;
        rank_dword_800E1898 = 0;
        rank_dword_800E1894 = 0;
        rank_dword_800E1890 = 0;
        pocket_set_moji_obj( 0, 0xA0, 0x64, 0, 0 );
        pocket_set_cursor( 0xA0, 0x67, 0x60, 0xC, 0 );
        GM_SeSet2( 0, 0x3F, 0x20 );
        rank_dword_800C3288 = 0;
        rank_dword_800C327C = -1;
        break;
    case 1:
        pocket_set_moji_obj( 3, 0xA0, 0x80, 0, -1 );
        flags = rank_dword_800E1874;
        if ( flags == 0 )
        {
            break;
        }
        if ( flags == 0xC1000001 )
        {
            pocket_set_moji_obj( 2, 0xA0, 0x80, 0, 2 );
        }
        if ( flags == 0x1000009 )
        {
            pocket_set_moji_obj( 2, 0xA0, 0x80, 0, 1 );
            pocket_set_cursor( 0xA0, 0x83, 0x60, 0xC, 4 );
            rank_dword_800E18A0 = 6;
            rank_dword_800E1874 = 0;
            mts_wup_tsk( 8 );
            pocket_draw_string( work, captions[ 9 ] );
            rank_dword_800E18A4 = 0xF;
            break;
        }
        if ( flags & 0x4000000 )
        {
            pocket_set_moji_obj( 2, 0xA0, 0x80, 0, 4 );
            pocket_set_cursor( 0xA0, 0x83, 0x60, 0xC, 4 );
        }
        if ( flags & 0x1000000 )
        {
            pocket_draw_string( work, captions[ (unsigned char)rank_dword_800E1874 ] );
            rank_dword_800E18A4 = 0xF;
        }
        if ( flags & 0x40000000 )
        {
            rank_dword_800E18A0 = 2;
            rank_dword_800E18A4 = 1;
        }
        else if ( flags & 0x20000000 )
        {
            rank_dword_800E18A4 = 0;
            switch ( (unsigned char)rank_dword_800E1874 )
            {
            case 1:
                if ( rank_dword_800E1894 != 0 )
                {
                    divisor = 4;
                }
                else
                {
                    divisor = -4;
                }
                if ( rank_dword_800E1890 != 0 )
                {
                    pocket_close_select_info( rank_dword_800E1890 );
                    rank_dword_800E1890 = 0;
                }
                pocket_alloc_select_info( &rank_dword_800E1894, 3 );
                rank_dword_800E18A8 = rank_dword_800E1894;
                rank_800CDCF4( work, rank_dword_800E0758, rank_dword_800E1894 );
                rank_dword_800E18A0 = 3;
                pocket_set_moji_obj( 0, 0xA0, 0x18, 4, 0 );
                pocket_set_menu_obj( 4, 0xA0, 0x64, divisor, rank_dword_800E1894 );
                pocket_set_line_obj( 5, 0xA0, 0x1A, 0xA0, 0x1A, divisor );
                pocket_set_line_obj( 6, 0xA0, 0x20, 0xA0, 0x60, divisor );
                pocket_set_obj_off( 7 );
                pocket_set_obj_off( 8 );
                break;
            }
        }
        else if ( flags & 0x10000000 )
        {
            initial = ( flags & 0x100000 ) == 0;
            rank_dword_800E18A0 = 5;
            pocket_alloc_select_info( &rank_dword_800E1898, 2 );
            rank_dword_800E18A8 = rank_dword_800E1898;
            rank_800CDEB8( work, rank_dword_800C3328, 2, initial,
                           rank_dword_800C32FC[ (unsigned char)rank_dword_800E1874 ],
                           rank_dword_800E1898 );
            pocket_draw_string( work, rank_dword_800C32F4[ (unsigned char)rank_dword_800E1874 ] );
            rank_dword_800E18A4 = 1;
        }
        else if ( (int)flags < 0 )
        {
            rank_dword_800E18A0 = 7;
            rank_dword_800E1874 = 0;
            mts_wup_tsk( 8 );
        }
        else
        {
            rank_dword_800E18A0 = 1;
            rank_dword_800E1874 = 0;
            mts_wup_tsk( 8 );
        }
        break;
    case 2:
        if ( pad->press & 0xF0 )
        {
            rank_dword_800E18A4 = 0;
            if ( rank_dword_800E1874 < 0 )
            {
                rank_dword_800E18A0 = 7;
            }
            else
            {
                rank_dword_800E18A0 = 1;
            }
            rank_dword_800E1874 = 0;
            mts_wup_tsk( 8 );
            pocket_set_moji_obj( 3, 0xA0, 0x80, 0, -1 );
            pocket_set_moji_obj( 2, 0xA0, 0x80, 0, -1 );
        }
        else
        {
            rank_800CE260( work->prim_ptr, ot );
        }
        break;
    case 3:
        if ( rank_dword_800C3278 & 0x80 )
        {
            rank_800CDCF4( work, rank_dword_800E0758, rank_dword_800E1894 );
            rank_dword_800C3278 &= ~0x80;
        }
        config.xpos  = 0xA0;
        config.ypos  = 0xC8;
        config.flags = 0x12;
        config.color = 0x66748956;
        _menu_number_draw_string2( work->prim_ptr, &config, "PRESS * TO EXIT" );
        if ( rank_800CE148( pad, &card, rank_dword_800E1894 ) != 0 )
        {
            printf( "Res %d\n", card );
            rank_dword_800E1874 = 0;
            rank_dword_800E18A0 = 1;
            rank_dword_800E18A4 = 0;
            rank_dword_800E1894->enable = 0;
            rank_dword_800E1878 = card;
        }
        break;
    case 5:
        if ( rank_800CE148( pad, &answer, rank_dword_800E1898 ) != 0 )
        {
            printf( "Res %d\n", answer );
            rank_dword_800E1898->enable = 0;
            if ( answer == -1 )
            {
                pocket_set_obj_off( 8 );
            }
            rank_dword_800E1874 = 0;
            rank_dword_800E1878 = answer;
            mts_wup_tsk( 8 );
            rank_dword_800E18A0 = 1;
            rank_dword_800E18A4 = 0;
        }
        else
        {
            rank_800CDFC8( work->prim_ptr, rank_dword_800E18A8 );
        }
        break;
    case 6:
        if ( mode == 0 )
        {
            sprintf( progress, "%d/100", rank_dword_800E0F60 );
            pocket_objbuf->moji[ 2 ].message = progress;
        }
        if ( rank_dword_800E1874 == 0x10000FF )
        {
            rank_dword_800E1874 = 0;
            mts_wup_tsk( 8 );
            rank_dword_800E18A0 = 1;
        }
        break;
    case 7:
        printf( "END SAVE MODE\n" );
        pocket_close_select_info( rank_dword_800E1890 );
        pocket_close_select_info( rank_dword_800E1894 );
        pocket_close_select_info( rank_dword_800E1898 );
        pocket_close_objects();
        printf( "END STATE %d\n", GM_Result );
        return 1;
    }
    if ( rank_dword_800E18A4 >= 2 )
    {
        rank_dword_800E18A4--;
    }
    else if ( rank_dword_800E18A4 > 0 )
    {
        pocket_show_message( work, ot, rank_dword_800E18A8 );
    }
    _NEW_PRIM( tpage, work->prim_ptr );
    setDrawTPage( tpage, 0, 1, getTPage( 0, 1, 960, 256 ) );
    addPrim( ot, tpage );
    pocket_do_objects( work->prim_ptr );
    return 0;
}

static void Act( Work *work )
{
    u_long *ot;

    work->prim_ptr->next = work->prim_ptr->buf[ GV_Clock ];
    work->prim_ptr->end = work->prim_ptr->next + 0x2000;

    ot = DG_Chanl( 1 )->ot[ GV_Clock ];
    work->prim_ptr->ot = ot;

    if ( rank_800CE330( work, &GM_CurrentPadData[ 2 ], work->mode ) )
    {
        GV_DestroyActor( work );
    }
}

static void Die( Work *work )
{
    GCL_ARGS arg;
    long data[2];

    GV_ResetPacketMemory();
    GV_PauseLevel &= ~GV_PAUSE_STOP;
    DG_RestartMainChanlSystem();

    if ( work->proc_id >= 0 )
    {
        arg.argc = 2;
        arg.argv = data;
        data[ 0 ] = rank_dword_800E1870;
        data[ 1 ] = rank_dword_800C3260[ 13 ] - 48;
        GCL_ForceExecProc( work->proc_id, &arg );
    }
}

static void *NewPocket( int mode )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_MANAGER, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "pocket.c" );

        if ( GCL_GetOption( 'p' ) )
        {
            work->proc_id = GCL_GetNextInt();
        }
        else
        {
            work->proc_id = -1;
        }

        work->prim.buf[ 0 ] = work->primbuf[ 0 ];
        work->prim.buf[ 1 ] = work->primbuf[ 1 ];
        work->prim_ptr = &work->prim;

        GV_PauseLevel |= GV_PAUSE_STOP;

        DG_StopMainChanlSystem();
        DG_BackGroundBlack();
        GV_SetPacketTempMemory();

        init_kcb( work );
        pocket_init_objects();

        work->mode = mode;

        if ( mode == 0 )
        {
            rank_dword_800E187C = 2;
        }
        else
        {
            rank_dword_800E187C = 3;
        }

        rank_dword_800E1878 = -1;

        mts_wup_tsk( MTSID_POCKET );

        rank_dword_800E18A0 = 0;
    }
    return (void *)work;
}

/*---------------------------------------------------------------------------*/

void *NewPocketDownload( void )
{
    return NewPocket( 0 );
}

void *NewPocketFoxdie( void )
{
    return NewPocket( 1 );
}
