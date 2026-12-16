/*
 * s17a_800D4994.c
 *
 * MGS Integral - stage 17a (REX hangar / snowfield)
 *
 * Retail .text range 0x800D4994..0x800D5F88 - the ninjalzr.c module:
 *
 *   800D4994 NewNinjaLaser            DEMO_NINJALASER (0x0041)
 *   800D4DC0 NinjaLaserAct_800D4DC0
 *   800D588C NinjaLaserDie_800D588C
 *   800D58BC NinjaLaser_800D58BC      spark/beam slot allocation
 *   800D5984 NewAwa3_800D5984         "awa_3" bubble burst
 *   800D5D3C Awa3Act_800D5D3C
 *   800D5F50 Awa3Die_800D5F50
 *
 * The two constructors are wired into source/stage/s17a.c as
 *   { 0x0041, (NEWCHARA *)NewNinjaLaser }
 *
 * Notes on retail quirks kept on purpose:
 *  - 0x800D58BC is called from three sites; the second call passes the actor
 *    itself where a MATRIX expects to be passed, and the two DG_SetPos calls
 *    in the timer < 0x1F path pass the actor as well.  Those expressions are
 *    reproduced verbatim (with casts) because that is what retail emits.
 *  - The spark-slot table at 0x1A8 has a stride of 0x21 bytes and 100
 *    entries (0xCE4 bytes); the child handle follows at 0xE8C.
 *  - Both the laser's and the bubble's vertex stores are a flat SVECTOR[28] /
 *    SVECTOR[32]; retail indexes it with an element index (i * 4 + k), which
 *    is what reproduces the per-vertex strength-reduced addresses.
 */

#include <string.h>
#include <stdlib.h>

#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

/* ------------------------------------------------------------------------- */
/*  Ninja laser (ninjalzr.c)                                                  */
/* ------------------------------------------------------------------------- */

#define NL_SLOTS        100
#define NL_SLOT_STRIDE  0x21
#define NL_SLOT_BYTES   ( NL_SLOTS * NL_SLOT_STRIDE )
#define NL_CHILD_OFFSET 0xE8C

typedef struct tagNINJALZRACT
{
    GV_ACT   actor;                 /* 0x000 */
    int      map;                   /* 0x020 */
    DG_PRIM *prims[ 7 ];            /* 0x024 */
    SVECTOR  verts[ 7 * 4 ];        /* 0x040 */
    SVECTOR  sparks[ 7 ];           /* 0x120 */
    int      life[ 7 ];             /* 0x158 */
    int      total;                 /* 0x174 */
    int      size;                  /* 0x178 */
    int      timer;                 /* 0x17C */
    int      sub_timer;             /* 0x180 */
    MATRIX  *world;                 /* 0x184 */
    MATRIX   mat;                   /* 0x188 */
    u_char   slot[ NL_SLOT_BYTES ]; /* 0x1A8 */
    int      child;                 /* 0xE8C */
} NINJALZRACT, *PNINJALZRACT, *LPNINJALZRACT;                       /* 0xE90 */

#define NL_PACK0( lpAct ) \
    ( ( (POLY_FT4 *)( lpAct )->prims[ i ]->packs[ 0 ] ) + 0 )
#define NL_PACK1( lpAct ) \
    ( ( (POLY_FT4 *)( lpAct )->prims[ i ]->packs[ 0 ] ) + 1 )

/* imports from the neighbouring objs of the same overlay */
extern void s01a_object_800D96B8( MATRIX *world, int size, int arg3, int arg4,
                           int arg5, int arg6, int arg7, int arg8, int arg9,
                           void *dst );
extern void *s17a_800D6480( MATRIX *world );

/* sprite descriptor used by the "awa_3" prim (overlay .data) */
RECT s17a_800C35AC = { 50, 50, 100, 100 };

/* actor name, shared with the awa_3 constructor in s17a_800D588C.c */
extern const char s17a_aNinjalzr_800E5A8C[];

void  s17a_800D4DC0( LPNINJALZRACT lpAct );
void  s17a_800D588C( LPNINJALZRACT lpAct );
void  s17a_800D58BC( LPNINJALZRACT lpAct, MATRIX *world, int size, u_char arg3,
                     u_char r, u_char g, u_char time, u_char c1, u_char c2,
                     u_char c3 );
void *s17a_800D5984( MATRIX *world );

void *s17a_800D4994( MATRIX *world, int size, int time )
{
    LPNINJALZRACT lpAct;
    DG_TEX     *tex;
    DG_PRIM    *prim;
    int         i;

    tex = DG_GetTexture( GV_StrCode( "blue_bonbori" ) );
    if ( tex == NULL )
    {
        return NULL;
    }

    lpAct = GV_NewActor( GV_ACTOR_USER, sizeof( NINJALZRACT ) );
    if ( lpAct == NULL )
    {
        return NULL;
    }

    GV_SetNamedActor( &lpAct->actor, s17a_800D4DC0, s17a_800D588C,
                      s17a_aNinjalzr_800E5A8C );

    lpAct->total     = time + 0x1E;
    lpAct->size      = size;
    lpAct->world     = world;
    lpAct->map       = GM_CurrentMap;
    lpAct->timer     = lpAct->total;

    for ( i = 0; i < 7; i++ )
    {
        prim = GM_MakePrim( DG_PRIM_POLY_FT4, 1, &lpAct->verts[ i * 4 ], NULL );
        lpAct->prims[ i ] = prim;

        {
            int u;
            int v;
            int w;
            int h;

            u = tex->off_x;
            w = tex->w;
            v = tex->off_y;
            h = tex->h;

            setUVWH( NL_PACK0( lpAct ), u, v, w, h );
            NL_PACK0( lpAct )->tpage = tex->tpage;
            NL_PACK0( lpAct )->clut  = tex->clut;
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

            setUVWH( NL_PACK1( lpAct ), u, v, w, h );
            NL_PACK1( lpAct )->tpage = tex->tpage;
            NL_PACK1( lpAct )->clut  = tex->clut;
        }

        NL_PACK0( lpAct )->tpage = NL_PACK0( lpAct )->tpage;
        NL_PACK1( lpAct )->tpage = NL_PACK1( lpAct )->tpage;

        setPolyFT4( NL_PACK0( lpAct ) );
        setPolyFT4( NL_PACK1( lpAct ) );

        setRGB0( NL_PACK0( lpAct ), 0, 0, 0 );
        setRGB0( NL_PACK1( lpAct ), 0, 0, 0 );

        setSemiTrans( NL_PACK0( lpAct ), 1 );
        setSemiTrans( NL_PACK1( lpAct ), 1 );
    }

    return lpAct;
}

const char s17a_aNinjalzr_800E5A8C[] = "ninjalzr.c";

void s17a_800D4DC0( LPNINJALZRACT lpAct )
{
    VECTOR  scale;
    SVECTOR vec;
    SVECTOR rot;
    MATRIX  mat;
    MATRIX  mat2;
    int     life_a;
    int     life_b;
    int     i;
    int     num;
    int     timer;
    int     last;
    int     rate;
    int     rate2;

    if ( lpAct->timer <= 0 )
    {
        GV_DestroyActor( lpAct );
        return;
    }

    GM_CurrentMap = lpAct->map;

    if ( --lpAct->sub_timer <= 0 )
    {
        if ( lpAct->child != 0 )
        {
            GV_DestroyActor( (GV_ACT *)lpAct->child );
        }

        lpAct->child = 0;
    }

    for ( i = 0; i < NL_SLOTS; i++ )
    {
        lpAct->slot[ i * NL_SLOT_STRIDE ]--;

        if ( (signed char)lpAct->slot[ i * NL_SLOT_STRIDE ] < 0 )
        {
            lpAct->slot[ i * NL_SLOT_STRIDE ] = 0;
        }
    }

    DG_SetPos( lpAct->world );

    vec.vx = 0x400;
    vec.vy = 0;
    vec.vz = 0;
    DG_RotatePos( &vec );

    vec.vx = 0;
    vec.vy = 0;
    vec.vz = 0x15E;
    DG_MovePos( &vec );

    ReadRotMatrix( &mat );
    ReadRotMatrix( &lpAct->mat );

    i = lpAct->size / 10;

    timer = i >> 1;
    lpAct->mat.t[ 0 ] += ( rand() % i ) - timer;
    lpAct->mat.t[ 1 ] += ( rand() % i ) - timer;
    lpAct->mat.t[ 2 ] += ( rand() % i ) - timer;

    last  = 0x1E;
    timer = lpAct->timer;

    if ( timer >= 0x1F )
    {
        i     = timer - 0x1E;
        rate  = ( 0x7F / i ) & 0xFF;
        rate2 = ( 0xFF / i ) & 0xFF;

        s17a_800D58BC( lpAct, &mat, lpAct->size >> 1, rate, rate, rate2, 6,
                       0, 0, 0 );

        num    = ( ( lpAct->total - lpAct->timer ) * 7 ) /
                 ( lpAct->total - 0x1E );
        life_a = ( ( lpAct->timer - 0x1E ) * 8 ) / ( lpAct->total - 0x1E );
        life_b = ( ( lpAct->timer - 0x1E ) * 7 ) / ( lpAct->total - 0x1E );

        for ( i = 0; i < num; i++ )
        {
            if ( lpAct->life[ i ] == 0 )
            {
                lpAct->sparks[ i ].vx = ( rand() & ( lpAct->size >> 1 ) ) -
                                        ( lpAct->size >> 2 );
                lpAct->sparks[ i ].vy = ( rand() & ( lpAct->size >> 1 ) ) -
                                        ( lpAct->size >> 2 );
                lpAct->sparks[ i ].vz =
                    lpAct->size +
                    ( ( rand() & ( lpAct->size >> 1 ) ) -
                      ( lpAct->size >> 2 ) );

                lpAct->life[ i ] = ( rand() & life_a ) + life_b + 5;

                setRGB0( NL_PACK0( lpAct ), 0x80, 0x80, 0xFF );
                setRGB0( NL_PACK1( lpAct ), 0x76, 0x76, 0xF5 );
            }
            else
            {
                lpAct->sparks[ i ].vx -=
                    lpAct->sparks[ i ].vx / lpAct->life[ i ];
                lpAct->sparks[ i ].vy -=
                    lpAct->sparks[ i ].vy / lpAct->life[ i ];
                lpAct->sparks[ i ].vz -=
                    lpAct->sparks[ i ].vz / lpAct->life[ i ];

                lpAct->life[ i ]--;
            }

            memset( &lpAct->verts[ i * 4 ], 0, 0x20 );

            lpAct->verts[ i * 4 ].vx     = -( lpAct->size >> 5 );
            lpAct->verts[ i * 4 ].vy     = -( lpAct->size >> 5 );
            lpAct->verts[ i * 4 + 1 ].vx = -( lpAct->size >> 5 );
            lpAct->verts[ i * 4 + 1 ].vy = ( lpAct->size >> 5 );
            lpAct->verts[ i * 4 + 2 ].vx = ( lpAct->size >> 5 );
            lpAct->verts[ i * 4 + 2 ].vy = -( lpAct->size >> 5 );
            lpAct->verts[ i * 4 + 3 ].vx = ( lpAct->size >> 5 );
            lpAct->verts[ i * 4 + 3 ].vy = ( lpAct->size >> 5 );

            vec.vx = ( mat.t[ 0 ] - GM_RenderCamera.position.vx ) >>
                     2;
            vec.vz = ( mat.t[ 2 ] - GM_RenderCamera.position.vz ) >>
                     2;
            vec.vy = ( mat.t[ 1 ] - GM_RenderCamera.position.vy ) >>
                     2;

            rot.vx = -ratan2( vec.vy,
                              SquareRoot0( ( vec.vx * vec.vx ) +
                                           ( vec.vz * vec.vz ) ) );
            rot.vy = ratan2( vec.vx, vec.vz );
            rot.vz = 0;

            DG_SetPos2( &DG_ZeroVector, &rot );
            DG_PutVector( &lpAct->verts[ i * 4 ], &lpAct->verts[ i * 4 ], 4 );

            DG_SetPos( &mat );

            vec = lpAct->sparks[ i ];
            DG_PutVector( &vec, &vec, 1 );

            DG_SetPos2( &vec, &DG_ZeroVector );
            DG_PutVector( &lpAct->verts[ i * 4 ], &lpAct->verts[ i * 4 ], 4 );
        }
    }
    else
    {
        if ( timer == last )
        {
            for ( i = 0; i < 7; i++ )
            {
                DG_PRIM *prim;

                prim = lpAct->prims[ i ];

                if ( prim != NULL )
                {
                    DG_DequeuePrim( prim );
                    DG_FreePrim( prim );
                }
            }

            lpAct->sub_timer = 10;
            lpAct->child     = (int)s17a_800D6480( &lpAct->mat );
        }
        else
    {
        if ( timer == 0xA )
        {
            DG_SetPos( &mat );

            vec.vx = 0x400;
            vec.vy = 0;
            vec.vz = 0;
            DG_RotatePos( &vec );

            ReadRotMatrix( &mat2 );

            scale.vx = 0x200;
            scale.vy = 0x200;
            scale.vz = 0x200;
            ScaleMatrix( &mat2, &scale );

            s17a_800D5984( &mat2 );
        }

        if ( lpAct->timer >= 7 )
        {
            i     = last - lpAct->timer;
            rate  = ( 0x7F / i ) & 0xFF;
            rate2 = ( 0xFF / i ) & 0xFF;

            s17a_800D58BC( lpAct, &mat, lpAct->size, rate, rate,
                           rate2, 6, 0, 0, 0 );
        }

        if ( lpAct->timer >= 0xB )
        {
            memset( &vec, 0, sizeof( SVECTOR ) );
            vec.vz = lpAct->size >> 2;
            DG_SetPos( &mat );
            DG_MovePos( &vec );

            ReadRotMatrix( &mat2 );

            i     = last - lpAct->timer;
            rate  = ( 0x5F / i ) & 0xFF;
            rate2 = ( 0xFF / i ) & 0xFF;

            s17a_800D58BC( lpAct, &mat2, lpAct->size >> 1, rate, rate, rate2,
                           6, 0, 0, 0 );
        }

        if ( lpAct->timer >= 0x10 )
        {
            memset( &vec, 0, sizeof( SVECTOR ) );
            vec.vz = lpAct->size >> 1;
            DG_SetPos( &mat );
            DG_MovePos( &vec );

            ReadRotMatrix( &mat2 );

            i     = last - lpAct->timer;
            rate  = ( 0x3F / i ) & 0xFF;
            rate2 = ( 0xFF / i ) & 0xFF;

            s17a_800D58BC( lpAct, &mat2, lpAct->size >> 1, rate, rate, rate2,
                           6, 0, 0, 0 );
        }
        }
    }

    lpAct->timer--;
}

void s17a_800D588C( LPNINJALZRACT lpAct )
{
    if ( lpAct->child != 0 )
    {
        GV_DestroyActor( (GV_ACT *)lpAct->child );
    }
}

void s17a_800D58BC( LPNINJALZRACT lpAct, MATRIX *world, int size, u_char arg3,
                    u_char r, u_char g, u_char time, u_char c1, u_char c2,
                    u_char c3 )
{
    int i;

    for ( i = 0; i < NL_SLOTS; i++ )
    {
        if ( lpAct->slot[ i * NL_SLOT_STRIDE ] == 0 )
        {
            break;
        }
    }

    if ( i >= NL_SLOTS )
    {
        return;
    }

    lpAct->slot[ i * NL_SLOT_STRIDE ] = time + 1;

    s01a_object_800D96B8( world, size, arg3, r, g, time, c1, c2, c3,
                   (u_char *)&lpAct->slot[ i * NL_SLOT_STRIDE ] + 1 );
}

/* ------------------------------------------------------------------------- */
/*  "awa_3" bubble burst (spawned by the laser at its 0x0A frame)             */
/* ------------------------------------------------------------------------- */

typedef struct _Awa3
{
    GV_ACT   actor;             /* 0x000 */
    int      map;               /* 0x020 */
    DG_PRIM *prim;              /* 0x024 */
    SVECTOR  verts[ 32 ];       /* 0x028 */
    SVECTOR  sparks[ 8 ];       /* 0x128 */
    short    r;                 /* 0x168 */
    short    g;                 /* 0x16A */
    short    b;                 /* 0x16C */
    int      count;             /* 0x170 */
} Awa3;                         /* 0x174 */

void  s17a_800D5D3C( Awa3 *lpAct );
void  s17a_800D5F50( Awa3 *lpAct );

void *s17a_800D5984( MATRIX *world )
{
    Awa3     *lpAct;
    DG_TEX   *tex;
    DG_PRIM  *prim;
    POLY_FT4 *pack;
    SVECTOR   s;
    SVECTOR   d;
    SVECTOR   v[ 4 ];
    int       i;
    int       angle;
    short     radius;

    tex = DG_GetTexture( GV_StrCode( "awa_3" ) );
    if ( tex == NULL )
    {
        return NULL;
    }

    lpAct = GV_NewActor( GV_ACTOR_USER, sizeof( Awa3 ) );
    if ( lpAct == NULL )
    {
        return NULL;
    }

    GV_SetNamedActor( &lpAct->actor, s17a_800D5D3C, s17a_800D5F50,
                      s17a_aNinjalzr_800E5A8C );

    lpAct->count = 8;
    lpAct->r     = 0xFF;
    lpAct->g     = 0xFF;
    lpAct->b     = 0xFF;
    lpAct->map   = GM_CurrentMap;

    DG_SetPos( world );

    for ( i = 0; i < 8; i++ )
    {
        angle  = GV_RandU( 0x1000 );
        s.vx   = rcos( angle );
        s.vz   = rsin( angle );
        radius = GV_RandU( 0x100 ) + 0x40;
        s.vx   = s.vx / radius;
        s.vz   = s.vz / radius;
        s.vy   = radius;

        d.vx = GV_RandS( 0x200 );
        d.vy = GV_RandS( 0x200 );
        d.vz = GV_RandS( 0x200 );

        v[ 0 ].vx = s.vx;
        v[ 0 ].vy = s.vy;
        v[ 0 ].vz = s.vz;

        v[ 1 ].vx = s.vx + d.vx;
        v[ 1 ].vy = s.vy + d.vy;
        v[ 1 ].vz = s.vz + d.vz;

        v[ 2 ].vx = s.vx - d.vx;
        v[ 2 ].vy = s.vy - d.vy;
        v[ 2 ].vz = s.vz - d.vz;

        v[ 3 ].vx = s.vx * 4;
        v[ 3 ].vy = s.vy * 4;
        v[ 3 ].vz = s.vz * 4;

        DG_RotVector( v, &lpAct->sparks[ i ], 1 );
        DG_PutVector( v, &lpAct->verts[ i * 4 ], 4 );
    }

    prim = GM_MakePrim( DG_PRIM_POLY_FT4, 8, lpAct->verts, &s17a_800C35AC );
    lpAct->prim = prim;

    pack = (POLY_FT4 *)lpAct->prim->packs[ 0 ];
    for ( i = 0; i < 8; i++ )
    {
        int u;
        int v;
        int w;
        int h;

        setlen( pack, 9 );
        setcode( pack, 0x2E );
        u = tex->off_x;
        w = tex->w;
        v = tex->off_y;
        h = tex->h;
        setUVWH( pack, u, v, w, h );
        pack->tpage = tex->tpage;
        pack->clut = tex->clut;
        pack->tpage |= 0x20;
        setRGB0( pack, 0x7F, 0xFF, 0xFF );
        pack++;
    }

    pack = (POLY_FT4 *)lpAct->prim->packs[ 1 ];
    for ( i = 0; i < 8; i++ )
    {
        int u;
        int v;
        int w;
        int h;

        setlen( pack, 9 );
        setcode( pack, 0x2E );
        u = tex->off_x;
        w = tex->w;
        v = tex->off_y;
        h = tex->h;
        setUVWH( pack, u, v, w, h );
        pack->tpage = tex->tpage;
        pack->clut = tex->clut;
        pack->tpage |= 0x20;
        setRGB0( pack, 0x7F, 0xFF, 0xFF );
        pack++;
    }

    return lpAct;
}

void s17a_800D5D3C( Awa3 *lpAct )
{
    POLY_FT4 *pk;
    short     color[ 3 ];
    int       k;
    int       o;
    int       fade;

    GM_CurrentMap = lpAct->map;

    lpAct->count--;
    if ( lpAct->count <= 0 )
    {
        GV_DestroyActor( lpAct );
        return;
    }

    fade = lpAct->count * 10;

    color[ 0 ] = ( lpAct->r * fade ) / 256;
    color[ 1 ] = ( lpAct->g * fade ) / 256;
    color[ 2 ] = ( lpAct->b * fade ) / 256;

    for ( k = 0, pk = (POLY_FT4 *)lpAct->prim->packs[ GV_Clock ]; k < 8; k++, pk++ )
    {
        o = k * 4;

        lpAct->verts[ o ].vx += lpAct->sparks[ k ].vx;
        lpAct->verts[ o ].vy += lpAct->sparks[ k ].vy;
        lpAct->verts[ o ].vz += lpAct->sparks[ k ].vz;
        lpAct->verts[ o + 1 ].vx += lpAct->sparks[ k ].vx;
        lpAct->verts[ o + 1 ].vy += lpAct->sparks[ k ].vy;
        lpAct->verts[ o + 1 ].vz += lpAct->sparks[ k ].vz;
        lpAct->verts[ o + 2 ].vx += lpAct->sparks[ k ].vx;
        lpAct->verts[ o + 2 ].vy += lpAct->sparks[ k ].vy;
        lpAct->verts[ o + 2 ].vz += lpAct->sparks[ k ].vz;
        lpAct->verts[ o + 3 ].vx += lpAct->sparks[ k ].vx;
        lpAct->verts[ o + 3 ].vy += lpAct->sparks[ k ].vy;
        lpAct->verts[ o + 3 ].vz += lpAct->sparks[ k ].vz;

        pk->r0 = color[ 0 ];
        pk->g0 = color[ 1 ];
        pk->b0 = color[ 2 ];
    }
}

void s17a_800D5F50( Awa3 *lpAct )
{
    DG_PRIM *prim;

    prim = lpAct->prim;
    if ( prim != NULL )
    {
        DG_DequeuePrim( prim );
        DG_FreePrim( prim );
    }
}
