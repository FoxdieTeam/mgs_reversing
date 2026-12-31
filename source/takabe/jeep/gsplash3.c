#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"

#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

typedef struct _Work {
    GV_ACT   actor;
    int      map;
    DG_PRIM *prim;
    SVECTOR  speeds[24];
    SVECTOR  vertices[96];
    int      time;
} Work;

/*---------------------------------------------------------------------------*/

void MovePacks( SVECTOR *speeds, SVECTOR *vertices, int count )
{
    int rx, ry, rz;
    int x, y;

    while ( --count >= 0 )
    {
        rx = GV_RandS( 256 );
        ry = GV_RandS( 256 );
        rz = GV_RandU( 80 );

        vertices[ 0 ].vz = vertices[ 1 ].vz = vertices[ 2 ].vz = vertices[ 3 ].vz = rz;

        x = GV_RandU( 64 );
        y = GV_RandU( 64 );
        vertices[ 0 ].vx = rx + x;
        vertices[ 0 ].vy = ry + y;

        x = GV_RandU( 64 );
        y = GV_RandU( 64 );
        vertices[ 3 ].vx = rx - x;
        vertices[ 3 ].vy = ry - y;

        x = GV_RandU( 64 );
        y = GV_RandU( 64 );
        vertices[ 1 ].vx = rx + x;
        vertices[ 1 ].vy = ry - y;

        x = GV_RandU( 64 );
        y = GV_RandU( 64 );
        vertices[ 2 ].vx = rx - x;
        vertices[ 2 ].vy = ry + y;

        speeds->vx = rx / 4;
        speeds->vz = GV_RandU( 256 ) + 150;
        speeds->vy = ry / 4;

        vertices += 4;
        speeds++;
    }
}

void UpdatePacks( SVECTOR *speeds, SVECTOR *vertices, int count )
{
    int rnd;
    int x, y, z;

    while ( --count >= 0 )
    {
        speeds->vy -= 8;
        speeds->vx -= speeds->vx / 4;
        speeds->vz -= speeds->vz / 4;

        rnd = GV_RandS( 64 );
        x = speeds->vx;
        y = speeds->vy;
        z = speeds->vz;

        vertices[ 0 ].vx += x;
        vertices[ 0 ].vy += y;
        vertices[ 0 ].vz += z;
        z = vertices[ 0 ].vz;

        vertices[ 1 ].vx += x;
        vertices[ 1 ].vy += y;
        vertices[ 1 ].vz = z + rnd;

        vertices[ 2 ].vx += x;
        vertices[ 2 ].vy += y;
        vertices[ 2 ].vz = z - rnd;

        vertices[ 3 ].vx += x;
        vertices[ 3 ].vy += y;
        vertices[ 3 ].vz = z;

        vertices += 4;
        speeds++;
    }
}

void InitPacks( POLY_FT4 *packs0, POLY_FT4 *packs1, int n_packs, DG_TEX *tex )
{
    while ( --n_packs >= 0 )
    {
        setPolyFT4( packs0 );
        setSemiTrans( packs0, 1 );

        setPolyFT4( packs1 );
        setSemiTrans( packs1, 1 );

        DG_SetPacketTexture4( packs0, tex );
        DG_SetPacketTexture4( packs1, tex );

        packs0++;
        packs1++;
    }
}

void ShadePacks( POLY_FT4 *packs, int n_packs, short bright )
{
    int color;

    bright *= 4;
    color = MAKE_RGB( bright, bright, bright );
    while ( --n_packs >= 0 )
    {
        LSTORE( ( LLOAD( &packs->r0 ) & RGBA_A_MASK ) | color, &packs->r0 );
        packs++;
    }
}

static void Act( Work *work )
{
    short time, bright;
    DG_PRIM *prim;

    GM_CurrentMap = work->map;

    time = --work->time;
    if ( time <= 0 )
    {
        GV_DestroyActor( work );
        return;
    }

    UpdatePacks( work->speeds, work->vertices, 24 );

    prim = work->prim;
    bright = 100 + time * 5;

    if ( bright > 255 )
    {
        ShadePacks( prim->packs[ GV_Clock ], 24, 255 );
    }
    else
    {
        ShadePacks( prim->packs[ GV_Clock ], 24, bright );
    }

    prim->world.t[ 0 ] += Takabe_JeepSystem.pos.vx;
    prim->world.t[ 1 ] += Takabe_JeepSystem.pos.vy;
    prim->world.t[ 2 ] += Takabe_JeepSystem.pos.vz;
}

static void Die( Work *work )
{
    GM_FreePrim( work->prim );
}

static int GetResources( Work *work, MATRIX *world )
{
    DG_PRIM *prim;
    DG_TEX *tex;

    work->map = GM_CurrentMap;

    MovePacks( work->speeds, work->vertices, 24 );

    work->prim = prim = GM_MakePrim( DG_PRIM_POLY_FT4, 24, work->vertices, NULL );
    if ( prim == NULL ) return -1;

    DG_SetPos( world );
    DG_PutPrim( prim );
    DG_RaisePrim( prim, 500 );

    tex = DG_GetTexture( PCX_M19_C2_GLASS1HLF );
    if ( tex == NULL ) return -1;

    InitPacks( prim->packs[ 0 ], prim->packs[ 1 ], 24, tex );
    ShadePacks( prim->packs[ GV_Clock ], 24, 255 );

    work->time = 24;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewGlassSplash3( MATRIX *world )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "gsplash3.c" );
        if ( GetResources( work, world ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}
