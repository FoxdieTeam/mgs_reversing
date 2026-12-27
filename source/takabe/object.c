#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

void Takabe_RefreshObjectPacks( DG_OBJS *objs );

static DG_OBJS *MakePreshade( int model, DG_LITS *lit, int flag )
{
    DG_DEF  *def;
    DG_OBJS *objs;

    def = GV_GetCache( GV_CacheID( model, 'k' ) );
    objs = DG_MakeObjs( def, flag, 0 );
    DG_PutObjs( objs );

    if ( lit ){
        DG_MakePreshade( objs, lit->lights, lit->n_lights );
    } else {
        DG_MakePreshade( objs, NULL, 0 );
    }

    DG_QueueObjs( objs );
    DG_GroupObjs( objs, GM_CurrentMap );

    return objs;
}

DG_OBJS *Takabe_MakePreshade( int model, DG_LITS *lit )
{
    return MakePreshade( model, lit, ( DG_FLAG_TEXT | DG_FLAG_PAINT | DG_FLAG_TRANS | DG_FLAG_BOUND | DG_FLAG_ONEPIECE ) );
}

DG_OBJS *Takabe_MakeElevatorPreshade( int model, DG_LITS *lit )
{
    DG_SetPos( &DG_ZeroMatrix );
    return Takabe_MakePreshade( model, lit );
}

void Takabe_FreeObjs( DG_OBJS *objs )
{
    DG_DequeueObjs( objs );
    DG_FreePreshade( objs );
    DG_FreeObjs( objs );
}

void Takabe_ReshadeModel( DG_OBJS *objs, DG_LITS *lit )
{
    DG_MakePreshade( objs, lit->lights, lit->n_lights );
    Takabe_RefreshObjectPacks( objs );
}

void Takabe_RefreshObjectPacks( DG_OBJS *objs )
{
    DG_OBJ *obj;
    int     n_models;

    n_models = objs->n_models;
    obj = objs->objs;
    while ( n_models > 0 ){
        if ( obj->packs[0] ){
            DG_WriteObjPacketRGB( obj, 0 );
        }
        if ( obj->packs[1] ){
            DG_WriteObjPacketRGB( obj, 1 );
        }
        obj++;
        n_models--;
    }
}

void Takabe_InitPreshadeObjsMem()
{
    /* do nothing */
}

int Takabe_DuplicateModel()
{
    return 0;
}

void Takabe_FreeDuplicateMemory()
{
    /* do nothing */
}

int Takabe_MakePreshadeObjectDupl()
{
    return 0;
}
