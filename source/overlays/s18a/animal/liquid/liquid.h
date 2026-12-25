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

struct _LiquidWork;

typedef void (*ACTION)(struct _LiquidWork *, int);
typedef void (*PUTCHAR)(struct _LiquidWork *);

typedef struct _LiquidWork {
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
    int            field_90C;      // 0x90C
    int            field_910;      // 0x910
    int            field_914;      // 0x914
    int            field_918;      // 0x918
    int            field_91C;      // 0x91C
    SVECTOR        field_920;      // 0x920
    TARGET        *field_928;      // 0x928
    ACTION         field_92C;      // 0x92C
    ACTION         field_930;      // 0x930
    int            field_934;      // 0x934
    int            field_938;      // 0x938
    int            field_93C;      // 0x93C
    int            field_940;      // 0x940
    int            field_944;      // 0x944
    int            field_948;      // 0x948
    HOMING        *hom;            // 0x94C
    int            field_950;      // 0x950
    int            field_954;      // 0x954
    int            field_958;      // 0x958
    int            field_95C;      // 0x95C
    int            field_960;      // 0x960
    int            field_964;      // 0x964
    int            field_968;      // 0x968
    int            field_96C;      // 0x96C
    SVECTOR        field_970;      // 0x970
    int            field_978;      // 0x978
    int            field_97C;      // 0x97C
    int            field_980;      // 0x980
    int            field_984;      // 0x984
    int            life;           // 0x988
    int            field_98C;      // 0x98C
    SVECTOR       *field_990;      // 0x990
    int            field_994;      // 0x994
    int            camera_mode;    // 0x998
    int            field_99C;      // 0x99C
    int            field_9A0;      // 0x9A0
    int            field_9A4;      // 0x9A4
    int            field_9A8;      // 0x9A8
    int            field_9AC;      // 0x9AC
    int            field_9B0;      // 0x9B0
    int            field_9B4;      // 0x9B4
    int            field_9B8;      // 0x9B8
    short          field_9BC;      // 0x9BC
    short          field_9BE;      // 0x9BE
    PUTCHAR        field_9C0[8];   // 0x9C0
    int            proc_e;         // 0x9E0
    int            proc_b;         // 0x9E4  run when the countdown expires
    int            proc_s;         // 0x9E8
    int            vox[19];        // 0x9EC
    GV_ACT        *shadow;         // 0xA38
    u_char         damage[8];      // 0xA3C  punch, kick, through, punch, kick, okiagari, fumituke, tackle
    SVECTOR        field_A44;      // 0xA44
} LiquidWork;                      // 0xA4C

/*---------------------------------------------------------------------------*/

static inline void SetAction(LiquidWork *work, int action, int interp)
{
    extern short ActionTable[];

    work->field_93C = action;
    GM_ConfigObjectAction(&work->body, ActionTable[action], 0, interp);
}

static inline void SetAction2(LiquidWork *work, int action, int interp, u_long mask)
{
    extern short ActionTable[];

    GM_ConfigObjectOverride(&work->body, ActionTable[action], 0, interp, mask);
}

static inline void SetMode(LiquidWork *work, ACTION action)
{
    work->field_92C = action;
    work->field_934 = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
    GM_ConfigMotionAdjust(&work->body, NULL);
}

static inline void SetModeNoAdjust(LiquidWork *work, ACTION action)
{
    work->field_92C = action;
    work->field_934 = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
}

static inline void UnsetMode(LiquidWork *work)
{
    SetAction2(work, 0, 4, 0);
    work->field_930 = NULL;
    work->field_938 = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
}

/*---------------------------------------------------------------------------*/

/* liquid.c */
void *NewLiquid(int name, int where);
void LIQUID_SetCameraMode(int mode);
void LIQUID_InitCamera(LiquidWork *work);
void LIQUID_InitTarget(LiquidWork *work);
int  LIQUID_InitObject(LiquidWork *work, int name, int where);

/* action.c */
void s18a_liq_act_800CC2A0(LiquidWork *work);

/* put.c */
void s18a_liq_act_800CC488(LiquidWork *work, int unit);
int  s18a_liq_act_800CC660(LiquidWork *work, int index);
void s18a_liq_act_800CC6DC(LiquidWork *work);

/* liq_act.c */
void s18a_liq_act_800CC7BC(LiquidWork *work);

/* think.c */
void s18a_liq_act_800D0D28(LiquidWork *work);

/* other actors */
void *NewBombLed(SVECTOR *pos);
void *NewLensFlare(MATRIX *world, int time);
int   GetCountdownTime(void);
void  SetCountdownTime(int time);
void *NewCountdown(int time, int proc);

#endif
