#ifndef _NINJA_H_
#define _NINJA_H_

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

#define NINJA_FLAG_CLOAK  0x02  /* cloaked; checked with STATE_THERMG */
#define NINJA_FLAG_CLONES 0x04  /* clone phase; drives the visibility flicker */

#define TARGET_FLAG (TARGET_AVAIL|TARGET_CAPTURE|TARGET_POWER|TARGET_PUSH\
                    |TARGET_SEEK)

typedef struct {
    int     n_points;
    SVECTOR points[32];
} ROUTE;

struct _Work;

typedef void (*ACTION)(struct _Work *, int) ;
typedef void (*PUTCHAR)(struct _Work *) ;

typedef struct _Work {
    GV_ACT         actor;
    CONTROL        control;
    OBJECT         body;
    MOTION_CONTROL m_ctrl;
    MOTION_SEGMENT m_segs1[17];
    MOTION_SEGMENT m_segs2[17];
    SVECTOR        rots[16];
    SVECTOR        adjust[16];
    MATRIX         light[2];
    int            index;
    OBJECT         weapon;
    int            force_melee;
    TARGET        *target;
    TARGET         punch;
    HOMING        *hom;
    int            gravity;
    SVECTOR        pos;
    ROUTE          routes[16];
    short          n_routes;
    char           pad1[2];
    short          route;
    short          route_point;
    SVECTOR        target_pos;
    int            target_addr;
    int            field_1974;
    int            field_1978;
    int            field_197C;
    SVECTOR        field_1980;
    int            saved_addr;
    SVECTOR        saved_pos;
    ACTION         action;
    ACTION         action2;
    int            time;
    int            time2;
    int            motion;
    int            actend;
    int            player_visible;
    int            command;
    int            dir;
    int            field_19B8;
    GV_ACT        *kogaku;
    int            flag;
    int            think1;
    int            think2;
    int            think3;
    int            count3;
    int            think_time;
    int            field_19D8;
    int            field_19DC;
    int            field_19E0;
    int            life;
    char           pad2[4];
    int            field_19EC;
    int            field_19F0;
    int            tenmetu_force;
    int            katana_state;
    int            bunsin_state;
    int            field_1A00;
    int            sphere_state;
    int            field_1A08;
    int            field_1A0C;
    int            sphere_mode;
    int            field_1A14;
    GV_ACT        *clone1;
    GV_ACT        *clone2;
    void          *bunsin1;
    void          *bunsin2;
    int            player_dir;
    int            player_dist;
    char           pad3[4];
    int            damage_mode;
    int            last_damage_mode;
    int            combo;
    PUTCHAR        putchars[8];
    SVECTOR        shadow_verts[4];
    DG_PRIM       *shadow_prim;
    SVECTOR        field_1A84;
    int            param_e;
    int            proc_w;
    int            proc_b;
    int            vox[35];
    short          knock_timer;
    short          field_1B26;
    short          field_1B28;
    char           pad4[2];
    u_char         damage[6];
} Work;

/*---------------------------------------------------------------------------*/

static inline void SetAction( Work *work, int action, int interp )
{
    extern short ActionTable[];

    work->motion = action;
    GM_ConfigObjectAction( &( work->body ), ActionTable[ action ], 0, interp );
}

static inline void SetAction2( Work *work, int action, int interp, u_long mask )
{
    extern short ActionTable[];

    GM_ConfigObjectOverride( &( work->body ), ActionTable[ action ], 0, interp, mask );
}

static inline void SetMode( Work *work, void *action )
{
    work->action = action;
    work->time = 0;

    work->control.turn.vx = work->control.turn.vz = 0;
}

static inline void UnsetMode( Work *work )
{
    SetAction2( work, 0, 4, 0 );
    work->action2 = NULL;
    work->time2 = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
}

/*---------------------------------------------------------------------------*/

/* ninja.c */
void *NewNinjaBoss(int name, int where);
void *NewNinjaClone(int name, int map, CONTROL *control, int type);
void NINJA_SetCameraMode(int mode);

/* action.c */
void NINJA_Action(Work *work);

/* put.c */
void NINJA_PutSpark(Work *work, int unit);
void NINJA_PutBlood(Work *work, int unit);
int NINJA_SetPutChar(Work *work, int index);
void NINJA_ExecPutChars(Work *work);

/* ninjaact.c */
void NinjaActionMain(Work *work);

/* think.c */
void NinjaThink(Work *work);

#endif /* _NINJA_H_ */
