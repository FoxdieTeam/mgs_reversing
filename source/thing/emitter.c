#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

#define PRIM_TYPE   (DG_PRIM_RECTANGLE|DG_PRIM_POLY_FT4)

#define TEXTURE     GV_StrCode( "sfex0236" )

typedef struct _Work {
    GV_ACT   actor;
    DG_PRIM *prim;
    SVECTOR  vecs[8];
    char     pad[4];
} Work;

/*---------------------------------------------------------------------------*/

static RECT Rect = { 1000, 1000, 2000, 2000 };

/*---------------------------------------------------------------------------*/

static void InitPacks( POLY_FT4 *packs, int n_packs, DG_TEX *unused, char bright )
{
    DG_TEX *tex;

    tex = DG_GetTexture( TEXTURE );

    while ( --n_packs >= 0 ) {
        setPolyFT4( packs );
        setSemiTrans( packs, 1 );
        setRGB0( packs, bright, bright, bright );
        DG_SetPacketTexture4( packs, tex );
        packs++;
    }
}

static void Die( Work *work )
{
    GM_FreePrim( work->prim );
}

static int GetVecs( char *param, SVECTOR *out )
{
    int   count;
    char *res;

    count = 0;
    while ( 1 ){
        res = GCL_NextStr();
        if ( res == NULL ) break;

        GCL_StrToSV( res, (short *)out );

        out++;
        count++;
    }

    return count;
}

static int GetResources( Work *work, int map, int count )
{
    DG_PRIM *prim;
    DG_TEX  *tex;

    GM_SetCurrentMap( map );

    prim = work->prim = GM_MakePrim( PRIM_TYPE, count, work->vecs, &Rect );
    if ( prim == NULL ) return -1;

    DG_RaisePrim( prim, 1000 );

    tex = DG_GetTexture( TEXTURE );
    if ( tex == NULL ) return -1;

    InitPacks( prim->packs[0], count, tex, 64 );
    InitPacks( prim->packs[1], count, tex, 72 );

    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewEmitter( int name, int where, int argc, char **argv )
{
    Work *work;
    int   count;

    work = GV_NewActor( GV_ACTOR_USER, sizeof( Work ) );
    if ( work != NULL ){
        GV_SetNamedActor( &( work->actor ), NULL, Die, "emitter.c" );
        count = GetVecs( GCL_GetOption( 'p' ), work->vecs );
        if ( GetResources( work, where, count ) < 0 ){
            GV_DestroyActor( &( work->actor ) );
            return NULL;
        }
    }
    return (void *)work;
}
