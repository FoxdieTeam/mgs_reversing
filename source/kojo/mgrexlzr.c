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
#include "strcode.h"

#include "common.h"

/******************************************************************************
 * definitions and typedefs and structures
 */

#define N_VERTS     8

#define DEF_FLAG    (0x1|DG_MODEL_TRANS|DG_MODEL_BOTHFACE)
#define BODY_FLAG   (DG_FLAG_TEXT|DG_FLAG_TRANS|DG_FLAG_SHADE|DG_FLAG_BOUND\
                    |DG_FLAG_ONEPIECE|DG_FLAG_AMBIENT)

typedef struct tagMGREXLZRACT
{
    GV_ACT         actor;
    int            nName;
    MATRIX        *lpWorld;
    SVECTOR        svectStart;
    SVECTOR        svectEnd;
    OBJECT_NO_ROTS body;
    MATRIX         light[2];
    int            nIndex;
    SVECTOR        verts[N_VERTS * 9 * 2];
    u_char         vindices[N_VERTS * 7 * 4];
    SVECTOR        norms[N_VERTS];
    u_char         nindices[N_VERTS * 7 * 4];
    u_char         uvs[N_VERTS * 7 * 8];
    u_short        texids[N_VERTS * 7];
    int            nTime;
} MGREXLZRACT, *PMGREXLZRACT, *LPMGREXLZRACT;

/******************************************************************************
 * functions
 */

static void Act( LPMGREXLZRACT lpAct );
static void Die( LPMGREXLZRACT lpAct );

/******************************************************************************
 * locals
 */

static DG_DEF Def = {
    1,                                  /* n_models */
    1,                                  /* n_x_models */
    -32000, -32000, -32000,             /* lx, ly, lz */
     32000,  32000,  32000,             /* ux, uy, uz */
    {
        {
            DEF_FLAG,                   /* flag */
            N_VERTS * 7,                /* n_faces */
            -32000, -32000, -32000,     /* lx, ly, lz */
             32000,  32000,  32000,     /* ux, uy, uz */
            0, 0, 0,                    /* tx, ty, tz */
            -1,                         /* parent */
            -1,                         /* extend */
            N_VERTS * 9,                /* n_verts */
            NULL,                       /* verts */
            NULL,                       /* vindices */
            N_VERTS,                    /* n_norms */
            NULL,                       /* norms */
            NULL,                       /* nindices */
            NULL,                       /* uvs */
            NULL,                       /* texids */
            0                           /* pad0 */
        }
    }
};

/******************************************************************************
 * publics
 */

void *NewMGRexLaser( MATRIX *lpWorld )
{
    SVECTOR svect1;
    LPMGREXLZRACT lpAct;
    u_char *indices, *uvs, *nindices;
    int i, j, nIndex, nAng, nStep, nU0, nV0, nU1, nV1;
    short *texids;
    SVECTOR *normal;

    lpAct = GV_NewActor( GV_ACTOR_USER, sizeof( MGREXLZRACT ) );
    if ( lpAct == NULL ) return NULL;

    GV_SetNamedActor( &lpAct->actor, Act, Die, "mgrexlzr.c" );

    lpAct->nTime = N_VERTS;
    lpAct->lpWorld = lpWorld;
    lpAct->nName = GM_CurrentMap;

    Def.models[ 0 ].verts = lpAct->verts;
    Def.models[ 0 ].norms = lpAct->norms;
    Def.models[ 0 ].nindices = lpAct->nindices;
    Def.models[ 0 ].uvs = lpAct->uvs;
    Def.models[ 0 ].vindices = lpAct->vindices;
    Def.models[ 0 ].texids = lpAct->texids;

    indices = lpAct->vindices;
    for ( i = 0; i < 7; i++ )
    {
        nIndex = i * 9;
        for ( j = N_VERTS; j > 0; j-- )
        {
            *indices++ = nIndex;
            *indices++ = nIndex + 9;
            *indices++ = nIndex + 10;
            *indices++ = nIndex + 1;
            nIndex++;
        }
    }

    DG_SetPos( lpWorld );

    memset( &svect1, 0x00, sizeof( SVECTOR ) );
    DG_PutVector( &svect1, &svect1, 1 );

    /* BUG: verts[0] is skipped, vindices[0..8] is trampled */
    for ( i = 144; i > 0; i-- )
    {
        lpAct->verts[ i ] = svect1;
    }

    texids = (short *)lpAct->texids;
    for ( i = 56; i > 0; i-- )
    {
        *texids++ = PCX_REX_CHINKO_01;
    }

    uvs = lpAct->uvs;
    nU1 = 0;
    for ( i = 0; i < 7; i++ )
    {
        nU0 = nU1;
        nU1 = ( i + 1 ) * 255 / 7;
        nV1 = 0;
        for ( j = 0; j < N_VERTS; j++ )
        {
            nV0 = nV1;
            nV1 = ( j + 1 ) * 255 / 8;
            uvs[ 0 ] = nU0; uvs[ 1 ] = nV0;
            uvs[ 2 ] = nU1; uvs[ 3 ] = nV0;
            uvs[ 4 ] = nU1; uvs[ 5 ] = nV1;
            uvs[ 6 ] = nU0; uvs[ 7 ] = nV1;
            uvs += 8;
        }
    }

    nindices = lpAct->nindices;
    for ( i = 0; i < 7; i++ )
    {
        for ( j = N_VERTS; j > 0; j-- )
        {
            *nindices++ = i;
            *nindices++ = i + 1;
            *nindices++ = i + 1;
            *nindices++ = i;
        }
    }

    normal = lpAct->norms;
    nAng = 0;
    nStep = 128;
    for ( i = N_VERTS; i > 0; i-- )
    {
        normal->vx = rcos( nAng );
        normal->vy = rsin( nAng );
        nAng += nStep;
        normal++;
    }

    lpAct->light[ 0 ].m[ 0 ][ 0 ] = 4096;
    lpAct->light[ 0 ].m[ 0 ][ 1 ] = 0;
    lpAct->light[ 0 ].m[ 0 ][ 2 ] = 0;
    lpAct->light[ 1 ].m[ 0 ][ 0 ] = 2048;
    lpAct->light[ 1 ].m[ 1 ][ 0 ] = 2048;
    lpAct->light[ 1 ].m[ 2 ][ 0 ] = 2048;

    lpAct->body.flag = BODY_FLAG;
    lpAct->body.light = lpAct->light;
    lpAct->body.map_name = GM_CurrentMap;
    lpAct->body.objs = DG_MakeObjs( &Def, lpAct->body.flag, 0 );
    DG_QueueObjs( lpAct->body.objs );
    DG_GroupObjs( lpAct->body.objs, lpAct->body.map_name );
    lpAct->body.objs->world = DG_ZeroMatrix;
    lpAct->body.objs->light = lpAct->light;
    lpAct->body.objs->objs[ 0 ].raise = 1000;
    DG_InvisibleObjs( lpAct->body.objs );
    return (void *)lpAct;
}

/******************************************************************************
 * statics
 */
 
static void Act( LPMGREXLZRACT lpAct )
{
    MATRIX world;
    SVECTOR svect1;
    SVECTOR *verts, *pos;
    int nDx, nDy, nDz, i;

    if ( --lpAct->nTime < 0 )
    {
        DG_VisibleObjs( lpAct->body.objs );
    }

    DG_SetPos( lpAct->lpWorld );
    memset( &lpAct->svectStart, 0x00, sizeof( SVECTOR ) );
    DG_PutVector( &lpAct->svectStart, &lpAct->svectStart, 1 );

    DG_SetPos( lpAct->lpWorld );
    memset( &svect1, 0x00, sizeof( SVECTOR ) );
    svect1.vz = 30000;
    DG_MovePos( &svect1 );
    ReadRotMatrix( &world );
    memset( &lpAct->svectEnd, 0x00, sizeof( SVECTOR ) );
    DG_PutVector( &lpAct->svectEnd, &lpAct->svectEnd, 1 );

    DG_SetPos( lpAct->lpWorld );

    lpAct->nIndex = ( lpAct->nIndex + 7 ) & 7;
    verts = &lpAct->verts[ lpAct->nIndex * 9 ];
    lpAct->body.objs->def->models[ 0 ].verts = verts;

    pos = (SVECTOR *)SCRPAD_ADDR;
    nDx = ( lpAct->svectStart.vx - lpAct->svectEnd.vx ) / 8;
    nDy = ( lpAct->svectStart.vy - lpAct->svectEnd.vy ) / 8;
    nDz = ( lpAct->svectStart.vz - lpAct->svectEnd.vz ) / 8;

    *pos = lpAct->svectEnd;
    for ( i = 9; i > 0; i-- )
    {
        verts[ 0 ] = *pos;
        verts[ 72 ] = *pos;
        pos->vx += nDx;
        pos->vy += nDy;
        pos->vz += nDz;
        verts++;
    }
}

static void Die( LPMGREXLZRACT lpAct )
{
    GM_FreeObject( (OBJECT *)&lpAct->body );
}
