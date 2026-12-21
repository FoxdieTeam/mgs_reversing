#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"

#include "takabe/prim.h"

/*---------------------------------------------------------------------------*/

typedef struct _Work {
    GV_ACT   actor;
    int      map;
    DG_PRIM *prim;
    DG_TEX  *tex;
    MATRIX   world;
    MATRIX  *root_mat;
    SVECTOR  offset;
    int      flag;
    int      time;
    int      time2;
    int      time3;
    int      index;
    SVECTOR  verts[16];
    SVECTOR  speeds[16];
    DVECTOR  flags[16];
} Work;

/*---------------------------------------------------------------------------*/

static void InitPrim( Work *work );
static void UpdatePrim( Work *work, int update );

/*---------------------------------------------------------------------------*/

static void Act( Work *work )
{
    GM_SetCurrentMap( work->map );

    if ( work->flag & 0x1 )
    {
        work->world = *work->root_mat;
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
    work->root_mat = world;
    work->map = GM_CurrentMap;
    work->world = *world;
    work->flag = flag;
    work->time = time;
    InitPrim( work );
    work->time2 = 80;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewDrumSmoke( MATRIX *world, int flag, int time )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof( Work ) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "drumsmke.c" );
        if ( GetResources( work, world, flag, time ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}

void *NewDrumSmokeOffset( MATRIX *world, SVECTOR *offset, int flag, int time )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof( Work ) );
    if ( work != NULL )
    {
        GV_SetNamedActor( &work->actor, Act, Die, "drumsmke.c" );
        if ( GetResources( work, world, flag, time ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }

        work->offset = *offset;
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

        packs->tpage = ( packs->tpage & ~0x60 ) | (2<<5);

        setRGB0( packs, 0, 0, 0 );
        packs++;
    }
}

static void InitPrim( Work *work )
{
    DG_TEX *tex;
    DG_PRIM *prim;

    work->tex = tex = DG_GetTexture( PCX_SMOKE );
    work->prim = prim = Takabe_MakeIndividualRect3DPrim( 16, work->verts );

    InitPacks( prim->packs[ 0 ], tex, 16 );
    InitPacks( prim->packs[ 1 ], tex, 16 );

    prim->world = DG_ZeroMatrix;
    prim->raise = 500;
}

static void UpdatePrim( Work *work, int update )
{
    DVECTOR *flag;
    SVECTOR *vert;
    POLY_FT4 *packs;
    SVECTOR *speed;
    int i, xs, ys, x, y, w, h, bright;

    flag = work->flags;
    vert = work->verts;
    packs = work->prim->packs[ GV_Clock ];
    speed = work->speeds;

    if ( update != 0 )
    {
        if ( work->time3 < 0 )
        {
            work->flags[ work->index ].vx = work->time2;
            work->flags[ work->index ].vy = GV_RandU( 16 );

            DG_SetPos( &work->world );
            DG_PutVector( &work->offset, &work->verts[ work->index ], 1 );
            work->verts[ work->index ].pad = 750;

            work->speeds[ work->index ].vx = GV_RandS( 8 );
            work->speeds[ work->index ].vy = GV_RandS( 8 ) + 30;
            work->speeds[ work->index ].vz = GV_RandS( 8 );

            work->time3 = 12;
            work->index = ( work->index + 1 ) & 0xf;
        }
        else
        {
            work->time3--;
        }
    }

    for ( i = 16; i > 0; i-- )
    {
        if ( flag->vx != 0 )
        {
            vert->pad += 5;

            vert->vx += speed->vx;
            vert->vy += speed->vy;
            vert->vz += speed->vz;

            xs = flag->vy & 7;
            ys = flag->vy / 8;

            x = work->tex->off_x;
            w = work->tex->w + 1;
            packs->u0 = packs->u2 = x + w * xs / 8;
            packs->u1 = packs->u3 = x + w * ( xs + 1 ) / 8 - 1;

            y = work->tex->off_y;
            h = work->tex->h + 1;
            packs->v0 = packs->v1 = y + h * ys / 4;
            packs->v2 = packs->v3 = y + h * ( ys + 1 ) / 4 - 1;

            if ( ++flag->vy >= 30 ) flag->vy = 0;

            bright = MIN( flag->vx * 2, 255 );
            setRGB0( packs, bright, bright, bright );
            flag->vx--;
        }
        else
        {
            vert->pad = 0;
            setRGB0( packs, 0, 0, 0 );
        }

        vert++;
        speed++;
        flag++;
        packs++;
    }
}
