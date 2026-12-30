#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "psxdefs.h"

#include "jeep.h"

/* The jeep Liquid drives (jeep2.c). */
typedef struct _Jeep2Work Jeep2Work;

typedef void (*Jeep2Func)(Jeep2Work *work);

struct _Jeep2Work
{
    /* +0x000 */ GV_ACT         actor;
    /* +0x020 */ GV_ACT        *liquid;          // jeep_liq.c actor
    /* +0x024 */ CONTROL        control;
    /* +0x0A0 */ TARGET        *target;
    /* +0x0A4 */ OBJECT         jeep_b;
    /* +0x188 */ OBJECT         jeep_t;
    /* +0x26C */ OBJECT_NO_ROTS gun;
    /* +0x290 */ MATRIX         light[2];
    /* +0x2D0 */ OBJECT_NO_ROTS fhl;
    /* +0x2F4 */ OBJECT_NO_ROTS hl;
    /* +0x318 */ MATRIX         light2;
    /* +0x338 */ char           pad_338[0x358 - 0x338];
    /* +0x358 */ VECTOR         pos;             // world position
    /* +0x368 */ VECTOR         old_pos;
    /* +0x378 */ SVECTOR        speed;
    /* +0x380 */ SVECTOR        field_380;
    /* +0x388 */ SVECTOR        old_speed;
    /* +0x390 */ SVECTOR        rot;
    /* +0x398 */ SVECTOR        old_rot;
    /* +0x3A0 */ int            lateral;         // offset from the road centre
    /* +0x3A4 */ int            lateral_target;
    /* +0x3A8 */ int            velocity;
    /* +0x3AC */ int            old_velocity;
    /* +0x3B0 */ int            target_velocity;
    /* +0x3B4 */ int            flags;
    /* +0x3B8 */ int            shake;           // swerve amplitude after a hit
    /* +0x3BC */ int            se_timer;
    /* +0x3C0 */ int            field_3C0;
    /* +0x3C4 */ int            liq_hit;         // set by jeep_liq.c when Liquid is hit
    /* +0x3C8 */ int            time;
    /* +0x3CC */ int            step;            // step of the current state
    /* +0x3D0 */ Jeep2Func      state;
    /* +0x3D4 */ int            field_3D4;
    /* +0x3D8 */ int            field_3D8;
    /* +0x3DC */ Jeep2Func      speed_func;
    /* +0x3E0 */ int            sub_time;        // counter of steer_func / mode_func
    /* +0x3E4 */ int            sub_step;        // step of steer_func / mode_func
    /* +0x3E8 */ Jeep2Func      steer_func;
    /* +0x3EC */ int            field_3EC;
    /* +0x3F0 */ int            field_3F0;
    /* +0x3F4 */ int            field_3F4;
    /* +0x3F8 */ Jeep2Func      mode_func;
}; /* 0x3FC */

extern void    s19b_jeep_gls_800CEC24(int arg0, SVECTOR *out);
extern void   *NewJeepLamp2(MATRIX *root);
extern void    s19b_jeep2_800D6AD8(Jeep2Work *work);
extern int     s19b_jeep_gls_800CEDFC(int arg0, int arg1);
extern int     s19b_spark2_m_800D9C90(CONTROL *control, VECTOR *pos, int *unused, SVECTOR *out);
extern int     s19b_spark2_m_800D9EC0(SVECTOR *pos, SVECTOR *rot, SVECTOR *cur, SVECTOR *prev);
extern void    s19b_spark2_m_800DA0B4(SVECTOR *rots, int arg1, SVECTOR *from, SVECTOR *to);
extern GV_ACT *s19b_spark2_m_800D8670(CONTROL *root_ctrl, MATRIX *root_mat, int *hit);
extern int     s19b_jeep_800D399C(void);
extern int     s19b_jeep_800D39B4(SVECTOR *dst);
extern void    s19b_jlamp_800D0A20(int arg0);
extern u_char  s19b_dword_800C3A9C[];

void s19b_jeep_liq_800D6FB8(Jeep2Work *work);
void s19b_jeep_liq_800D7114(Jeep2Work *work);
void s19b_jeep_liq_800D7200(Jeep2Work *work);
void s19b_jeep_liq_800D7330(Jeep2Work *work);
void s19b_jeep_liq_800D7468(Jeep2Work *work);
void s19b_jeep_liq_800D76B0(Jeep2Work *work);
void s19b_jeep_liq_800D76F8(Jeep2Work *work, Jeep2Func func);
int  s19b_jeep_liq_800D771C(int center, int from, int to);
void s19b_jeep_liq_800D77F0(Jeep2Work *work);
void s19b_jeep_liq_800D7860(Jeep2Work *work);
void s19b_jeep_liq_800D797C(Jeep2Work *work);
void s19b_jeep_liq_800D7A5C(Jeep2Work *work);
void s19b_jeep_liq_800D7ACC(Jeep2Work *work);
void s19b_jeep_liq_800D7B3C(Jeep2Work *work, Jeep2Func func);
void s19b_jeep_liq_800D7BB0(Jeep2Work *work);
void s19b_jeep_liq_800D7C0C(Jeep2Work *work);
void s19b_jeep_liq_800D7CBC(Jeep2Work *work);
void s19b_jeep_liq_800D7D68(Jeep2Work *work);
void s19b_jeep_liq_800D8014(Jeep2Work *work, Jeep2Func func);
void s19b_jeep_liq_800D8044(Jeep2Work *work);
void s19b_jeep_liq_800D8118(Jeep2Work *work);
void s19b_jeep_liq_800D81A8(Jeep2Work *work);

/*---------------------------------------------------------------------------*/

SVECTOR s19b_dword_800C3A7C = {0, 1435, -925};
VECTOR s19b_dword_800C3A84 = {2048, 2048, 2048};
static SVECTOR TargetSize = {365, 440, 677};

/*---------------------------------------------------------------------------*/

void s19b_jeep2_800D667C(Jeep2Work *work)
{
    CONTROL *control;
    TARGET  *target;
    SVECTOR  out;
    SVECTOR  pos;
    SVECTOR  rot;

    work->old_pos = work->pos;
    work->pos.vx += work->speed.vx;
    work->pos.vz += work->speed.vz;

    control = &work->control;
    control->mov.vx = work->pos.vx - Takabe_JeepSystem.world_pos.vx;
    control->mov.vz = work->pos.vz - Takabe_JeepSystem.world_pos.vz;

    if (work->liq_hit != 0)
    {
        if (work->field_3C0 == 0)
        {
            work->target_velocity -= work->target_velocity / 4;
        }
        work->flags |= 1;
        if (work->shake == 0)
        {
            work->shake = 20;
        }
    }
    else
    {
        work->flags &= ~1;
    }
    work->liq_hit = 0;

    if (work->shake != 0)
    {
        work->shake--;
    }

    work->state(work);

    if (s19b_jeep_gls_800CEDFC(control->mov.vz, -8000) == 31)
    {
        GV_DestroyActor(work);
        return;
    }

    work->flags &= ~0xC;

    target = work->target;
    if (target->damaged & 8)
    {
        control->mov.vx += target->offset.vx;
        control->mov.vz += target->offset.vz;
        work->pos.vx += target->offset.vx;
        work->pos.vy += target->offset.vy;

        if (work->steer_func != s19b_jeep_liq_800D7D68)
        {
            work->flags |= 8;
            if (work->se_timer == 0)
            {
                work->se_timer = 15;
                GM_SeSet(&control->mov, 0xB0);
            }
        }
        else
        {
            work->flags |= 4;
            if (work->field_3C0 == 0)
            {
                work->rot.vy = GV_NearExp2(work->rot.vy, 0x800);
            }
            if (work->se_timer == 0 && target->offset.vx >= 41)
            {
                work->se_timer = 15;
                GM_SeSet(&control->mov, 0xB0);
            }
        }
    }

    target->damaged &= ~8;
    target->offset = DG_ZeroVector;

    if (work->se_timer != 0)
    {
        work->se_timer--;
    }

    s19b_spark2_m_800D9C90(control, &work->pos, &work->velocity, &out);
    s19b_spark2_m_800D9EC0(&control->mov, &work->rot, &work->speed, &work->old_speed);
    s19b_spark2_m_800DA0B4(work->jeep_t.rots, work->old_velocity, &work->rot, &work->old_rot);

    control->turn = work->rot;
    control->turn.vx = 0;

    pos = control->mov;
    pos.vy += 250;
    DG_GetLightMatrix(&pos, &work->light[0]);

    GM_ActControl(control);

    GM_ActObject2(&work->jeep_b);
    RotMatrixX(work->rot.vx, &work->jeep_b.objs->world);
    ScaleMatrix(&work->jeep_b.objs->world, &s19b_dword_800C3A84);

    rot.vx = control->rot.vx;
    rot.vy = control->rot.vy;
    rot.vz = 0;
    DG_SetPos2(&control->mov, &rot);

    GM_ActObject2(&work->jeep_t);
    RotMatrixX(work->rot.vx, &work->jeep_t.objs->world);
    ScaleMatrix(&work->jeep_t.objs->world, &s19b_dword_800C3A84);

    GM_ActObject2((OBJECT *)&work->fhl);
    GM_ActObject2((OBJECT *)&work->hl);

    DG_SetPos(&work->jeep_b.objs->world);
    DG_MovePos(&s19b_dword_800C3A7C);
    GM_ActObject2((OBJECT *)&work->gun);

    GM_MoveTarget(work->target, &control->mov);
}

void s19b_jeep2_800D6A70( Jeep2Work *work ) // Die
{
    GM_FreeControl( &work->control );
    GM_FreeObject( &work->jeep_b );
    GM_FreeObject( &work->jeep_t );
    GM_FreeObject( (OBJECT *)&work->gun );
    GM_FreeObject( (OBJECT *)&work->fhl );
    GM_FreeObject( (OBJECT *)&work->hl );
    GM_FreeTarget( work->target );
    GV_DestroyActor( work->liquid );
}

void s19b_jeep2_800D6AD8( Jeep2Work *work ) // InitTarget
{
    work->target = GM_AllocTarget();
    GM_SetTarget( work->target, TARGET_PUSH, NO_SIDE, &TargetSize );
}

int s19b_jeep2_800D6B18(Jeep2Work *work, int name, int where)
{
    CONTROL        *control = &work->control;
    SVECTOR        *rot;
    OBJECT         *obj;
    OBJECT_NO_ROTS *nr;
    SVECTOR         vec;
    short           z;

    if (GM_InitControl(control, name, where) < 0)
    {
        return -1;
    }

    GM_ConfigControlHazard(control, -1, -2, -1);
    GM_ConfigControlInterp(control, 0);

    rot = &control->rot;
    obj = &work->jeep_t;

    work->control.mov = work->control.rot = work->control.turn = DG_ZeroVector;
    work->control.step = DG_ZeroVector;
    control->rot.vy  = 0x800;
    control->turn.vy = 0x800;

    GM_InitObject(&work->jeep_b, 0x26C7, 0x2D, 0);
    GM_InitObject(obj, 0x26D9, 0x2D, 0);
    GM_ConfigObjectJoint(&work->jeep_b);
    GM_ConfigObjectJoint(obj);
    GM_ConfigObjectLight(&work->jeep_b, &work->light[0]);
    GM_ConfigObjectLight(obj, &work->light[0]);

    nr = &work->gun;
    GM_InitObjectNoRots(nr, 0x3FA9, 0x6D, 0);
    GM_ConfigObjectLight((OBJECT *)nr, &work->light[0]);

    nr = &work->fhl;
    GM_InitObjectNoRots(nr, 0x3A07, 0x16D, 0);
    nr->objs->root = &work->jeep_b.objs->world;
    GM_ConfigObjectLight((OBJECT *)nr, &work->light2);

    nr = &work->hl;
    GM_InitObjectNoRots(nr, 0xDA10, 0x16D, 0);
    nr->objs->root = &work->jeep_b.objs->world;
    GM_ConfigObjectLight((OBJECT *)nr, &work->light2);

    work->light2.t[0] = 0x80;
    work->light2.t[1] = 0x80;
    work->light2.t[2] = 0x80;

    s19b_jeep2_800D6AD8(work);

    work->rot = work->control.rot;

    work->pos = Takabe_JeepSystem.world_pos;
    work->pos.vz += 20000;
    work->old_pos = work->pos;
    work->old_pos.vz += 400;

    work->old_speed = work->speed = work->field_380 = DG_ZeroVector;
    work->speed.vz = -400;
    work->old_speed.vz = -0x800;

    work->target_velocity = 0x1A9;
    work->velocity = 0x1A9;
    work->lateral = 0;
    work->lateral_target = 0;
    work->flags = 0;
    work->shake = 0;

    z = work->pos.vz - Takabe_JeepSystem.world_pos.vz;
    control->mov.vz = z;
    s19b_jeep_gls_800CEC24(z, &vec);
    control->mov.vx = vec.vx;
    work->pos.vx = vec.vx + Takabe_JeepSystem.world_pos.vx;
    control->mov.vy = vec.vy;

    work->state = s19b_jeep_liq_800D76B0;
    work->speed_func = s19b_jeep_liq_800D7ACC;
    work->steer_func = s19b_jeep_liq_800D7BB0;
    work->time = 0;
    work->step = 0;
    work->field_3D4 = 0;
    work->field_3D8 = 0;
    work->sub_time = 0;
    work->sub_step = 0;
    work->field_3EC = 0;
    work->field_3F0 = 0;
    work->field_3F4 = 0;
    work->mode_func = s19b_jeep_liq_800D81A8;

    work->liquid = s19b_spark2_m_800D8670(control, &work->jeep_b.objs->world, &work->liq_hit);
    NewJeepLamp2(&work->jeep_b.objs->world);

    Takabe_JeepSystem.active2  = 1;
    Takabe_JeepSystem.control2 = control;
    Takabe_JeepSystem.rot2 = rot;
    Takabe_JeepSystem.liq_flags = 0x10000;
    Takabe_JeepSystem.body2 = &work->jeep_b;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewJeep2( int name, int where )
{
    Jeep2Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof(Jeep2Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, s19b_jeep2_800D667C, s19b_jeep2_800D6A70, "jeep2.c" );
        if ( s19b_jeep2_800D6B18( work, name, where ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}

/*---------------------------------------------------------------------------*/

void s19b_jeep_liq_800D6FB8(Jeep2Work *work)
{
    SVECTOR *pos = &work->control.mov;
    SVECTOR  rot;
    SVECTOR  vec;

    memset(&vec, 0, 8);
    vec.vz = work->velocity;
    rot = vec;
    DG_SetPos2(&DG_ZeroVector, &work->rot);
    DG_RotVector(&rot, &rot, 1);
    work->speed.vx = rot.vx;
    work->speed.vz = rot.vz;
    s19b_jeep_gls_800CEC24(pos->vz - 0x640, &vec);
    GV_SubVec3(&vec, pos, &vec);
    vec.vx += work->lateral;
    vec.vx += rsin(work->time << 5) * 50 >> 12;
    vec.vx += (rsin(work->time << 7) << 1) * work->shake >> 12;
    work->rot.vy = GV_VecDir2(&vec);
    work->time++;
    work->old_velocity = work->velocity;
}
void s19b_jeep_liq_800D7114(Jeep2Work *work)
{
    int state;

    work->speed_func(work);
    work->steer_func(work);
    work->mode_func(work);
    s19b_jeep_liq_800D6FB8(work);

    state = Takabe_JeepSystem.seg_event;
    if (state != 0)
    {
        if (state == 6)
        {
            work->state = s19b_jeep_liq_800D7200;
        }
        else if (state == 7)
        {
            work->state = s19b_jeep_liq_800D7330;
        }
        else if (state == 8)
        {
            work->state = s19b_jeep_liq_800D7468;
        }
    }
    if (work->state != s19b_jeep_liq_800D7114)
    {
        work->field_3EC = 0;
        s19b_jeep_liq_800D76F8(work, s19b_jeep_liq_800D77F0);
        s19b_jeep_liq_800D7B3C(work, s19b_jeep_liq_800D7BB0);
        s19b_jeep_liq_800D8014(work, s19b_jeep_liq_800D8044);
        work->step = 0;
    }
}
void s19b_jeep_liq_800D7200(Jeep2Work *work)
{
    SVECTOR *pos = &work->control.mov;

    switch (work->step)
    {
    case 0:
        s19b_jeep_liq_800D7A5C(work);
        s19b_jeep_liq_800D6FB8(work);
        work->lateral = GV_NearSpeed(work->lateral, 750, 50);
        if (s19b_jeep_gls_800CEDFC(pos->vz, 2000) == 10)
        {
            work->step = 1;
        }
        break;
    case 1:
        s19b_jeep_liq_800D7860(work);
        s19b_jeep_liq_800D6FB8(work);
        s19b_jeep_liq_800D7CBC(work);
        if (s19b_jeep_gls_800CEDFC(pos->vz, 3000) == 12)
        {
            work->step = 2;
        }
        break;
    case 2:
        s19b_jeep_liq_800D77F0(work);
        s19b_jeep_liq_800D6FB8(work);
        work->lateral = GV_NearSpeed(work->lateral, 650, 50);
        if (work->lateral == 650)
        {
            work->state = s19b_jeep_liq_800D7114;
            work->lateral_target = 650;
            work->step = 0;
        }
        break;
    }
}
void s19b_jeep_liq_800D7330(Jeep2Work *work)
{
    SVECTOR *pos = &work->control.mov;

    switch (work->step)
    {
    case 0:
        s19b_jeep_liq_800D7A5C(work);
        s19b_jeep_liq_800D6FB8(work);
        work->lateral = GV_NearSpeed(work->lateral, 750, 50);
        if (s19b_jeep_gls_800CEDFC(pos->vz, 2000) == 11)
        {
            work->step = 1;
        }
        break;
    case 1:
        s19b_jeep_liq_800D797C(work);
        s19b_jeep_liq_800D6FB8(work);
        s19b_jeep_liq_800D7C0C(work);
        if (s19b_jeep_gls_800CEDFC(pos->vz, 3000) == 13)
        {
            work->step = 2;
        }
        break;
    case 2:
        s19b_jeep_liq_800D797C(work);
        s19b_jeep_liq_800D6FB8(work);
        work->lateral = GV_NearSpeed(work->lateral, 750, 50);
        if (work->lateral == 750)
        {
            work->state = s19b_jeep_liq_800D7114;
            s19b_jeep_liq_800D8014(work, s19b_jeep_liq_800D8118);
            work->step = 0;
        }
        break;
    }
}
void s19b_jeep_liq_800D7468(Jeep2Work *work)
{
    SVECTOR *pos = &work->control.mov;
    SVECTOR  rot;
    SVECTOR  vec;

    switch (work->step)
    {
    case 0:
        work->time = 0;
        work->step = 1;
        work->field_3C0 = 1;
        Takabe_JeepSystem.liq_flags |= 0x20000;
        GM_GameStatus |= 0x104A2000;
        s19b_jlamp_800D0A20(1);
        /* fallthrough */
    case 1:
        s19b_jeep_liq_800D797C(work);
        s19b_jeep_liq_800D6FB8(work);
        work->lateral = GV_NearSpeed(work->lateral, 500, 30);
        if (s19b_jeep_gls_800CEDFC(pos->vz, 22000) == 14)
        {
            work->step = 2;
        }
        break;
    case 2:
        s19b_jeep_liq_800D6FB8(work);
        work->lateral = GV_NearSpeed(work->lateral, 250, 30);
        work->velocity = GV_NearSpeed(work->velocity, 500, 3);
        if (s19b_jeep_gls_800CEDFC(pos->vz, 6000) == 14)
        {
            work->step = 3;
            work->field_380 = work->speed;
        }
        break;
    case 3:
        memset(&vec, 0, 8);
        vec.vz = work->velocity;
        rot = vec;
        DG_SetPos2(&DG_ZeroVector, &work->rot);
        DG_RotVector(&rot, &rot, 1);
        work->field_380.vx = GV_NearExp8(work->field_380.vx, 0);
        work->field_380.vz = GV_NearExp8(work->field_380.vz, 0);
        work->speed.vx = rot.vx + work->field_380.vx;
        work->speed.vz = rot.vz + work->field_380.vz;
        work->rot.vy = GV_NearExp8(work->rot.vy, 0xC00);
        work->velocity = GV_NearExp4(work->velocity, 0);
        work->old_velocity = 0;
        if (work->speed.vx == 0 && work->speed.vz == 0)
        {
            work->step = 4;
        }
        break;
    case 4:
        break;
    }
    work->time++;
}
void s19b_jeep_liq_800D76B0(Jeep2Work *work)
{
    work->speed_func(work);
    work->lateral = 0;
    work->mode_func(work);
    s19b_jeep_liq_800D6FB8(work);
}

void s19b_jeep_liq_800D76F8(Jeep2Work *work, Jeep2Func func)
{
    if (work->speed_func != func)
    {
        work->speed_func = func;
        work->field_3D8 = 0;
        work->field_3D4 = 0;
    }
}

int s19b_jeep_liq_800D771C(int center, int from, int to)
{
    int diff = to - from;
    int base = s19b_jeep_800D399C();

    if (diff >= 0)
    {
        if (diff > 3000)
        {
            center = GV_NearSpeed(center, base + 100, 15);
        }
        else if (diff > 750)
        {
            center = GV_NearSpeed(center, base + 50, 8);
        }
        else if (diff > 93)
        {
            center = GV_NearSpeed(center, base + 15, 3);
        }
    }
    else
    {
        if (diff < -3000)
        {
            center = GV_NearSpeed(center, base - 100, 15);
        }
        else if (diff < -750)
        {
            center = GV_NearSpeed(center, base - 50, 8);
        }
        else if (diff < -93)
        {
            center = GV_NearSpeed(center, base - 15, 3);
        }
    }
    return center;
}
void s19b_jeep_liq_800D77F0(Jeep2Work *work)
{
    int v = work->pos.vz - (Takabe_JeepSystem.world_pos.vz - Takabe_JeepSystem.offset.vz);
    s19b_jeep_800D399C();
    work->target_velocity = s19b_jeep_liq_800D771C(work->target_velocity, 0x753, v);
    work->velocity = GV_NearSpeed(work->velocity, work->target_velocity, 5);
}
void s19b_jeep_liq_800D7860(Jeep2Work *work)
{
    int s1 = work->pos.vz - (Takabe_JeepSystem.world_pos.vz - Takabe_JeepSystem.offset.vz);
    int a1 = s19b_jeep_800D399C();

    if (work->field_3D4 == 0)
    {
        if (work->flags & 8)
        {
            int v1 = work->velocity - 0x32;
            int v0;
            work->velocity = v1;
            v0 = v1 - v1 / 16;
            work->velocity = v0;
            work->target_velocity = v0;
            work->field_3D4 = 0x3c;
            Takabe_JeepSystem.liq_flags |= 2;
        }
        else if (s1 >= 0x5dd)
        {
            work->target_velocity = GV_NearSpeed(work->target_velocity, a1 + 0x32, 7);
            Takabe_JeepSystem.liq_flags |= 0x1000;
        }
    }
    else
    {
        work->target_velocity = s19b_jeep_liq_800D771C(work->target_velocity, 0xbb8, s1);
        work->field_3D4--;
    }
    work->velocity = GV_NearSpeed(work->velocity, work->target_velocity, 5);
}
void s19b_jeep_liq_800D797C(Jeep2Work *work)
{
    int v = work->pos.vz - (Takabe_JeepSystem.world_pos.vz - Takabe_JeepSystem.offset.vz);
    s19b_jeep_800D399C();
    work->target_velocity = s19b_jeep_liq_800D771C(work->target_velocity, 0, v);
    work->velocity = GV_NearSpeed(work->velocity, work->target_velocity, 5);
}
void s19b_jeep_liq_800D79EC(Jeep2Work *work)
{
    int v = work->pos.vz - (Takabe_JeepSystem.world_pos.vz - Takabe_JeepSystem.offset.vz);
    s19b_jeep_800D399C();
    work->target_velocity = s19b_jeep_liq_800D771C(work->target_velocity, -0x177, v);
    work->velocity = GV_NearSpeed(work->velocity, work->target_velocity, 5);
}
void s19b_jeep_liq_800D7A5C(Jeep2Work *work)
{
    int v = work->pos.vz - (Takabe_JeepSystem.world_pos.vz - Takabe_JeepSystem.offset.vz);
    s19b_jeep_800D399C();
    work->target_velocity = s19b_jeep_liq_800D771C(work->target_velocity, 0xbb8, v);
    work->velocity = GV_NearSpeed(work->velocity, work->target_velocity, 5);
}
void s19b_jeep_liq_800D7ACC(Jeep2Work *work)
{
    int v = work->pos.vz - (Takabe_JeepSystem.world_pos.vz - Takabe_JeepSystem.offset.vz);
    s19b_jeep_800D399C();
    work->target_velocity = s19b_jeep_liq_800D771C(work->target_velocity, 0x1194, v);
    work->velocity = GV_NearSpeed(work->velocity, work->target_velocity, 5);
}

void s19b_jeep_liq_800D7B3C(Jeep2Work *work, Jeep2Func func)
{
    if (work->steer_func != func)
    {
        work->steer_func = func;
        work->sub_step = 0;
        work->sub_time = 0;
    }
}

int s19b_jeep_liq_800D7B60(int center, int range)
{
    return (rand() * range >> 15) - range / 2 + center;
}
void s19b_jeep_liq_800D7BB0(Jeep2Work *work)
{
    if (++work->sub_time == 0x1e)
    {
        work->lateral_target = s19b_jeep_liq_800D7B60(0, 0x4b0);
        work->sub_time = 0;
    }
    work->lateral = GV_NearSpeed(work->lateral, work->lateral_target, 0x1e);
}
void s19b_jeep_liq_800D7C0C(Jeep2Work *work)
{
    int n = work->sub_time + 1;
    work->sub_time = n;

    switch (work->sub_step)
    {
    case 0:
        work->lateral_target = 0x546;
        work->lateral = GV_NearSpeed(work->lateral, 0x546, 0x32);
        if (work->sub_time == 0x28)
        {
            work->sub_step = 1;
            work->sub_time = 0x13;
        }
        break;
    case 1:
        if (n == 0x14)
        {
            work->lateral_target = s19b_jeep_liq_800D7B60(0x4e2, 0xfa);
            work->sub_time = 0;
        }
        work->lateral = GV_NearSpeed(work->lateral, work->lateral_target, 0x1e);
        break;
    }
}
void s19b_jeep_liq_800D7CBC(Jeep2Work *work)
{
    int n = work->sub_time + 1;
    work->sub_time = n;

    switch (work->sub_step)
    {
    case 0:
        work->lateral_target = 0x5dc;
        if (work->sub_time == 0x28)
        {
            work->sub_step = 1;
            work->sub_time = 0x13;
        }
        work->lateral = GV_NearSpeed(work->lateral, work->lateral_target, 0x32);
        break;
    case 1:
        if (n == 0x14)
        {
            work->lateral_target = s19b_jeep_liq_800D7B60(0x5dc, 0xfa);
            work->sub_time = 0;
        }
        work->lateral = GV_NearSpeed(work->lateral, work->lateral_target, 0x1e);
        break;
    }
}
void s19b_jeep_liq_800D7D68(Jeep2Work *work)
{
    int n = work->sub_time + 1;
    work->sub_time = n;

    switch (work->sub_step)
    {
    case 0:
        if (n == 1)
        {
            work->lateral_target = s19b_jeep_liq_800D7B60(0x2ee, 0x190);
        }
        else if (n == 0x1e)
        {
            work->sub_step = 1;
            work->sub_time = 0;
        }
        work->lateral = GV_NearSpeed(work->lateral, work->lateral_target, 0x32);
        break;
    case 1:
        if (n == 1)
        {
            work->lateral_target = -0x226;
        }
        else if (n == 0x3c)
        {
            work->sub_step = 0;
            work->sub_time = 0;
        }
        work->lateral = GV_NearSpeed(work->lateral, work->lateral_target, 0x64);
        break;
    }
}
void s19b_jeep_liq_800D7E2C(Jeep2Work *work)
{
    int n = work->sub_time + 1;
    work->sub_time = n;

    switch (work->sub_step)
    {
    case 0:
        if (n == 1)
        {
            work->lateral_target = s19b_jeep_liq_800D7B60(-0x2ee, 0x96);
        }
        else if (n == 0x3c)
        {
            work->sub_step = 1;
            work->sub_time = 0;
        }
        {
            int r = GV_NearSpeed(work->lateral, work->lateral_target, 0x4b);
            work->lateral = r;
            if (r == work->lateral_target)
            {
                Takabe_JeepSystem.liq_flags |= 0x2000;
            }
        }
        break;
    case 1:
        if (n == 1)
        {
            work->lateral_target = s19b_jeep_liq_800D7B60(-0x2ee, 0xfa);
        }
        else if (n == 0x1e)
        {
            work->sub_step = 1;
            work->sub_time = 0;
        }
        work->lateral = GV_NearSpeed(work->lateral, work->lateral_target, 0x19);
        break;
    }
}
void s19b_jeep_liq_800D7F20(Jeep2Work *work)
{
    int n = work->sub_time + 1;
    work->sub_time = n;

    switch (work->sub_step)
    {
    case 0:
        if (n == 1)
        {
            work->lateral_target = s19b_jeep_liq_800D7B60(0x2ee, 0x96);
            work->sub_time = 0;
        }
        else if (n == 0x3c)
        {
            work->sub_step = 1;
            work->sub_time = 0;
        }
        {
            int r = GV_NearSpeed(work->lateral, work->lateral_target, 0x4b);
            work->lateral = r;
            if (r == work->lateral_target)
            {
                Takabe_JeepSystem.liq_flags |= 0x2000;
            }
        }
        break;
    case 1:
        if (n == 1)
        {
            work->lateral_target = s19b_jeep_liq_800D7B60(0x2ee, 0xfa);
        }
        else if (n == 0x1e)
        {
            work->sub_step = 1;
            work->sub_time = 0;
        }
        work->lateral = GV_NearSpeed(work->lateral, work->lateral_target, 0x19);
        break;
    }
}
void s19b_jeep_liq_800D8014(Jeep2Work *work, Jeep2Func func)
{
    if (work->mode_func != func)
    {
        work->mode_func = func;
        work->sub_step = 0;
        work->sub_time = 0;
        work->flags &= ~2;
    }
}
void s19b_jeep_liq_800D8044(Jeep2Work *work)
{
    SVECTOR sp10;

    s19b_jeep_800D39B4(&sp10);
    if (Takabe_JeepSystem.has_homing_target != 0 && work->field_3F0 >= 0x15)
    {
        work->field_3F0 = 0;
        if (work->lateral > 0)
        {
            s19b_jeep_liq_800D7B3C(work, s19b_jeep_liq_800D7E2C);
        }
        else
        {
            s19b_jeep_liq_800D7B3C(work, s19b_jeep_liq_800D7F20);
        }
        Takabe_JeepSystem.liq_flags |= 0x1000;
        GM_SeSet(&work->control.mov, s19b_dword_800C3A9C[GV_RandU(4)]);
    }
    else
    {
        work->field_3F0++;
    }
}
void s19b_jeep_liq_800D8118(Jeep2Work *work)
{
    SVECTOR dst;
    int     d;

    s19b_jeep_800D39B4(&dst);
    d = work->control.mov.vz - dst.vz;
    if (d < 0)
    {
        work->field_3EC = 5;
        s19b_jeep_liq_800D76F8(work, s19b_jeep_liq_800D79EC);
        s19b_jeep_liq_800D7B3C(work, s19b_jeep_liq_800D7D68);
    }
    else
    {
        work->field_3EC = 2;
        s19b_jeep_liq_800D76F8(work, s19b_jeep_liq_800D79EC);
        s19b_jeep_liq_800D7B3C(work, s19b_jeep_liq_800D7F20);
    }
}
void s19b_jeep_liq_800D81A8(Jeep2Work *work)
{
    int n = work->field_3F0;
    work->field_3F0 = n + 1;
    if (n == 0)
    {
        GM_GameStatus |= STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_RADAR_OFF | STATE_PADRELEASE;
        s19b_jlamp_800D0A20(0);
    }
    else if (n >= 0x150)
    {
        GM_GameStatus &= ~(STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_RADAR_OFF | STATE_PADRELEASE);
        s19b_jeep_liq_800D8014(work, s19b_jeep_liq_800D8044);
        s19b_jeep_liq_800D76F8(work, s19b_jeep_liq_800D77F0);
        work->state = s19b_jeep_liq_800D7114;
    }
}
