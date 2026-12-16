#include <string.h>
#include <stdlib.h>

#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

typedef struct tagBLOODHZDACT
{
    GV_ACT   actor;             /* 0x000 */
    int      map;               /* 0x020 */
    DG_PRIM *prims[ 5 ];        /* 0x024 */
    SVECTOR  verts[ 20 ];       /* 0x038 */
} BLOODHZDACT, *PBLOODHZDACT, *LPBLOODHZDACT; /* 0x0D8 */

#define PACK0( lpAct ) \
    ( ( (POLY_FT4 *)( lpAct )->prims[ i ]->packs[ 0 ] ) + 0 )
#define PACK1( lpAct ) \
    ( ( (POLY_FT4 *)( lpAct )->prims[ i ]->packs[ 0 ] ) + 1 )

/* main exe helper: reads the matrix translation plus the "facing" angles */
extern void GetMatrix( SVECTOR *pos, SVECTOR *rot, MATRIX *mat );

static void Act( LPBLOODHZDACT lpAct );
static void Die( LPBLOODHZDACT lpAct );

void *NewBloodHazard( MATRIX *world, int width, int height, int size,
                      int depth )
{
    LPBLOODHZDACT lpAct;
    DG_TEX       *tex;
    SVECTOR       pos;
    SVECTOR       rot;
    SVECTOR       vec;
    SVECTOR       to;
    HZD_FLR      *floor;
    HZD_SEG      *seg;
    int           i;

    tex = NULL;

    lpAct = GV_NewActor( GV_ACTOR_USER, sizeof( BLOODHZDACT ) );
    if ( lpAct == NULL )
    {
        return NULL;
    }

    GV_SetNamedActor( &lpAct->actor, Act, Die,
                      "bloodhzd.c" );
    lpAct->map = GM_CurrentMap;

    GetMatrix( &pos, &rot, world );

    for ( i = 0; i < 5; i++ )
    {
        vec.vx = rand() % width;
        vec.vy = rand() % height;

        lpAct->prims[ i ] = GM_MakePrim( DG_PRIM_POLY_FT4, 1,
                                         lpAct->verts + i * 4, NULL );

        /* pick the decal variant from the 3 x 3 layout of the hazard area */
        if ( ( vec.vx / ( width / 3 ) ) == 1 && ( vec.vy / ( height / 3 ) ) == 1 )
        {
            tex = DG_GetTexture( GV_StrCode( "chi_01" ) );
        }
        else if ( ( vec.vx / ( width >> 1 ) ) == 0 && ( vec.vy / ( height >> 1 ) ) == 0 )
        {
            tex = DG_GetTexture( GV_StrCode( "chi_02" ) );
        }
        else if ( ( vec.vx / ( width >> 1 ) ) == 1 && ( vec.vy / ( height >> 1 ) ) == 0 )
        {
            tex = DG_GetTexture( GV_StrCode( "chi_03" ) );
        }
        else if ( ( vec.vx / ( width >> 1 ) ) == 0 && ( vec.vy / ( height >> 1 ) ) == 1 )
        {
            tex = DG_GetTexture( GV_StrCode( "chi_04" ) );
        }
        else if ( ( vec.vx / ( width >> 1 ) ) == 1 && ( vec.vy / ( height >> 1 ) ) == 1 )
        {
            tex = DG_GetTexture( GV_StrCode( "chi_05" ) );
        }

        {
            int u;
            int v;
            int w;
            int h;

            u = tex->off_x;
            w = tex->w;
            v = tex->off_y;
            h = tex->h;

            setUVWH( PACK0( lpAct ), u, v, w, h );
            PACK0( lpAct )->tpage = tex->tpage;
            PACK0( lpAct )->clut  = tex->clut;
        }

        {
            int u;
            int v;
            int w;
            int h;

            u = tex->off_x;
            w = tex->w;
            v = tex->off_y;
            h = tex->h;

            setUVWH( PACK1( lpAct ), u, v, w, h );
            PACK1( lpAct )->tpage = tex->tpage;
            PACK1( lpAct )->clut  = tex->clut;
        }

        PACK0( lpAct )->tpage |= 0x40;
        PACK1( lpAct )->tpage |= 0x40;

        setPolyFT4( PACK0( lpAct ) );
        setPolyFT4( PACK1( lpAct ) );

        setRGB0( PACK0( lpAct ), 0, 0xFF, 0xFF );
        setRGB0( PACK1( lpAct ), 0, 0xFF, 0xFF );

        setSemiTrans( PACK0( lpAct ), 1 );
        setSemiTrans( PACK1( lpAct ), 1 );

        /* grid cell -> rotation offsets, then cast a ray into the hazard */
        vec.vx = ( vec.vx - ( width >> 1 ) ) + rot.vx;
        vec.vy = ( vec.vy - ( height >> 1 ) ) + rot.vy;
        vec.vz = rot.vz;

        memset( &to, 0, sizeof( SVECTOR ) );
        to.vz = depth;
        DG_SetPos2( &DG_ZeroVector, &vec );
        DG_PutVector( &to, &to, 1 );

        to.vx += pos.vx;
        to.vy += pos.vy;
        to.vz += pos.vz;

        if ( HZD_OnlineHazardCheck( GM_GetMap( lpAct->map )->hzd, &pos, &to,
                                    HZD_CHK_ALL, 0 ) == 0 )
        {
            continue;
        }

        if ( (int)HZD_GetOnlineHazard() < 0 )
        {
            seg = HZD_GetOnlineHazard();

            to.vx = -( ( seg->p1.z - seg->p2.z ) * -seg->p1.h );
            to.vy = 0;
            to.vz = ( seg->p1.x - seg->p2.x ) * -seg->p1.h;
        }
        else
        {
            floor = HZD_GetOnlineHazard();

            to.vx = ( floor->p2.y - floor->p3.y ) *
                    ( floor->p1.z - floor->p2.z ) -
                    ( floor->p2.z - floor->p3.z ) *
                    ( floor->p1.y - floor->p2.y );

            to.vy = ( floor->p2.z - floor->p3.z ) *
                    ( floor->p1.x - floor->p2.x ) -
                    ( floor->p2.x - floor->p3.x ) *
                    ( floor->p1.z - floor->p2.z );

            to.vz = ( floor->p2.x - floor->p3.x ) *
                    ( floor->p1.y - floor->p2.y ) -
                    ( floor->p2.y - floor->p3.y ) *
                    ( floor->p1.x - floor->p2.x );
        }

        /* to holds the surface normal now - convert it to a rotation */
        vec.vx = -ratan2( to.vy,
                          SquareRoot0( ( to.vx * to.vx ) +
                                       ( to.vz * to.vz ) ) );
        vec.vy = ratan2( to.vx, to.vz );
        vec.vz = 0;

        lpAct->verts[ i * 4 + 0 ].vx = -( size >> 1 );
        lpAct->verts[ i * 4 + 0 ].vy = -( size >> 1 );
        lpAct->verts[ i * 4 + 1 ].vx = -( size >> 1 );
        lpAct->verts[ i * 4 + 1 ].vy = ( size >> 1 );
        lpAct->verts[ i * 4 + 2 ].vx = ( size >> 1 );
        lpAct->verts[ i * 4 + 2 ].vy = -( size >> 1 );
        lpAct->verts[ i * 4 + 3 ].vx = ( size >> 1 );
        lpAct->verts[ i * 4 + 3 ].vy = ( size >> 1 );

        HZD_GetOnlinePoint( &to );

        DG_SetPos2( &to, &vec );
        DG_PutVector( lpAct->verts + i * 4, lpAct->verts + i * 4, 4 );
    }

    // Dead code that messes up the codegen :)
    {
        struct { int x; } a, b;

        if ( ( a.x * 2 ) & 1 )
        {
            if ( ( b.x * 2 ) & 1 )
            {
                GetMatrix( 0, 0, 0 );
            }
        }
    }

    return lpAct;
}

static void Act( LPBLOODHZDACT lpAct )
{
    GM_SetCurrentMap( lpAct->map );
}

static void Die( LPBLOODHZDACT lpAct )
{
    int i;

    for ( i = 0; i < 5; i++ )
    {
        GM_FreePrim( lpAct->prims[ i ] );
    }
}
