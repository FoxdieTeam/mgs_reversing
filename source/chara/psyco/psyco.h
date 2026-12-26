#ifndef __MGS_CHARA_PSYCO_H__
#define __MGS_CHARA_PSYCO_H__

#include "game.h"

typedef struct _PSYOBJ {
    int      name;
    int      flag;
    SVECTOR  pos;
    SVECTOR  rot;
    CONTROL *control;
} PSYOBJ;

extern SVECTOR psyco_pos;

PSYOBJ *PSYOBJ_FindObject( int name );
void PSYOBJ_Init( void );

void *NewPsychoObject( int name, int where );

#endif // __MGS_CHARA_PSYCO_H__
