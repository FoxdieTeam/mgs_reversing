#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"

#include "overlays/s19b/takabe/jeep.h"
#include "takabe/prim.h"

/*---------------------------------------------------------------------------*/

typedef struct _Work {
    GV_ACT   actor;
    int      map;
    DG_PRIM *prim;
    DG_TEX  *tex;
    MATRIX   world;
    MATRIX  *root;
    int      flag;
    int      time;
    int      time2;
    int      time3;
    int      index;
    SVECTOR  vertices[16];
    SVECTOR  flags[16];
} Work;

/*---------------------------------------------------------------------------*/

static void InitPrim( Work *work );
static void UpdatePrim( Work *work, int update );

/*---------------------------------------------------------------------------*/

static void Act( Work *work )
{
    GM_CurrentMap = work->map;

    work->prim->world.t[ 0 ] += Takabe_JeepSystem.pos.vx;
    work->prim->world.t[ 1 ] += Takabe_JeepSystem.pos.vy;
    work->prim->world.t[ 2 ] += Takabe_JeepSystem.pos.vz;

    if ( work->prim->world.t[ 2 ] > 32000 )
    {
        GV_DestroyActor( work );
        return;
    }

    if ( work->flag & 0x1 )
    {
        work->world = *work->root;
    }

    if ( work->time > 0 )
    {
        UpdatePrim( work, 1 );
    }
    else
    {
        UpdatePrim( work, 1 );

        if ( work->time2 == 0 )
        {
            GV_DestroyActor( work );
            return;
        }

        work->time2--;
    }

    work->time--;
}

static void Die( Work *work )
{
    GM_FreePrim( work->prim );
}

static int GetResources( Work *work, MATRIX *world, int flag, int time )
{
    work->root = world;
    work->map = GM_CurrentMap;
    work->world = *world;
    work->flag = flag;
    work->time = time;
    InitPrim( work );
    work->time2 = 40;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewJeepDrumFire( MATRIX *world, int flag, int time )
{
    Work* work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "jdrumfir.c" );
        if ( GetResources( work, world, flag, time ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}

/*---------------------------------------------------------------------------*/

static void InitPacks( POLY_FT4 *packs, DG_TEX *tex, int n_packs )
{
    int x, y, w, h;

    while ( --n_packs != -1 )
    {
        setPolyFT4( packs );
        setSemiTrans( packs, 1 );

        x = tex->off_x;
        w = tex->w;
        packs->u0 = packs->u2 = x;
        packs->u1 = packs->u3 = x + ( w + 1 ) / 4 - 1;

        y = tex->off_y;
        h = tex->h;
        packs->v0 = packs->v1 = y;
        packs->v2 = packs->v3 = y + ( h + 1 ) / 4 - 1;

        packs->tpage = tex->tpage;
        packs->clut = tex->clut;

        packs->tpage |= 3<<5;
        setRGB0( packs, 0, 0, 0 );
        packs++;
    }
}

static void InitPrim( Work *work )
{
    DG_TEX *tex;
    DG_PRIM *prim;

    tex = work->tex = DG_GetTexture( PCX_FIRE2 );
    prim = work->prim = Takabe_MakeIndividualRect3DPrim( 16, work->vertices );
    InitPacks( prim->packs[ 0 ], tex, 16 );
    InitPacks( prim->packs[ 1 ], tex, 16 );
    prim->world = DG_ZeroMatrix;
    prim->raise = 500;
}

static void UpdatePrim( Work *work, int update )
{
    SVECTOR *flag;
    SVECTOR *vert;
    int i, sx, sy, x, y, w, h, bright;
    POLY_FT4 *packs;

    if ( update != 0 )
    {
        if ( work->time3 < 0 )
        {
            flag = &work->flags[ work->index ];
            flag->vx = work->time2;
            flag->vy = 255;
            flag->vz = GV_RandU( 16 );

            vert = &work->vertices[ work->index ];
            vert->vx = work->world.t[ 0 ] + GV_RandS( 256 ) / 2;
            vert->vz = work->world.t[ 2 ] + GV_RandS( 256 ) / 2;

            vert->pad = work->time2 * 20 - 200;
            if ( vert->pad < 200 ) vert->pad = 200;
            vert->vy = work->world.t[ 1 ] + vert->pad;

            work->time3 = 12;
            work->index = ( work->index + 1 ) & 0xf;
        }
        else
        {
            work->time3--;
        }
    }

    vert = work->vertices;
    flag = work->flags;
    packs = work->prim->packs[ GV_Clock ];
    for ( i = 16; i > 0; vert++, flag++, packs++, i-- )
    {
        if ( flag->vx != 0 )
        {
            sx = flag->vz & 3;
            sy = flag->vz / 4;

            x = work->tex->off_x;
            w = work->tex->w;
            packs->u0 = packs->u2 = x + ( w + 1 ) * sx / 4;
            packs->u1 = packs->u3 = x + ( w + 1 ) * ( sx + 1 ) / 4 - 1;

            y = work->tex->off_y;
            h = work->tex->h;
            packs->v0 = packs->v1 = y + ( h + 1 ) * sy / 4;
            packs->v2 = packs->v3 = y + ( h + 1 ) * ( sy + 1 ) / 4 - 1;

            if ( ++flag->vz >= 16 ) flag->vz = 0;

            bright = flag->vx * 16;
            if ( bright > 255 ) bright = 255;

            if ( flag->vy > 0 )
            {
                bright -= flag->vy;
                if ( bright < 0 ) bright = 0;
                flag->vy = flag->vy / 2;
            }

            setRGB0( packs, bright, bright, bright );

            vert->pad -= 10;
            if ( vert->pad < 200 ) vert->pad = 200;
            if ( vert->pad != 200 ) vert->vy -= 10;
            flag->vx--;
        }
        else
        {
            vert->pad = 0;
            setRGB0( packs, 0, 0, 0 );
        }
    }
}
