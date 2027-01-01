#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "mgstype.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "libgcl/libgcl.h"
#include "anime/animconv/anime.h"
#include "strcode.h"
#include "takabe/thing.h"

extern void sna_act_helper2_helper2_80033054(int id, SVECTOR *vec);
extern int  s19a_dword_800E0E18;
extern int  s19a_dword_800E0E1C;
extern int  s19a_dword_800E0E20;

typedef struct _Work
{
    GV_ACT          actor;                  /* 0x000 */
    CONTROL        *root_ctrl;              /* 0x020 */
    MATRIX         *root_mat;               /* 0x024 */
    CONTROL         control;                /* 0x028 */
    OBJECT          body;                   /* 0x0A4 */
    MOTION_CONTROL  m_ctrl;                 /* 0x188 */
    MOTION_SEGMENT  m_segs1[17];            /* 0x1D8 */
    MOTION_SEGMENT  m_segs2[17];            /* 0x43C */
    SVECTOR         rots[16];               /* 0x6A0 */
    SVECTOR         adjust[16];             /* 0x720 */
    MATRIX          light[2];               /* 0x7A0 */
    int             field_7E0;              /* 0x7E0 */
    int             field_7E4;              /* 0x7E4 */
    TARGET         *target;                 /* 0x7E8 */
    void          (*action)(struct _Work *, int);  /* 0x7EC */
    void          (*action2)(struct _Work *, int); /* 0x7F0 */
    int             time;                   /* 0x7F4 */
    int             time2;                  /* 0x7F8 */
    int             motion;                 /* 0x7FC */
    int             field_800;              /* 0x800 */
    char            pad_804[0x14];
    short           field_818;              /* 0x818 */
    short           field_81A;              /* 0x81A */
    short           field_81C;              /* 0x81C */
    short           field_81E;              /* 0x81E */
} Work;

SVECTOR s19a_dword_800C3908 = {345, 915, -440};

void s19a_800DC0A0(Work *work);
void s19a_800DBA54(Work *work, int time);
void s19a_800DBB44(Work *work, int time);
void s19a_800DBC28(Work *work, int time);
void s19b_jeep_sne_800D424C(Work *work, int time);
void s19b_jeep_sne_800D4414(Work *work, int time);
void s19b_jeep_sne_800D4488(Work *work, int time);
void s19b_jeep_sne_800D4500(Work *work, int time);
void s19b_jeep_sne_800D4574(Work *work, int time);
void s19b_jeep_sne_800D45E8(Work *work, int time);
void s19b_jeep_sne_800D4660(Work *work, int time);
void s19b_jeep_sne_800D46D4(Work *work, int time);

void s19a_800DB53C(Work *work)
{
    CONTROL *control;
    OBJECT  *body;
    DG_OBJS *objs;

    control = &work->control;

    s19a_800DC0A0(work);

    body = &work->body;
    GM_ActMotion(body);
    sna_act_helper2_helper2_80033054(work->field_7E0, &work->adjust[6]);
    work->adjust[6].vy = GV_NearSpeed(work->adjust[6].vy, work->field_7E4, 200);

    control->turn = DG_ZeroVector;
    control->rot = control->turn;
    control->mov = s19a_dword_800C3908;

    GM_ActControl(control);
    GM_ActObject(body);

    objs = body->objs;
    CompMatrix(work->root_mat, &objs->world, &objs->world);
    control->mov.vx = objs->world.t[0];
    control->mov.vy = objs->world.t[1];
    control->mov.vz = objs->world.t[2];
    DG_GetLightMatrix(&control->mov, work->light);
    GM_MoveTarget(work->target, &control->mov);
}

int s19a_800DB668(Work *work, int name, int variant)
{
    CONTROL *control;
    OBJECT  *body;
    int      archive;

    control = &work->control;
    if (GM_InitControl(control, name, GM_CurrentMap) < 0)
    {
        return -1;
    }

    control->mov = work->root_ctrl->mov;
    control->rot = work->root_ctrl->rot;
    GM_ConfigControlInterp(control, 4);

    body = &work->body;
    if (variant == 0)
    {
        GM_InitObject(body, GV_StrCode("meryl"), 0x2D, GV_StrCode("mel_19a"));
        work->field_7E0 = GV_StrCode("メリル");
        work->field_818 = 0x82;
        work->field_81A = 0x83;
        work->field_81C = 0x84;
        work->field_81E = 0x82;
    }
    else
    {
        GM_InitObject(body, GV_StrCode("otacom"), 0x2D, GV_StrCode("mel_19a"));
        work->field_7E0 = GV_StrCode("メリル");
        work->field_818 = 0x85;
        work->field_81A = 0x86;
        work->field_81C = 0x87;
        work->field_81E = 0x85;
    }

    GM_ConfigObjectJoint(body);
    archive = GV_StrCode("mel_19a");
    GM_ConfigMotionControl(body, &work->m_ctrl, archive, work->m_segs1,
                           work->m_segs2, control, work->rots);
    GM_ConfigObjectLight(body, work->light);
    GM_ConfigObjectAction(body, 14, 0x1C, 0);
    GM_ActMotion(&work->body);
    GM_ConfigMotionAdjust(body, work->adjust);
    work->target = GM_AllocTarget();

    control->r_sphere = -2;
    return 0;
}

void s19b_jeep_mrl_800D4098(Work *work)
{
    GM_FreeTarget(work->target);
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body);
}

void *s19b_jeep_mrl_800D40D4(CONTROL *root_ctrl, MATRIX *root_mat, int variant)
{
    Work *work;

    work = (Work *)GV_NewActor(GV_ACTOR_AFTER, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, (GV_ACTFUNC)s19a_800DB53C, (GV_ACTFUNC)s19b_jeep_mrl_800D4098, "pkjp_mrl.c");
        work->root_ctrl = root_ctrl;
        work->root_mat = root_mat;
        if (s19a_800DB668(work, GV_StrCode("meryl"), variant) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }
    return (void *)work;
}

int s19a_800DB950(Work *work)
{
    int flag;

    flag = work->field_800;

    if (flag & 0x2)
    {
        work->action = s19b_jeep_sne_800D46D4;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }

    if (flag & 0x1)
    {
        work->action = s19b_jeep_sne_800D424C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }

    if (flag & 0x20)
    {
        work->action = s19b_jeep_sne_800D4414;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }

    if (flag & 0x200)
    {
        work->action = s19b_jeep_sne_800D4574;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }

    if (flag & 0x1000)
    {
        work->action = s19a_800DBA54;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }

    if (flag & 0x2000)
    {
        work->action = s19a_800DBC28;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }

    return 0;
}

void s19b_jeep_sne_800D424C(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 0;
        GM_ConfigObjectAction(&work->body, 0, 0, 4);
    }
    s19a_800DB950(work);
}

void s19a_800DBA54(Work *work, int time)
{
    SVECTOR svec;

    if (time == 0)
    {
        work->motion = 0xE;
        GM_ConfigObjectAction(&work->body, 0xE, 0, 4);
    }

    if (time == 1)
    {
        svec.vx = work->body.objs->objs[4].world.t[0];
        svec.vy = work->body.objs->objs[4].world.t[1];
        svec.vz = work->body.objs->objs[4].world.t[2];
        GM_SeSet(&svec, 0xB2);
    }

    if ((time & 3) == 2)
    {
        s19a_dword_800E0E1C = 0xFF;
    }

    if (work->body.is_end != 0)
    {
        if (work->field_800 & 0x10000)
        {
            work->action = s19a_800DBB44;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
        else
        {
            work->time = 0;
        }
    }
}

void s19a_800DBB44(Work *work, int time)
{
    SVECTOR svec;

    if (time == 0)
    {
        work->motion = 0xE;
        GM_ConfigObjectAction(&work->body, 0xE, 0, 4);
    }

    if (time == 1)
    {
        svec.vx = work->body.objs->objs[4].world.t[0];
        svec.vy = work->body.objs->objs[4].world.t[1];
        svec.vz = work->body.objs->objs[4].world.t[2];
        GM_SeSet(&svec, 0xB1);
    }

    if ((time & 3) == 2)
    {
        s19a_dword_800E0E1C = 0xFF;
    }

    if (work->body.is_end != 0)
    {
        s19a_dword_800E0E18 = 1;
        work->action = s19b_jeep_sne_800D424C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19a_800DBC28(Work *work, int time)
{
    SVECTOR vec;
    int     ang;

    if (time == 0)
    {
        work->motion = 0;
        GM_ConfigObjectAction(&work->body, 0, 0, 4);
    }

    GV_SubVec3(&GM_PlayerPosition, &work->control.mov, &vec);

    ang = -ratan2(vec.vz, vec.vx) - work->control.rot.vy;
    ang &= 0xFFF;
    if (ang & 0x800)
    {
        ang -= 0x1000;
    }
    if (ang < -0x400)
    {
        ang = -0x400;
    }
    if (ang > 0x400)
    {
        ang = 0x400;
    }

    work->field_7E4 = ang;

    if (!(work->field_800 & 0x2000))
    {
        work->action = s19b_jeep_sne_800D424C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_7E4 = 0;
    }
}

void s19b_jeep_sne_800D4414(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 7;
        GM_ConfigObjectAction(&work->body, 7, 0, 4);
    }
    if (!s19a_800DB950(work) && work->body.is_end != 0)
    {
        work->action = s19b_jeep_sne_800D4488;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19b_jeep_sne_800D4488(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 8;
        GM_ConfigObjectAction(&work->body, 8, 0, 0);
    }
    if (!s19a_800DB950(work) && !(work->field_800 & 0x20000))
    {
        work->action = s19b_jeep_sne_800D4500;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19b_jeep_sne_800D4500(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 9;
        GM_ConfigObjectAction(&work->body, 9, 0, 4);
    }
    if (!s19a_800DB950(work) && work->body.is_end != 0)
    {
        work->action = s19b_jeep_sne_800D424C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19b_jeep_sne_800D4574(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 1;
        GM_ConfigObjectAction(&work->body, 1, 0, 4);
    }
    if (!s19a_800DB950(work) && work->body.is_end != 0)
    {
        work->action = s19b_jeep_sne_800D45E8;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19b_jeep_sne_800D45E8(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 2;
        GM_ConfigObjectAction(&work->body, 2, 0, 0);
    }
    if (!s19a_800DB950(work) && !(work->field_800 & 0x20000))
    {
        work->action = s19b_jeep_sne_800D4660;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19b_jeep_sne_800D4660(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 3;
        GM_ConfigObjectAction(&work->body, 3, 0, 4);
    }
    if (!s19a_800DB950(work) && work->body.is_end != 0)
    {
        work->action = s19b_jeep_sne_800D424C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19b_jeep_sne_800D46D4(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 13;
        GM_ConfigObjectAction(&work->body, 13, 0, 4);
        GM_SeSet(&work->control.mov, work->field_818);
    }
    if (work->body.is_end != 0)
    {
        work->action = s19b_jeep_sne_800D424C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19a_800DC028(Work *work)
{
    void (*action)(Work *, int);
    int    time;
    int    motion;

    time = work->time;
    action = work->action;
    work->time = time + 1;

    if (action == NULL)
    {
        action = s19a_800DBA54;
        motion = 14;

        work->action = action;
        work->motion = motion;
        GM_ConfigObjectAction(&work->body, motion, 0, 0);
    }

    action(work, time);
}

void s19a_800DC0A0(Work *work)
{
    int mask;

    mask = s19a_dword_800E0E20;
    work->field_800 = mask;
    s19a_dword_800E0E20 = mask & 0xFFFF0000;

    s19a_800DC028(work);
}
