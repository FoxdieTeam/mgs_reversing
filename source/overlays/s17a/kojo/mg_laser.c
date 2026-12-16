#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "anime/animconv/anime.h"
#include "takabe/thing.h"

/* mg_laser.c -- Metal Gear REX laser sight actor.
 * Address range: 0x800E1C48 .. 0x800E2B54 (canonical overlay base 0x800C3208).
 */

#define MG_LASER_PRIM_TYPE ( DG_PRIM_POLY_FT4 | DG_PRIM_RECTANGLE )

#define BODY_FLAG ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                  | DG_FLAG_BOUND | DG_FLAG_ONEPIECE | DG_FLAG_AMBIENT )

typedef struct tagMGLASERACT
{
    GV_ACT         actor;             /* 0x000 */
    int            where;             /* 0x020 */
    u_char         pad_24[ 0x24 ];    /* 0x024 */
    TARGET         target;            /* 0x048 */
    u_char         pad_90[ 0x40 ];    /* 0x090 */
    MATRIX        *root;              /* 0x0D0 */
    SVECTOR        pos2;              /* 0x0D4 */
    SVECTOR        pos1;              /* 0x0DC */
    int            timer;             /* 0x0E4 */
    TARGET         push;              /* 0x0E8 */
    int            count;             /* 0x130 */
    DG_PRIM       *prim1;             /* 0x134 */
    DG_PRIM       *prim2;             /* 0x138 */
    int            color;             /* 0x13C */
    int            index;             /* 0x140 */
    int            fade[ 8 ];         /* 0x144 */
    SVECTOR        points[ 8 ];       /* 0x164 */
    OBJECT_NO_ROTS obj;               /* 0x1A4 */
    MATRIX         light;             /* 0x1C8 */
    MATRIX         field_1E8;         /* 0x1E8 */
    int            index2;            /* 0x208 */
    SVECTOR        verts[ 144 ];      /* 0x20C */
    u_char         vindices[ 0xE0 ];  /* 0x68C */
    SVECTOR        normals[ 8 ];      /* 0x76C */
    u_char         nindices[ 0xE0 ];  /* 0x7AC */
    u_char         texcoords[ 0x1C0 ];/* 0x88C */
    u_short        materials[ 0x3A ]; /* 0xA4C */
} MGLASERACT, *PMGLASERACT, *LPMGLASERACT;

/* data supplied by the overlay data image */
extern MATRIX DG_ZeroMatrix;

u_short        s17a_800C537C[ 2 ] = { 0x5E8B, 0x3223 };
DG_DEF s17a_800C5380 = {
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
SVECTOR        s17a_800C53F8 = { 0, -20000, 0 };
SVECTOR        s17a_800C5400 = { 100, 500, 100 };
SVECTOR        s17a_800C5408 = { 300, 1500, 300 };
RECT           s17a_800C5410 = { 300, 300, 600, 600 };
RECT           s17a_800C5418 = { 500, 500, 1000, 1000 };
SVECTOR s17a_800C5420 = { -854, 0, 0 };
SVECTOR s17a_800C5428 = { 0, -500, 1800 };


extern int            s17a_800E5E30;

extern int            s01a_800E1FCC( SVECTOR *in0, VECTOR *in1, SVECTOR *out, int len );

void s17a_800E1C48( DG_PRIM *prim, DG_TEX *tex );
void s17a_800E1D2C( DG_PRIM *prim, int color );
void s17a_800E1D50( POLY_FT4 *poly, DG_TEX *tex, int count );
void s17a_800E1DE4( DG_PRIM *prim, DG_TEX *tex );
void s17a_800E1E7C( LPMGLASERACT work, int mode );
void s17a_800E1F70( LPMGLASERACT work );
void s17a_800E24B8( LPMGLASERACT work );
int  s17a_800E2528( LPMGLASERACT work, int vital, int side );
int  s17a_800E25B4( LPMGLASERACT work, MATRIX *root, int side, int vital );
void s17a_800E28A4( LPMGLASERACT work, SVECTOR *sv );
void s17a_800E2AF8( MATRIX *root, MATRIX *out );
/*---------------------------------------------------------------------------*/


void s17a_800E1C48( DG_PRIM *prim, DG_TEX *tex )
{
    POLY_FT4 *p0;
    POLY_FT4 *p1;

    p0 = prim->packs[ 0 ];
    p1 = prim->packs[ 1 ];

    setPolyFT4( p0 );
    setSemiTrans( p0, 1 );
    setPolyFT4( p1 );
    setSemiTrans( p1, 1 );
    setRGB0( p0, 0, 0, 0 );
    setRGB0( p1, 0, 0, 0 );

    DG_SetPacketTexture4( p0, tex );
    DG_SetPacketTexture4( p1, tex );

    prim->raise = 1000;
}

void s17a_800E1D2C( DG_PRIM *prim, int color )
{
    POLY_FT4 *p0;
    POLY_FT4 *p1;

    p0 = prim->packs[ 0 ];
    p1 = prim->packs[ 1 ];

    setRGB0( p0, color, color, color );
    setRGB0( p1, color, color, color );
}

void s17a_800E1D50( POLY_FT4 *packs, DG_TEX *tex, int n )
{
    int i;

    for ( i = n - 1; i != -1; i--, packs++ )
    {
        setPolyFT4( packs );
        setSemiTrans( packs, 1 );
        DG_SetPacketTexture4( packs, tex );
        packs->tpage |= 0x60;
        setRGB0( packs, 0, 0, 0 );
    }
}

void s17a_800E1DE4( DG_PRIM *prim, DG_TEX *tex )
{
    s17a_800E1D50( prim->packs[ 0 ], tex, 8 );
    s17a_800E1D50( prim->packs[ 1 ], tex, 8 );

    prim->world = DG_ZeroMatrix;
    prim->raise = 1000;
}

void s17a_800E1E7C( LPMGLASERACT work, int mode )
{
    POLY_FT4 *poly;
    int      *fade;
    int       i;
    int       color;

    poly = work->prim2->packs[ GV_Clock ];
    fade = work->fade;

    if ( mode != 0 )
    {
        work->points[ work->index ] = work->pos1;
        work->fade[ work->index ] = 8;
        work->index++;
        if ( work->index >= 8 )
        {
            work->index = 0;
        }
    }

    for ( i = 8; i > 0; i-- )
    {
        color = *fade;
        if ( color != 0 )
        {
            int c = color * 255;
            if ( c < 0 )
            {
                c += 7;
            }
            c >>= 3;
            setRGB0( poly, c, c, c );
            *fade = *fade - 1;
        }
        else
        {
            setRGB0( poly, 0, 0, 0 );
        }
        fade++;
        poly++;
    }
}

void s17a_800E1F70( LPMGLASERACT work )
{
    SVECTOR  pos;
    SVECTOR  hit;
    SVECTOR  dir;
    SVECTOR  seg;
    SVECTOR  tgt;
    MATRIX   mat;
    VECTOR   vec;
    MAP     *map;
    int      len;
    int      n;
    int      i;
    int      seglen;
    int      found;
    int      mode;
    int      idx;

    switch ( THING_Msg_CheckMessage( 0x3B49, 2, s17a_800C537C ) )
    {
    case 0:
        work->timer = -1;
        break;

    case 1:
        GV_DestroyActor( work );
        return;
    }

    GM_CurrentMap = work->where;
    map = GM_GetMap( work->where );

    if ( work->timer >= 0 )
    {
        s17a_800E2AF8( work->root, &mat );

        work->pos2.vx = mat.t[ 0 ];
        work->pos2.vy = mat.t[ 1 ];
        work->pos2.vz = mat.t[ 2 ];

        DG_SetPos( &mat );

        pos = work->pos2;

        dir.vx = 0;
        dir.vy = -0x3A98;
        dir.vz = 0;

        ApplyRotMatrix( &dir, &vec );

        vec.vx = ( vec.vx << 1 ) + pos.vx;
        vec.vy = ( vec.vy << 1 ) + pos.vy;
        vec.vz = ( vec.vz << 1 ) + pos.vz;

        len = s01a_800E1FCC( &pos, &vec, &hit, 0x7530 );

        n = len / 20000 + 1;

        DG_RotVector( &s17a_800C53F8, &dir, 1 );

        seglen = 0;
        found = 0;

        if ( n > 0 )
        {
            do
            {
                seglen += 20000;

                if ( len < seglen )
                {
                    seg = hit;
                }
                else
                {
                    GV_AddVec3( &pos, &dir, &seg );
                }

                if ( HZD_OnlineHazardCheck( map->hzd, &pos, &seg, 0xF, 0xE ) != 0 )
                {
                    HZD_GetOnlinePoint( &seg );
                    n = 1;
                }

                if ( found == 0 )
                {
                    if ( GM_OnlineTargetCheck( &pos, &seg, map->index, &tgt,
                                               work->target.side ) != 0 )
                    {
                        found = 1;
                    }
                    else
                    {
                        tgt = seg;
                    }
                }

                pos = seg;

                n--;
            } while ( n > 0 );

            seglen -= 20000;
        }

        work->pos1 = seg;

        DG_SetPos( &mat );

        GM_MoveTarget( &work->target, &tgt );
        GM_PowerTarget( &work->target );
        AN_RecoilSmoke( &work->pos1 );

        if ( --work->count <= 0 )
        {
            GM_SeSetMode( &work->pos2, 0xB7, 1 );
            work->count = 7;
        }
    }

    work->index2 = ( work->index2 + 7 ) & 7;

    {
        SVECTOR *v;
        SVECTOR *spad;
        int      dx, dy, dz;

        v = &work->verts[ work->index2 * 9 ];

        work->obj.objs->def->models[ 0 ].verts = v;

        spad = (SVECTOR *)getScratchAddr( 0 );

        dx = ( work->pos2.vx - work->pos1.vx ) / 8;
        dy = ( work->pos2.vy - work->pos1.vy ) / 8;
        dz = ( work->pos2.vz - work->pos1.vz ) / 8;

        *spad = work->pos1;

        for ( idx = 9; idx > 0; idx-- )
        {
            v[ 0 ]  = *spad;
            v[ 72 ] = *spad;
            v++;

            spad->vx += dx;
            spad->vy += dy;
            spad->vz += dz;
        }
    }

    if ( work->timer > 0 )
    {
        work->color = GV_NearSpeed( work->color, 0x80, 0x14 );
        s17a_800E1E7C( work, 1 );
    }
    else
    {
        work->color = GV_NearExp2( work->color, 0 );
        s17a_800E1E7C( work, 0 );
    }

    s17a_800E1D2C( work->prim1, work->color );

    i = GM_PlayerPosition.vx - work->pos1.vx;
    mode = GM_PlayerPosition.vz - work->pos1.vz;

    if ( ABS( i ) < 0x1388 && ABS( mode ) < 0x1388 )
    {
        s17a_800E5E30 = 0x2D;
    }

    work->push.center = work->pos1;

    GM_PushTarget( &work->push );

    if ( --work->timer < -8 )
    {
        GV_DestroyActor( work );
    }
}

void s17a_800E24B8( LPMGLASERACT work )
{
    GM_FreeObject( (OBJECT *)&work->obj );
    GM_FreePrim( work->prim1 );
    GM_FreePrim( work->prim2 );
}

int s17a_800E2528( LPMGLASERACT work, int vital, int side )
{
    GM_SetTarget( &work->target, TARGET_POWER, side, &s17a_800C5400 );
    GM_SetPowerTarget( &work->target, POWER_ONCE, -1, vital, 0, &DG_ZeroVector );
    GM_SetTarget( &work->push, TARGET_PUSH, PLAYER_SIDE, &s17a_800C5408 );

    return 0;
}

int s17a_800E25B4( LPMGLASERACT work, MATRIX *root, int side, int vital )
{
    SVECTOR   sv;
    MATRIX    mat;
    MATRIX   *light;
    SVECTOR  *pos;
    OBJECT_NO_ROTS *obj;
    DG_PRIM  *prim;
    DG_TEX   *tex;
    DG_OBJS  *objs;
    int       flag;
    u_short   map_name;

    s17a_800E2AF8( root, &mat );

    sv.vx = mat.t[ 0 ];
    sv.vy = mat.t[ 1 ];
    sv.vz = mat.t[ 2 ];

    s17a_800E28A4( work, &sv );

    light = &work->light;
    obj = &work->obj;

    obj->flag = flag = BODY_FLAG;
    obj->light = light;
    obj->map_name = GM_CurrentMap;

    objs = DG_MakeObjs( &s17a_800C5380, obj->flag, 0 );

    obj->objs = objs;

    DG_QueueObjs( objs );

    map_name = obj->map_name;
    work->obj.objs->group_id = map_name;
    work->obj.objs->world = DG_ZeroMatrix;
    work->obj.objs->light = light;
    work->obj.objs->objs[ 0 ].raise = 1000;

    pos = &work->pos2;

    prim = (DG_PRIM *)GM_MakePrim( MG_LASER_PRIM_TYPE, 1, pos, &s17a_800C5410 );
    work->prim1 = prim;
    if ( prim == NULL )
    {
        return -1;
    }

    tex = DG_GetTexture( 0xBFE9 );
    s17a_800E1C48( prim, tex );

    prim = (DG_PRIM *)GM_MakePrim( MG_LASER_PRIM_TYPE, 8, work->points, &s17a_800C5418 );
    work->prim2 = prim;
    if ( prim == NULL )
    {
        return -1;
    }

    tex = DG_GetTexture( 0xBFE9 );
    s17a_800E1DE4( prim, tex );

    s17a_800E2528( work, vital, side );

    work->root = root;
    work->where = GM_CurrentMap;

    GM_SeSetMode( pos, 0xB6, 1 );

    work->count = 10;

    return 0;
}

void *s17a_800E27F0( MATRIX *root, int side, int vital, int life )
{
    LPMGLASERACT work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof( MGLASERACT ) );

    if ( work != NULL )
    {
        GV_SetNamedActor( work, s17a_800E1F70, s17a_800E24B8, "mg_laser.c" );

        if ( s17a_800E25B4( work, root, side, vital ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }

        work->timer = life;
    }

    return work;
}

void s17a_800E28A4( LPMGLASERACT work, SVECTOR *sv )
{
    DG_MDL  *mdl;
    SVECTOR *vert;
    SVECTOR *norm;
    u_char  *vp;
    u_char  *nind;
    u_char  *texc;
    u_short *mats;
    int      i, j;
    int      v, v0v, v1v;
    int      u0, u1;
    int      angle;
    short    mat_id;
    int      step;

    mdl = &s17a_800C5380.models[ 0 ];

    mdl->verts = work->verts;
    mdl->norms = work->normals;
    mdl->nindices = work->nindices;
    mdl->uvs = work->texcoords;
    mdl->vindices = work->vindices;
    mdl->texids = work->materials;

    vp = work->vindices;

    for ( i = 0; i < 7; i++ )
    {
        v = i * 9;
        for ( j = 8; j > 0; j-- )
        {
            *vp++ = v;
            *vp++ = v + 9;
            *vp++ = v + 0xA;
            *vp++ = v + 1;
            v++;
        }
    }

    vert = work->verts;

    {
        u_long a;
        u_long b;

        a = ( (u_long *)sv )[ 0 ];
        b = ( (u_long *)sv )[ 1 ];

        for ( j = 0x90; j > 0; j-- )
        {
            ( (u_long *)vert )[ 0 ] = a;
            ( (u_long *)vert )[ 1 ] = b;
            vert++;
        }
    }

    mat_id = -0x4018;
    DG_GetTexture( -0x4018 );

    mats = work->materials;

    for ( j = 0x38; j > 0; j-- )
    {
        *mats++ = mat_id;
    }

    texc = work->texcoords;
    u0 = 0;

    for ( i = 0; i < 7; i++ )
    {
        u1 = u0;
        u0 = ( i + 1 ) * 255 / 7;
        v1v = 0;

        for ( j = 0; j < 8; j++ )
        {
            v0v = v1v;
            v1v = ( j + 1 ) * 255 / 8;

            texc[ 0 ] = u1;
            texc[ 1 ] = v0v;
            texc[ 2 ] = u0;
            texc[ 3 ] = v0v;
            texc[ 4 ] = u0;
            texc[ 5 ] = v1v;
            texc[ 6 ] = u1;
            texc[ 7 ] = v1v;
            texc += 8;
        }
    }

    nind = work->nindices;

    for ( i = 0; i < 7; i++ )
    {
        for ( j = 8; j > 0; j-- )
        {
            *nind++ = i;
            *nind++ = i + 1;
            *nind++ = i + 1;
            *nind++ = i;
        }
    }

    norm = work->normals;
    step = 0x80;
    angle = 0;

    for ( j = 8; j > 0; j-- )
    {
        norm->vx = rcos( angle );
        norm->vy = rsin( angle );
        angle += step;
        norm++;
    }

    work->light.m[ 0 ][ 0 ] = 0x1000;
    work->light.m[ 0 ][ 1 ] = 0;
    work->light.m[ 0 ][ 2 ] = 0;

    work->field_1E8.m[ 0 ][ 0 ] = 0x800;
    work->field_1E8.m[ 1 ][ 0 ] = 0x800;
    work->field_1E8.m[ 2 ][ 0 ] = 0x800;
}

void s17a_800E2AF8( MATRIX *root, MATRIX *out )
{
    MATRIX rot;

    DG_SetPos( root );
    DG_MovePos( &s17a_800C5428 );

    RotMatrix_gte( &s17a_800C5420, &rot );
    MulRotMatrix0( &rot, out );

    SetRotMatrix( out );
    ReadRotMatrix( out );
}
