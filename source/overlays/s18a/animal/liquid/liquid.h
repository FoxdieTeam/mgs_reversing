#ifndef _LIQUID_H_
#define _LIQUID_H_

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

#define TARGET_FLAG (TARGET_AVAIL|TARGET_CAPTURE|TARGET_POWER|TARGET_SEEK)

typedef struct {
    SVECTOR points[2];
} ROUTE;

struct _Work;

typedef void (*ACTION)(struct _Work *, int);
typedef void (*PUTCHAR)(struct _Work *);

typedef struct _Work {
    GV_ACT         actor;          // 0x000
    CONTROL        control;        // 0x020
    OBJECT         body;           // 0x09C
    OBJECT         weapon;         // 0x180
    MOTION_CONTROL m_ctrl;         // 0x264
    MOTION_SEGMENT m_segs1[17];    // 0x2B4
    MOTION_SEGMENT m_segs2[17];    // 0x518
    SVECTOR        rots[16];       // 0x77C
    SVECTOR        adjust[16];     // 0x7FC
    MATRIX         light[2];       // 0x87C
    TARGET        *target;         // 0x8BC
    TARGET        *target2;        // 0x8C0
    TARGET         punch;          // 0x8C4
    int            gravity;      // 0x90C
    int            field_910;      // 0x910
    int            field_914;      // 0x914
    int            field_918;      // 0x918
    int            field_91C;      // 0x91C
    SVECTOR        field_920;      // 0x920
    TARGET        *field_928;      // 0x928
    ACTION         action;      // 0x92C
    ACTION         action2;      // 0x930
    int            time;      // 0x934
    int            time2;      // 0x938
    int            motion;      // 0x93C
    int            actend;      // 0x940
    int            field_944;      // 0x944
    int            field_948;      // 0x948
    HOMING        *hom;            // 0x94C
    int            command;      // 0x950
    int            dir;      // 0x954
    int            field_958;      // 0x958
    int            think1;      // 0x95C
    int            think2;      // 0x960
    int            think3;      // 0x964
    int            count3;      // 0x968
    int            field_96C;      // 0x96C
    SVECTOR        target_pos;      // 0x970
    int            alert_time;      // 0x978
    int            think_time;      // 0x97C
    int            field_980;      // 0x980
    int            field_984;      // 0x984
    int            life;           // 0x988
    int            field_98C;      // 0x98C
    ROUTE         *route;          // 0x990
    int            route_point;    // 0x994
    int            camera_mode;    // 0x998
    int            field_99C;      // 0x99C
    int            field_9A0;      // 0x9A0
    int            field_9A4;      // 0x9A4
    int            field_9A8;      // 0x9A8
    int            player_dir;      // 0x9AC
    int            player_dist;      // 0x9B0
    int            field_9B4;      // 0x9B4
    int            damage_mode;      // 0x9B8
    short          field_9BC;      // 0x9BC
    short          field_9BE;      // 0x9BE
    PUTCHAR        putchars[8];   // 0x9C0
    int            proc_e;         // 0x9E0
    int            proc_b;         // 0x9E4
    int            proc_s;         // 0x9E8
    int            vox[19];        // 0x9EC
    GV_ACT        *shadow;         // 0xA38
    u_char         damage[8];      // 0xA3C
    SVECTOR        field_A44;      // 0xA44
} Work;                      // 0xA4C

/*---------------------------------------------------------------------------*/

static inline void SetAction(Work *work, int action, int interp)
{
    extern short ActionTable[];

    work->motion = action;
    GM_ConfigObjectAction(&work->body, ActionTable[action], 0, interp);
}

static inline void SetAction2(Work *work, int action, int interp, u_long mask)
{
    extern short ActionTable[];

    GM_ConfigObjectOverride(&work->body, ActionTable[action], 0, interp, mask);
}

static inline void SetMode(Work *work, ACTION action)
{
    work->action = action;
    work->time = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
    GM_ConfigMotionAdjust(&work->body, NULL);
}

static inline void SetModeNoAdjust(Work *work, ACTION action)
{
    work->action = action;
    work->time = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
}

static inline void UnsetMode(Work *work)
{
    SetAction2(work, 0, 4, 0);
    work->action2 = NULL;
    work->time2 = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
}

/*---------------------------------------------------------------------------*/

/* liquid.c */
void *NewLiquid(int name, int where);
void LIQUID_SetCameraMode(int mode);
void LIQUID_InitCamera(Work *work);
void LIQUID_InitTarget(Work *work);
int LIQUID_InitObject(Work *work, int name, int where);

/* action.c */
void LIQUID_Action(Work *work);

/* put.c */
void LIQUID_PutBlood(Work *work, int unit);
int LIQUID_SetPutChar(Work *work, int index);
void LIQUID_ExecPutChars(Work *work);

/* liq_act.c */
void LiquidActionMain(Work *work);

/* think.c */
void LiquidThink(Work *work);

#endif /* _LIQUID_H_ */
