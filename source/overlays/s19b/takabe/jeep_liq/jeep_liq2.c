#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "jeep_liq.h"

extern SVECTOR s19b_dword_800C3AA0;
extern SVECTOR s19b_dword_800C3AA8;
extern SVECTOR s19b_dword_800C3AB0;
extern SVECTOR s19b_dword_800C3AB8;
extern SVECTOR s19b_dword_800C3AC0;
extern short   s19b_dword_800C3AC8[];
extern int  s19b_dword_800DE650;
extern void *NewJeepBlood(MATRIX *world, int count, MATRIX *root);
extern void *NewJeepBullet(MATRIX *world, int side, int mode, int mode2);
extern void  s19b_jblood_800C7FB8(MATRIX *world);
extern int   s19b_dword_800C3AD4;
extern void  s19b_jeep_gls_800CEC24(int arg0, SVECTOR *out);
extern void *NewSpark2M(MATRIX *world);

void s19b_spark2_m_800D8BC8(Work *work, int time);
void s19b_spark2_m_800D8CEC(Work *work, int time);
void s19b_spark2_m_800D8E10(Work *work, int time);
void s19b_spark2_m_800D8F34(Work *work, int time);
void s19b_spark2_m_800D8FB0(Work *work, int time);
void s19b_spark2_m_800D902C(Work *work, int time);
void s19b_spark2_m_800D90A8(Work *work, int time);
void s19b_spark2_m_800D9148(Work *work, int time);
void s19b_spark2_m_800D91DC(Work *work, int time);
void s19b_spark2_m_800D92C8(Work *work, int time);
void s19b_spark2_m_800D932C(Work *work, int time);
void s19b_spark2_m_800D9390(Work *work, int time);
void s19b_spark2_m_800D9434(Work *work, int time);
void s19b_spark2_m_800D94C8(Work *work, int time);
void s19b_spark2_m_800D9AA8(Work *work);
void s19b_spark2_m_800D9C04(Work *work);

void s19b_spark2_m_800D8724(Work *work, int arg1, int arg2)
{
    MATRIX  m;
    DG_OBJ *obj = &work->body.objs->objs[arg1];

    DG_SetPos(&obj->world);
    DG_MovePos(&s19b_dword_800C3AA0);
    DG_RotatePos(&s19b_dword_800C3AA8);
    ReadRotMatrix(&m);
    NewJeepBlood(&m, arg2, &obj->world);
}


int s19b_spark2_m_800D87A4(Work *work)
{
    TARGET *target = work->target;
    int     level;
    int     vital;

    if (target->damaged & TARGET_POWER)
    {
        target->force = DG_ZeroVector;
        GM_SeSet(&work->control.mov, 0x81);

        /* both arms spell out the same tail: cross-jumping merges it back */
        if (!(Takabe_JeepSystem.liq_flags & 0x20000))
        {
            work->action = s19b_spark2_m_800D9390;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
        else
        {
            work->action = s19b_spark2_m_800D9434;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }

        target->damage  = 0;
        target->damaged = 0;

        if (target->vital <= 0)
        {
            Takabe_JeepSystem.field_44++;
            vital = target->vital + 0xBF;
            level = GM_GameLevel;
            if (level > 0)
            {
                vital += level << 6;
            }
            target->vital = vital;
        }
        return 1;
    }

    if (work->press & 0x2000000)
    {
        work->action = s19b_spark2_m_800D94C8;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }

    return 0;
}

int s19b_spark2_m_800D88D8(Work *work)
{
    if (s19b_spark2_m_800D87A4(work) != 0)
    {
        work->target->class = TARGET_AVAIL;
        return 1;
    }
    return 0;
}

void s19b_spark2_m_800D8918(Work *work)
{
    TARGET *target = work->target;
    int     level  = GM_GameLevel;
    int     vital;

    if (level > 0)
    {
        vital = (level << 6) + 0xBF;
    }
    else
    {
        vital = 0xBF;
    }

    GM_SetTarget(target, (TARGET_POWER | TARGET_SEEK), ENEMY_SIDE, &s19b_dword_800C3AB0);
    GM_SetPowerTarget(target, 1, -1, vital, 7, &s19b_dword_800C3AB8);
}


int s19b_spark2_m_800D899C(Work *work)
{
    int v = work->press;

    if (v & 0x1)
    {
        work->action = s19b_spark2_m_800D8BC8;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if (v & 0x2)
    {
        work->action = s19b_spark2_m_800D8CEC;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if (v & 0x4)
    {
        work->action = s19b_spark2_m_800D8E10;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if (v & 0x10)
    {
        work->action = s19b_spark2_m_800D90A8;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if (v & 0x04000000)
    {
        work->action = s19b_spark2_m_800D92C8;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    return 0;
}

void s19b_spark2_m_800D8A48(Work *work)
{
    GV_NearExp4PV(&work->adjust[2], &work->adjust2_target, 3);
    GV_NearExp4PV(&work->adjust[6], &work->adjust6_target, 3);
}

void s19b_spark2_m_800D8A88(Work *work)
{
    int v = work->sn_dir - work->root_ctrl->rot.vy;
    work->adjust2_target.vy = v;
    work->adjust6_target.vy = v;
}

void s19b_spark2_m_800D8AAC(Work *work)
{
    int base = work->sn_dir + 0xCC0;
    int v    = base - work->root_ctrl->rot.vy;
    work->adjust2_target.vy = v;
    work->adjust6_target.vy = v;
}

void s19b_spark2_m_800D8ACC(Work *work)
{
    int base = work->sn_dir + 0x340;
    int v    = base - work->root_ctrl->rot.vy;
    work->adjust2_target.vy = v;
    work->adjust6_target.vy = v;
}

void s19b_spark2_m_800D8AEC(Work *work)
{
    MATRIX m;

    DG_SetPos(&work->body.objs->objs[4].world);
    DG_MovePos(&s19b_dword_800C3AC0);
    ReadRotMatrix(&m);
    NewJeepBullet(&m, 2, 1, 0);
    GM_SeSet(&work->control.mov, SE_GUNCAM_SHOT);
    s19b_jblood_800C7FB8(&m);
}

void s19b_spark2_m_800D8B54(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 0;
        GM_ConfigObjectAction(&work->body, 0, 0, 4);
    }
    if (s19b_spark2_m_800D88D8(work) == 0)
    {
        if (s19b_spark2_m_800D899C(work) == 0)
        {
            work->target->class |= TARGET_POWER | TARGET_SEEK;
        }
    }
}


void s19b_spark2_m_800D8BC8(Work *work, int time)
{
    int f900 = work->press;

    if (time == 0)
    {
        work->motion = 1;
        GM_ConfigObjectAction(&work->body, 1, 0, 4);
    }
    s19b_spark2_m_800D8A88(work);

    if (!(f900 & 1))
    {
        work->action = s19b_spark2_m_800D8B54;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->adjust2_target = DG_ZeroVector;
        work->adjust6_target = DG_ZeroVector;
        return;
    }

    if (f900 & 8)
    {
        work->action = s19b_spark2_m_800D8F34;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (s19b_spark2_m_800D88D8(work) != 0) return;
    if (s19b_spark2_m_800D899C(work) != 0) return;
    work->target->class |= TARGET_POWER | TARGET_SEEK;
}


void s19b_spark2_m_800D8CEC(Work *work, int time)
{
    int f900 = work->press;

    if (time == 0)
    {
        work->motion = 3;
        GM_ConfigObjectAction(&work->body, 3, 0, 4);
    }
    s19b_spark2_m_800D8AAC(work);

    if (!(f900 & 2))
    {
        work->action = s19b_spark2_m_800D8B54;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->adjust2_target = DG_ZeroVector;
        work->adjust6_target = DG_ZeroVector;
        return;
    }

    if (f900 & 8)
    {
        work->action = s19b_spark2_m_800D8FB0;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (s19b_spark2_m_800D88D8(work) != 0) return;
    if (s19b_spark2_m_800D899C(work) != 0) return;
    work->target->class |= TARGET_POWER | TARGET_SEEK;
}


void s19b_spark2_m_800D8E10(Work *work, int time)
{
    int f900 = work->press;

    if (time == 0)
    {
        work->motion = 2;
        GM_ConfigObjectAction(&work->body, 2, 0, 4);
    }
    s19b_spark2_m_800D8ACC(work);

    if (!(f900 & 4))
    {
        work->action = s19b_spark2_m_800D8B54;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->adjust2_target = DG_ZeroVector;
        work->adjust6_target = DG_ZeroVector;
        return;
    }

    if (f900 & 8)
    {
        work->action = s19b_spark2_m_800D902C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (s19b_spark2_m_800D88D8(work) != 0) return;
    if (s19b_spark2_m_800D899C(work) != 0) return;
    work->target->class |= TARGET_POWER | TARGET_SEEK;
}

void s19b_spark2_m_800D8F34(Work *work, int time)
{
    if (time == 0)
    {
        s19b_spark2_m_800D8AEC(work);
    }
    if (s19b_spark2_m_800D88D8(work) != 0)
    {
        return;
    }
    if (time == 1)
    {
        work->action = s19b_spark2_m_800D8BC8;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    work->target->class |= TARGET_POWER | TARGET_SEEK;
}

void s19b_spark2_m_800D8FB0(Work *work, int time)
{
    if (time == 0)
    {
        s19b_spark2_m_800D8AEC(work);
    }
    if (s19b_spark2_m_800D88D8(work) != 0)
    {
        return;
    }
    if (time == 1)
    {
        work->action = s19b_spark2_m_800D8CEC;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    work->target->class |= TARGET_POWER | TARGET_SEEK;
}

void s19b_spark2_m_800D902C(Work *work, int time)
{
    if (time == 0)
    {
        s19b_spark2_m_800D8AEC(work);
    }
    if (s19b_spark2_m_800D88D8(work) != 0)
    {
        return;
    }
    if (time == 1)
    {
        work->action = s19b_spark2_m_800D8E10;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    work->target->class |= TARGET_POWER | TARGET_SEEK;
}


void s19b_spark2_m_800D90A8(Work *work, int time)
{
    if (time < 8)
    {
        work->target->class |= TARGET_POWER | TARGET_SEEK;
    }
    if (s19b_spark2_m_800D88D8(work) != 0)
    {
        return;
    }
    if (time == 0)
    {
        work->motion = 0x10;
        GM_ConfigObjectAction(&work->body, 0x10, 0, 4);
    }
    if (work->body.is_end != 0)
    {
        work->action = s19b_spark2_m_800D9148;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19b_spark2_m_800D9148(Work *work, int time)
{
    int f900 = work->press;

    if (!(f900 & 0x10))
    {
        work->action = s19b_spark2_m_800D91DC;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }
    if (s19b_spark2_m_800D88D8(work) != 0) return;
    if (time == 0)
    {
        work->motion = 0x11;
        GM_ConfigObjectAction(&work->body, 0x11, 0, 4);
    }
    if (time >= 0x5B)
    {
        work->action = s19b_spark2_m_800D91DC;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19b_spark2_m_800D91DC(Work *work, int time)
{
    if (time < 8 && (work->press & 0x10))
    {
        work->action = s19b_spark2_m_800D9148;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (time >= 8)
    {
        work->target->class |= TARGET_POWER | TARGET_SEEK;
    }

    if (s19b_spark2_m_800D88D8(work) != 0)
    {
        return;
    }

    if (work->field_93C != 0 && time >= 0xB)
    {
        work->action = s19b_spark2_m_800D8B54;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_93C = 0;
    }

    if (time == 0)
    {
        work->motion = 0x12;
        GM_ConfigObjectAction(&work->body, 0x12, 0, 4);
    }

    if (work->body.is_end == 0)
    {
        return;
    }

    work->action = s19b_spark2_m_800D8B54;
    work->time = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}


void s19b_spark2_m_800D92C8(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 10;
        GM_ConfigObjectAction(&work->body, 10, 0, 4);
    }
    if (work->body.is_end != 0)
    {
        work->action = s19b_spark2_m_800D932C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19b_spark2_m_800D932C(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 10;
        GM_ConfigObjectAction(&work->body, 10, 0, 4);
    }
    if (work->body.is_end != 0)
    {
        work->action = s19b_spark2_m_800D932C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19b_spark2_m_800D9390(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 20;
        GM_ConfigObjectAction(&work->body, 20, 0, 4);
        GM_SeSet(&work->control.mov, 0x81);
        s19b_spark2_m_800D8724(work, 5, 1);
        *work->hit |= 1;
    }
    if (work->body.is_end != 0)
    {
        work->action = s19b_spark2_m_800D8B54;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_940 = 45;
        work->field_93C = 0;
    }
}

void s19b_spark2_m_800D9434(Work *work, int time)
{
    if (s19b_spark2_m_800D899C(work) != 0)
    {
        return;
    }
    if (time == 0)
    {
        GM_SeSet(&work->control.mov, 0x81);
        s19b_spark2_m_800D8724(work, 5, 1);
        *work->hit |= 1;
    }
    if (time < 0x11)
    {
        return;
    }
    work->action = s19b_spark2_m_800D8B54;
    work->time = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

void s19b_spark2_m_800D94C8(Work *work, int time)
{
    work->target->class |= TARGET_POWER | TARGET_SEEK;
    if (s19b_spark2_m_800D88D8(work) != 0)
    {
        return;
    }
    if (time == 0)
    {
        work->motion = 0x13;
        GM_ConfigObjectAction(&work->body, 0x13, 0, 4);
    }
    if (work->body.is_end != 0)
    {
        work->action = s19b_spark2_m_800D8B54;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19b_spark2_m_800D9558(Work *work)
{
    int          old;
    ACTION handler;

    work->target->class = TARGET_AVAIL;
    old     = work->time;
    handler = work->action;
    work->time = old + 1;

    if (handler == NULL)
    {
        s19b_spark2_m_800D8918(work);
        handler     = s19b_spark2_m_800D8B54;
        work->action = handler;
    }
    handler(work, old);

    s19b_spark2_m_800D8A48(work);

    if (work->field_940 != 0)
    {
        work->target->class = TARGET_AVAIL;
        work->field_940 -= 1;
    }
}

void s19b_spark2_m_800D95FC(Work *work)
{
    SVECTOR diff;

    GV_SubVec3(&GM_PlayerPosition, &work->control.mov, &diff);
    diff.vy = 0;
    work->sn_dir = GV_VecDir2(&diff);
    work->sn_dis = GV_VecLen3(&diff);
}


void s19b_spark2_m_800D964C(Work *work)
{
    s19b_spark2_m_800D95FC(work);
    s19b_spark2_m_800D9C04(work);
    s19b_spark2_m_800D9558(work);
}

int s19b_spark2_m_800D9680(Work *work)
{
    int js = Takabe_JeepSystem.liq_flags;

    if (js & 0x1000)
    {
        work->think3 = 4;
        work->count3 = 0;
        work->press |= 0x10;
        return 1;
    }
    if (js & 0x2)
    {
        work->press |= 0x02000000;
    }
    else if (js & 0x8000)
    {
        work->press = 0x04000000;
        return 1;
    }
    else if (work->motion == 0x14)
    {
        work->think3 = 4;
        work->count3 = 0;
        work->press |= 0x10;
        return 1;
    }
    return 0;
}

void s19b_spark2_m_800D9704(Work *work)
{
    if (s19b_spark2_m_800D9680(work) != 0)
    {
        return;
    }

    if (work->sn_dis < 0xFA0 || work->field_93C != 0)
    {
        int f930 = work->sn_dir;
        int new_f914;

        if ((unsigned)(f930 - 0x601) < 0x3FF)
        {
            new_f914 = 1;
        }
        else if ((unsigned)(f930 - 0x201) < 0x3FF)
        {
            new_f914 = 3;
        }
        else if ((unsigned)(f930 - 0xA01) < 0x3FF)
        {
            new_f914 = 2;
        }
        else
        {
            work->count3 += 1;
            return;
        }

        work->think3 = new_f914;
        work->count3 = 0;
        return;
    }

    work->count3 += 1;
}

void s19b_spark2_m_800D97A8(Work *work)
{
    int v;

    if (s19b_spark2_m_800D9680(work) != 0)
    {
        return;
    }

    if (work->motion != 1)
    {
        work->count3 = 0;
    }

    if (work->count3 >= 0x4C)
    {
        work->think3 = 0;
        work->count3 = 0;
        return;
    }

    v = s19b_dword_800DE650;
    if (work->count3 == v + 6 || work->count3 == v + 9 || work->count3 == v + 0xC)
    {
        work->press |= 8;
    }
    work->press |= 1;
    work->dir = work->sn_dir;
    work->count3 += 1;
}

void s19b_spark2_m_800D985C(Work *work)
{
    int v;

    if (s19b_spark2_m_800D9680(work) != 0)
    {
        return;
    }

    if (work->motion != 3)
    {
        work->count3 = 0;
    }

    if (work->count3 >= 0x4C)
    {
        work->think3 = 0;
        work->count3 = 0;
        return;
    }

    v = s19b_dword_800DE650;
    if (work->count3 == v + 6 || work->count3 == v + 9 || work->count3 == v + 0xC)
    {
        work->press |= 8;
    }
    work->press |= 2;
    work->dir = work->sn_dir;
    work->count3 += 1;
}

void s19b_spark2_m_800D9910(Work *work)
{
    int v;

    if (s19b_spark2_m_800D9680(work) != 0)
    {
        return;
    }

    if (work->motion != 2)
    {
        work->count3 = 0;
    }

    if (work->count3 >= 0x4C)
    {
        work->think3 = 0;
        work->count3 = 0;
        return;
    }

    v = s19b_dword_800DE650;
    if (work->count3 == v + 6 || work->count3 == v + 9 || work->count3 == v + 0xC)
    {
        work->press |= 8;
    }
    work->press |= 4;
    work->dir = work->sn_dir;
    work->count3 += 1;
}

void s19b_spark2_m_800D99C4(Work *work)
{
    int js = Takabe_JeepSystem.liq_flags;
    work->press |= 0x10;
    if (work->count3 >= 61 || (js & 0x2000))
    {
        work->field_93C = 1;
        work->think3 = 0;
    }
    if (js & 0x2)
    {
        work->think3 = 1;
        work->press |= 0x02000000;
    }
    work->count3 += 1;
}

void s19b_spark2_m_800D9A30(Work *work)
{
    if (Takabe_JeepSystem.liq_flags & 0x1000)
    {
        work->think3 = 4;
        work->count3 = 0;
        work->press |= 0x10;
    }
    else
    {
        work->count3 += 1;
    }
}

void s19b_spark2_m_800D9A74(Work *work)
{
    int new_f900 = work->press | 0x10;
    int js = Takabe_JeepSystem.liq_flags;
    work->press = new_f900;
    if (js & 0x2000)
    {
        work->think3 = 0;
    }
    work->count3 += 1;
}

void s19b_spark2_m_800D9AA8(Work *work)
{
    switch (work->think3)
    {
    case 0:
        s19b_spark2_m_800D9704(work);
        break;
    case 1:
        s19b_spark2_m_800D97A8(work);
        break;
    case 2:
        s19b_spark2_m_800D985C(work);
        break;
    case 3:
        s19b_spark2_m_800D9910(work);
        break;
    case 4:
        s19b_spark2_m_800D99C4(work);
        break;
    }
}

void s19b_spark2_m_800D9B38(Work *work)
{
    switch (work->think3)
    {
    case 0:
        s19b_spark2_m_800D9A30(work);
        break;
    case 4:
        s19b_spark2_m_800D9A74(work);
        break;
    }
}

void s19b_spark2_m_800D9B88(Work *work)
{
    switch (work->think2)
    {
    case 0: s19b_spark2_m_800D9AA8(work); break;
    case 1: s19b_spark2_m_800D9B38(work); break;
    }

    if (Takabe_JeepSystem.liq_flags & 0x10000000)
    {
        work->think2 = 1;
    }
    else
    {
        work->think2 = 0;
    }
}

void s19b_spark2_m_800D9C04(Work *work)
{
    short *table = s19b_dword_800C3AC8;
    int    idx;

    work->dir = -1;
    work->press = 0;
    idx = GM_GameLevel + 1;
    s19b_dword_800DE650 = table[idx];

    if (work->think1 == 0)
    {
        s19b_spark2_m_800D9B88(work);
    }

    Takabe_JeepSystem.liq_flags &= 0xFFFF0000;
    work->field_920 += 1;
}

int s19b_spark2_m_800D9C90(CONTROL *ctl, VECTOR *world_pos, int *unused_arg, SVECTOR *out)
{
    SVECTOR near;
    int     unused[2];
    SVECTOR hit;
    SVECTOR pos;
    MATRIX  m;
    int     len;

    (void)unused;
    pos = ctl->mov;
    pos.vy += 250;
    if (HZD_NearHazardCheck(ctl->map->hzd, &pos, 0x1DB, HZD_CHK_SEGMENT, 0) > 0)
    {
        HZD_GetNearVector(&near);
        hit = near;
        len = GV_VecLen3(&near);
        GV_AddVec3(&near, &pos, &hit);
        if (len < 0x1E5)
        {
            m = DG_ZeroMatrix;
            m.t[0] = hit.vx;
            m.t[1] = hit.vy;
            m.t[2] = hit.vz;
            NewSpark2M(&m);
            s19b_dword_800C3AD4 += GV_PassageTime;
            if (s19b_dword_800C3AD4 >= 7)
            {
                s19b_dword_800C3AD4 -= 6;
                GM_SeSetMode(&hit, 0xC3, GM_SEMODE_BOMB);
            }
        }
        if (len < 0x1DB)
        {
            GV_LenVec3(&near, &near, len, -0x1DB);
            GV_AddVec3(&near, &hit, &hit);
            GV_SubVec3(&pos, &hit, out);
            ctl->mov = hit;
            /* sic: the original subtracts out->vx three times from world_pos->vx */
            world_pos->vx -= out->vx;
            world_pos->vx -= out->vx;
            world_pos->vx -= out->vx;
            return 1;
        }
    }
    return 0;
}
const SVECTOR s19b_dword_800DDEA8 = {0, 0, 0x232, 0};

int s19b_spark2_m_800D9EC0(SVECTOR *pos, SVECTOR *rot, SVECTOR *cur, SVECTOR *prev)
{
    int     vz = pos->vz;
    SVECTOR ahead;
    SVECTOR step;
    SVECTOR dir;
    SVECTOR yaw;
    SVECTOR far;
    int     d;
    int     abs;

    dir = s19b_dword_800DDEA8;
    yaw = DG_ZeroVector;
    yaw.vy = rot->vy;
    DG_SetPos2(&DG_ZeroVector, &yaw);
    DG_RotVector(&dir, &dir, 1);
    s19b_jeep_gls_800CEC24(vz, &ahead);
    s19b_jeep_gls_800CEC24(vz + dir.vz, &step);
    pos->vy = ahead.vy;
    GV_SubVec3(&ahead, &step, &ahead);
    s19b_jeep_gls_800CEC24(vz + 0x400, &far);
    rot->vx = -ratan2(far.vy - pos->vy, 0x400);

    d = (-cur->vx * prev->vz + cur->vz * prev->vx) >> 9;
    *prev = *cur;
    rot->vz -= d;
    abs = rot->vz;
    if (abs < 0)
    {
        abs = -abs;
    }
    rot->vz = GV_NearSpeed(rot->vz, 0, (200 - abs) / 32 + 1);
    if (rot->vz < -140)
    {
        rot->vz = -140;
    }
    if (rot->vz > 140)
    {
        rot->vz = 140;
    }
    return pos->vy;
}
void s19b_spark2_m_800DA0B4(SVECTOR *rots, int arg1, SVECTOR *from, SVECTOR *to)
{
    int d = (arg1 << 12) / 1178;
    int dy;
    int step;

    rots[1].vx += d;
    rots[2].vx += d;
    rots[3].vx += d;
    rots[4].vx += d;

    dy = from->vy - to->vy;
    if (arg1 < 0)
    {
        dy = -dy;
    }
    step = dy * 4;
    rots[3].vy = GV_NearExp4P(rots[3].vy, step);
    rots[4].vy = GV_NearExp4P(rots[4].vy, step);
    *to = *from;
}
