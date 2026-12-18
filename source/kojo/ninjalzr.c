/******************************************************************************
 * System   : METALGEAR^3 for PlayStation
 * Computer : PlayStation
 * OS       : PlayStation
 * Compiler : psyq
 * Module   :
 */

/******************************************************************************
 * included
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "common.h"

/******************************************************************************
 * definitions and typedefs and structures
 */

#define N_PRIM  7
#define N_ANIM 100

typedef struct {
    char nCount;
    char script[32];
} ANIM;

typedef struct tagNINJALASERACT
{
    GV_ACT  actor;
    int     nMap;
    DG_PRIM *lpPrim[N_PRIM];
    SVECTOR vertices[N_PRIM*4];
    SVECTOR pos[N_PRIM];
    int     life[N_PRIM];
    int     nTotal;
    int     nSize;
    int     nTime;
    int     nChildTime;
    MATRIX  *lpWorld;
    MATRIX  local;
    ANIM    anim[N_ANIM];
    void    *lpChild;
} NINJALASERACT, *PNINJALASERACT, *LPNINJALASERACT;

typedef struct tagLASERBUBBLEACT
{
    GV_ACT  actor;
    int     nMap;
    DG_PRIM *lpPrim;
    SVECTOR vertices[ 32 ];
    SVECTOR speeds[ 8 ];
    short   nR;
    short   nG;
    short   nB;
    int     nTime;
} LASERBUBBLEACT, *PLASERBUBBLEACT, *LPLASERBUBBLEACT;

#define PACK0 ( ( (POLY_FT4 *)lpAct->lpPrim[ i ]->packs[ 0 ] ) + 0 )
#define PACK1 ( ( (POLY_FT4 *)lpAct->lpPrim[ i ]->packs[ 0 ] ) + 1 )

/******************************************************************************
 * locals
 */

static RECT Rect = {50, 50, 100, 100};

/******************************************************************************
 * functions
 */

extern void AN_NinjaLaser( MATRIX *lpWorld, int nSize, char nR, char nG, char nB, char nCount, char nDr, char nDg, char nDb, char *lpScript );

extern void *NewMGRexLaser( MATRIX *lpWorld );

static void Act( LPNINJALASERACT lpAct );
static void Die( LPNINJALASERACT lpAct );
static void PutLaser( LPNINJALASERACT lpAct, MATRIX *lpWorld, int nSize, u_char nR, u_char nG, u_char nB, u_char nCount, u_char nDr, u_char nDg, u_char nDb );

static void *NewLaserBubble( MATRIX *lpWorld );
static void BubbleAct( LPLASERBUBBLEACT lpAct );
static void BubbleDie( LPLASERBUBBLEACT lpAct );

/******************************************************************************
 * publics
 */

void *NewNinjaLaser( MATRIX *lpWorld, int nSize, int nTime )
{
    DG_TEX *lpTex;
    LPNINJALASERACT lpAct;
    int i;
    DG_PRIM *lpPrim;

    lpTex = DG_GetTexture( GV_StrCode( "blue_bonbori" ) );
    if ( lpTex == NULL ) return NULL;

    lpAct = GV_NewActor( GV_ACTOR_USER, sizeof( NINJALASERACT ) );
    if ( lpAct == NULL ) return NULL;

    GV_SetNamedActor( &lpAct->actor, Act, Die, "ninjalzr.c" );

    lpAct->nMap = GM_CurrentMap;
    lpAct->nTotal = nTime + 30;
    lpAct->nSize = nSize;
    lpAct->nTime = lpAct->nTotal;
    lpAct->lpWorld = lpWorld;

    for ( i = 0; i < N_PRIM; i++ )
    {
        lpAct->lpPrim[ i ] = lpPrim = GM_MakePrim( DG_PRIM_POLY_FT4, 1, &lpAct->vertices[ i * 4 ], NULL );

        // DG_SetPacketTexture4( PACK0, lpTex );
        {
            int u, v, w, h;

            u = lpTex->off_x;
            w = lpTex->w;
            v = lpTex->off_y;
            h = lpTex->h;

            setUVWH( PACK0, u, v, w, h );
            PACK0->tpage = lpTex->tpage;
            PACK0->clut  = lpTex->clut;
        }

        // DG_SetPacketTexture4( PACK1, lpTex );
        {
            int u, v, w, h;

            u = lpTex->off_x;
            w = lpTex->w;
            v = lpTex->off_y;
            h = lpTex->h;

            setUVWH( PACK1, u, v, w, h );
            PACK1->tpage = lpTex->tpage;
            PACK1->clut  = lpTex->clut;
        }

        PACK0->tpage = PACK0->tpage;
        PACK1->tpage = PACK1->tpage;

        setPolyFT4( PACK0 );
        setPolyFT4( PACK1 );

        setRGB0( PACK0, 0, 0, 0 );
        setRGB0( PACK1, 0, 0, 0 );

        setSemiTrans( PACK0, 1 );
        setSemiTrans( PACK1, 1 );
    }

    return lpAct;
}

/******************************************************************************
 * statics
 */

static void Act( LPNINJALASERACT lpAct )
{
    VECTOR vect1;
    SVECTOR svect1;
    SVECTOR svect2;
    MATRIX local;
    MATRIX pos;
    int i, nIter, nLife1, nLife2, nPos;

    if ( lpAct->nTime <= 0 )
    {
        GV_DestroyActor( &lpAct->actor );
        return;
    }

    GM_SetCurrentMap( lpAct->nMap );

    if ( --lpAct->nChildTime <= 0 )
    {
        if ( lpAct->lpChild != NULL )
        {
            GV_DestroyActor( lpAct->lpChild );
        }

        lpAct->lpChild = NULL;
    }

    for ( i = 0; i < N_ANIM; i++ )
    {
        if ( (signed char)--lpAct->anim[ i ].nCount < 0 )
        {
            lpAct->anim[ i ].nCount = 0;
        }
    }

    DG_SetPos( lpAct->lpWorld );

    svect1.vx = 1024;
    svect1.vy = 0;
    svect1.vz = 0;

    DG_RotatePos( &svect1 );

    svect1.vx = 0;
    svect1.vy = 0;
    svect1.vz = 350;

    DG_MovePos( &svect1 );

    ReadRotMatrix( &local );
    ReadRotMatrix( &lpAct->local );

    i = lpAct->nSize / 10;
    lpAct->local.t[ 0 ] += ( rand() % i ) - ( i >> 1 );
    lpAct->local.t[ 1 ] += ( rand() % i ) - ( i >> 1 );
    lpAct->local.t[ 2 ] += ( rand() % i ) - ( i >> 1 );

    if ( lpAct->nTime > 30 )
    {
        i = lpAct->nTime - 30;
        PutLaser( lpAct, &local, lpAct->nSize >> 1, 127 / i, 127 / i, 255 / i, 6, 0, 0, 0 );

        nIter = ( lpAct->nTotal - lpAct->nTime ) * 7 / ( lpAct->nTotal - 30 );
        nLife1 = ( lpAct->nTime - 30 ) * 8 / ( lpAct->nTotal - 30 );
        nLife2 = ( lpAct->nTime - 30 ) * 7 / ( lpAct->nTotal - 30 );

        for ( i = 0; i < nIter; i++ )
        {
            if ( lpAct->life[ i ] == 0 )
            {
                nPos = ( rand() & ( lpAct->nSize >> 1 ) ) - ( lpAct->nSize >> 2 );
                lpAct->pos[ i ].vx = nPos;
                nPos = ( rand() & ( lpAct->nSize >> 1 ) ) - ( lpAct->nSize >> 2 );
                lpAct->pos[ i ].vy = nPos;
                nPos = ( rand() & ( lpAct->nSize >> 1 ) ) - ( lpAct->nSize >> 2 );
                lpAct->pos[ i ].vz = lpAct->nSize + nPos;
                lpAct->life[ i ] = ( rand() & nLife1 ) + nLife2 + 5;

                setRGB0( PACK0, 128, 128, 255 );
                setRGB0( PACK1, 118, 118, 245 );
            }
            else
            {
                lpAct->pos[ i ].vx -= lpAct->pos[ i ].vx / lpAct->life[ i ];
                lpAct->pos[ i ].vy -= lpAct->pos[ i ].vy / lpAct->life[ i ];
                lpAct->pos[ i ].vz -= lpAct->pos[ i ].vz / lpAct->life[ i ];
                lpAct->life[ i ]--;
            }

            memset( &lpAct->vertices[ i * 4 ], 0x00, sizeof(SVECTOR) * 4 );

            lpAct->vertices[ i * 4 + 0 ].vx = -( lpAct->nSize >> 5 );
            lpAct->vertices[ i * 4 + 0 ].vy = -( lpAct->nSize >> 5 );
            lpAct->vertices[ i * 4 + 1 ].vx = -( lpAct->nSize >> 5 );
            lpAct->vertices[ i * 4 + 1 ].vy = ( lpAct->nSize >> 5 );
            lpAct->vertices[ i * 4 + 2 ].vx = ( lpAct->nSize >> 5 );
            lpAct->vertices[ i * 4 + 2 ].vy = -( lpAct->nSize >> 5 );
            lpAct->vertices[ i * 4 + 3 ].vx = ( lpAct->nSize >> 5 );
            lpAct->vertices[ i * 4 + 3 ].vy = ( lpAct->nSize >> 5 );

            svect1.vx = ( local.t[ 0 ] - GM_RenderCamera.position.vx ) >> 2;
            svect1.vz = ( local.t[ 2 ] - GM_RenderCamera.position.vz ) >> 2;
            svect1.vy = ( local.t[ 1 ] - GM_RenderCamera.position.vy ) >> 2;

            svect2.vx = -ratan2( svect1.vy, SquareRoot0( svect1.vx * svect1.vx + svect1.vz * svect1.vz ) );
            svect2.vy = ratan2( svect1.vx, svect1.vz );
            svect2.vz = 0;

            DG_SetPos2( &DG_ZeroVector, &svect2 );
            DG_PutVector( &lpAct->vertices[ i * 4 ], &lpAct->vertices[ i * 4 ], 4 );

            DG_SetPos( &local );

            svect1 = lpAct->pos[ i ];
            DG_PutVector( &svect1, &svect1, 1 );

            DG_SetPos2( &svect1, &DG_ZeroVector );
            DG_PutVector( &lpAct->vertices[ i * 4 ], &lpAct->vertices[ i * 4 ], 4 );
        }
    }
    else if ( lpAct->nTime == 30 )
    {
        for ( i = 0; i < N_PRIM; i++ )
        {
            GM_FreePrim( lpAct->lpPrim[ i ] );
        }

        lpAct->nChildTime = 10;
        lpAct->lpChild = NewMGRexLaser( &lpAct->local );
    }
    else
    {
        if ( lpAct->nTime == 10 )
        {
            DG_SetPos( &local );

            svect1.vx = 1024;
            svect1.vy = 0;
            svect1.vz = 0;

            DG_RotatePos( &svect1 );
            ReadRotMatrix( &pos );

            vect1.vx = 512;
            vect1.vy = 512;
            vect1.vz = 512;

            ScaleMatrix( &pos, &vect1 );
            NewLaserBubble( &pos );
        }

        if ( lpAct->nTime > 6 )
        {
            i = 30 - lpAct->nTime;
            PutLaser( lpAct, &local, lpAct->nSize, 127 / i, 127 / i, 255 / i, 6, 0, 0, 0 );
        }

        if ( lpAct->nTime > 10 )
        {
            memset( &svect1, 0x00, sizeof( SVECTOR ) );
            svect1.vz = lpAct->nSize >> 2;
            DG_SetPos( &local );
            DG_MovePos( &svect1 );

            ReadRotMatrix( &pos );

            i = 30 - lpAct->nTime;
            PutLaser( lpAct, &pos, lpAct->nSize >> 1, 95 / i, 95 / i, 255 / i, 6, 0, 0, 0 );
        }

        if ( lpAct->nTime > 15 )
        {
            memset( &svect1, 0x00, sizeof( SVECTOR ) );
            svect1.vz = lpAct->nSize >> 1;
            DG_SetPos( &local );
            DG_MovePos( &svect1 );

            ReadRotMatrix( &pos );

            i = 30 - lpAct->nTime;
            PutLaser( lpAct, &pos, lpAct->nSize >> 1, 63 / i, 63 / i, 255 / i, 6, 0, 0, 0 );
        }
    }

    lpAct->nTime--;
}

static void Die( LPNINJALASERACT lpAct )
{
    if ( lpAct->lpChild != NULL )
    {
        GV_DestroyActor( lpAct->lpChild );
    }
}

static void PutLaser( LPNINJALASERACT lpAct, MATRIX *lpWorld, int nSize, u_char nR, u_char nG, u_char nB, u_char nCount, u_char nDr, u_char nDg, u_char nDb )
{
    int i;

    for ( i = 0; i < N_ANIM; i++ )
    {
        if ( lpAct->anim[ i ].nCount == 0 ) break;
    }

    if ( i < N_ANIM )
    {
        lpAct->anim[ i ].nCount = nCount + 1;
        AN_NinjaLaser( lpWorld, nSize, nR, nG, nB, nCount, nDr, nDg, nDb, lpAct->anim[ i ].script );
    }
}

/******************************************************************************
 */

static void *NewLaserBubble( MATRIX *lpWorld )
{
    SVECTOR svect1;
    SVECTOR svect2;
    SVECTOR svect3[ 4 ];
    DG_TEX *lpTex;
    LPLASERBUBBLEACT lpAct;
    int i, nDir;
    DG_PRIM *lpPrim;
    POLY_FT4 *lpPacks;

    lpTex = DG_GetTexture( GV_StrCode( "awa_3" ) );
    if ( lpTex == NULL ) return NULL;

    lpAct = GV_NewActor( GV_ACTOR_USER, sizeof( LASERBUBBLEACT ) );
    if ( lpAct == NULL ) return NULL;

    GV_SetNamedActor( lpAct, BubbleAct, BubbleDie, "ninjalzr.c" );

    lpAct->nTime = 8;
    lpAct->nR = 255;
    lpAct->nG = 255;
    lpAct->nB = 255;
    lpAct->nMap = GM_CurrentMap;

    DG_SetPos( lpWorld );

    for ( i = 0; i < 8; i++ )
    {
        nDir = GV_RandU( 4096 );
        svect1.vx = rcos( nDir );
        svect1.vz = rsin( nDir );

        svect1.vy = GV_RandU( 256 ) + 64;
        svect1.vx /= svect1.vy;
        svect1.vz /= svect1.vy;

        svect2.vx = GV_RandS( 512 );
        svect2.vy = GV_RandS( 512 );
        svect2.vz = GV_RandS( 512 );

        svect3[ 0 ].vx = svect1.vx;
        svect3[ 0 ].vy = svect1.vy;
        svect3[ 0 ].vz = svect1.vz;
        svect3[ 1 ].vx = svect1.vx + svect2.vx;
        svect3[ 1 ].vy = svect1.vy + svect2.vy;
        svect3[ 1 ].vz = svect1.vz + svect2.vz;
        svect3[ 2 ].vx = svect1.vx - svect2.vx;
        svect3[ 2 ].vy = svect1.vy - svect2.vy;
        svect3[ 2 ].vz = svect1.vz - svect2.vz;
        svect3[ 3 ].vx = svect1.vx * 4;
        svect3[ 3 ].vy = svect1.vy * 4;
        svect3[ 3 ].vz = svect1.vz * 4;

        DG_RotVector( svect3, &lpAct->speeds[ i ], 1 );
        DG_PutVector( svect3, &lpAct->vertices[ i * 4 ], 4 );
    }

    lpAct->lpPrim = lpPrim = GM_MakePrim( DG_PRIM_POLY_FT4, 8, lpAct->vertices, &Rect );

    lpPacks = lpAct->lpPrim->packs[ 0 ];
    for ( i = 0; i < 8; i++ )
    {
        setPolyFT4( lpPacks );
        setSemiTrans( lpPacks, 1 );
        DG_SetPacketTexture4( lpPacks, lpTex );
        lpPacks->tpage |= (1<<5);
        setRGB0( lpPacks, 127, 255, 255 );
        lpPacks++;
    }

    lpPacks = lpAct->lpPrim->packs[ 1 ];
    for ( i = 0; i < 8; i++ )
    {
        setPolyFT4( lpPacks );
        setSemiTrans( lpPacks, 1 );
        DG_SetPacketTexture4( lpPacks, lpTex );
        lpPacks->tpage |= (1<<5);
        setRGB0( lpPacks, 127, 255, 255 );
        lpPacks++;
    }

    return lpAct;
}

static void BubbleAct( LPLASERBUBBLEACT lpAct )
{
    SVECTOR svect1;
    int nBright, i;
    POLY_FT4 *lpPacks;

    GM_SetCurrentMap( lpAct->nMap );

    if ( --lpAct->nTime <= 0 )
    {
        GV_DestroyActor( lpAct );
        return;
    }

    nBright = lpAct->nTime * 10;
    svect1.vx = lpAct->nR * nBright / 256;
    svect1.vy = lpAct->nG * nBright / 256;
    svect1.vz = lpAct->nB * nBright / 256;

    lpPacks = lpAct->lpPrim->packs[ GV_Clock ];
    for ( i = 0; i < 8; i++ )
    {
        lpAct->vertices[ i * 4 + 0 ].vx += lpAct->speeds[ i ].vx;
        lpAct->vertices[ i * 4 + 0 ].vy += lpAct->speeds[ i ].vy;
        lpAct->vertices[ i * 4 + 0 ].vz += lpAct->speeds[ i ].vz;
        lpAct->vertices[ i * 4 + 1 ].vx += lpAct->speeds[ i ].vx;
        lpAct->vertices[ i * 4 + 1 ].vy += lpAct->speeds[ i ].vy;
        lpAct->vertices[ i * 4 + 1 ].vz += lpAct->speeds[ i ].vz;
        lpAct->vertices[ i * 4 + 2 ].vx += lpAct->speeds[ i ].vx;
        lpAct->vertices[ i * 4 + 2 ].vy += lpAct->speeds[ i ].vy;
        lpAct->vertices[ i * 4 + 2 ].vz += lpAct->speeds[ i ].vz;
        lpAct->vertices[ i * 4 + 3 ].vx += lpAct->speeds[ i ].vx;
        lpAct->vertices[ i * 4 + 3 ].vy += lpAct->speeds[ i ].vy;
        lpAct->vertices[ i * 4 + 3 ].vz += lpAct->speeds[ i ].vz;

        setRGB0( lpPacks, svect1.vx, svect1.vy, svect1.vz );
        lpPacks++;
    }
}

static void BubbleDie( LPLASERBUBBLEACT lpAct )
{
    GM_FreePrim( lpAct->lpPrim );
}
