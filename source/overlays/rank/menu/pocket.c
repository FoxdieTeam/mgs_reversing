#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libpad.h>

#include "mts.h"
#include "game.h"
#include "menu/radio.h"
#include "menu/menuman.h"
#include "overlays/rank/chara/pocket/pocket.h"

/*---------------------------------------------------------------------------*/

typedef struct _Work {
    GV_ACT    actor;
    KCB       kcb;
    int       proc_id;
    int       mode;
    MenuPrim *prim_ptr;
    MenuPrim  prim;
    char      primbuf[ 2 ][ 0x2000 ];
} Work;

/* Memory card check actor (rank_800CCFC4) */
typedef struct _CheckWork {
    GV_ACT actor;
    int    proc_id;
} CheckWork;

#define POCKET_SAVE_TAIL ((int *)( pocket_image + rank_dword_800C3330 - 0x80 ))

extern GV_PAD *GM_CurrentPadData;

extern unsigned char pocket_image[];
extern unsigned char rank_dword_800CB334[];

extern char  rank_dword_800C3260[];
extern char  rank_dword_800C326C[];
extern const char rank_dword_800E06D0[];
extern const char rank_dword_800E06E4[];

extern int    rank_dword_800C3278;
extern int    rank_dword_800C327C;
extern int    rank_dword_800C3280;
extern int    rank_dword_800C3284;
extern int    rank_dword_800C3288;
extern char  *rank_dword_800C328C[];
extern char  *rank_dword_800C32C4[];
extern char  *rank_dword_800C32F4[];
extern char  *rank_dword_800C32FC[];
extern char  *rank_dword_800C3328[];
extern int    rank_dword_800C3330;

extern int    rank_dword_800E0F60;
extern int    rank_dword_800E0F64[ 67 ];

extern int      rank_dword_800E1870;
extern int      rank_dword_800E1874;
extern int      rank_dword_800E1878;
extern int      rank_dword_800E187C;
extern int      rank_dword_800E1880[ 2 ];
extern MEMCARD *rank_dword_800E1888[ 2 ];
extern SELECT_INFO *rank_dword_800E1890;
extern SELECT_INFO *rank_dword_800E1894;
extern SELECT_INFO *rank_dword_800E1898;
extern RadioFileModeStru_800ABB7C *rank_dword_800E189C;
extern int    rank_dword_800E18A0;
extern int    rank_dword_800E18A4;
extern SELECT_INFO *rank_dword_800E18A8;
extern int    rank_dword_800E196C;
extern const char *rank_dword_800C330C[];
extern const char *rank_dword_800C3320[];

void rank_800CD1A8( MenuPrim *prim, RadioFileModeStruElem *elem );
void rank_800CD230( MenuPrim *prim, RadioFileModeStruElem *elem );
void rank_800CD32C( MenuPrim *prim, RadioFileModeStruElem *elem );
void rank_800CDCF4( Work *work, const char *message, SELECT_INFO *info );
void rank_800CDFC8( MenuPrim *prim, SELECT_INFO *info );

/* memory card routines in mcx/ */
int  rank_800DD3C0( int mode, int *cmd, int *result );
void rank_800DF4E8( int port );
void rank_800DF358( int port, int *serial );
void rank_800DEF68( int port, int arg1, int arg2 );
void rank_800DF098( int port );
void rank_800DCC24( void );
void rank_800DCC94( void );

void rank_800CC014( int port );
extern RECT   rank_dword_800C3304;

/*---------------------------------------------------------------------------*/

void rank_800CC19C( char *dst );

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
    p = POCKET_SAVE_TAIL - 96;
    for ( i = 0; i < 128; i++ )
    {
        *p++ = w;
    }

    p = POCKET_SAVE_TAIL - 96;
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

    base = POCKET_SAVE_TAIL;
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
    int  serial;
    int  cmd;
    int  result;
    int  flags;
    int *base;

    rank_800DF358( port, &serial );
    rank_800DD3C0( 0, &cmd, &result );
    printf( "------------\n" );
    printf( "SERIAL:0x%08x=%d(10)\n", serial, serial );
    printf( "------------\n" );

    base = POCKET_SAVE_TAIL;
    *( base - 29 ) = serial;

    if ( rank_dword_800E196C == ( serial & 0xFFFFFF ) )
    {
        int *p;

        printf( "------------CHANGE BIGBOSS\n" );
        p = POCKET_SAVE_TAIL;
        printf( "------------%08x\n", *( p - 27 ) );
        flags = *( p - 27 ) & 0xFF03FFFF;
        *( p - 27 ) = flags;
        base = POCKET_SAVE_TAIL;
        *( base + 2 ) = flags;
    }
}
int rank_800CC104( int port )
{
    int cmd;
    int result;
    int retries;

    retries = 4;
    do
    {
        rank_800DF4E8( port << 4 );
        for ( ;; )
        {
            if ( rank_800DD3C0( 1, &cmd, &result ) != 0 )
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

extern char *MGS_MemoryCardName;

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
    int cmd;
    int result;
    int port;

    port = card->port << 4;
    rank_800CC014( port );
    rank_800DEF68( port, 1, 10 );
    rank_800DD3C0( 0, &cmd, &result );
    if ( result != 0 )
    {
        return 0;
    }

    memcard_write( card->port, rank_dword_800C3260, 0, (char *)pocket_image, rank_dword_800C3330 );

    while ( memcard_status() > 0 )
    {
        rank_dword_800E0F60 = ( rank_dword_800C3330 - memcard_status() ) * 100 / rank_dword_800C3330;
        mts_wait_vbl( 2 );
    }

    if ( memcard_status() != 0 )
    {
        return 0;
    }

    rank_dword_800E0F60 = 100;
    mts_wait_vbl( 2 );
    mts_wait_vbl( 30 );
    rank_800DF098( port );
    rank_800DD3C0( 0, &cmd, &result );
    return !result;
}

const char rank_dword_800E041C[] = "-----------------------------\n";

extern RankPocketOut rank_dword_800E18B0;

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
    printf( (char *)rank_dword_800E041C );
    printf( (char *)rank_dword_800E041C );
    printf( (char *)rank_dword_800E041C );
    memcard_read( card->port, name, rank_dword_800C3330 - 0x100, (char *)&rank_dword_800E0F64[ 3 ], 0x100 );

    while ( memcard_status() > 0 )
    {
        mts_wait_vbl( 2 );
    }

    if ( memcard_status() == 0 )
    {
        return rank_800CC3D4();
    }
    return 0;
}

int rank_800CC70C( int arg0 )
{
    rank_dword_800E1874 = arg0;
    mts_slp_tsk();
    return rank_dword_800E1878;
}

int rank_800CC104( int arg );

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
    rank_800CC70C( 0x0100000A );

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
                    memcard_files( port );
                }
            }
        }

        if ( var_s2 == 0 )
        {
            rank_800CC70C( 0x41000008 );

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
            rank_800CC70C( 0x43000005 );
            if ( s6 == 0 )
            {
                if ( rank_800CC70C( 0x10000001 ) == 0 )
                {
                    err = memcard_check( rank_dword_800C327C ) & 0xFF;
                    if ( err != temp_s0 )
                    {
                        rank_800CC70C( 0x45000003 );
                        goto loop_3;
                    }

                    rank_800CC70C( 0x0100000B );

                    if ( !memcard_format( rank_dword_800C327C ) )
                    {
                        rank_dword_800C327C = -1;
                        rank_800CC70C( 0x45000007 );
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
                        rank_800CC70C( 0x45000003 );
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
        pMem = memcard_files( rank_dword_800C327C );
        pMemcard = pMem;
        rank_dword_800E1888[ rank_dword_800C327C ] = pMem;

        if ( pMem == NULL )
        {
            rank_800CC70C( 0x45000003 );
            goto loop_3;
        }

        s4 = rank_dword_800C3260;
        rank_800CC19C( s4 );

        if ( s6 == 0 )
        {
            fidx = rank_800CC1E0( pMem, s4 );

            if ( fidx >= 0 )
            {
                rank_800CC70C( 0x4300000C );
                rank_800CC70C( 0x4300000D );

                if ( rank_800CC70C( 0x10000000 ) != 0 )
                {
                    goto loop_3;
                }

                if ( memcard_check( rank_dword_800C327C ) != 0 )
                {
                    rank_800CC70C( 0x45000003 );
                    rank_dword_800C327C = -1;
                    goto loop_3;
                }

                if ( memcard_delete( rank_dword_800C327C, pMem->files[ fidx ].name ) == 0 )
                {
                    rank_800CC70C( 0x45000003 );
                    goto block_72;
                }

                pMemcard = memcard_files( rank_dword_800C327C );
                rank_dword_800E1888[ rank_dword_800C327C ] = pMemcard;
            }

            if ( pMemcard->free_blocks < 4 )
            {
                rank_800CC70C( 0x43200004 );
                goto block_72;
            }

            rank_dword_800E0F60 = 0;
            rank_800CC70C( 0x01000009 );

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
                rank_800CC70C( 0x43200004 );
                goto block_72;
            }

            rank_800CC70C( 0x01000009 );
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
    rank_800CC70C( 0x010000FF );
block_71_4500:
    rank_800CC70C( 0x45000003 );
    goto block_72;

block_75:
    rank_800CC70C( 0x010000FF );
    GM_PadResetDisable = 0;
    rank_dword_800E1870 = 0;
    rank_800CC70C( 0xC1000001 );
    return;

exit_cancel:
    rank_800CC70C( 0x80000000 );
    rank_dword_800E1870 = 1;
    return;

block_72:
    GM_PadResetDisable = 0;
    rank_dword_800E1870 = 5;
    rank_800CC70C( 0xC5000002 );
}

void rank_800CCDC4( void )
{
    mts_set_vsync_task();
    mts_wait_vbl( 1 );
    PadStopCom();
    rank_800DCC24();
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
    rank_800DCC94();
    mts_wait_vbl( 1 );
    PadStartCom();
}

int rank_800CCEC4( void )
{
    rank_dword_800E187C = -1;
    mts_wup_tsk( 8 );
    while ( mts_get_task_status( 8 ) )
    {
        mts_wait_vbl( 2 );
    }
    return 1;
}

void rank_800CCDC4( void );

int rank_800CCF10( void )
{
    rank_dword_800E187C = 0;
    mts_set_stack_check( 8, (void *)&rank_dword_800E1870, 0x800 );
    mts_sta_tsk( 8, rank_800CCDC4, (void *)&rank_dword_800E1870 );
    return 1;
}

void rank_800CCF64( CheckWork *work )
{
    GCL_ARGS args;
    long     argv[ 1 ];

    if ( rank_dword_800E1878 >= 0 )
    {
        if ( work->proc_id >= 0 )
        {
            args.argc = 1;
            argv[ 0 ] = rank_dword_800E1878;
            args.argv = argv;
            GCL_ExecProc( work->proc_id, &args );
        }

        GV_DestroyActor( work );
    }
}

void *rank_800CCFC4( void )
{
    CheckWork *work;

    work = GV_NewActor( 5, sizeof( CheckWork ) );
    work->proc_id = GCL_GetOption( 'p' ) ? GCL_GetNextInt() : -1;
    if ( work != NULL )
    {
        GV_SetNamedActor( work, rank_800CCF64, NULL, "pocket.c" );
    }
    while ( mts_get_task_status( 8 ) == 0 )
    {
        mts_wait_vbl( 2 );
    }
    rank_dword_800E187C = 1;
    rank_dword_800E1878 = -1;
    mts_wup_tsk( 8 );
    return work;
}

void rank_800CD074( Work *work )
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

void rank_800CD178( int *arr, int len )
{
    int i;

    for ( i = 0; i < len; i++, arr += 2 )
    {
        arr[ 0 ] += arr[ 1 ];
    }
}

void rank_800CD1A8( MenuPrim *pGlue, RadioFileModeStruElem *pElem )
{
    RadioFileModeUnk1 *pUnk;
    TextConfig         textConfig;

    pUnk = pElem->field_C_unk1;
    if ( pElem->field_0 == 1 )
    {
        rank_800CD178( &pUnk->field_8, 2 );
        pUnk->field_18 = 0x3d482e;
    }
    textConfig.xpos = pUnk->field_8 >> 16;
    textConfig.ypos = pUnk->field_10 >> 16;
    textConfig.flags = 0x12;
    textConfig.color = pUnk->field_18 | 0x66000000;

    _menu_number_draw_string2( pGlue, &textConfig, (char *)pUnk->field_4 );
}

void rank_800CD230( MenuPrim *pGlue, RadioFileModeStruElem *pElem )
{
    LINE_F2           *pPrim;
    RadioFileModeUnk1 *pUnk;

    pUnk = pElem->field_C_unk1;
    if ( pElem->field_0 == 1 )
    {
        rank_800CD178( &pUnk->field_4, 4 );
    }

    if ( pUnk->field_4 != pUnk->field_14 || pUnk->field_C != pUnk->field_1C )
    {
        _NEW_PRIM( pPrim, pGlue );

        LSTORE( pUnk->field_24, &pPrim->r0 );
        pPrim->x0 = pUnk->field_4 >> 16;
        pPrim->y0 = pUnk->field_C >> 16;
        pPrim->x1 = pUnk->field_14 >> 16;
        pPrim->y1 = pUnk->field_1C >> 16;
        setLineF2( pPrim );
        addPrim( pGlue->ot, pPrim );
    }
}

void rank_800CD32C( MenuPrim *pGlue, RadioFileModeStruElem *pElem )
{
    RadioFileModeUnk1 *pUnk;
    int                x, y, w, h;
    TILE              *pTile;

    pUnk = pElem->field_C_unk1;
    if ( pElem->field_0 == 1 )
    {
        rank_800CD178( &pUnk->field_4, 4 );
    }
    x = ( pUnk->field_4 >> 16 );
    y = ( pUnk->field_C >> 16 );
    w = pUnk->field_14 >> 16;
    h = pUnk->field_1C >> 16;
    x -= w / 2;
    y -= h / 2;

    _NEW_PRIM( pTile, pGlue );

    LSTORE( 0x72A452, &pTile->r0 );
    setTile( pTile );
    pTile->x0 = x;
    pTile->y0 = y;
    pTile->w = w;
    pTile->h = h;
    setSemiTrans( pTile, 0 );
    addPrim( pGlue->ot, pTile );

    radio_draw_face_frame( pGlue, x, y, w, h );
    radio_draw_face_frame( pGlue, x, y, w, h );
}

void rank_800CD474( MenuPrim *prim, RadioFileModeStruElem *elem )
{
    RadioFileModeUnk1 *unk;

    unk = elem->field_C_unk1;
    if ( elem->field_0 == 1 )
    {
        rank_800CD178( &unk->field_4, 2 );
    }

    ( (SELECT_INFO *)unk->field_14 )->xofs = unk->field_4 >> 16;
    ( (SELECT_INFO *)unk->field_14 )->yofs = unk->field_C >> 16;
    rank_800CDFC8( prim, (SELECT_INFO *)unk->field_14 );
}

void rank_800CD4E4( void )
{
    int i;

    rank_dword_800E189C = GV_AllocMemory( GV_PACKET_MEMORY0, sizeof( RadioFileModeStru_800ABB7C ) );
    if ( !rank_dword_800E189C )
    {
        printf( (char *)rank_dword_800E06D0 );
    }

    for ( i = 11; i >= 0; i-- )
    {
        rank_dword_800E189C->field_0_array[ i ].field_0 = 0;
    }
}

void rank_800CD540( void )
{
    GV_FreeMemory( GV_PACKET_MEMORY0, rank_dword_800E189C );
}

void rank_800CD568( int idx, int x, int y, int divisor, int idx2 )
{
    RadioFileModeStru_800ABB7C *rfm;
    RadioFileModeUnk2          *unk;
    RadioFileModeStruElem      *elem;

    rfm = rank_dword_800E189C;
    unk = &rfm->field_c0_array[ idx ];
    elem = &rfm->field_0_array[ idx ];

    unk->field_4 = rank_dword_800C330C[ idx2 ];

    elem->field_8_pFn = rank_800CD1A8;
    elem->field_C_unk1 = (RadioFileModeUnk1 *)unk;

    if ( idx2 < 0 )
    {
        elem->field_0 = 0;
        return;
    }

    if ( divisor <= 0 )
    {
        unk->field_8 = x * 65536;
        unk->field_10 = y * 65536;
        elem->field_0 = 2;
    }
    else
    {
        unk->field_C = ( x * 65536 - unk->field_8 ) / divisor;
        unk->field_14 = ( y * 65536 - unk->field_10 ) / divisor;
        elem->field_0 = 1;
    }

    unk->field_18 = 0x748956;
    elem->field_4 = divisor;
}

void rank_800CD688( int idx, int x, int y, int divisor, SELECT_INFO *info )
{
    RadioFileModeStru_800ABB7C *rfm;
    RadioFileModeUnk1          *unk;
    RadioFileModeStruElem      *elem;

    rfm = rank_dword_800E189C;
    elem = &rfm->field_0_array[ idx ];
    unk = &rfm->field_220_unk1;

    elem->field_8_pFn = rank_800CD474;
    elem->field_C_unk1 = unk;

    if ( divisor <= 0 )
    {
        unk->field_4 = x * 65536;
        unk->field_C = y * 65536;
        elem->field_0 = 2;
    }
    else
    {
        unk->field_8 = ( x * 65536 - unk->field_4 ) / divisor;
        unk->field_10 = ( y * 65536 - unk->field_C ) / divisor;
        elem->field_0 = 1;
    }

    unk->field_14 = (int)info;
    elem->field_4 = divisor;
}

void rank_800CD760( int idx, int x0, int y0, int x1, int y1, int divisor )
{
    RadioFileModeStru_800ABB7C *rfm;
    RadioFileModeUnk1          *unk;
    RadioFileModeStruElem      *elem;

    rfm = rank_dword_800E189C;
    elem = &rfm->field_0_array[ idx ];
    unk = &rfm->field_130_array[ idx - 5 ];

    elem->field_8_pFn = rank_800CD230;
    elem->field_C_unk1 = unk;
    if ( divisor <= 0 )
    {
        unk->field_4 = x0 * 65536;
        unk->field_C = y0 * 65536;
        unk->field_14 = x1 * 65536;
        unk->field_1C = y1 * 65536;
        elem->field_0 = 2;
    }
    else
    {
        unk->field_8 = ( x0 * 65536 - unk->field_4 ) / divisor;
        unk->field_10 = ( y0 * 65536 - unk->field_C ) / divisor;
        unk->field_18 = ( x1 * 65536 - unk->field_14 ) / divisor;
        unk->field_20 = ( y1 * 65536 - unk->field_1C ) / divisor;
        elem->field_0 = 1;
    }

    unk->field_24 = 0x3d482e;
    elem->field_4 = divisor;
}

void rank_800CD8D8( int index )
{
    RadioFileModeStruElem *entry;

    entry = &rank_dword_800E189C->field_0_array[ index ];
    entry->field_0 = 0;
}

void rank_800CD8F0( int x0, int y0, int x1, int y1, int divisor )
{
    RadioFileModeStru_800ABB7C *rfm;
    RadioFileModeStruElem      *elem;
    RadioFileModeUnk1          *unk;

    rfm = rank_dword_800E189C;
    elem = &rfm->field_0_array[ 11 ];
    unk = (RadioFileModeUnk1 *)&rfm->field_220_unk1.field_18;

    elem->field_8_pFn = rank_800CD32C;
    elem->field_C_unk1 = unk;

    if ( divisor <= 0 )
    {
        unk->field_4 = x0 * 65536;
        unk->field_C = y0 * 65536;
        unk->field_14 = x1 * 65536;
        unk->field_1C = y1 * 65536;
        elem->field_0 = 2;
    }
    else
    {
        unk->field_8 = ( x0 * 65536 - unk->field_4 ) / divisor;
        unk->field_10 = ( y0 * 65536 - unk->field_C ) / divisor;
        unk->field_18 = ( x1 * 65536 - unk->field_14 ) / divisor;
        unk->field_20 = ( y1 * 65536 - unk->field_1C ) / divisor;
        elem->field_0 = 1;
    }

    elem->field_4 = divisor;
}

void rank_800CDA44( void *prim )
{
    RadioFileModeStruElem *entry;
    int i;

    entry = rank_dword_800E189C->field_0_array;
    for ( i = 0; i < 12; i++, entry++ )
    {
        if ( entry->field_0 == 0 ) continue;

        if ( entry->field_4 < 0 )
        {
            entry->field_4++;
        }
        else
        {
            entry->field_8_pFn( prim, entry );
            if ( entry->field_0 == 1 && --entry->field_4 == 0 ) entry->field_0 = 2;
        }
    }
}

void rank_800CDB1C( SPRT *sprt )
{
    LSTORE( 0x80808080, &sprt->r0 );
    setSprt( sprt );
    setClut( sprt, 960, 510 );
}

void rank_800CDB44( Work *work, char *string )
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

void rank_800CDBB0( Work *work, u_long *ot, SELECT_INFO *info )
{
    KCB *kcb;
    SPRT *sprt;

    kcb = &work->kcb;
    _NEW_PRIM( sprt, work->prim_ptr );
    rank_800CDB1C( sprt );
    setXY0( sprt, 160 - kcb->max_width / 2, 200 );
    setUV0( sprt, 0, 4 );
    setWH( sprt, 252, 14 );
    addPrim( ot, sprt );
}

void rank_800CDC70( SELECT_INFO *info )
{
    if ( info != NULL ) GV_FreeMemory( GV_PACKET_MEMORY0, info );
}

void rank_800CDC98( SELECT_INFO **info, int num )
{
    if ( *info != NULL ) return;
    *info = GV_AllocMemory( GV_PACKET_MEMORY0, sizeof(SELECT_INFO) + num * sizeof(MENU_CURPOS) );
    if ( *info == NULL ) printf( (char *)rank_dword_800E06E4 );
}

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
const char rank_dword_800E0774[] = "PRESS * TO EXIT";
const char rank_dword_800E0784[] = "Res %d\n";
const char rank_dword_800E078C[] = "%d/100";
const char rank_dword_800E0794[] = "END SAVE MODE\n";
const char rank_dword_800E07A4[] = "END STATE %d\n";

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


void rank_800CDEB8( Work *work, char **menu_text, int menu_num, int initial, char *message, SELECT_INFO *info )
{
    MENU_CURPOS *menu;
    int i;

    menu = info->menu;
    for ( i = 0; i < menu_num; i++ )
    {
        strcpy( menu->mes, menu_text[ i ] );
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
                rank_800CD8F0( config.xpos, ypos, info->height, 12, 2 );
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
        rank_dword_800C330C[ 0 ] = rank_dword_800E0720;
        rank_dword_800C330C[ 1 ] = rank_dword_800E072C;
        rank_dword_800C330C[ 3 ] = rank_dword_800E0730;
    }
    else
    {
        captions = rank_dword_800C32C4;
        rank_dword_800C330C[ 0 ] = rank_dword_800E073C;
        rank_dword_800C330C[ 1 ] = rank_dword_800E0744;
        rank_dword_800C330C[ 3 ] = rank_dword_800E0750;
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
        rank_800CD568( 0, 0xA0, 0x64, 0, 0 );
        rank_800CD8F0( 0xA0, 0x67, 0x60, 0xC, 0 );
        GM_SeSet2( 0, 0x3F, 0x20 );
        rank_dword_800C3288 = 0;
        rank_dword_800C327C = -1;
        break;
    case 1:
        rank_800CD568( 3, 0xA0, 0x80, 0, -1 );
        flags = rank_dword_800E1874;
        if ( flags == 0 )
        {
            break;
        }
        if ( flags == 0xC1000001 )
        {
            rank_800CD568( 2, 0xA0, 0x80, 0, 2 );
        }
        if ( flags == 0x1000009 )
        {
            rank_800CD568( 2, 0xA0, 0x80, 0, 1 );
            rank_800CD8F0( 0xA0, 0x83, 0x60, 0xC, 4 );
            rank_dword_800E18A0 = 6;
            rank_dword_800E1874 = 0;
            mts_wup_tsk( 8 );
            rank_800CDB44( work, captions[ 9 ] );
            rank_dword_800E18A4 = 0xF;
            break;
        }
        if ( flags & 0x4000000 )
        {
            rank_800CD568( 2, 0xA0, 0x80, 0, 4 );
            rank_800CD8F0( 0xA0, 0x83, 0x60, 0xC, 4 );
        }
        if ( flags & 0x1000000 )
        {
            rank_800CDB44( work, captions[ (unsigned char)rank_dword_800E1874 ] );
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
                    rank_800CDC70( rank_dword_800E1890 );
                    rank_dword_800E1890 = 0;
                }
                rank_800CDC98( &rank_dword_800E1894, 3 );
                rank_dword_800E18A8 = rank_dword_800E1894;
                rank_800CDCF4( work, rank_dword_800E0758, rank_dword_800E1894 );
                rank_dword_800E18A0 = 3;
                rank_800CD568( 0, 0xA0, 0x18, 4, 0 );
                rank_800CD688( 4, 0xA0, 0x64, divisor, rank_dword_800E1894 );
                rank_800CD760( 5, 0xA0, 0x1A, 0xA0, 0x1A, divisor );
                rank_800CD760( 6, 0xA0, 0x20, 0xA0, 0x60, divisor );
                rank_800CD8D8( 7 );
                rank_800CD8D8( 8 );
                break;
            }
        }
        else if ( flags & 0x10000000 )
        {
            initial = ( flags & 0x100000 ) == 0;
            rank_dword_800E18A0 = 5;
            rank_800CDC98( &rank_dword_800E1898, 2 );
            rank_dword_800E18A8 = rank_dword_800E1898;
            rank_800CDEB8( work, rank_dword_800C3328, 2, initial,
                           rank_dword_800C32FC[ (unsigned char)rank_dword_800E1874 ],
                           rank_dword_800E1898 );
            rank_800CDB44( work, rank_dword_800C32F4[ (unsigned char)rank_dword_800E1874 ] );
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
            rank_800CD568( 3, 0xA0, 0x80, 0, -1 );
            rank_800CD568( 2, 0xA0, 0x80, 0, -1 );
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
        _menu_number_draw_string2( work->prim_ptr, &config, rank_dword_800E0774 );
        if ( rank_800CE148( pad, &card, rank_dword_800E1894 ) != 0 )
        {
            printf( (char *)rank_dword_800E0784, card );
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
            printf( (char *)rank_dword_800E0784, answer );
            rank_dword_800E1898->enable = 0;
            if ( answer == -1 )
            {
                rank_800CD8D8( 8 );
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
            sprintf( progress, (char *)rank_dword_800E078C, rank_dword_800E0F60 );
            rank_dword_800E189C->field_c0_array[ 2 ].field_4 = progress;
        }
        if ( rank_dword_800E1874 == 0x10000FF )
        {
            rank_dword_800E1874 = 0;
            mts_wup_tsk( 8 );
            rank_dword_800E18A0 = 1;
        }
        break;
    case 7:
        printf( (char *)rank_dword_800E0794 );
        rank_800CDC70( rank_dword_800E1890 );
        rank_800CDC70( rank_dword_800E1894 );
        rank_800CDC70( rank_dword_800E1898 );
        rank_800CD540();
        printf( (char *)rank_dword_800E07A4, GM_Result );
        return 1;
    }
    if ( rank_dword_800E18A4 >= 2 )
    {
        rank_dword_800E18A4--;
    }
    else if ( rank_dword_800E18A4 > 0 )
    {
        rank_800CDBB0( work, ot, rank_dword_800E18A8 );
    }
    _NEW_PRIM( tpage, work->prim_ptr );
    setDrawTPage( tpage, 0, 1, getTPage( 0, 1, 960, 256 ) );
    addPrim( ot, tpage );
    rank_800CDA44( work->prim_ptr );
    return 0;
}

int rank_800CE330( Work *work, GV_PAD *pad, int mode );

void rank_800CEBA8( Work *work )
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

void rank_800CEC40( Work *work )
{
    GCL_ARGS arg;
    long data[ 2 ];

    GV_ResetPacketMemory();
    GV_PauseLevel &= ~GV_PAUSE_STOP;
    DG_RestartMainChanlSystem();

    if ( work->proc_id >= 0 )
    {
        arg.argc = 2;
        arg.argv = data;
        data[ 0 ] = rank_dword_800E1870;
        data[ 1 ] = rank_dword_800C326C[ 1 ] - 48;
        GCL_ForceExecProc( work->proc_id, &arg );
    }
}

void *rank_800CECC0( int arg0 )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_MANAGER, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, rank_800CEBA8, rank_800CEC40, "pocket.c" );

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

        rank_800CD074( work );
        rank_800CD4E4();

        work->mode = arg0;

        if ( arg0 == 0 )
        {
            rank_dword_800E187C = 2;
        }
        else
        {
            rank_dword_800E187C = 3;
        }

        rank_dword_800E1878 = -1;

        mts_wup_tsk( 8 /* MTSID_POCKET */ );

        rank_dword_800E18A0 = 0;
    }
    return (void *)work;
}

void *rank_800CEDCC( void )
{
    return rank_800CECC0( 0 );
}

void *rank_800CEDEC( void )
{
    return rank_800CECC0( 1 );
}
