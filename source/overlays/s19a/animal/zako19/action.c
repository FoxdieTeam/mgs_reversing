#include "zako19.h"
#include "mgstype.h"
#include "game/game.h"
#include <sys/types.h>
#include <libgte.h>
#include <stdio.h>
#include "libgv/libgv.h"
#include <libgpu.h>
#include "libdg/libdg.h"
#include "game/item.h"
#include "include/linkvar.h"
#include "enemy/asiato.h"
#include "libgcl/libgcl.h"
#include "include/strcode.h"
#include "chara/snake/shadow.h"
#include "enemy/glight.h"
#include "enemy/eyeflash.h"

/* Forward declarations */
int s14e_800C6A34(char *work);
int s19a_800CDCFC(char *work);
int s14e_800C6ADC( SVECTOR *vec );
int s19a_800CDD54(Work *work);
int s14e_800C6DB0(char *work);
int s10a_800CA358( Work *work );
void s19a_800CE008( Work *work );
void s19a_800CE134( Work *work );
int s14e_800C6F40(int a0, int a1);
void s10a_800CA3B4(char *work);
int s03d_800CDE1C(char *work);
void s14e_800C712C(char *work);
int s14e_800C7194(char *work);
void s10a_800CA640( Work *work, int time );
void s10a_800CA7E8( Work *work, int time );
void s14e_800C77F8(char *work, int flag);
void s10a_800CAA88( Work *work, int time );
void s19a_800CED08(void);
void s10a_800CAB78(char *work, int time);
extern int s10a_800CB370( char *work, int idx );

void s10a_800CACFC( Work *work, int time );
void s14e_800C7B9C(char *work, int time);
void s14e_800C7CD0(char *work, int time);
void s14e_800C7E28(char *work, int time);
void s19a_800CF340( Work *work, int time );
void s14e_800C82D0(char *work);
void s19a_800CF6B8( Work *work, int time );
void s14e_800C86D4(char *work, int flag);
void s14e_800C8748(char *work, int time);
void s14e_800C8898(char *work, int time);
void s14e_800C8A10(char *work, int time);
void s19a_800CFE30( Work *work, int time );
void s19a_800CFF34( Work *work, int time );
void s19a_800D0048( Work *work, int time );
void s19a_800D055C( Work *work, int time );
void s19a_800D073C( Work *work, int time );
void s14e_800C95B8(char *work, int time);
void s10a_800CADC4( Work *work );




int s14e_800C6A34(char *work)
{
    TARGET *target;

    target = *(TARGET **)(work + 0x900);
    if (target->damaged & 2)
    {
        if (target->a_mode == 0x24)
        {
            *(void **)(work + 0x8EC) = (void *)s19a_800CF340;
            *(int *)(work + 0x8F4) = 0;
            *(short *)(work + 0x70) = 0;
            *(short *)(work + 0x6C) = 0;
            GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
        }
        else
        {
            *(void **)(work + 0x8EC) = (void *)s19a_800CF6B8;
            *(int *)(work + 0x8F4) = 0;
            *(short *)(work + 0x70) = 0;
            *(short *)(work + 0x6C) = 0;
            GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
        }
        target->damaged = 0;
        return 1;
    }
    return 0;
}

int s19a_800CDCFC(char *work)
{
    if ((*(unsigned short **)(work + 0x900))[3] & 0x20)
    {
        return 1;
    }
    return 0;
}


int s14e_800C6ADC( SVECTOR *vec )
{
    return ABS( vec->vx ) + ABS( vec->vy ) + ABS( vec->vz );
}


extern SVECTOR DG_ZeroVector;

static inline void SetModeZ14_VzVx(Work *work, ACTION action)
{
    work->action = action;
    work->time = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    GM_ConfigMotionAdjust(&work->body, NULL);
}

int s19a_800CDD54(Work *work)
{
    short   a_mode;
    TARGET *target;

    target = work->target;
    if (!(target->damaged & TARGET_POWER))
    {
        return 0;
    }

    a_mode = (u_short)target->a_mode - 1;

    switch (a_mode)
    {
    case 2:
        target->force = DG_ZeroVector;
        if (target->faint <= 0)
        {
            work->act.field_14 = 1;
            SetModeZ14_VzVx(work, s19a_800D0048);
        }
        else
        {
            SetModeZ14_VzVx(work, s19a_800CFF34);
        }
        break;
    case 3:
        work->act.field_14 = 0;
        SetModeZ14_VzVx(work, s19a_800D0048);
        break;
    case 0:
        target->force = DG_ZeroVector;
        if (target->vital <= 0)
        {
            work->act.field_14 = 1;
            SetModeZ14_VzVx(work, s19a_800D0048);
        }
        else
        {
            SetModeZ14_VzVx(work, s19a_800CFF34);
        }
        break;
    case 1:
        if (s14e_800C6ADC(&target->force) < 100)
        {
            work->act.field_14 = 3;
        }
        else
        {
            work->act.field_14 = 2;
        }
        SetModeZ14_VzVx(work, s19a_800D0048);
        break;
    case 4:
        work->act.field_14 = 3;
        SetModeZ14_VzVx(work, s19a_800D0048);
        break;
    case 7:
        SetModeZ14_VzVx(work, (ACTION)s14e_800C86D4);
        break;
    case 8:
        SetModeZ14_VzVx(work, (ACTION)s14e_800C8748);
        break;
    }

    target->damage = 0;
    target->damaged = 0;
    return 1;
}


extern int  GM_GameStatus;

int s14e_800C6DB0(char *work)
{
    if (GM_GameStatus & 2)
    {
        *(void **)(work + 0x8EC) = (void *)s14e_800C8748;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
        return 1;
    }

    return 0;
}

/* s10a_800CA358.c  —  zako10-style actor startup blob (3 functions)
 *
 * Retail 0x800CDF9C..0x800CE2F8 (215 instructions), one linker object:
 *
 *   0x800CDF9C  s10a_800CA358  (27 insns)  per-frame sub-think dispatcher
 *   0x800CE008  s19a_800CE008  (75 insns)  target / capture / power setup
 *   0x800CE134  s19a_800CE134  (113 insns) actor init, zone snap + reset count
 *
 * Work is zako10's layout (ZAKO10_WORK): PARAM is 14 bytes, so every member
 * from VISION on sits 4 bytes lower than the zako14 offsets — vision 0xB88,
 * alert_level 0xB94, start_pos 0xBD4, target_pos 0xBDC, field_BE8 0xBE4,
 * start_map 0xBE8, last_addr 0xBEC, target_addr 0xBF0, next_addr 0xC0C,
 * next_pos 0xC18 and field_C44 (short) 0xC3C.
 *
 * s14e_800C6A34 / s14e_800C6DB0 are the ported s14e helpers that also live
 * in this overlay (see s19a_800CDC70.c / s19a_800CDF44.c); s19a_800CDD54 is
 * the local target-hit reaction.  All three take the raw work pointer.
 *
 * Verified against the immutable target (build/canonical_targets/s19a.bin,
 * base 0x800C3208): 215/215 words byte-identical, including every relocation
 * word, and the whole s19a overlay relinks to the canonical SHA256.
 */






/* 0x800CDF9C -- per-frame sub-think chain; keeps the target available as
 * soon as any of the three subordinate states reports a hit. */
int s10a_800CA358( Work *work )
{
    if ( s14e_800C6A34( (char *)work ) | s19a_800CDD54( work )
         | s14e_800C6DB0( (char *)work ) )
    {
        work->target->class = TARGET_AVAIL;
        return 1;
    }

    return 0;
}

/* 0x800CE008 -- body/attack/touch target setup (byte-identical twin of
 * s19a_800CD180 in s19a_800CD048.c). */
void s19a_800CE008( Work *work )
{
    TARGET *target;
    TARGET *trg;
    int     life, faint;

    target = work->target;
    life = work->param.life;
    faint = work->param.faint;
    GM_SetTarget( target, TARGET_FLAG, ENEMY_SIDE, &ZAKO14_TARGET_SIZE );
    GM_SetPowerTarget( target, POWER_DECREASE, -1, life, faint, &ZAKO14_TARGET_FORCE );
    GM_SetCaptureTarget( target, -1, faint, NULL, NULL );
    GM_SetC4Target( target, &work->body.objs->objs[ 1 ].world );

    trg = &work->attack;
    GM_SetTarget( trg, TARGET_POWER, PLAYER_SIDE, &ZAKO14_ATTACK_SIZE );
    GM_SetPowerTarget( trg, POWER_CONST | POWER_EXPLODE, 5, 0, 3, &ZAKO14_ATTACK_FORCE );

    trg = &work->touch;
    GM_SetTarget( trg, TARGET_TOUCH, ENEMY_SIDE, &ZAKO14_TOUCH_SIZE );
    GM_SetPowerTarget( trg, POWER_CONST | POWER_EXPLODE, 5, 0, 0, &ZAKO14_TOUCH_FORCE );
}

/* 0x800CE134 -- actor init: snap to the bound-out zone, reset the think
 * counters, then consume one reset credit from param.g_flag. */
void s19a_800CE134( Work *work )
{
    HZD_ZON *zone;
    CONTROL *ctrl;
    int      addr;
    int      val;
    char     reset_num;

    ctrl = &work->control;
    work->field_9E4 = 1;
    GM_ConfigControlAttribute( ctrl, 0xD );

    s19a_800CE008( work );

    addr = HZD_BoundOutZone( ZAKO14Command.map->hzd, ZAKO14_PlayerAddress & 0xFF,
                             ZAKO14Command.zones[ ZAKO14Command.far_zone ], 200 );

    zone = &ctrl->map->hzd->def->zones[ addr ];
    ctrl->mov.vx = zone->x;
    ctrl->mov.vy = zone->y + 1000;
    ctrl->mov.vz = zone->z;
    ctrl->levels[ 0 ] = zone->y;

    ctrl->map = GM_GetMap( work->start_map );

    work->param.item = 1;
    work->think1 = 0;
    work->think2 = 0;
    work->think3 = 0;
    work->think4 = 0;
    work->count3 = 0;
    work->next_node = work->n_nodes - 1;

    work->target_addr = work->field_BE8;
    work->target_pos = work->start_pos;

    work->alert_level = 0;
    work->vision.facedir = 0;
    work->vision.range = 512;
    work->pad.sound = 0;
    work->pad.field_4 = 1;
    work->field_C44 = 0;
    work->target_map = work->start_map;
    work->vision.length = ZAKO14_EYE_LENGTH;
    work->next_pos = work->start_pos;

    val = work->field_BE8;
    work->next_addr = val;
    work->last_addr = val;

    reset_num = work->param.g_flag;
    if ( reset_num != 0xFF )
    {
        if ( !reset_num )
        {
            printf( " Err Err Enemy Reset Num Err CALL KOREKADOOOOOOOOOO!!\n" );
        }
        else
        {
            work->param.g_flag = reset_num - 1;
        }
    }
}


int s14e_800C6F40(int a0, int a1)
{
    int diff;

    if (a1 < 0 || a0 < 0)
    {
        return 0;
    }

    diff = GV_DiffDirS(a0, a1);
    if (diff < -0x380 || diff > 0x380)
    {
        return 0;
    }

    if (diff >= 0)
    {
        return 1;
    }

    return 2;
}


extern OBJECT *GM_PlayerBody;

void s10a_800CA3B4(char *work)
{
    int dy;
    int ang;
    int val;

    dy = GM_PlayerBody->objs->objs[6].world.t[1] - ((OBJECT *)(work + 0x9C))->objs->objs[6].world.t[1];
    ang = (ratan2(*(int *)(work + 0xC28), dy) & 0xFFF) - 0x400;
    val = GV_NearExp8(*(short *)(work + 0x734), ang);
    *(short *)(work + 0x734) = val;
    *(short *)(work + 0x754) = val;
    if (val < 0)
    {
        *(short *)(work + 0x75C) = val * 3;
    }
    else
    {
        *(short *)(work + 0x75C) = (val * 3) / 2;
    }
}


static const SVECTOR c_pos = { -200, 1000, 600, 0 };
static const SVECTOR c_dir = { 5, 0, 100, 0 };
static const SVECTOR c_size = { 400, 1000, 400, 0 };
const int s19a_dword_800E0058 = 0; /* unreferenced, as s03d_dword_800DB560 */

int s03d_800CDE1C(char *work)
{
    SVECTOR rot;
    SVECTOR pos;
    SVECTOR dir;
    SVECTOR size;
    TARGET *target;

    target = (TARGET *)(work + 0x994);
    pos = c_pos;
    dir = c_dir;
    size = c_size;
    GM_SetTarget(target, 4, 2, &size);
    DG_SetPos2((SVECTOR *)(work + 0x20), (SVECTOR *)(work + 0x28));
    DG_RotVector(&dir, &rot, 1);
    GM_SetPowerTarget(target, 0, 2, 0x20, 1, &rot);
    DG_PutVector(&pos, &target->center, 1);
    return GM_PowerTarget(target);
}



void s14e_800C712C(char *work)
{
    TARGET *target;

    target = (TARGET *)(work + 0x904);
    GM_SetPowerTarget(target, 7, 5, 0, 3, &ZAKO14_ATTACK_FORCE);
    GM_MoveTarget(target, (SVECTOR *)(work + 0x20));
    GM_PowerTarget(target);
}

/* s19a_800CE54C.c  —  zako14 pad-command -> action selection
 *
 * Reads pad.press (0xB38) and installs an act function:
 *   family A uses SetMode2 semantics  (action2 0x8F0 / time2 0x8F8, return 0)
 *   family B uses SetMode  semantics  (action 0x8EC / time 0x8F4,  return 1)
 * plus control.turn.vz 0x70 / .vx 0x6C and GM_ConfigMotionAdjust.
 *
 * Each arm is written out in full (like source/animal/zako11a/action.c
 * s11a_800CABF0): cc1psx cross-jumps the identical arm tails, reproducing
 * the single shared tail block placed after the last arm.
 */



static inline void SetModeZ14_Raw(char *work, void *action)
{
    *(void **)(work + 0x8EC) = action;
    *(int *)(work + 0x8F4) = 0;
    *(short *)(work + 0x70) = 0;
    *(short *)(work + 0x6C) = 0;
    GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
}

static inline void SetMode2Z14(char *work, void *action)
{
    if (*(void **)(work + 0x8F0) == NULL)
    {
        *(void **)(work + 0x8F0) = action;
        *(int *)(work + 0x8F8) = 0;
    }

    *(short *)(work + 0x70) = 0;
    *(short *)(work + 0x6C) = 0;
    GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
}

int s14e_800C7194(char *work)
{
    int press;

    press = *(int *)(work + 0xB38);

    if (press & 0x1)
    {
        SetMode2Z14(work, (void *)s11a_800CD198);
        return 0;
    }

    if (press & 0x2)
    {
        SetMode2Z14(work, (void *)s11a_800CD264);
        return 0;
    }

    if (press & 0x4)
    {
        SetMode2Z14(work, (void *)s11a_800CD330);
        return 0;
    }

    if (press & 0x2000)
    {
        SetMode2Z14(work, (void *)s11a_800CD3C8);
        return 0;
    }

    if (press & 0x40)
    {
        SetMode2Z14(work, (void *)s11a_800CD460);
        return 0;
    }

    if (press & 0x80)
    {
        SetMode2Z14(work, (void *)s11a_800CD514);
        return 0;
    }

    if (press & 0x400)
    {
        SetMode2Z14(work, (void *)s11a_800CD5DC);
        return 0;
    }

    if (press & 0x800)
    {
        SetMode2Z14(work, (void *)s11a_800CD680);
        return 0;
    }

    if (press & 0x200)
    {
        SetMode2Z14(work, (void *)s11a_800CD748);
        return 0;
    }

    if (press & 0x800000)
    {
        SetMode2Z14(work, (void *)s11a_800CD960);
        return 0;
    }

    if (press & 0x1000000)
    {
        SetMode2Z14(work, (void *)s11a_800CDAA8);
        return 0;
    }

    if (press & 0x100)
    {
        SetModeZ14_Raw(work, (void *)s14e_800C77F8);
        return 1;
    }

    if (press & 0x20)
    {
        SetModeZ14_Raw(work, (void *)s10a_800CAA88);
        return 1;
    }

    if (press & 0x400000)
    {
        SetModeZ14_Raw(work, (void *)s19a_800CED08);
        return 1;
    }

    if (press & 0x30000)
    {
        SetModeZ14_Raw(work, (void *)s10a_800CAB78);
        *(short *)(work + 0x734) = 0;
        return 1;
    }

    return 0;
}



/*
 * Motion table.  The zako11a-style code here indexes it from
 * s19a_dword_800C35B4; the zako10 objects linked into s19a index it as
 * ActionTable[ action - 4 ], so ActionTable starts four entries in.
 */
short s19a_dword_800C35B4[] = {
    19, 20, 10, 22,
};
short ActionTable[] = {
                     9, 34, 35, 36,
    45, 13, 12, 26, 15, 14, 16, 27,
     8, 46, 19, 21, 30, 31, 32, 33,
    37, 19, 19, 25,  5,  2, 42,  4,
    39, 40,  6,  7, 38,  3, 41, 17,
    18, 43, 23, 24, 28, 29,  0,  1,
    51, 17, 18, 43, 22
};

u_char  s19a_dword_800C3620[] = { 1, 4, 0, 0 };
u_char  s19a_dword_800C3624[] = { 255, 4, 0, 0 };
SVECTOR s19a_dword_800C3628 = { -150, 0, 300 };


void s10a_800CA640( Work *work, int time );
void s10a_800CA7E8( Work *work, int time );

static inline void SetActionZ14( Work *work, int action, int interp )
{
    work->act.motion1 = action;
    GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ action ], 0, interp );
}

static inline void SetModeZ14( Work *work, ACTION action )
{
    work->action = action;
    work->time = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
    GM_ConfigMotionAdjust( &work->body, NULL );
}

static inline void UnsetModeZ14( Work *work )
{
    work->act.motion2 = 0;
    GM_ConfigObjectOverride( &work->body, s19a_dword_800C35B4[ 0 ], 0, 4, 0 );
    work->action2 = NULL;
    work->time2 = 0;
    work->act.motion2 = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
}

/* 0x800CE750 : 106 insns */
void s10a_800CA640( Work *work, int time )
{
    work->target->class |= TARGET_FLAG;
    work->act_status |= 0x1;
    if ( ZAKO14Command.alert_mode == 0 ) work->target->class |= TARGET_C4;
    work->vision.length = ZAKO14_EYE_LENGTH;

    if ( time == 0 ) SetActionZ14( work, 0, 4 );

    if ( s10a_800CA358( work ) || s14e_800C7194( (char *)work ) )
    {
        UnsetModeZ14( work );
        return;
    }

    if ( work->pad.dir >= 0 )
    {
        if ( GV_DiffDirAbs( work->control.rot.vy, work->pad.dir ) < 256 )
        {
            if ( work->pad.field_4 & 1 )
            {
                SetActionZ14( work, 2, 4 );
            }
            else
            {
                SetActionZ14( work, 1, 4 );
            }

            SetModeZ14( work, s10a_800CA7E8 );
        }
        else
        {
            work->control.turn.vy = work->pad.dir;
        }
    }

    work->vision.facedir = work->control.rot.vy;
}

/* 0x800CE8F8 : 166 insns */
void s10a_800CA7E8( Work *work, int time )
{
    CONTROL *ctrl;
    SVECTOR *vecs;
    int      dir, motion, touches, touch, touch2, size;

    work->target->class |= TARGET_FLAG;
    if ( ZAKO14Command.alert_mode == 0 ) work->target->class |= TARGET_C4;
    work->vision.length = ZAKO14_EYE_LENGTH;

    if ( s10a_800CA358( work ) )
    {
        UnsetModeZ14( work );
        return;
    }

    if ( s14e_800C7194( (char *)work ) )
    {
        UnsetModeZ14( work );
        return;
    }

    ctrl = &work->control;
    vecs = ctrl->vecs;
    dir = work->pad.dir;
    motion = work->act.motion1;
    touch = -1;

    if ( ( work->pad.field_4 & 1 ) && motion != 2 )
    {
        SetActionZ14( work, 2, 4 );
    }

    if ( dir < 0 )
    {
        SetModeZ14( work, s10a_800CA640 );
        UnsetModeZ14( work );
        return;
    }

    touches = ctrl->n_touches;

    if ( touches > 0 )
    {
        touch = GV_VecDir2( vecs );
        if ( touches > 1 )
        {
            touch2 = GV_VecDir2( &ctrl->vecs[ 1 ] );
            if ( GV_DiffDirAbs( dir, touch2 ) < GV_DiffDirAbs( dir, touch ) )
            {
                touch = touch2;
            }
        }
    }

    if ( dir < 0 )
    {
        SetModeZ14( work, s10a_800CA640 );
        UnsetModeZ14( work );
        return;
    }

    switch ( s14e_800C6F40( dir, touch ) )
    {
    case 1:
        dir = ( touch - 1024 ) & 4095;
        break;
    case 2:
        dir = ( touch + 1024 ) & 4095;
        break;
    }

    if ( work->body.objs->bound_mode == 0 )
    {
        ctrl->rot.vy = dir;
        ctrl->turn.vy = dir;
    }
    else
    {
        ctrl->turn.vy = dir;
    }

    size = 0;
    if ( motion == 1 )
    {
        size = 50;
    }
    else if ( motion == 2 )
    {
        size = 100;
    }

    ctrl->step.vx = size * rsin( dir ) / 4096;
    ctrl->step.vz = size * rcos( dir ) / 4096;
    work->vision.facedir = work->control.rot.vy;
}


extern short s19a_dword_800C35B4[];

void s14e_800C77F8(char *work, int flag)
{
    if (flag == 0)
    {
        *(int *)(work + 0x8DC) = 3;
        *(short *)(work + 0x8E0) = 0x23;
        GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[35], 0, 4);
    }

    if (!s10a_800CA358((Work *)work) && *(short *)(work + 0xB6) != 0)
    {
        *(int *)(work + 0xB40) = 0;
        *(void **)(work + 0x8EC) = (void *)s14e_800C8898;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
}


#define __ZAKO_BUGFIX__
#define MOTION_DATA OAR_ENEMY
#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_AMBIENT | DG_FLAG_IRTEXTURE )
#define WEAPON_FLAG ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_ONEPIECE )

extern void *NewLSight( SVECTOR *from, SVECTOR *to, int color );
extern void   *AN_HeadMark( MATRIX *world, int mark );
extern void   *NewItemPut( SVECTOR *pos, SVECTOR *step, ITEM_INFO *info );
extern CONTROL *GM_WhereList[ 96 ];
extern int HZD_OnlineHazardCheck( HZD_HDL *hzd, SVECTOR *a, SVECTOR *b, int chk, int seg );
extern short ActionTable[];
extern void *NewHumanShadow2(CONTROL *control, OBJECT *parent, SVECTOR indices, int **enabled);
extern void *NewGunLight(MATRIX *world, int **pvisible);
extern void *NewEyeflash(MATRIX *world, SVECTOR *arg1, const char *texture, int arg3);
extern void AN_Breath(MATRIX *matrix);

static inline void SetModeNoAdjustZ14( Work *work, ACTION action )
{
    work->action = action;
    work->time = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
}


void s10a_800CA640( Work *work, int time );

void s10a_800CAA88( Work *work, int time )
{
    CONTROL *ctrl = &work->control;
    unsigned short usdir;

    work->target->class |= TARGET_FLAG;
    work->vision.length = ZAKO14_EYE_LENGTH;

    if ( time == 0 )
    {
        work->act.motion1 = 16;
        GM_ConfigObjectAction( &work->body, ActionTable[ 12 ], 0, 4 );
    }

    if ( s10a_800CA358( work ) == 0 )
    {
        if ( work->body.is_end != 0 || !( work->pad.press & 0x20 ) )
        {
            work->action = s10a_800CA640;
            work->time = 0;
            work->control.turn.vx = work->control.turn.vz = 0;
            GM_ConfigMotionAdjust( &work->body, 0 );
        }
        else
        {
            usdir = work->sn_dir;
            ctrl->step.vx = 0;
            ctrl->step.vz = 0;
            ctrl->turn.vy = usdir;
            work->vision.facedir = work->control.rot.vy;
        }
    }
}

void s19a_800CED08(void)
{
}



void s10a_800CAB78(char *work, int time)
{
    int press;

    (*(TARGET **)(work + 0x900))->class |= 0x9F;
    press = *(int *)(work + 0xB38);
    *(short *)(work + 0xB8C) = ZAKO14_EYE_LENGTH;

    if (time == 0)
    {
        if (press & 0x10000)
        {
            *(short *)(work + 0x8E0) = 3;
            GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[3], 0, 4);
        }
        else
        {
            *(short *)(work + 0x8E0) = 5;
            GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[5], 0, 4);
        }

        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), (SVECTOR *)(work + 0x724));
    }

    s10a_800CA3B4(work);

    if (s10a_800CA358((Work *)work) != 0)
    {
        return;
    }

    if (!(press & 0x30000))
    {
        *(void **)(work + 0x8EC) = (void *)s10a_800CA640;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
        return;
    }

    if (press & 0x40000)
    {
        *(void **)(work + 0x8EC) = (void *)s10a_800CACFC;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        return;
    }

    if (press & 0x80000)
    {
        *(void **)(work + 0x8EC) = (void *)s14e_800C7B9C;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
        return;
    }

    if (press & 0x100000)
    {
        *(void **)(work + 0x8EC) = (void *)s14e_800C7CD0;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        return;
    }

    if (press & 0x200000)
    {
        *(void **)(work + 0x8EC) = (void *)s14e_800C7E28;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        return;
    }

    *(short *)(work + 0x6E) = *(unsigned short *)(work + 0xB48);
    *(short *)(work + 0xB88) = *(unsigned short *)(work + 0x2A);
}


#define __ZAKO_BUGFIX__
#define MOTION_DATA OAR_ENEMY
#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_AMBIENT | DG_FLAG_IRTEXTURE )
#define WEAPON_FLAG ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_ONEPIECE )



extern int s10a_800CB370( char *work, int idx );

void s10a_800CACFC( Work *work, int time )
{
    work->target->class |= TARGET_FLAG;
    work->vision.length = ZAKO14_EYE_LENGTH;

    if ( time == 0 )
    {
        work->act.motion1 = 4;
        GM_ConfigObjectAction( &work->body, ActionTable[ 0 ], 0, 0 );
        s10a_800CB370( (char *)work, 3 );
        GM_ConfigMotionAdjust( &work->body, work->adjust );
    }

    s10a_800CA3B4( (char *)work );
    if ( s10a_800CA358( work ) == 0 )
    {
        SetModeNoAdjustZ14( work, (ACTION)s10a_800CAB78 );
    }
}



void s14e_800C7B9C(char *work, int time)
{
    SVECTOR *rot;

    (*(TARGET **)(work + 0x900))->class |= 0x9F;
    *(short *)(work + 0xB8C) = ZAKO14_EYE_LENGTH;

    if (time == 0)
    {
        *(short *)(work + 0x8E0) = 5;
        GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[5], 0, 4);
        *(short *)(work + 0x6E) = *(short *)(work + 0xB48);
    }

    if (s10a_800CA358((Work *)work))
    {
        return;
    }

    if (time >= 16)
    {
        rot = (SVECTOR *)(work + 0x28);
        if (time < 31)
        {
            rot->vy = (rot->vy - 0x20) & 0xFFF;
        }
        else if (time < 61)
        {
            rot->vy = (rot->vy + 0x20) & 0xFFF;
        }
        else if (time < 76)
        {
            rot->vy = (rot->vy - 0x20) & 0xFFF;
        }

        if ((time & 1) == 0)
        {
            GM_SeSet((SVECTOR *)(work + 0x20), 0x2E);
            s10a_800CB370((char *)work, 3);
        }

        if (time >= 77)
        {
            *(void **)(work + 0x8EC) = (void *)s10a_800CAB78;
            *(int *)(work + 0x8F4) = 0;
            *(short *)(work + 0x70) = 0;
            *(short *)(work + 0x6C) = 0;
            GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
        }

        *(short *)(work + 0x6E) = rot->vy;
    }
}


extern SVECTOR        GM_PlayerPosition;
extern void          *NewGrenadeEnemy(CONTROL *control, OBJECT *parent, int num_parent, u_long *flags, SVECTOR *pos, int side);

void s14e_800C7CD0(char *work, int time)
{
    (*(TARGET **)(work + 0x900))->class |= 0x9F;
    *(short *)(work + 0xB8C) = ZAKO14_EYE_LENGTH;

    if (time == 0)
    {
        *(short *)(work + 0x8E0) = 7;
        GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[7], 0, 4);
        *(void **)(work + 0xB54) = NewGrenadeEnemy((CONTROL *)(work + 0x20), (OBJECT *)(work + 0x9C), 9, (u_long *)(work + 0xB50), &GM_PlayerPosition, 2);
    }

    if (time >= 5)
    {
        *(int *)(work + 0xB50) |= 1;
    }

    if (time == 0x11)
    {
        GM_SeSet((SVECTOR *)(work + 0x20), 0x2C);
    }

    if (time == 0x2D)
    {
        *(int *)(work + 0xB50) |= 4;
    }

    if (s10a_800CA358((Work *)work) != 0)
    {
        GV_DestroyActor(*(GV_ACT **)(work + 0xB54));
        return;
    }

    if (*(short *)(work + 0xB6) != 0)
    {
        GV_DestroyActor(*(GV_ACT **)(work + 0xB54));
        *(void **)(work + 0x8EC) = (void *)s10a_800CAB78;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
}



void s14e_800C7E28(char *work, int time)
{
    (*(TARGET **)(work + 0x900))->class |= 0x9F;
    *(short *)(work + 0xB8C) = ZAKO14_EYE_LENGTH;

    if (time == 0)
    {
        *(short *)(work + 0x8E0) = 8;
        GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[8], 0, 0);
    }

    if (time == 3)
    {
        if (s03d_800CDE1C(work))
        {
            GM_SeSet((SVECTOR *)(work + 0x20), 0x25);
        }
    }

    *(short *)(work + 0x6E) = *(unsigned short *)(work + 0xC2C);

    if (s10a_800CA358((Work *)work) == 0 && *(short *)(work + 0xB6) != 0)
    {
        *(void **)(work + 0x8EC) = (void *)s10a_800CAB78;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
}



void s11a_800CB964(char *work, int flag)
{
    *(short *)(work + 0xB8C) = 0;

    if (flag == 0)
    {
        *(short *)(work + 0x8E0) = 0x15;
        GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[21], 0, 4);
    }

    if (!s10a_800CA358((Work *)work))
    {
        (*(TARGET **)(work + 0x900))->class |= 0x9F;
        if (*(short *)(work + 0xB6) != 0)
        {
            *(int *)(work + 0x8FC) = 1;
            *(void **)(work + 0x8EC) = (void *)s10a_800CA640;
            *(int *)(work + 0x8F4) = 0;
            *(short *)(work + 0x70) = 0;
            *(short *)(work + 0x6C) = 0;
            GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
        }
    }
}



extern void s14e_800CA2E4( Work *work, int a, int b );

void s19a_800CF340( Work *work, int time )
{
    TARGET  *target;
    CONTROL *control;

    target = work->target;
    control = &work->control;

    work->act.field_1E = 0;
    work->act_status |= 0x8;

    if ( time == 0 )
    {
        work->act.field_14 = 6;
        work->act.motion1 = 31;
        GM_ConfigObjectAction( &work->body, ((short *)&s19a_dword_800C35B4)[ 31 ], 0, 4 );
    }

    if ( time > 7 && time < 20 )
    {
        s14e_800C712C( (char *)work );
    }

    if ( work->act.motion1 == 31 )
    {
        if ( time == 22 )
        {
            if ( ( control->mov.vy - control->levels[ 0 ] ) < 2000 )
            {
                GM_SeSetMode( &control->mov, 142, GM_SEMODE_BOMB );
                GM_SeSetMode( &control->mov, 51, GM_SEMODE_BOMB );
                s14e_800CA2E4( work, 6, 0 );
                GM_SetNoise( 100, 4, &control->mov );
            }
            else if ( ( control->mov.vy - control->levels[ 0 ] ) > 3000 )
            {
                work->target->vital = 0;
                GM_SeSetMode( &control->mov, 142, GM_SEMODE_BOMB );
            }
        }

        if ( work->body.is_end )
        {
            if ( control->grounded == 0 )
            {
                work->act.motion1 = 40;
                GM_ConfigObjectAction( &work->body, ((short *)&s19a_dword_800C35B4)[ 40 ], 0, 4 );
            }
            else
            {
                SetModeZ14_VzVx( work, (ACTION)s14e_800C8898 );
            }
        }
    }
    else if ( control->grounded != 0 )
    {
        GM_SeSetMode( &control->mov, 142, GM_SEMODE_BOMB );
        GM_SeSetMode( &control->mov, 51, GM_SEMODE_BOMB );
        GM_SetNoise( 100, 4, &control->mov );
        s14e_800CA2E4( work, 6, 1 );

        if ( work->target->vital <= 0 )
        {
            SetModeZ14_VzVx( work, s19a_800D073C );
        }
        else
        {
            SetModeZ14_VzVx( work, (ACTION)s14e_800C8898 );
        }
    }

    if ( time < 24 )
    {
        control->turn = *target->field_1C;
    }

    if ( time < 22 )
    {
        work->control.hzd_height = -32767;
    }
}


extern CONTROL *GM_PlayerControl;
extern SVECTOR  s19a_dword_800C3628;

void s14e_800C82D0(char *work)
{
    SVECTOR pos;

    *(SVECTOR *)(work + 0x6C) = GM_PlayerControl->rot;
    DG_SetPos2(&GM_PlayerPosition, &GM_PlayerControl->rot);
    DG_PutVector(&s19a_dword_800C3628, &pos, 1);
    GV_SubVec3(&pos, (SVECTOR *)(work + 0x20), (SVECTOR *)(work + 0x64));
}


extern u_char s19a_dword_800C3620[];
extern u_char s19a_dword_800C3624[];

extern void *NewPadVibration( unsigned char *data, int time );

void s19a_800CF6B8( Work *work, int time )
{
    TARGET *target;
    int     motion;

    target = work->target;
    motion = work->act.motion1;

    work->act.field_1E = 0;
    work->act_status |= 0xC;

    if ( time == 0 )
    {
        work->field_B5A = target->faint;
        GM_SeSet( &work->control.mov, 143 );
    }

    if ( work->field_B5A != target->faint )
    {
        GM_SeSet( &work->control.mov, 143 );
        work->field_B5A = target->faint;
    }

    if ( target->damaged & TARGET_POWER )
    {
        s14e_800CA2E4( work, 5, 0 );
        GM_SeSet( &work->control.mov, 143 );

        target->force = DG_ZeroVector;
        target->damage = 0;
        target->damaged = 0;

        if ( target->vital <= 0 )
        {
            if ( target->a_mode == 1 )
            {
                ((short *)work)[ 0xC3C / 2 ] = 1;
            }

            work->act.field_14 = 5;
            target->side = ENEMY_SIDE;
            SetModeZ14_VzVx( work, s19a_800D0048 );
            target->captured = 0;
        }
    }

    switch ( GM_PlayerAction )
    {
    case 7:
    case 13:
        if ( motion != 27 && motion != 48 )
        {
            target->side = PLAYER_SIDE;
            work->act.motion1 = 27;
            GM_ConfigObjectAction( &work->body, ((short *)&s19a_dword_800C35B4)[ 27 ], 0, 4 );
            work->field_B5C = 0;
        }

        if ( work->field_B5C == 50 && target->faint > 0 )
        {
            work->act.motion1 = 48;
            GM_ConfigObjectAction( &work->body, ((short *)&s19a_dword_800C35B4)[ 48 ], 0, 4 );
        }

        if ( motion == 48 && !( work->field_B5C & 7 ) )
        {
            NewPadVibration( s19a_dword_800C3620, 1 );
            NewPadVibration( s19a_dword_800C3624, 2 );
        }

        work->control.turn = GM_PlayerControl->rot;
        s14e_800C82D0( (char *)work );
        work->field_B5C++;
        break;
    case 38:
        if ( motion != 28 )
        {
            target->side = PLAYER_SIDE;
            work->act.motion1 = 28;
            GM_ConfigObjectAction( &work->body, ((short *)&s19a_dword_800C35B4)[ 28 ], 0, 4 );
        }

        work->control.turn = GM_PlayerControl->rot;
        s14e_800C82D0( (char *)work );
        break;
    case 39:
        work->act.field_14 = 4;
        target->side = ENEMY_SIDE;
        target->vital = 0;
        SetModeZ14_VzVx( work, s19a_800D0048 );
        return;
    default:
        work->act.field_14 = 5;
        target->side = ENEMY_SIDE;
        SetModeZ14_VzVx( work, s19a_800D0048 );
        return;
    }

    if ( work->sn_dis > 800 )
    {
        target->captured = 0;
    }

    work->target->class |= ( TARGET_POWER | TARGET_SEEK );
    work->vision.facedir = work->control.rot.vy;
}



void s14e_800C86D4(char *work, int flag)
{
    if (flag == 0)
    {
        *(short *)(work + 0x8E0) = 0x26;
        GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[38], 0, 4);
    }

    if (*(short *)(work + 0xB6) != 0)
    {
        *(void **)(work + 0x8EC) = (void *)s19a_800D073C;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
}



void s14e_800C8748(char *work, int time)
{
    SVECTOR *mov;
    int      base;

    mov = (SVECTOR *)(work + 0x20);

    *(short *)(work + 0x8E6) = 0;
    *(short *)(work + 0xB8C) = 0;
    *(int *)(work + 0xB6C) |= 8;

    if (time == 0)
    {
        *(short *)(work + 0x8E0) = 32;
        GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[32], 0, 4);
        (*(TARGET **)(work + 0x900))->faint = 0;
    }

    if (s10a_800CA358((Work *)work) != 0)
    {
        return;
    }

    base = 10;

    if (time == base)
    {
        *(int *)(work + 0x8DC) = 1;
        *(short *)(work + 0x8E0) = 37;
        GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[37], 0, 4);
    }
    else
    {
        (*(TARGET **)(work + 0x900))->class |= 0x9F;
    }

    if (time == base + 24)
    {
        GM_SeSet(mov, 81);
    }

    if (time == base + 46)
    {
        GM_SeSet(mov, 51);
    }

    if (time < base + 50)
    {
        return;
    }

    if (*(short *)(work + 0xB6) != 0)
    {
        *(void **)(work + 0x8EC) = (void *)s14e_800C8898;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
}



void s14e_800C8898(char *work, int time)
{
    int x;

    *(int *)(work + 0xB6C) |= 0x20;

    if (time == 0)
    {
        if (*(int *)(work + 0x8DC) < 3)
        {
            if (*(int *)(work + 0x8DC) == 1)
            {
                *(short *)(work + 0x8E0) = 0x29;
                GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[41], 0, 4);
            }
            else
            {
                *(short *)(work + 0x8E0) = 0x27;
                GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[39], 0, 4);
            }
        }
        else
        {
            *(short *)(work + 0x8E0) = 0x28;
            GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[40], 0, 4);
        }

        x = (short)(*(short *)(work + 0x20) % 30);
        if (x < 0)
        {
            x = -x;
        }
        *(short *)(work + 0xB5A) = x + 10;
    }

    if (s19a_800CDCFC(work))
    {
        *(void **)(work + 0x8EC) = (void *)s14e_800C8A10;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
    else if (*(short *)(work + 0xB5A) < time)
    {
        if ((*(TARGET **)(work + 0x900))->faint <= 0)
        {
            (*(TARGET **)(work + 0x900))->faint = *(unsigned short *)(work + 0xB80);
        }

        *(void **)(work + 0x8EC) = (void *)s19a_800CFE30;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
}


extern void  s19a_800D1638(char *work);

void s14e_800C8A10(char *work, int time)
{
    if (time == 0)
    {
        if (*(int *)(work + 0x8DC) < 3)
        {
            *(short *)(work + 0x8E0) = 0x2E;
            GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[46], 0, 4);
        }
        else
        {
            *(short *)(work + 0x8E0) = 0x2F;
            GM_ConfigObjectAction((OBJECT *)(work + 0x9C), s19a_dword_800C35B4[47], 0, 4);
        }

        GM_SeSet((SVECTOR *)(work + 0x20), 0x36);
    }

    if (time == 4)
    {
        s19a_800D1638(work);
    }

    if (*(short *)(work + 0xB6) != 0)
    {
        *(void **)(work + 0x8EC) = (void *)s19a_800D073C;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
}



/*
 * s19a_800CFE30.s (0x800CFE30..0x800D0834) -- 5 callables, one stub.
 *
 * Direct ports of the verified zako14 siblings (source/animal/zako14/
 * zako14com.c + source/overlays/s14e/animal/zako14/zako14_data.c):
 *   0x800CFE30  ~ s14e_800C8AD8   (action re-pick on field_14 / field_B5A)
 *   0x800CFF34  ~ s14e_800C8BE8   (attack entry)
 *   0x800D0048  ~ s14e_800C8CF8   (field_14 state machine, 2 jump tables)
 *   0x800D055C  ~ s14e_800C8898   (motion1 >= 0x27 idle branch)
 *   0x800D073C  ~ s14e_800C94A8   (death/fall mode)
 */


/* sibling overlay entry points, already matched */
extern void s14e_800CA2E4( Work *work, int a1, int a2 );  /* 0x800D1564 */
extern void s14e_800CA354( Work *work );                  /* 0x800D15D4 */
void        s19a_800D055C( Work *work, int time );
void        s19a_800D073C( Work *work, int time );

/*
 * SetModeZ14_VzVx (zako.h): turn.vz first, then turn.vx, then the motion adjust.
 * Retail stores 0x70 (vz) before 0x6C (vx) and puts the vx store in the
 * GM_ConfigMotionAdjust delay slot.
 */
/* 0x800CFE30 : 65 insns */
void s19a_800CFE30( Work *work, int time )
{
    work->act.field_1E = 0;
    work->act_status |= 0x8;

    if ( time == 0 )
    {
        if ( work->act.field_14 < 3 )
        {
            if ( work->field_B5A >= 150 )
            {
                work->act.motion1 = 44;
                GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 44 ], 0, 4 );
            }
            else
            {
                work->act.motion1 = 42;
                GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 42 ], 0, 4 );
            }
        }
        else
        {
            if ( work->field_B5A >= 150 )
            {
                work->act.motion1 = 45;
                GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 45 ], 0, 4 );
            }
            else
            {
                work->act.motion1 = 43;
                GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 43 ], 0, 4 );
            }
        }
    }

    if ( work->body.is_end != 0 )
    {
        SetModeZ14_VzVx( work, s10a_800CA640 );
    }
}

/* 0x800CFF34 : 69 insns */
void s19a_800CFF34( Work *work, int time )
{
    CONTROL *ctrl;
    TARGET  *target;

    work->act.field_1E = 0;
    work->target->class |= TARGET_FLAG;
    work->vision.length = *(u_short *)&ZAKO14_EYE_LENGTH;   /* lhu 0x800C3794 */
    work->act_status |= 0x8;

    if ( s10a_800CA358( work ) != 0 )
    {
        return;
    }

    target = work->target;
    if ( time == 0 )
    {
        work->act.motion1 = 15;
        GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 15 ], 0, 4 );

        ctrl = &work->control;
        GM_SeSetMode( &ctrl->mov, 0x8D, GM_SEMODE_BOMB );

        if ( target->a_mode == 3 )
        {
            GM_SeSet( &ctrl->mov, 0x34 );
            s14e_800CA354( work );
        }
        else
        {
            s14e_800CA2E4( work, 5, 0 );
        }
    }

    if ( work->body.is_end != 0 )
    {
        SetModeZ14_VzVx( work, s10a_800CA640 );
    }
}

/* 0x800D0048 : 325 insns, two 6-entry jump tables (rdata 0x800E005C/0074) */
void s19a_800D0048( Work *work, int time )
{
    ACT     *act;
    CONTROL *control;

    work->act.field_1E = 0;
    work->act_status |= 0x8;

    act = &work->act;
    control = &work->control;
    control->step = work->target->force;

    if ( time == 0 )
    {
        switch ( act->field_14 )
        {
        case 0:
            GM_SeSet( &control->mov, 0x34 );
            work->act.motion1 = 34;
            GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 34 ], 0, 4 );
            GM_SeSetMode( &control->mov, 0x8E, GM_SEMODE_BOMB );
            s14e_800CA2E4( work, 5, 0 );
            work->field_B5A = 17;
            break;

        case 1:
            work->act.motion1 = 37;
            GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 37 ], 0, 4 );

            if ( work->target->vital <= 0 )
            {
                if ( GM_Weapon == 9 )
                {
                    s14e_800CA2E4( work, 6, 2 );
                }
                else
                {
                    s14e_800CA2E4( work, 6, 1 );
                }
                GM_SeSetMode( &control->mov, 0x91, GM_SEMODE_BOMB );
            }
            else
            {
                s14e_800CA2E4( work, 5, 0 );
                GM_SeSetMode( &control->mov, 0x8E, GM_SEMODE_BOMB );
            }

            work->field_B5A = 46;
            break;

        case 3:
            GM_SeSetMode( &control->mov, 0x8E, GM_SEMODE_BOMB );
            work->act.motion1 = 35;
            GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 35 ], 0, 4 );
            s14e_800CA2E4( work, 5, 0 );
            work->field_B5A = 17;
            break;

        case 2:
            GM_SeSetMode( &control->mov, 0x8E, GM_SEMODE_BOMB );
            work->act.motion1 = 36;
            GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 36 ], 0, 4 );
            s14e_800CA2E4( work, 5, 0 );
            work->field_B5A = 37;
            break;

        case 4:
            GM_SeSet( &control->mov, 0x90 );
            work->act.motion1 = 29;
            GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 29 ], 0, 4 );
            work->field_B5A = 67;
            break;

        case 5:
            work->act.motion1 = 30;
            GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 30 ], 0, 4 );
            work->field_B5A = 15;
            break;
        }
    }

    switch ( act->field_14 )
    {
    case 0:
        if ( time < 12 )
        {
            control->turn.vy += 170;
        }

        if ( time > 6 && time < 30 )
        {
            s14e_800C712C( (char *)work );
        }

        if ( time < 20 )
        {
            work->control.hzd_height = -32767;
        }
        break;

    case 1:
        if ( time == 24 )
        {
            GM_SeSet( &control->mov, 0x51 );
        }
        break;

    case 3:
        if ( time > 6 && time < 30 )
        {
            s14e_800C712C( (char *)work );
        }

        if ( time < 15 )
        {
            control->hzd_height = -32767;
        }
        break;

    case 2:
        if ( time > 6 && time < 30 )
        {
            s14e_800C712C( (char *)work );
        }

        if ( time < 20 )
        {
            control->hzd_height = -32767;
        }
        break;

    case 4:
    case 5:
        work->act_status |= 0x4;
        break;
    }

    if ( time > 16 && control->grounded != 0 )
    {
        control->step = DG_ZeroVector;
    }

    if ( time == work->field_B5A )
    {
        if ( ( control->mov.vy - control->levels[ 0 ] ) < 2000 )
        {
            GM_SeSet( &control->mov, 0x33 );
            GM_SetNoise( 100, 4, &control->mov );
            s14e_800CA2E4( work, 6, 0 );
        }
        else if ( ( control->mov.vy - control->levels[ 0 ] ) > 3000 )
        {
            work->target->vital = 0;
            SetModeZ14_VzVx( work, s19a_800D055C );
            return;
        }
    }

    if ( work->body.is_end )
    {
        work->act.field_1E = 1;
        work->target->force = DG_ZeroVector;

        if ( work->target->vital <= 0 )
        {
            SetModeZ14_VzVx( work, s19a_800D073C );
        }
        else
        {
            SetModeZ14_VzVx( work, (ACTION)s14e_800C8898 );
        }
    }
}

/* 0x800D055C : 120 insns */
void s19a_800D055C( Work *work, int time )
{
    CONTROL *control;

    work->act.field_1E = 0;
    work->act_status |= 0x8;

    control = &work->control;
    control->step = work->target->force;

    if ( time == 0 && work->act.field_14 != 2 )
    {
        GM_SeSet( &control->mov, 0x8E );
    }

    if ( time >= 17 && control->grounded != 0 )
    {
        control->step = DG_ZeroVector;
    }

    if ( work->act.motion1 < 0x27 )
    {
        if ( work->body.is_end != 0 )
        {
            if ( work->act.field_14 < 3 )
            {
                if ( work->act.field_14 == 1 )
                {
                    work->act.motion1 = 41;
                    GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 41 ], 0, 4 );
                }
                else
                {
                    work->act.motion1 = 39;
                    GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 39 ], 0, 4 );
                }
            }
            else
            {
                work->act.motion1 = 40;
                GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 40 ], 0, 4 );
            }
        }
    }
    else if ( control->grounded )
    {
        work->act.field_1E = 1;
        work->target->force = DG_ZeroVector;
        GM_SeSet( &control->mov, 0x33 );
        s14e_800CA2E4( work, 6, 1 );
        SetModeZ14_VzVx( work, s19a_800D073C );
    }
}

/* 0x800D073C : 63 insns */
void s19a_800D073C( Work *work, int time )
{
    work->act_status |= 0x40;

    if ( time == 0 )
    {
        if ( work->act.field_14 < 3 )
        {
            if ( work->act.field_14 == 1 )
            {
                work->act.motion1 = 51;
                GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 51 ], 0, 4 );
            }
            else
            {
                work->act.motion1 = 49;
                GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 49 ], 0, 4 );
            }
        }
        else
        {
            work->act.motion1 = 50;
            GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 50 ], 0, 4 );
        }

        GM_ConfigControlAttribute( &work->control, 0 );
        work->alert_level = 0;                  /* sw 0xB94 */
    }

    if ( time & 2 )
    {
        work->field_9E4 = 0;
    }
    else
    {
        work->field_9E4 = 1;
    }

    if ( time >= 9 )
    {
        SetModeZ14_VzVx( work, (ACTION)s14e_800C95B8 );
    }
}


void s14e_800C95B8(char *work, int time)
{
    *(int *)(work + 0xB6C) |= 0x40;

    if (time == 0)
    {
        *(int *)(work + 0x9E4) = 0;
        *(SVECTOR *)(work + 0x20) = ZAKO14_NO_POINT;
        ZAKO14Command.watchers[*(signed char *)(work + 0xB74)].field_4 = 1;

        if (*(short *)(work + 0xC3C) == 0)
        {
            GM_EnemyKillCount++;
        }
    }

    if (ZAKO14Command.watchers[*(signed char *)(work + 0xB74)].field_4 == 2)
    {
        s19a_800CE134((Work *)work);

        *(void **)(work + 0x8EC) = (void *)s10a_800CA640;
        *(int *)(work + 0x8F4) = 0;
        *(short *)(work + 0x70) = 0;
        *(short *)(work + 0x6C) = 0;
        GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
    }
}


#define __ZAKO_BUGFIX__
#define MOTION_DATA OAR_ENEMY
#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_AMBIENT | DG_FLAG_IRTEXTURE )
#define WEAPON_FLAG ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_ONEPIECE )


void s10a_800CA640( Work *work, int time );

void s10a_800CADC4( Work *work )
{
    ACT     *act;
    CONTROL *control;
    ACTION   action;
    int      time;

    act = &work->act;
    control = &work->control;

    work->trigger = 0;
    work->vision.length = 0;
    work->target->class = TARGET_AVAIL;
    work->field_8FC = 0;
    work->act_status = 0;
    work->field_C38 = 0;

    action = work->action;

    control->height = ( work->body.height * work->scale ) / 4096;
    control->hzd_height = control->levels[ 0 ] + 750;

    time = work->time++;

    if ( action == NULL )
    {
        action = s10a_800CA640;
        work->action = s10a_800CA640;
    }

    action( work, time );

    action = work->action2;
    if ( work->action2 != NULL )
    {
        time = work->time2++;
        action( work, time );
    }

    if ( act->field_1E == 0 )
    {
        control->r_sphere = GV_NearExp2( control->r_sphere, act->field_1C );
    }
    else
    {
        control->r_sphere = -1;
    }

    if ( work->target->class & TARGET_POWER )
    {
        work->hom->flag = 1;
    }
    else
    {
        work->hom->flag = 0;
    }

    if ( act->field_04 < 0 && control->grounded ) act->field_04 = 0;

    act->field_04 -= 16;
    control->step.vy = act->field_04;

    if ( work->mark_time > 0 ) work->mark_time--;
}
