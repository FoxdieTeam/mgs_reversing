
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "anime/animconv/anime.h"
#include "takabe/spark2.h"

/*---------------------------------------------------------------------------*/
/* mg_hatch.c -- Metal Gear REX hatch panel actor.
 *
 * Canonical overlay image base: 0x800C3208.
 * This file covers 0x800E2B54 .. 0x800E32B4 (the first six functions of the
 * module; the module itself ends at 0x800E4B68).
 */

SVECTOR s17a_800C5430 = { 0, 0, 300 };

typedef struct tagMGHATCHACT
{
    MATRIX         world;      /* 0x00 */
    int            where;      /* 0x20 */
    OBJECT_NO_ROTS obj;        /* 0x24 */
    MATRIX         light;      /* 0x48 */
    u_char         pad_68[ 0x40 ];
    SVECTOR        ang;        /* 0xA8 */
    SVECTOR        pos;        /* 0xB0 */
    SVECTOR        rot;        /* 0xB8 */
    SVECTOR        vel;        /* 0xC0 */
    int            time;       /* 0xC8 */
} MGHATCHACT, *PMGHATCHACT, *LPMGHATCHACT;

void s17a_800E2B54( LPMGHATCHACT work );
void s17a_800E2DEC( LPMGHATCHACT work );
int  s17a_800E2E0C( LPMGHATCHACT work, MATRIX *mat );

/*---------------------------------------------------------------------------*/

void s17a_800E2B54( LPMGHATCHACT work )
{
    GM_CurrentMap = work->where;

    if ( work->time < 6 )
    {
        AN_RecoilSmoke( &work->pos );
    }

    GV_AddVec3( &work->pos, &work->vel, &work->pos );
    GV_AddVec3( &work->rot, &work->ang, &work->rot );

    work->vel.vx -= work->vel.vx / 8;
    work->vel.vz -= work->vel.vz / 8;
    work->vel.vy -= 40;

    work->ang.vx -= work->ang.vx / 16;
    work->ang.vy -= work->ang.vy / 16;
    work->ang.vz -= work->ang.vz / 16;

    if ( work->pos.vy < 0 )
    {
        work->pos.vy = -work->pos.vy - 100;

        work->vel.vy = -work->vel.vy / 4;
        work->vel.vx -= work->vel.vx / 4;
        work->vel.vz -= work->vel.vz / 4;

        work->rot = DG_ZeroVector;

        work->ang.vx -= work->ang.vx / 2;
        work->ang.vy -= work->ang.vy / 2;
        work->ang.vz -= work->ang.vz / 2;

        if ( work->pos.vy < 0 )
        {
            GV_DestroyActor( work );
        }
    }

    DG_SetPos2( &work->pos, &work->rot );
    GM_ActObject2( (OBJECT *)&work->obj );

    if ( work->time >= 0x3D )
    {
        if ( work->time & 1 )
        {
            work->obj.objs->flag &= ~DG_FLAG_INVISIBLE;
        }
        else
        {
            work->obj.objs->flag |= DG_FLAG_INVISIBLE;
        }
    }

    if ( work->time >= 0x51 )
    {
        GV_DestroyActor( work );
    }

    work->time++;
}

void s17a_800E2DEC( LPMGHATCHACT work )
{
    GM_FreeObject( (OBJECT *)&work->obj );
}

int s17a_800E2E0C( LPMGHATCHACT work, MATRIX *mat )
{
    OBJECT_NO_ROTS *obj;

    obj = &work->obj;

    GM_InitObjectNoRots( obj, GV_StrCode( "rex_mhat" ), 0x6D, 0 );
    GM_ConfigObjectLight( (OBJECT *)obj, &work->light );

    ApplyMatrixSV( mat, &s17a_800C5430, &work->vel );

    work->pos.vx = mat->t[ 0 ];
    work->pos.vy = mat->t[ 1 ];
    work->pos.vz = mat->t[ 2 ];

    work->ang.vx = GV_RandU( 0x100 );
    work->ang.vy = GV_RandS( 0x100 );
    work->ang.vz = GV_RandS( 0x100 );

    work->time = 0;
    work->where = GM_CurrentMap;

    NewSpark2( mat );

    return 0;
}

void *s17a_800E2EE4( MATRIX *mat )
{
    LPMGHATCHACT work;

    work = GV_NewActor( 5, sizeof( MGHATCHACT ) );

    if ( work != NULL )
    {
        GV_SetNamedActor( work, s17a_800E2B54, s17a_800E2DEC, "mg_hatch.c" );

        if ( s17a_800E2E0C( work, mat ) < 0 )
        {
            GV_DestroyActor( work );
            return 0;
        }
    }

    return work;
}
