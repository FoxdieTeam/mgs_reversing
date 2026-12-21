#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

typedef struct _Work {
    GV_ACT   actor;
    int      map;
    DG_PRIM *prim;
    MATRIX   world;
    SVECTOR  speeds[32];
    SVECTOR  vertices[64];
    SVECTOR  light_pos;
    char     unused[64];
    SVECTOR  pos;
    int      time;
} Work;

typedef struct {
    DR_TPAGE tpage;
    CVECTOR  color;
    short    x0, y0;
    short    x1, y1;
} PACK;

typedef struct {
    MATRIX  world;
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR out[0];
} ScrPad;

#define SCRPAD  ((ScrPad *)SCRPAD_ADDR)

#define WORLD   (&(SCRPAD->world))
#define POS     (&(SCRPAD->pos))
#define ROT     (&(SCRPAD->rot))
#define OUT     (SCRPAD->out)

/*---------------------------------------------------------------------------*/

const SVECTOR LightPos = {0, 0, 500};

/*---------------------------------------------------------------------------*/

static void InitScratch( int count )
{
    MATRIX *world;
    SVECTOR *rot, *pos, *out;

    world = WORLD;
    rot = ROT;
    pos = POS;
    out = OUT;

    *pos = DG_ZeroVector;
    rot->vz = 0;

    while ( --count >= 0 )
    {
        rot->vx = GV_RandS( 256 );
        rot->vy = GV_RandS( 256 );

        RotMatrixYXZ_gte( rot, world );
        DG_SetPos( world );

        pos->vz = GV_RandU( 512 ) + 64;
        DG_RotVector( pos, out, 1 );
        out++;
    }
}

static void InitVerts( SVECTOR *speeds, SVECTOR *verts, MATRIX *world, int count )
{
    SVECTOR *pos;
    int x, y, z;

    pos = OUT;
    DG_SetPos( world );
    DG_RotVector( pos, pos, count );

    while ( --count >= 0 )
    {
        x = pos->vx;
        y = pos->vy;
        z = pos->vz;

        speeds->vx = x;
        speeds->vy = y;
        speeds->vz = z;

        verts[ 0 ].vx = x;
        verts[ 0 ].vy = y;
        verts[ 0 ].vz = z;
        verts[ 1 ].vx = x / 4;
        verts[ 1 ].vy = y / 4;
        verts[ 1 ].vz = z / 4;

        verts += 2;
        speeds++;
        pos++;
    }
}

static void UpdateVerts( SVECTOR *speeds, SVECTOR *verts, int count )
{
    int x, y, z;

    while ( --count >= 0 )
    {
        x = speeds->vx;
        y = speeds->vy;
        z = speeds->vz;

        verts[ 1 ] = verts[ 0 ];

        verts->vx += x;
        verts->vy += y;
        verts->vz += z;

        speeds->vx = x - x / 4;
        speeds->vy = y - y / 4 - 3;
        speeds->vz = z - z / 4;

        verts += 2;
        speeds++;
    }
}

static void InitPacks( PACK *packs, int n_packs )
{
    while ( --n_packs >= 0 )
    {
        packs->tpage.tag = 0x04000000;
        packs->tpage.code[ 0 ] = _get_mode( 0, 1, getTPage( 0, 1, 0, 0 ) );
        LSTORE( 0x428080FF, &packs->color );
        packs++;
    }
}

static void ShadePacks( PACK *packs, int n_packs, int bright )
{
    while ( --n_packs >= 0 )
    {
        packs->color.r = bright;
        packs->color.g = bright / 2;
        packs->color.b = bright / 2;
        packs++;
    }
}

static void Act( Work *work )
{
    DG_PRIM *prim;
    int last_time, time, bright;

    GM_SetCurrentMap( work->map );

    if ( work->time == 8 )
    {
        GM_SeSet( &work->pos, SE_SPARKS );
    }

    last_time = work->time;
    time = --work->time;

    if ( work->time <= 0 )
    {
        GV_DestroyActor( work );
        return;
    }

    UpdateVerts( work->speeds, work->vertices, 32 );

    prim = work->prim;

    bright = time * 16 + 50;
    if ( bright > 255 ) bright = 255;

    ShadePacks( prim->packs[ GV_Clock ], 32, bright );

    bright = ( last_time - 29 ) * 512;
    if ( bright > 0 )
    {
        DG_SetTmpLight( &work->light_pos, bright, 1000 );
    }

    work->world.t[ 1 ] -= 16;

    DG_SetPos( &work->world );
    DG_PutPrim( prim );
}

static void Die( Work *work )
{
    GM_FreePrim( work->prim );
}

static int GetResources( Work *work, MATRIX *world )
{
    SVECTOR light_pos;
    DG_PRIM *prim;

    work->map = GM_CurrentMap;

    InitScratch( 32 );
    InitVerts( work->speeds, work->vertices, world, 32 );

    DG_SetFreePrimParam( 20, 2, 12, 4 );

    work->prim = prim = GM_MakePrim( DG_PRIM_FREE, 32, work->vertices, NULL );
    if ( prim == NULL ) return -1;

    DG_SetPos( world );
    DG_PutPrim( prim );

    light_pos = LightPos;
    DG_PutVector( &light_pos, &work->light_pos, 1 );

    InitPacks( prim->packs[ 0 ], 32 );
    InitPacks( prim->packs[ 1 ], 32 );

    work->world = DG_ZeroMatrix;
    DG_COPY_VEC( (VECTOR *)work->world.t, (VECTOR *)world->t );
    DG_COPY_VEC( &work->pos, (VECTOR *)world->t );

    work->time = 8;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewSpark2Laser( MATRIX *world )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof( Work ) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "spark2l.c" );
        if ( GetResources( work, world ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}
