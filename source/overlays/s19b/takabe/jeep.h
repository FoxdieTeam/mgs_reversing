#ifndef __MGS_TAKABE_JEEP_H__
#define __MGS_TAKABE_JEEP_H__

#include "game.h"

#include "takabe/democame.h"

typedef struct _JEEP_ATTACH {
    MATRIX *world;
    SVECTOR pos;
} JEEP_ATTACH;

typedef struct _JEEP_SYSTEM {
    char        pad1[4];
    CONTROL    *control;         // set by jeep.c
    SVECTOR    *rot;             // set by jeep.c
    int         active2;         // set by jeep2.c
    CONTROL    *control2;        // set by jeep2.c
    SVECTOR    *rot2;            // set by jeep2.c
    SVECTOR     pos;             // this frame's scroll of the world, added to every object
    SVECTOR     offset;          // next frame's scroll (pushed by jeep.c, copied by jeep_srl.c)
    VECTOR      world_pos;       // world position of the jeep
    SVECTOR     field_38;        // position of the last road segment created (jeep_srl.c)
    int         seg_event;       // event of the road segment being entered (jeep_srl.c)
    int         field_44;        // decremented by jeep_srl.c, incremented by spark2_m.c
    int         otacon;          // 'c' option of the scroll: jeep_mrl.c loads Otacon instead of Meryl
    int         flags;
    int         mrl_flags;       // set by jeep.c, consumed by jeep_mrl.c
    int         liq_flags;       // set by jeep2.c / jeep_liq.c / jeepdemo.c, consumed by spark2_m.c
    char        pad2[4];
    int         has_homing_target;
    OBJECT     *snake_body;
    OBJECT     *meryl_body;
    OBJECT     *liq_body;
    OBJECT     *body;            // set by jeep.c
    OBJECT     *body2;           // set by jeep2.c
    char        pad3[4];
    int         field_78;        // 0x800 while the scroll actor is alive
    int         field_7C;
    MATRIX      world;
    char        pad4[136];
    SVECTOR     camera_pos;      // Snake's camera point
    SVECTOR     meryl_head;      // world position of Meryl's head (jeep_mrl.c)
    SVECTOR     liq_pos;         // world position of Liquid (jeep_liq.c)
    SVECTOR     attach_pos[2];   // world position of the attach points of the two jeeps
    JEEP_ATTACH attach[2];
    struct _DemoCameraWork *demo_camera;
} JEEP_SYSTEM;

#ifndef __TAKABE_JEEP_C__
extern JEEP_SYSTEM Takabe_JeepSystem;
#endif // __TAKABE_JEEP_C__

#endif // __MGS_TAKABE_JEEP_H__
