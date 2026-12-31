#ifndef __MGS_TAKABE_JEEP_LIQ_H__
#define __MGS_TAKABE_JEEP_LIQ_H__

#include "game.h"

struct _Work;

typedef void ( *ACTION )( struct _Work *, int );

typedef struct _Work {
    GV_ACT         actor;
    CONTROL       *root_ctrl;
    MATRIX        *root_mat;
    CONTROL        control;
    OBJECT         body;
    MOTION_CONTROL m_ctrl;
    MOTION_SEGMENT m_segs1[17];
    MOTION_SEGMENT m_segs2[17];
    SVECTOR        rots[16];
    SVECTOR        adjust[16];
    SVECTOR        adjust2_target;
    SVECTOR        adjust6_target;
    char           pad1[8];
    SVECTOR        head_adjust;
    MATRIX         light[2];
    OBJECT         weapon;
    TARGET        *target;
    HOMING        *homing;
    ACTION         action;
    char           pad2[4];
    int            time;
    char           pad3[4];
    int            motion;
    int            press;
    int            dir;
    char           pad4[4];
    int            think1;
    int            think2;
    int            think3;
    int            count3;
    char           pad5[4];
    int            field_920;
    char           pad6[12];
    int            sn_dir;
    int            sn_dis;
    char           pad7[4];
    int            field_93C;
    int            field_940;
    int           *hit;
} Work;

/*---------------------------------------------------------------------------*/

/* jlq_act.c */
void s19b_spark2_m_800D964C( Work *work );

#endif // __MGS_TAKABE_JEEP_LIQ_H__
