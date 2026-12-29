#ifndef __MGS_TAKABE_JEEP_H__
#define __MGS_TAKABE_JEEP_H__

#include "game.h"

#include "overlays/s19b/takabe/democame.h"

typedef struct _JEEP_SYSTEM {
    char            pad1[0x4];
    CONTROL        *control;
    char            pad2[0x10];
    SVECTOR         pos;
    char            pad3[0x4];
    short           field_24;
    char            pad4[0xA];
    int             field_30;
    char            pad5[0x4];
    SVECTOR         field_38;
    int             field_40;
    char            pad6[0x8];
    int             field_4C;
    int             field_50;
    int             field_54;
    char            pad7[0x4];
    int             field_5C;
    OBJECT         *body;
    char            pad8[0x8];
    int            *field_6C;
    int            *field_70;
    char            pad9[0x4];
    int             field_78;
    int             field_7C;
    MATRIX          world;
    char            pad10[0x88];
    int             field_128;
    char            pad11[0x4];
    int             field_130;
    char            pad12[0x4];
    SVECTOR         field_138;
    SVECTOR         field_140;
    SVECTOR         field_148;
    int             field_150;
    SVECTOR         field_154;
    int             field_15C;
    SVECTOR         field_160;
    DemoCameraWork *democam;
} JEEP_SYSTEM;

#ifndef __TAKABE_JEEP_C__
extern JEEP_SYSTEM Takabe_JeepSystem;
#endif // __TAKABE_JEEP_C__

#endif // __MGS_TAKABE_JEEP_H__
