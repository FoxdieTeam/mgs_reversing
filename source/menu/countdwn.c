#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"

#include "menu/radar.h"
#include "menu/radio.h"

/*---------------------------------------------------------------------------*/

static RadioUnknown s19b_dword_800C3258 = {
    {
        {1, 0, 7, 2},
        {0, 1, 2, 7},
        {7, 1, 2, 7},
        {1, 7, 7, 2},
        {0, 9, 2, 6},
        {7, 9, 2, 6},
        {1, 14, 7, 2}
    },
    MAKE_RGB(137, 37, 24),
    MAKE_RGB(24, 8, 0)
};

static RadioUnknown s19b_dword_800C327C = {
    {
        {1, 0, 5, 2},
        {0, 1, 2, 5},
        {5, 1, 2, 5},
        {1, 5, 5, 2},
        {0, 7, 2, 5},
        {5, 7, 2, 5},
        {1, 11, 5, 2}
    },
    MAKE_RGB(137, 37, 24),
    MAKE_RGB(24, 8, 0)
};

static u_char s19b_dword_800C32A0[] = {3, 13, 27, 37, 51, 59};
static u_char s19b_dword_800C32A8[] = {32, 32, 32, 32, 35, 35};
static u_char s19b_dword_800C32B0[] = {24, 36, 24, 43, 48, 37, 48, 44};
static u_char s19b_dword_800C32B8[] = {1, 29, 67, 1, 1, 50, 67, 1};

static int     SECTION(".bss") countdown_time;
static int     SECTION(".bss") countdown_proc;
static DG_TEX *SECTION(".bss") warn1_texture;
static DG_TEX *SECTION(".bss") warn2_texture;

/*---------------------------------------------------------------------------*/

static void draw_image( MenuPrim *prim, int x, int y, int bright, DG_TEX *tex )
{
    POLY_FT4 *pack;

    _NEW_PRIM( pack, prim );
    DG_SetPacketTexture4( pack, tex );
    setRGB0( pack, bright, bright, bright );
    setXYWH( pack, x, y, tex->w, tex->h );
    setPolyFT4( pack );
    setSemiTrans( pack, 1 );
    addPrim( prim->ot, pack );
}

static void exec_countdown_proc( void )
{
    GCL_ARGS args;
    long data[1];

    if ( countdown_proc >= 0 )
    {
        args.argc = 1;
        args.argv = data;
        data[ 0 ] = countdown_time / 30;
        GCL_ForceExecProc( countdown_proc, &args );
        countdown_proc = -1;
    }
}

static void radar_func( MenuWork *work, u_long *ot )
{
    int time, i, base, value, tens, unit, color, bright;
    RadioUnknown *font;
    u_char *rect;

    time = countdown_time * 100 / 30;
    if ( countdown_time > 0 && --countdown_time == 0 )
    {
        exec_countdown_proc();
    }

    for ( i = 0; i < 8; i += 2 )
    {
        TILE *tile;

        NEW_PRIM( tile, work );
        tile->x0 = s19b_dword_800C32B0[ i + 0 ] - 34;
        tile->y0 = s19b_dword_800C32B0[ i + 1 ] - 26;
        tile->w = 1;
        tile->h = 2;

        if ( ( time % 100 ) < 50 )
        {
            color = MAKE_RGB( 24, 8, 0 );
        }
        else
        {
            color = MAKE_RGB( 137, 37, 24 );
        }

        LSTORE( color, &tile->r0 );
        setTile( tile );
        setSemiTrans( tile, 1 );
        addPrim( ot, tile );
    }

    font = &s19b_dword_800C327C;
    base = 100;
    for ( i = 5; i >= 0; i -= 2 )
    {
        value = time % base;
        tens = value / 10;
        unit = value % 10;
        time /= base;
        sub_8003FD50( work->prim, s19b_dword_800C32A0[ i ] - 34, s19b_dword_800C32A8[ i ] - 26, unit, font, 1 );
        sub_8003FD50( work->prim, s19b_dword_800C32A0[ i - 1 ] - 34, s19b_dword_800C32A8[ i - 1 ] - 26, tens, font, 1 );
        font = &s19b_dword_800C3258;
        base = 60;
    }

    rect = s19b_dword_800C32B8;
    for ( i = 2; i > 0; i-- )
    {
        TILE *tile;

        NEW_PRIM( tile, work );
        tile->x0 = rect[ 0 ] - 34;
        tile->y0 = rect[ 1 ] - 26;
        LSTORE( MAKE_RGB( 137, 37, 24 ), &tile->r0 );
        tile->w = rect[ 2 ];
        tile->h = rect[ 3 ];
        setTile( tile );
        setSemiTrans( tile, 1 );
        addPrim( ot, tile );
        rect += 4;
    }

    {
        DR_TPAGE *tpage;

        NEW_PRIM( tpage, work );
        setDrawTPage( tpage, 1, 0, getTPage( 0, 2, 960, 256 ) );
        addPrim( ot, tpage );
    }

    bright = GV_Time % 16;
    if ( bright < 8 )
    {
        bright = 128 - bright * 16;
    }
    else
    {
        bright = 128;
    }

    draw_image( work->prim, -34, -25, bright, warn1_texture );
    draw_image( work->prim, -33, -13, 128, warn2_texture );

    {
        TILE *tile;

        NEW_PRIM( tile, work );
        tile->x0 = -34;
        tile->w = 69;
        tile->y0 = -26;
        tile->h = 52;
        LSTORE( 0xDE, &tile->r0 );
        setTile( tile );
        setSemiTrans( tile, 1 );
        addPrim( ot, tile );
    }

    {
        DR_TPAGE *tpage;

        NEW_PRIM( tpage, work );
        setDrawTPage( tpage, 1, 0, getTPage( 0, 0, 960, 256 ) );
        addPrim( ot, tpage );
    }
}

/*---------------------------------------------------------------------------*/

int GetCountdownTime( void )
{
    return countdown_time;
}

void SetCountdownTime( int time )
{
    countdown_time = time;
}

/*---------------------------------------------------------------------------*/

static void Die( GV_ACT *work )
{
    MENU_SetRadarFunc( NULL );
    exec_countdown_proc();
}

static void Act( GV_ACT *work )
{
    /* do nothing */
}

/*---------------------------------------------------------------------------*/

void *NewCountdown( int time, int proc )
{
    GV_ACT *work;

    countdown_time = time;
    countdown_proc = proc;
    warn1_texture = DG_GetTexture( PCX_CD_WARN );
    warn2_texture = DG_GetTexture( PCX_CD_KEIKOKU );

    work = GV_NewActor( GV_ACTOR_USER, sizeof(GV_ACT) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "countdwn.c" );
        MENU_SetRadarFunc( radar_func );
    }
    return (void *)work;
}

void NewCountdownGcl( void )
{
    int time, proc;

    time = 10000;
    proc = -1;

    if ( GCL_GetOption( 't' ) != NULL )
    {
        time = GCL_GetNextInt() * 30;
    }

    if ( GCL_GetOption( 'p' ) != NULL )
    {
        proc = GCL_GetNextInt();
    }

    NewCountdown( time, proc );
}
