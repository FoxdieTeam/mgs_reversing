#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

typedef struct _Work {
    /* +0x000 */ GV_ACT         actor;
    /* +0x020 */ void          *field_20;
    /* +0x024 */ CONTROL        control;
    /* +0x0A0 */ TARGET        *target;
    /* +0x0A4 */ OBJECT         jeep_b;
    /* +0x188 */ OBJECT         jeep_t;
    /* +0x26C */ OBJECT_NO_ROTS gun;
    /* +0x290 */ MATRIX         light[2];
    /* +0x2D0 */ OBJECT_NO_ROTS fhl;
    /* +0x2F4 */ OBJECT_NO_ROTS hl;
    /* +0x318 */ char           pad1[0xE4];
} Work;

/*---------------------------------------------------------------------------*/

SVECTOR s19b_dword_800C3A7C = {0, 1435, -925};
VECTOR s19b_dword_800C3A84 = {2048, 2048, 2048};
static SVECTOR TargetSize = {365, 440, 677};

/*---------------------------------------------------------------------------*/

#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jeep2_800D667C.s")
void s19b_jeep2_800D667C( Work *work ); // Act

void s19b_jeep2_800D6A70( Work *work ) // Die
{
    GM_FreeControl( &work->control );
    GM_FreeObject( &work->jeep_b );
    GM_FreeObject( &work->jeep_t );
    GM_FreeObject( (OBJECT *)&work->gun );
    GM_FreeObject( (OBJECT *)&work->fhl );
    GM_FreeObject( (OBJECT *)&work->hl );
    GM_FreeTarget (work->target );
    GV_DestroyActor( work->field_20 );
}

void s19b_jeep2_800D6AD8( Work *work ) // InitTarget
{
    work->target = GM_AllocTarget();
    GM_SetTarget( work->target, TARGET_PUSH, NO_SIDE, &TargetSize );
}

#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jeep2_800D6B18.s")
int s19b_jeep2_800D6B18( Work *work, int name, int where ); // GetResources

/*---------------------------------------------------------------------------*/

void *NewJeep2( int name, int where )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, s19b_jeep2_800D667C, s19b_jeep2_800D6A70, "jeep2.c" );
        if ( s19b_jeep2_800D6B18( work, name, where ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}
