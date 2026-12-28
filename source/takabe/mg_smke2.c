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
    int      where;
    DG_PRIM *prim;
    DG_TEX  *tex;
    MATRIX   world;
    MATRIX  *parent;
    SVECTOR  offset;
    SVECTOR  vec;
    int      flag;
    int      time;
    int      fade;
    int      unk6C;
    int      unk70;
    SVECTOR  verts[ 16 ];
    SVECTOR  speeds[ 16 ];
    SVECTOR  flags[ 16 ];
} Work;

/*---------------------------------------------------------------------------*/

static void InitPrim( Work *work );
static void UpdatePrim( Work *work, int mode );

/*---------------------------------------------------------------------------*/

static void Act( Work *work )
{
    GM_SetCurrentMap( work->where );

    work->world = *work->parent;

    if ( work->time > 0 )
    {
        UpdatePrim( work, 1 );
    }
    else
    {
        UpdatePrim( work, 0 );
        if ( work->fade == 0 )
        {
            GV_DestroyActor( &work->actor );
            return;
        }
        work->fade--;
    }

    work->time--;
}

static void Die( Work *work )
{
    GM_FreePrim( work->prim );
}

static int GetResources( Work *work, MATRIX *mat, int time )
{
    work->parent = mat;
    work->where = GM_CurrentMap;
    work->world = *mat;
    work->time = time;
    InitPrim( work );
    work->fade = 13;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewMGSmoke2( MATRIX *mat, SVECTOR *offset, SVECTOR *vec, int time )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof( Work ) );
    if ( work != NULL )
    {
        GV_SetNamedActor( &work->actor, Act, Die, "mg_smke2.c" );
        if ( GetResources( work, mat, time ) < 0 )
        {
            GV_DestroyActor( &work->actor );
            return NULL;
        }
        work->offset = *offset;
        work->vec = *vec;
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

        packs->tpage = ( packs->tpage & ~0x60 ) | ( 3 << 5 );

        setRGB0( packs, 0, 0, 0 );
        packs++;
    }
}

static void InitPrim( Work *work )
{
    DG_TEX  *tex;
    DG_PRIM *prim;

    work->tex = tex = DG_GetTexture( PCX_SMOKE );
    work->prim = prim = Takabe_MakeIndividualRect3DPrim( 16, work->verts );

    InitPacks( prim->packs[ 0 ], tex, 16 );
    InitPacks( prim->packs[ 1 ], tex, 16 );

    prim->world = DG_ZeroMatrix;
    prim->raise = 1000;
}

static void UpdatePrim( Work *work, int mode )
{
    SVECTOR  *flag;
    SVECTOR  *vert;
    POLY_FT4 *packs;
    SVECTOR  *speed;
    int       i;
    int       xs, ys;
    int       x, y, w, h;
    int       shade;

    flag = work->flags;
    vert = work->verts;
    packs = work->prim->packs[ GV_Clock ];
    speed = work->speeds;

    if ( mode != 0 )
    {
        if ( work->unk6C < 0 )
        {
            work->flags[ work->unk70 ].vx = work->fade;
            work->flags[ work->unk70 ].vz = 255;
            work->flags[ work->unk70 ].vy = GV_RandU( 16 );

            DG_SetPos( &work->world );
            DG_PutVector( &work->offset, &work->verts[ work->unk70 ], 1 );
            DG_RotVector( &work->vec, &work->speeds[ work->unk70 ], 1 );
            work->verts[ work->unk70 ].pad = 1300;

            work->speeds[ work->unk70 ].vx += GV_RandS( 32 );
            work->speeds[ work->unk70 ].vy += GV_RandS( 32 );
            work->speeds[ work->unk70 ].vz += GV_RandS( 32 );
            work->speeds[ work->unk70 ].pad = 15;

            work->unk6C = -1;
            work->unk70 = ( work->unk70 + 1 ) & 15;
        }
        else
        {
            work->unk6C--;
        }
    }

    for ( i = 16; i > 0; i-- )
    {
        if ( flag->vx != 0 )
        {
            vert->vx += speed->vx;
            vert->vy += speed->vy;
            vert->vz += speed->vz;
            vert->pad += speed->pad;

            if ( vert->vy < 0 )
            {
                vert->vy = 0;
                speed->vy = GV_RandU( 32 ) + 1;
                speed->vx = speed->vx / 4 + GV_RandS( 128 );
                speed->vz = speed->vz / 4 + GV_RandS( 128 );
                speed->pad = 20;

                vert->vx += speed->vx;
                vert->vy += speed->vy;
                vert->vz += speed->vz;
            }

            xs = flag->vy & 7;
            ys = flag->vy / 8;

            x = work->tex->off_x;
            w = work->tex->w + 1;
            packs->u0 = packs->u2 = x + ( w * xs ) / 8;
            packs->u1 = packs->u3 = x + ( w * ( xs + 1 ) ) / 8 - 1;

            y = work->tex->off_y;
            h = work->tex->h + 1;
            packs->v0 = packs->v1 = y + ( h * ys ) / 4;
            packs->v2 = packs->v3 = y + ( h * ( ys + 1 ) ) / 4 - 1;

            if ( ++flag->vy >= 30 )
            {
                flag->vy = 0;
            }

            shade = MIN( flag->vx * 64, 255 );
            if ( flag->vz > 0 )
            {
                shade -= flag->vz;
                if ( shade < 0 )
                {
                    shade = 0;
                }
                flag->vz /= 2;
            }
            shade /= 4;
            setRGB0( packs, shade, shade, shade );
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
