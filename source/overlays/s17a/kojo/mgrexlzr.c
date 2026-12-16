#include <string.h>
#include <stdlib.h>

#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

typedef struct tagMGREXLZRACT
{
    GV_ACT          actor;              /* 0x000 */
    int             map;                /* 0x020 */
    MATRIX         *world;              /* 0x024 */
    SVECTOR         start;              /* 0x028 */
    SVECTOR         end;                /* 0x030 */
    OBJECT_NO_ROTS  object;             /* 0x038 */
    MATRIX          light[ 2 ];         /* 0x05C */
    int             frame;              /* 0x09C */
    SVECTOR         verts[ 144 ];       /* 0x0A0 */
    u_char          vindices[ 224 ];    /* 0x520 */
    SVECTOR         normals[ 8 ];       /* 0x600 */
    u_char          nindices[ 224 ];    /* 0x640 */
    u_char          texcoords[ 448 ];   /* 0x720 */
    u_short         materials[ 56 ];    /* 0x8E0 */
    int             count;              /* 0x950 */
} MGREXLZRACT, *PMGREXLZRACT, *LPMGREXLZRACT;                             /* 0x954 */

/* model of the REX laser; the mesh pointers are set from the work */
DG_DEF s17a_800C365C = {
    1,                                  /* n_models */
    1,                                  /* n_x_models */
    -32000, -32000, -32000,             /* lx, ly, lz */
     32000,  32000,  32000,             /* ux, uy, uz */
    {
        {
            0x403,                      /* flag */
            56,                         /* n_faces */
            -32000, -32000, -32000,     /* lx, ly, lz */
             32000,  32000,  32000,     /* ux, uy, uz */
            0, 0, 0,                    /* tx, ty, tz */
            -1,                         /* parent */
            -1,                         /* extend */
            72,                         /* n_verts */
            NULL,                       /* verts */
            NULL,                       /* vindices */
            8,                          /* n_norms */
            NULL,                       /* norms */
            NULL,                       /* nindices */
            NULL,                       /* uvs */
            NULL,                       /* texids */
            0                           /* pad0 */
        }
    }
};

void  s17a_800D6824( LPMGREXLZRACT lpAct );
void  s17a_800D6A2C( LPMGREXLZRACT lpAct );
void *s17a_800D6480( MATRIX *world );

void *s17a_800D6480( MATRIX *world )
{
    LPMGREXLZRACT lpAct;
    DG_OBJS  *objs;
    SVECTOR   origin;
    u_char   *indices;
    u_char   *nidx;
    u_char   *tex;
    short    *materials;
    SVECTOR  *np;
    int       i;
    int       j;
    int       n;
    int       angle;
    int       step;
    u_short   mname;

    lpAct = GV_NewActor( GV_ACTOR_USER, sizeof( MGREXLZRACT ) );
    if ( lpAct == NULL )
    {
        return NULL;
    }

    GV_SetNamedActor( &lpAct->actor, s17a_800D6824, s17a_800D6A2C,
                      "mgrexlzr.c" );

    lpAct->count = 8;
    lpAct->world = world;
    lpAct->map   = GM_CurrentMap;

    s17a_800C365C.models[ 0 ].verts    = lpAct->verts;
    s17a_800C365C.models[ 0 ].norms    = lpAct->normals;
    s17a_800C365C.models[ 0 ].nindices = lpAct->nindices;
    s17a_800C365C.models[ 0 ].uvs      = lpAct->texcoords;
    s17a_800C365C.models[ 0 ].vindices = lpAct->vindices;
    s17a_800C365C.models[ 0 ].texids   = lpAct->materials;

    indices = lpAct->vindices;

    for ( i = 0; i < 7; i++ )
    {
        n = i * 9;
        for ( j = 8; j > 0; j-- )
        {
            *indices++ = n;
            *indices++ = n + 9;
            *indices++ = n + 10;
            *indices++ = n + 1;
            n++;
        }
    }

    DG_SetPos( world );

    memset( &origin, 0, sizeof( SVECTOR ) );
    DG_PutVector( &origin, &origin, 1 );

    for ( i = 144; i > 0; i-- )
    {
        lpAct->verts[ i ] = origin;
    }

    materials = (short *)lpAct->materials;
    for ( i = 56; i > 0; i-- )
    {
        *materials++ = 0xBFE8;
    }

    {
        int level;
        int prev;
        int uv;
        int last;

        tex   = lpAct->texcoords;
        level = 0;

        for ( i = 0; i < 7; i++ )
        {
            prev  = level;
            level = ( ( i + 1 ) * 255 ) / 7;
            uv    = 0;
            for ( j = 0; j < 8; j++ )
            {
                last = uv;
                uv   = ( ( j + 1 ) * 255 ) / 8;

                tex[ 0 ] = prev;
                tex[ 1 ] = last;
                tex[ 2 ] = level;
                tex[ 3 ] = last;
                tex[ 4 ] = level;
                tex[ 5 ] = uv;
                tex[ 6 ] = prev;
                tex[ 7 ] = uv;
                tex += 8;
            }
        }
    }

    nidx = lpAct->nindices;
    for ( i = 0; i < 7; i++ )
    {
        for ( j = 8; j > 0; j-- )
        {
            *nidx++ = i;
            *nidx++ = i + 1;
            *nidx++ = i + 1;
            *nidx++ = i;
        }
    }

    np    = lpAct->normals;
    angle = 0;
    step  = 0x80;
    for ( i = 8; i > 0; i-- )
    {
        np->vx = rcos( angle );
        np->vy = rsin( angle );
        angle += step;
        np++;
    }

    lpAct->object.flag = 0x15D;

    lpAct->light[ 0 ].m[ 0 ][ 0 ] = 0x1000;
    lpAct->light[ 1 ].m[ 0 ][ 0 ] = 0x800;
    lpAct->light[ 1 ].m[ 1 ][ 0 ] = 0x800;
    lpAct->light[ 1 ].m[ 2 ][ 0 ] = 0x800;
    lpAct->light[ 0 ].m[ 0 ][ 1 ] = 0;
    lpAct->light[ 0 ].m[ 0 ][ 2 ] = 0;

    lpAct->object.light    = lpAct->light;
    lpAct->object.map_name = GM_CurrentMap;

    objs = DG_MakeObjs( &s17a_800C365C, lpAct->object.flag, 0 );
    lpAct->object.objs = objs;
    DG_QueueObjs( objs );

    mname = lpAct->object.map_name;
    lpAct->object.objs->group_id        = mname;
    lpAct->object.objs->world           = DG_ZeroMatrix;
    lpAct->object.objs->light           = lpAct->light;
    lpAct->object.objs->objs[ 0 ].raise = 1000;
    lpAct->object.objs->flag           |= DG_FLAG_INVISIBLE;

    return lpAct;
}

void s17a_800D6824( LPMGREXLZRACT lpAct )
{
    MATRIX   mat;
    SVECTOR  offset;
    SVECTOR *spad;
    SVECTOR *verts;
    int      i;
    int      dx;
    int      dy;
    int      dz;

    lpAct->count--;
    if ( lpAct->count < 0 )
    {
        lpAct->object.objs->flag &= ~DG_FLAG_INVISIBLE;
    }

    DG_SetPos( lpAct->world );

    memset( &lpAct->start, 0, sizeof( SVECTOR ) );
    DG_PutVector( &lpAct->start, &lpAct->start, 1 );

    DG_SetPos( lpAct->world );

    memset( &offset, 0, sizeof( SVECTOR ) );
    offset.vz = 30000;
    DG_MovePos( &offset );

    ReadRotMatrix( &mat );

    memset( &lpAct->end, 0, sizeof( SVECTOR ) );
    DG_PutVector( &lpAct->end, &lpAct->end, 1 );

    DG_SetPos( lpAct->world );

    lpAct->frame = ( lpAct->frame + 7 ) & 7;

    verts = &lpAct->verts[ lpAct->frame * 9 ];
    lpAct->object.objs->def->models[ 0 ].verts = verts;

    spad = (SVECTOR *)0x1F800000;

    dx = ( lpAct->start.vx - lpAct->end.vx ) / 8;
    dy = ( lpAct->start.vy - lpAct->end.vy ) / 8;
    dz = ( lpAct->start.vz - lpAct->end.vz ) / 8;

    *spad = lpAct->end;

    for ( i = 9; i > 0; i-- )
    {
        verts[ 0 ]  = *spad;
        verts[ 72 ] = *spad;
        verts++;

        spad->vx += dx;
        spad->vy += dy;
        spad->vz += dz;
    }
}

void s17a_800D6A2C( LPMGREXLZRACT lpAct )
{
    GM_FreeObject( (OBJECT *)&lpAct->object );
}
