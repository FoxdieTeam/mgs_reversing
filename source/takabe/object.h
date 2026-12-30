#ifndef __MGS_TAKABE_OBJECT_H__
#define __MGS_TAKABE_OBJECT_H__

#include "libdg.h"

extern DG_OBJS *Takabe_MakePreshade( int model, DG_LITS *lit );
extern DG_OBJS *Takabe_MakeElevatorPreshade( int model, DG_LITS *lit );
extern void     Takabe_FreeObjs( DG_OBJS *objs );
extern void     Takabe_ReshadeModel( DG_OBJS *objs, DG_LITS *lit );
extern void     Takabe_RefreshObjectPacks( DG_OBJS *objs );
extern void     Takabe_InitPreshadeObjsMem();
extern int      Takabe_DuplicateModel();
extern void     Takabe_FreeDuplicateMemory();
extern int      Takabe_MakePreshadeObjectDupl();

#endif // __MGS_TAKABE_OBJECT_H__
