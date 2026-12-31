#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "chara/snake/sna_init.h"
#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

typedef struct _Work Work;

typedef void ( *ACTION )( Work *work, int );

struct _Work {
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
    MATRIX         light[2];
    int            name;
    int            turn;
    TARGET        *target;
    ACTION         action;
    ACTION         action2;
    int            time;
    int            time2;
    int            motion;
    int            flag;
    char           pad1[20];
    short          sounds[4];
};

/*---------------------------------------------------------------------------*/

void s19b_jeep_mrl_800D424C( Work *work, int time );
void s19b_jeep_mrl_800D4290( Work *work, int time );
void s19b_jeep_mrl_800D43AC( Work *work, int time );
void s19b_jeep_mrl_800D4414( Work *work, int time );
void s19b_jeep_mrl_800D4488( Work *work, int time );
void s19b_jeep_mrl_800D4500( Work *work, int time );
void s19b_jeep_mrl_800D4574( Work *work, int time );
void s19b_jeep_mrl_800D45E8( Work *work, int time );
void s19b_jeep_mrl_800D4660( Work *work, int time );
void s19b_jeep_mrl_800D46D4( Work *work, int time );
void s19b_jeep_mrl_800D47B8( Work *work );

static SVECTOR s19b_dword_800C39E0 = {345, 915, -440};

/*---------------------------------------------------------------------------*/

static void Act( Work *work )
{
    CONTROL *ctl = &work->control;
    OBJECT  *body;
    DG_OBJS *objs;
    SVECTOR *jpos = &Takabe_JeepSystem.meryl_head;

    s19b_jeep_mrl_800D47B8(work);
    body = &work->body;
    GM_ActMotion(body);
    sna_act_helper2_helper2_80033054(work->name, &work->adjust[6]);
    work->adjust[6].vy = GV_NearSpeed(work->adjust[6].vy, work->turn, 200);
    ctl->rot = ctl->turn = DG_ZeroVector;
    ctl->mov = s19b_dword_800C39E0;
    GM_ActControl(ctl);
    GM_ActObject(body);
    objs = body->objs;
    CompMatrix(work->root_mat, &objs->world, &objs->world);
    ctl->mov.vx = objs->world.t[0];
    ctl->mov.vy = objs->world.t[1];
    ctl->mov.vz = objs->world.t[2];
    DG_GetLightMatrix(&ctl->mov, &work->light[0]);
    jpos->vx = body->objs->objs[6].world.t[0];
    jpos->vy = body->objs->objs[6].world.t[1];
    jpos->vz = body->objs->objs[6].world.t[2];
    GM_MoveTarget(work->target, &ctl->mov);
}

static int GetResources( Work *work, int name, int otacon )
{
    CONTROL *ctl = &work->control;
    OBJECT  *body;

    if (GM_InitControl(ctl, name, GM_CurrentMap) < 0)
    {
        return -1;
    }
    ctl->mov = work->root_ctrl->mov;
    ctl->rot = work->root_ctrl->rot;
    GM_ConfigControlInterp(ctl, 4);

    body = &work->body;
    if (otacon == 0)
    {
        GM_InitObject(body, GV_StrCode("meryl"), 0x2D, GV_StrCode("mel_19b"));
        work->name = GV_StrCode("メリル");
        work->sounds[0] = 0x82;
        work->sounds[1] = 0x83;
        work->sounds[2] = 0x84;
        work->sounds[3] = 0x82;
    }
    else
    {
        GM_InitObject(body, GV_StrCode("otacom"), 0x2D, GV_StrCode("mel_19b"));
        work->name = GV_StrCode("オタコン");
        work->sounds[0] = 0x85;
        work->sounds[1] = 0x86;
        work->sounds[2] = 0x87;
        work->sounds[3] = 0x85;
    }
    GM_ConfigObjectJoint(body);
    GM_ConfigMotionControl(body, &work->m_ctrl, GV_StrCode("mel_19b"), work->m_segs1, work->m_segs2,
                           ctl, work->rots);
    GM_ConfigObjectLight(body, &work->light[0]);
    GM_ConfigObjectAction(body, 0, 0, 0);
    GM_ActMotion(&work->body);
    GM_ConfigMotionAdjust(body, work->adjust);
    work->target = GM_AllocTarget();
    Takabe_JeepSystem.meryl_body = body;
    ctl->r_sphere = -2;
    return 0;
}

static void Die( Work *work )
{
    GM_FreeTarget( work->target );
    GM_FreeControl( &work->control );
    GM_FreeObject( &work->body );
}

/*---------------------------------------------------------------------------*/

void *NewJeepMeryl( CONTROL *root_ctrl, MATRIX *root_mat, int otacon )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_AFTER, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "jeep_mrl.c" );
        work->root_ctrl = root_ctrl;
        work->root_mat = root_mat;
        if ( GetResources( work, GV_StrCode( "meryl" ), otacon ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}

/*---------------------------------------------------------------------------*/

int s19b_jeep_mrl_800D4188(Work *work)
{
    int flag = work->flag;

    if (flag & 2)
    {
        work->action = s19b_jeep_mrl_800D46D4;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if (flag & 1)
    {
        work->action = s19b_jeep_mrl_800D424C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if (flag & 0x20)
    {
        work->action = s19b_jeep_mrl_800D4414;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if (flag & 0x200)
    {
        work->action = s19b_jeep_mrl_800D4574;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if (flag & 0x1000)
    {
        work->action = s19b_jeep_mrl_800D43AC;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if ((flag & 0x10000) == 0)
    {
        work->action = s19b_jeep_mrl_800D4290;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    return 0;
}

void s19b_jeep_mrl_800D424C(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 0;
        GM_ConfigObjectAction(&work->body, 0, 0, 4);
    }
    s19b_jeep_mrl_800D4188(work);
}
void s19b_jeep_mrl_800D4290(Work *work, int time)
{
    SVECTOR sp10;
    int     diff;

    if (time == 0)
    {
        work->motion = 0;
        GM_ConfigObjectAction(&work->body, 0, 0, 4);
    }
    if ((Takabe_JeepSystem.flags & 1) && GV_RandU(0x100) < 0x14)
    {
        GM_SeSet(&work->control.mov, work->sounds[2]);
    }
    GV_SubVec3(&GM_PlayerPosition, &work->control.mov, &sp10);

    diff = (GM_PlayerControl->rot.vy - work->control.rot.vy) - work->root_ctrl->rot.vy;
    diff &= 0xFFF;
    if (diff & 0x800)
    {
        diff -= 0x1000;
    }
    if (diff < -0x400)
    {
        diff = -0x400;
    }
    if (diff > 0x400)
    {
        diff = 0x400;
    }
    work->turn = diff;

    if (work->flag & 0x10000)
    {
        work->turn = 0;
        if (s19b_jeep_mrl_800D4188(work) == 0)
        {
            work->action = s19b_jeep_mrl_800D424C;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
    }
}
void s19b_jeep_mrl_800D43AC(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 7;
        GM_ConfigObjectAction(&work->body, 7, 0, 4);
    }
    if (work->flag & 0x10000)
    {
        work->action = s19b_jeep_mrl_800D424C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
/*---------------------------------------------------------------------------*/

void s19b_jeep_mrl_800D4414(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 7;
        GM_ConfigObjectAction(&work->body, 7, 0, 4);
    }
    if (s19b_jeep_mrl_800D4188(work) != 0) return;
    if (work->body.is_end == 0) return;
    work->action = s19b_jeep_mrl_800D4488;
    work->time = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

void s19b_jeep_mrl_800D4488(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 8;
        GM_ConfigObjectAction(&work->body, 8, 0, 0);
    }
    if (s19b_jeep_mrl_800D4188(work) != 0) return;
    if (work->flag & 0x20000) return;
    work->action = s19b_jeep_mrl_800D4500;
    work->time = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

void s19b_jeep_mrl_800D4500(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 9;
        GM_ConfigObjectAction(&work->body, 9, 0, 4);
    }
    if (s19b_jeep_mrl_800D4188(work) != 0) return;
    if (work->body.is_end == 0) return;
    work->action = s19b_jeep_mrl_800D424C;
    work->time = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

void s19b_jeep_mrl_800D4574(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 1;
        GM_ConfigObjectAction(&work->body, 1, 0, 4);
    }
    if (s19b_jeep_mrl_800D4188(work) != 0) return;
    if (work->body.is_end == 0) return;
    work->action = s19b_jeep_mrl_800D45E8;
    work->time = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

void s19b_jeep_mrl_800D45E8(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 2;
        GM_ConfigObjectAction(&work->body, 2, 0, 0);
    }
    if (s19b_jeep_mrl_800D4188(work) != 0) return;
    if (work->flag & 0x20000) return;
    work->action = s19b_jeep_mrl_800D4660;
    work->time = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

void s19b_jeep_mrl_800D4660(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 3;
        GM_ConfigObjectAction(&work->body, 3, 0, 4);
    }
    if (s19b_jeep_mrl_800D4188(work) != 0) return;
    if (work->body.is_end == 0) return;
    work->action = s19b_jeep_mrl_800D424C;
    work->time = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}
void s19b_jeep_mrl_800D46D4(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 0xD;
        GM_ConfigObjectAction(&work->body, 0xD, 0, 4);
        GM_SeSet(&work->control.mov, work->sounds[0]);
    }
    if (work->body.is_end == 0) return;
    work->action = s19b_jeep_mrl_800D424C;
    work->time = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

void s19b_jeep_mrl_800D4744(Work *work)
{
    ACTION fn;
    int    old = work->time;

    work->time = old + 1;
    fn = work->action;
    if (fn == 0)
    {
        fn = s19b_jeep_mrl_800D424C;
        work->action = fn;
        work->motion = 0;
        GM_ConfigObjectAction(&work->body, 0, 0, 4);
    }
    fn(work, old);
}

void s19b_jeep_mrl_800D47B8( Work *work )
{
    work->flag = Takabe_JeepSystem.mrl_flags;
    Takabe_JeepSystem.mrl_flags &= 0xFFFF0000;

    s19b_jeep_mrl_800D4744( work );
}
