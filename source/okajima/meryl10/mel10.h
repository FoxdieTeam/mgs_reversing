#include "game.h"

#include "menu/menuman.h"

/*---------------------------------------------------------------------------*/

#define TARGET_FLAG ( TARGET_AVAIL | TARGET_POWER | TARGET_SEEK )

typedef struct {
    SVECTOR vertices[4];
    DG_PRIM *prim;
} SHADOW;

typedef struct _Work {
    GV_ACT         actor;
    int            map;
    CONTROL        control;
    OBJECT         body;
    OBJECT         weapon; // unused
    MOTION_CONTROL m_ctrl;
    MOTION_SEGMENT m_segs[17];
    SVECTOR        rots[16];
    SVECTOR        adjust[16];
    MATRIX         light[2];
    TARGET        *target;
    TARGET        *target2;
    HOMING        *hom;
    MATRIX         hom_mat;
    int            action;
    int            gravity;
    int            f690;
    char           pad1[8];
    int            fade; // TODO: name
    int            f6A0;
    int            f6A4;
    int            f6A8;
    int            f6AC;
    int            f6B0;
    SHADOW         shadow;
    char           pad2[20];
    int            voices[32];
    char           pad3[4];
    int            f770;
    int            f774;
    int            state;
    int            time;
    int            f780; // unused
    int            f784;
    int            f788;
    int            f78C;
    MENU_BAR_CONF  lifebar;
    int            life_rest;
    int            life;
    int            life_ratio;
    int            f7A8;
    int            f7AC; // unused
    int            stream_stop;
    int            f7B4; // unused
} Work;

/*---------------------------------------------------------------------------*/

// action.c
extern void ML10_Think( Work *work );
extern void ML10_Reset( Work *work );

// mel10act.c
extern void ML10_Init( Work *work );
extern void ML10_Act( Work *work );
