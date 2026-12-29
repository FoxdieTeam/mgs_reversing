#ifndef __MGS_TAKABE_JEEP_H__
#define __MGS_TAKABE_JEEP_H__

#include "game.h"
#include "overlays/s19b/takabe/democame.h"

/* The jeep Snake rides in (jeep.c); jeep_mrl.c holds its state handlers. */
typedef struct _JeepWork JeepWork;

typedef void (*JeepFunc)(JeepWork *);

struct _JeepWork
{
    /* +0x000 */ GV_ACT         actor;
    /* +0x020 */ GV_ACT        *mrl;
    /* +0x024 */ int            map;
    /* +0x028 */ CONTROL        control;
    /* +0x0A4 */ TARGET        *target;
    /* +0x0A8 */ OBJECT         body;
    /* +0x18C */ OBJECT         tyres;
    /* +0x270 */ MATRIX         light[2];
    /* +0x2B0 */ TARGET         target2;
    /* +0x2F8 */ OBJECT_NO_ROTS front_headlights;
    /* +0x31C */ OBJECT_NO_ROTS headlights;
    /* +0x340 */ MATRIX         light2;
    /* +0x360 */ char           pad_360[0x20];
    /* +0x380 */ VECTOR         pos;
    /* +0x390 */ VECTOR         old_pos;
    /* +0x3A0 */ SVECTOR        speed;
    /* +0x3A8 */ SVECTOR        field_3A8;
    /* +0x3B0 */ SVECTOR        old_speed;
    /* +0x3B8 */ SVECTOR        rot;
    /* +0x3C0 */ SVECTOR        old_rot;
    /* +0x3C8 */ short          lateral;
    /* +0x3CA */ short          lateral_target;
    /* +0x3CC */ int            field_3CC;
    /* +0x3D0 */ int            velocity;
    /* +0x3D4 */ int            target_velocity;
    /* +0x3D8 */ int            field_3D8;
    /* +0x3DC */ int            field_3DC;
    /* +0x3E0 */ int            vibrate_timer;
    /* +0x3E4 */ int            field_3E4;
    /* +0x3E8 */ int            old_velocity;
    /* +0x3EC */ int            steer;
    /* +0x3F0 */ int            field_3F0;
    /* +0x3F4 */ int            field_3F4;
    /* +0x3F8 */ JeepFunc       func_3F8;
};

#ifndef __S19B_JEEP_SYSTEM_H__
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
#endif // __S19B_JEEP_SYSTEM_H__

#endif // __MGS_TAKABE_JEEP_H__
