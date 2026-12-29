#ifndef __MGS_TAKABE_JEEP_EMY_H__
#define __MGS_TAKABE_JEEP_EMY_H__

#include "game.h"

struct _Work;
typedef void ( *ACTION )( struct _Work *, int );

typedef struct _Work {
    GV_ACT         actor;
    CONTROL        control;
    OBJECT         body;
    MOTION_CONTROL m_ctrl;
    MOTION_SEGMENT m_segs1[16 + 1];
    MOTION_SEGMENT m_segs2[16 + 1];
    SVECTOR        rots[16];
    SVECTOR        adjust[16];
    MATRIX         light[2];
    OBJECT         weapon;
    int            lod;
    DG_DEF        *models[2];
    TARGET        *target1;
    TARGET        *target2;
    HOMING        *hom;
    int            gravity;
    char           pad1[8];
    int            pushed;
    SVECTOR        push;
    SVECTOR        pos;
    SVECTOR        next;
    int            n_nodes;
    SVECTOR        nodes[4];
    ACTION         action;
    ACTION         action2;
    int            time;
    int            time2;
    int            motion;
    int            field_934;
    int            field_938;
    int            press;
    int            dir;
    int            think1;
    int            think2;
    int            think3;
    int            count3;
    int            count1;
    char           pad2[12];
    int            sn_dir;
    int            sn_dis;
    char           pad3[40];
} Work;

/*---------------------------------------------------------------------------*/

static inline void SetAction( Work *work, int action, int interp )
{
    extern short ActionTable[];

    work->motion = action;
    GM_ConfigObjectAction( &( work->body ), ActionTable[ action ], 0, interp );
}

static inline void SetMode( Work *work, ACTION action )
{
    work->action = action;
    work->time = 0;

    work->control.turn.vx = work->control.turn.vz = 0;
}

/*---------------------------------------------------------------------------*/

/* action.c */
extern void JEEP_EMY_Action( Work *work );

/* jemyact.c */
extern void JeepEnemyActionMain( Work *work );

/* think.c */
extern void JeepEnemyThink( Work *work );

#endif // __MGS_TAKABE_JEEP_EMY_H__
