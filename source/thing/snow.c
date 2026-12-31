#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"

/*---------------------------------------------------------------------------*/

typedef struct _SNOWFLAKE {
    SVECTOR  pos;
    SVECTOR  f8;
    SVECTOR  rot;
    SVECTOR  f18;
    DG_PRIM *prim;
    SVECTOR  vecs[32];
} SNOWFLAKE;

typedef struct _Work {
    GV_ACT    actor;
    SVECTOR   min;
    SVECTOR   max;
    SVECTOR   f30;
    SVECTOR   f38;
    int       n_flakes;
    int       f44;
    SNOWFLAKE flakes[32];
    int       colors[32];
    int       f2548;
    int       f254C;
    int       f2550;
    int       f2554;
    GV_MSG   *msgs;
} Work;

/*---------------------------------------------------------------------------*/

static SVECTOR snow_svec_800C3854 = { -5000, 0, -10000, 0 };
static SVECTOR snow_svec_800C385C = { 5000, 8000, 10000, 0 };
static SVECTOR snow_svec_800C3864 = { 0, -50, 0, 0 };
static RECT    snow_rect_800C386C = { 0, 0, 2, 2 };

static void Snow_800C5234( TILE *packs, int n_packs, int *colors )
{
    while ( --n_packs >= 0 ){
        LSTORE( *colors++, &packs->r0 );
        packs++;
    }
}

static void Snow_800C5260( int *colors, int n_colors )
{
    TILE tile;
    int  code;
    int  shade;

    setTile( &tile );
    code = LLOAD( &tile.r0 ) & RGBA_A_MASK;

    while ( --n_colors >= 0 ){
        shade = GV_RandU( 128 ) + 128;
        *colors++ = code | (shade / 2) | ((shade / 2) << 8) | (shade << 16);
    }
}

static void Snow_800C52F0( TILE *packs1, TILE *packs2, int n_packs, int *colors )
{
    int rnd;

    while ( --n_packs >= 0 ){
        rnd = GV_RandU( 2 ) + 1;

        setTile( packs1 );
        LSTORE( *colors, &packs1->r0 );
        setWH( packs1, rnd, rnd );

        setTile( packs2 );
        LSTORE( *colors, &packs2->r0 );
        setWH( packs2, rnd, rnd );

        packs1++;
        packs2++;
        colors++;
    }
}

static void Snow_800C53A0( SVECTOR *dst, int x0, int x1, int y0, int y1, int z0, int z1 )
{
    dst->vx = ((rand() & 0xFF) * (x1 - x0)) / 256 + x0;
    dst->vy = ((rand() & 0xFF) * (y1 - y0)) / 256 + y0;
    dst->vz = ((rand() & 0xFF) * (z1 - z0)) / 256 + z0;
}

static void Snow_800C547C( SVECTOR *dst, SVECTOR *src, SVECTOR *scale )
{
    dst->vx = src->vx + ((rand() & 0xFF) * scale->vx) / 256;
    dst->vy = src->vy + ((rand() & 0xFF) * scale->vy) / 256;
    dst->vz = src->vz + ((rand() & 0xFF) * scale->vz) / 256;
}

static void Snow_800C5544( Work *work, SNOWFLAKE *flake, int arg2, SVECTOR *target )
{
    SVECTOR  wind;
    int      s0;
    SVECTOR *vec;
    int      i;

    Snow_800C53A0( &flake->pos,
        work->min.vx, work->max.vx,
        work->min.vy, work->max.vy,
        work->min.vz, work->max.vz );

    if ( arg2 != 0 ){
        switch ( work->f44 ){
        case 0:
            flake->pos.vx = work->max.vx;
            break;
        case 1:
            flake->pos.vx = work->min.vx;
            break;
        case 2:
            flake->pos.vy = work->max.vy;
            break;
        case 3:
            flake->pos.vy = work->min.vy;
            break;
        case 4:
            flake->pos.vz = work->max.vz;
            break;
        case 5:
            flake->pos.vz = work->min.vz;
            break;
        }
    }

    GV_AddVec3( target, &flake->pos, &flake->pos );
    Snow_800C53A0( &flake->f18, -8, 8, -8, 8, -8, 8 );

    flake->rot = DG_ZeroVector;

    if ( GM_lpsvectWind != NULL ){
        if ( work->f2548 == 1 ){
            wind = *GM_lpsvectWind;

            if ( wind.vx < 0 ) wind.vx = -wind.vx;
            if ( wind.vy < 0 ) wind.vy = -wind.vy;
            if ( wind.vz < 0 ) wind.vz = -wind.vz;

            s0 = 2;
            if ( wind.vx >= wind.vy ){
                if ( wind.vz <= wind.vx ){
                    s0 = 0;
                    wind.vz = wind.vx;
                }
            }
            else if ( wind.vz <= wind.vy ){
                s0 = 1;
                wind.vz = wind.vy;
            }

            Snow_800C53A0( &flake->pos,
                work->min.vx / 2, work->max.vx / 2,
                work->min.vy / 2, work->max.vy / 2,
                work->min.vz / 2, work->max.vz / 2 );

            switch ( s0 * 2 + (wind.vz > 0) ){
            case 0:
                flake->pos.vx = work->min.vx;
                break;
            case 1:
                flake->pos.vx = work->max.vx;
                break;
            case 2:
                flake->pos.vy = work->min.vy;
                break;
            case 3:
                flake->pos.vy = work->max.vy;
                break;
            case 4:
                flake->pos.vz = work->min.vz;
                break;
            case 5:
                flake->pos.vz = work->max.vz;
                break;
            }
        }

        Snow_800C547C( &flake->f8, GM_lpsvectWind, &work->f38 );
        GV_AddVec3( GM_lpsvectWind, &work->f38, &flake->f8 );
    } else {
        Snow_800C547C( &flake->f8, &work->f30, &work->f38 );
        GV_AddVec3( &work->f30, &work->f38, &flake->f8 );
    }

    vec = flake->vecs;
    for ( i = 32; i > 0; i-- ){
        Snow_800C53A0( vec, -3000, 3000, -3000, 3000, -3000, 3000 );
        vec++;
    }
}

static void Snow_800C592C( Work *work )
{
    int     n_msgs;
    GV_MSG *msg;

    n_msgs = GV_ReceiveMessage( GV_StrCode( "雪" ), &work->msgs );
    if ( n_msgs <= 0 ) return;

    msg = work->msgs;
    while ( --n_msgs >= 0 ){
        switch ( msg->message[0] ){
        case HASH_ON:
            work->f2554 = 1;
            break;
        case HASH_OFF:
            work->f2554 = 0;
            break;
        default:
            work->f2550 = msg->message[0];
            break;
        }

        msg++;
    }
}

static int Snow_800C59C8( Work *work, SNOWFLAKE *flake )
{
    SVECTOR  target;
    SVECTOR  scaled;
    SVECTOR  front;
    SVECTOR *targetp;
    int      diff;

    GV_SubVec3( &GM_RenderCamera.target, &GM_RenderCamera.position, &front );
    GV_LenVec3( &front, &scaled, GV_VecLen3( &front ), work->f2550 );
    GV_AddVec3( &GM_RenderCamera.position, &scaled, &target );

    targetp = &target;

    diff = flake->pos.vx - targetp->vx;
    if ( diff >= (work->min.vx - 1000) && diff <= (work->max.vx + 1000) ){
        diff = flake->pos.vy - targetp->vy;
        if ( diff >= (work->min.vy - 1000) && diff <= (work->max.vy + 1000) ){
            diff = flake->pos.vz - targetp->vz;
            if ( diff >= (work->min.vz - 1000) && diff <= (work->max.vz + 1000) ){
                return 0;
            }
        }
    }

    Snow_800C5544( work, flake, 1, targetp );
    return 1;
}

static void Act( Work *work )
{
    SNOWFLAKE *flake;
    int        n_flakes;

    if ( GM_lpsvectWind == NULL ){
        work->f2548 = 0;
    }
    else if ( work->f2548 != 1 ){
        work->f2548 = 1;
    }

    flake = work->flakes;

    Snow_800C592C( work );

    n_flakes = work->n_flakes;

    while ( n_flakes > 0 ){
        if ( work->f2554 == 0 ){
            DG_InvisiblePrim( flake->prim );
            flake++;
        } else {
            DG_VisiblePrim( flake->prim );

            if ( !Snow_800C59C8( work, flake ) ){
                GV_AddVec3( &flake->pos, &flake->f8, &flake->pos );
                GV_AddVec3( &flake->rot, &flake->f18, &flake->rot );
            }

            DG_SetPos2( &flake->pos, &flake->rot );

            if ( work->f254C != 0 ){
                Snow_800C5234( flake->prim->packs[GV_Clock], 32, work->colors );
            }

            DG_PutPrim( flake->prim );
            flake++;
        }

        n_flakes--;
    }
}

static void Die( Work *work )
{
    int        n_flakes;
    SNOWFLAKE *flake;

    n_flakes = work->n_flakes;
    flake = work->flakes;

    while ( n_flakes > 0 ){
        GM_FreePrim( flake->prim );

        n_flakes--;
        flake++;
    }
}

static void GetOptions( Work *work )
{
    char *opt;
    int n_flakes;
    int x, y, z;
    int var_a2;

    work->min = snow_svec_800C3854;
    work->max = snow_svec_800C385C;
    work->f30 = snow_svec_800C3864;
    work->f38 = DG_ZeroVector;

    work->n_flakes = 32;

    opt = GCL_GetOption( 'l' );
    if ( opt != NULL ){
        GCL_StrToSV( opt, (short *)&work->min );
    }

    opt = GCL_GetOption( 'h' );
    if ( opt != NULL ){
        GCL_StrToSV( opt, (short *)&work->max );
    }

    opt = GCL_GetOption( 's' );
    if ( opt != NULL ){
        GCL_StrToSV( opt, (short *)&work->f30 );
    }

    opt = GCL_GetOption( 'w' );
    if ( opt != NULL ){
        GCL_StrToSV( opt, (short *)&work->f38 );
    }

    opt = GCL_GetOption( 'n' );
    if ( opt != NULL ){
        n_flakes = GCL_StrToInt( opt );

        if ( n_flakes <= 0 ) n_flakes = 1;
        if ( n_flakes > 1024 ) n_flakes = 1024;

        work->n_flakes = (n_flakes + 31) / 32;
    }

    work->f2550 = 6000;
    if ( GCL_GetOption( 'c' ) ){
        work->f2550 = GCL_StrToInt( GCL_NextStr() );
    }

    if ( GCL_GetOption( 'f' ) ){
        work->f254C = GCL_StrToInt( GCL_NextStr() );
    }

    x = work->f30.vx;
    y = work->f30.vy;
    z = work->f30.vz;

    if ( x < 0 ) x = -x;
    if ( y < 0 ) y = -y;
    if ( z < 0 ) z = -z;

    var_a2 = 2;
    if ( x >= y ){
        if ( x >= z ){
            var_a2 = 0;
            z = x;
        }
    }
    else if ( y >= z ){
        var_a2 = 1;
        z = y;
    }

    work->f44 = var_a2 * 2 + (z > 0);
}

static int GetResources( Work *work, int map )
{
    SNOWFLAKE *flake;
    int        n_flakes;
    DG_PRIM   *prim;

    GM_CurrentMap = map;

    Snow_800C5260( work->colors, 32 );

    flake = work->flakes;
    for ( n_flakes = work->n_flakes; n_flakes > 0; n_flakes-- ){
        prim = GM_MakePrim( DG_PRIM_RECTANGLE | DG_PRIM_TILE, 32, flake->vecs, &snow_rect_800C386C );
        flake->prim = prim;
        if ( prim == NULL ){
            return -1;
        }

        Snow_800C52F0( prim->packs[0], prim->packs[1], 32, work->colors );
        Snow_800C5544( work, flake, 0, &GM_WhereList[0]->mov );

        flake++;
    }

    work->f2554 = 1;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewSnow( int name, int where, int argc, char **argv )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof( Work ) );
    if ( work != NULL ){
        GetOptions( work );
        GV_SetNamedActor( &work->actor, Act, Die, "snow.c" );
        if ( GetResources( work, where ) < 0 ){
            GV_DestroyActor( &work->actor );
            return NULL;
        }
    }
    return (void *)work;
}
