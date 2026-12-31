#include "plasma_h.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*----------------------------------------------------------------*/

typedef struct _Work {
    GV_ACT   actor;
    int      map;
    char     pad1[4];
    DG_PRIM *prim;
    int      terminal_len;
    SVECTOR  pos[17];
    SVECTOR  vertices[68];
    SVECTOR  pos_terminal[2];
    SVECTOR  terminal_rot;
    int      ang_l[17];
    int      len_g[17];
    int      len_l[17];
    int      time;
    int      time_max;
} Work;

/*----------------------------------------------------------------*/

static int DirVecXY( SVECTOR *from, SVECTOR *to, SVECTOR *rot )
{
    int dx, dy, dz;
    int dis;
    int vec_vx, vec_vy, vec_vz;

    dx = (from->vx - to->vx) / 16;
    dy = (from->vy - to->vy) / 16;
    dz = (from->vz - to->vz) / 16;
    dis = SquareRoot0( dx * dx + dy * dy + dz * dz ) * 16;
/***** BEGIN MEMLEAK *****/

    vec_vx  = (long)(to->vx - from->vx);
    vec_vy  = (long)(to->vy - from->vy);
    vec_vz  = (long)(to->vz - from->vz);
    rot->vy = ( 4095 & ratan2( vec_vx, vec_vz ) ) ;
    rot->vx = ( 4095 & ratan2( dis, vec_vy ) ) ;
    rot->vz = 0;

    return  dis;

}

/*----------------------------------------------------------------*/
static void InitPacks( Work *work, POLY_FT4 *packs, int n_packs, DG_TEX *tex )
{
    while ( -- n_packs >= 0 ) {
        setPolyFT4( packs ) ;
        setSemiTrans( packs, 1 ) ;
        setRGB0( packs, 100, 100, 250 );
        DG_SetPacketTexture4( packs, tex ) ;
        packs->tpage|=1<<5; /* 半透明属性を設定(libgpu.hを参照) */
        packs ++ ;
    }
}

static void PlasmaEdgeInit( Work *work, SVECTOR *pos1, SVECTOR *pos2 )
{
    int limit;

    work->pos_terminal[0] = *pos1;
    work->pos_terminal[1] = *pos2;
    work->terminal_len=DirVecXY( &work->pos_terminal[0], &work->pos_terminal[1], &work->terminal_rot );

    limit=work->terminal_len/4;
    work->ang_l[0]  = GV_RandU(4096);
    work->ang_l[4]  = GV_RandU(512);
    work->len_g[4]  = GV_RandU(1024);
    work->len_l[4]  = (limit * GV_RandU(4096)) / 4096;
    work->ang_l[8]  = work->ang_l[4] + GV_RandS(512);
    work->len_g[8]  = GV_RandU(1024) + 1024;
    work->len_l[8]  = (limit * 2 * GV_RandU(4096)) / 4096;
    work->ang_l[12] = work->ang_l[8] + GV_RandS(512);
    work->len_g[12] = GV_RandU(1024) + 2048;
    work->len_l[12] = (limit * GV_RandU(4096)) / 4096;
    work->ang_l[16] = work->ang_l[12] + GV_RandS(512);
/***** END MEMLEAK *****/

    if ( work->len_g[8] < work->len_g[4] ){
        work->len_g[4] = work->len_g[8];
    }

    if ( work->len_g[12] < work->len_g[4] ){
        work->len_g[4] = work->len_g[12];
    }

    if ( work->len_g[12] < work->len_g[8] ){
        work->len_g[8] = work->len_g[12];
    }

    work->pos[0] = work->pos_terminal[0];
    work->pos[16] = work->pos_terminal[1];
    work->len_g[0] = 0;
    work->len_g[16] = 4096;
    work->len_l[0] = 0;
    work->len_l[16] = 0;
}

static void s08a_plasma_h_800D13B4( Work *work )
{
    int limit;
    int tmp;

    limit = work->terminal_len / 4;

    work->ang_l[0] += GV_RandS(128);
    work->ang_l[4] += GV_RandS(64);
    work->len_g[4] += GV_RandS(32);
    work->len_l[4] += GV_RandS(32);

    if ( work->len_l[4] < 0 ){
        work->len_l[4] = 0;
    }

    if ( work->len_l[4] > limit ){
        work->len_l[4] = limit;
    }

    work->ang_l[8] += GV_RandS(64);

    if ( work->ang_l[8] > (work->ang_l[4] + 512) ){
        work->ang_l[8] = work->ang_l[4] + GV_RandS(512);
    }

    if ( work->ang_l[8] < (work->ang_l[4] - 512) ){
        work->ang_l[8] = work->ang_l[4] + GV_RandS(512);
    }

    work->len_g[8] += GV_RandS(32);
    work->len_l[8] += GV_RandS(64) + 16;

    if ( work->len_l[8] < 0 ){
        work->len_l[8] = 0;
    }

    if ( work->len_l[8] > limit ){
        work->len_l[8] = limit;
    }

    work->ang_l[12] += GV_RandS(64);

    if ( work->ang_l[12] > (work->ang_l[8] + 512) ){
        work->ang_l[12] = work->ang_l[8] + GV_RandS(512);
    }

    if ( work->ang_l[12] < (work->ang_l[8] - 512) ){
        work->ang_l[12] = work->ang_l[8] + GV_RandS(512);
    }

    work->len_g[12] += GV_RandS(32);
    work->len_l[12] += GV_RandS(32);

    if ( work->len_l[12] < 0 ){
        work->len_l[12] = 0;
    }

    if ( work->len_l[12] > (limit * 2) ){
        work->len_l[12] = limit * 2;
    }

    if ( work->len_g[8] < work->len_g[4] ){
        tmp = work->len_g[4];
        work->len_g[4] = work->len_g[8];
        work->len_g[8] = tmp;
    }

    if ( work->len_g[12] < work->len_g[4] ){
        tmp = work->len_g[4];
        work->len_g[4] = work->len_g[12];
        work->len_g[12] = tmp;
    }

    if ( work->len_g[12] < work->len_g[8] ){
        tmp = work->len_g[8];
        work->len_g[8] = work->len_g[12];
        work->len_g[12] = tmp;
    }
}

static void s08a_plasma_h_800D1638( Work *work, int index, int step )
{
    int prev, next;

    prev = index - step;
    next = index + step;
    work->len_g[index] = work->len_g[prev] + (work->len_g[next] - work->len_g[prev]) * 3 / 4;
    work->len_l[index] = work->len_l[prev] + (work->len_l[next] - work->len_l[prev]) / 2;
    work->ang_l[index] = work->ang_l[prev] + (work->ang_l[next] - work->ang_l[prev]) / 2;
}

static void Act( Work *work )
{
    SVECTOR pos, rot;
    SVECTOR prev1, prev2;
    int i;
    int len;
    int *len_g, *len_l, *ang_l;
    SVECTOR *point, *iter;

    GM_SetCurrentMap( work->map );

    if ( work->time > work->time_max ){
        GV_DestroyActor( work );
    }

    work->time++;

    s08a_plasma_h_800D13B4( work );

    s08a_plasma_h_800D1638( work, 2, 2 );
    s08a_plasma_h_800D1638( work, 6, 2 );
    s08a_plasma_h_800D1638( work, 10, 2 );
    s08a_plasma_h_800D1638( work, 14, 2 );

    for ( i = 0; i < 8; i++ ){
        s08a_plasma_h_800D1638(work, i * 2 + 1, 1);
    }

    rot.vx = 0;
    rot.vz = 0;
    pos.vx = 0;

    point = work->pos;

    len_g = work->len_g;
    len_l = work->len_l;
    ang_l = work->ang_l;

    for ( i = 0; i < 17; i++, point++, len_g++, len_l++, ang_l++ ){
        pos.vy = (*len_g * work->terminal_len) / 4096;
        pos.vz = *len_l;
        rot.vy = *ang_l;
        DG_SetPos2( &DG_ZeroVector, &rot );
        DG_PutVector( &pos, point, 1 );
    }

    DG_SetPos2( &work->pos_terminal[0], &work->terminal_rot );
    DG_PutVector( work->pos, work->pos, 17 );

    len = work->terminal_len / 128;
    pos.vx = len + GV_RandS(16);
    pos.vy = len + GV_RandS(16);
    pos.vz = len;

    iter = work->pos + 1;
    point = work->vertices;

    prev1 = work->pos[0];
    GV_AddVec3( work->pos, &pos, &prev2 );

    for ( i = 0; i < 16; i++, iter++ ){
        *point++ = prev1;
        *point = *iter;
        prev1 = *point++;
        *point++ = prev2;
        GV_AddVec3( iter, &pos, point );
        prev2 = *point++;
    }
}

static void Die( Work *work )
{
    GM_FreePrim( work->prim );
}

static int InitPrim( Work *work )
{
    DG_TEX  *tex;
    DG_PRIM *prim;

    tex = DG_GetTexture( GV_StrCode( "plasma" ) );
    if ( tex == NULL ) return -1;

    work->prim = prim = GM_MakePrim( DG_PRIM_POLY_FT4, 17, work->vertices, NULL );
    if ( prim == NULL ) return -1;

    DG_RaisePrim( prim, 200 );

    InitPacks( work, prim->packs[0], 17, tex );
    InitPacks( work, prim->packs[1], 17, tex );
    return 0;
}

static int GetResources( Work *work, SVECTOR *start, SVECTOR *end, int time )
{
    work->map = GM_CurrentMap;
    work->time_max = time;

    if ( InitPrim( work ) < 0 ){
        return -1;
    }

    PlasmaEdgeInit( work, start, end );

    work->time = 0;
    return 0;
}

/*----------------------------------------------------------------*/

void *NewPlasmaH( SVECTOR *start, SVECTOR *end, int time )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_PREV, sizeof( Work ) );
    if ( work != NULL ){
        GV_SetNamedActor( work, Act, Die, "plasma_h.c" );

        if ( GetResources( work, start, end, time ) < 0 ){
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}
