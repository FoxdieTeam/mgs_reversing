#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

#define PRIM_TYPE   (DG_PRIM_POLY_FT4|DG_PRIM_RECTANGLE)

typedef struct _Work {
    GV_ACT   actor;
    int      map;
    SVECTOR  pos;
    SVECTOR *root_pos;
    int      depth;
    int      flag;
    DG_PRIM *prim;
} Work;

/*---------------------------------------------------------------------------*/

static RECT Rect = {300, 300, 600, 600};

/*---------------------------------------------------------------------------*/

static void InitPacks( DG_PRIM *prim, DG_TEX *tex )
{
    POLY_FT4 *packs0, *packs1;

    packs0 = prim->packs[ 0 ];
    packs1 = prim->packs[ 1 ];
    setPolyFT4( packs0 );
    setSemiTrans( packs0, 1 );
    setRGB0( packs0, 128, 128, 128 );
    DG_SetPacketTexture4( packs0, tex );
    packs0->tpage = ( packs0->tpage & ~(3<<5) ) | (1<<5);
    *packs1 = *packs0;
    DG_RaisePrim( prim, 1500 );
}

static void ShadePacks( DG_PRIM *prim, int bright, int index )
{
    POLY_FT4 *packs;

    packs = prim->packs[ index ];
    setRGB0( packs, bright, bright, bright );
}

static void Act( Work *work )
{
    GM_CurrentMap = work->map;

    work->pos.vx += Takabe_JeepSystem.pos.vx;
    work->pos.vy += Takabe_JeepSystem.pos.vy;
    work->depth += Takabe_JeepSystem.pos.vz;
    work->pos.vz = work->depth;

    if ( work->flag & 0x1 )
    {
        work->pos = *work->root_pos;
    }
    else if ( work->depth > 32000 )
    {
        GV_DestroyActor( work );
    }

    ShadePacks( work->prim, 128, GV_Clock );
}

static void Die( Work *work )
{
    GM_FreePrim( work->prim );
}

static int GetResources( Work *work, SVECTOR *root_pos, int tex, int unused )
{
    DG_PRIM *prim;

    work->root_pos = root_pos;
    work->map = GM_CurrentMap;
    work->pos = *root_pos;

    work->depth = work->pos.vz;
    if ( work->depth > 16000 )
    {
        work->depth -= 65536;
    }

    work->prim = prim = GM_MakePrim( PRIM_TYPE, 1, &work->pos, &Rect );
    if ( prim == NULL ) return -1;

    InitPacks( prim, DG_GetTexture( tex ) );
    ShadePacks( prim, 128, 0 );
    ShadePacks( prim, 128, 1 );

    DG_SetPos( &DG_ZeroMatrix );
    DG_PutPrim( work->prim );
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewJeepLamp( SVECTOR *root_pos, int tex, int unused )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "jlamp.c" );
        if ( GetResources( work, root_pos, tex, unused ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}
