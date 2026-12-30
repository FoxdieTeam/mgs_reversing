#ifndef __MGS_TAKABE_DEMOCAME_H__
#define __MGS_TAKABE_DEMOCAME_H__

#include "game.h"

typedef struct _DEMOCAMKEY {
    int     f0;
    int     f4;
    int     f8;
    SVECTOR fC;
    SVECTOR f14;
    int     f1C;
} DEMOCAMKEY;

typedef int  ( *INTERP1 )( int, int, int );
typedef void ( *INTERP2 )( SVECTOR *, SVECTOR *, int );

typedef struct _DemoCameraWork {
    GV_ACT      actor;
    SVECTOR     eye;
    SVECTOR     center;
    SVECTOR     rotate;
    int         track;
    int         type;
    SVECTOR    *field_40;
    SVECTOR    *field_44;
    SVECTOR    *field_48;
    int        *field_4C;
    SVECTOR     field_50;
    SVECTOR     field_58;
    SVECTOR     field_60;
    int         field_68;
    int         field_6C;
    int         field_70;
    int         field_74;
    INTERP1     field_78;
    INTERP2     field_7C;
    INTERP2     field_80;
    DEMOCAMKEY *field_84;
    int         field_88;
    int         field_8C;
    int         field_90;
    void       *field_94;
    char        pad1[0x14];
} DemoCameraWork;

#endif // __MGS_TAKABE_DEMOCAME_H__
