#include "jeep_emy.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

extern void AN_HeadMark( MATRIX *, int );
extern void Voicesys_800CE2D0( void );
extern void *NewJeepBlood( MATRIX *, int, MATRIX * );
extern void *NewJeepBullet2( MATRIX *, int, int, int );

/* BUG: bad declaration, should have int arg1 */
extern void s19b_jblood_800C8128( MATRIX * );
extern void s19b_jblood_800C7FB8( MATRIX * );

void s19b_jbullet_800C5560( Work *work, int time );
void s19b_jbullet_800C5654( Work *work, int time );
void s19b_jbullet_800C5714( Work *work, int time );
void s19b_jbullet_800C57E8( Work *work, int time );
void s19b_jbullet_800C58CC( Work *work, int time );
void s19b_jbullet_800C598C( Work *work, int time );
void s19b_jbullet_800C5C50( Work *work, int time );
void s19b_jbullet_800C5D18( Work *work, int time );
void s19b_jbullet_800C5E40( Work *work, int time );

short ActionTable[] =
{
    19, 10, 22, 9, 8, 27, 3, 7,
    38, 24, 23, 17, 18, 43, 22
};

static SVECTOR BloodPos = {0, 0, 100};
static SVECTOR BloodRot = {-1024, 0, 0};

static SVECTOR TargetSize = {200, 500, 200};
static SVECTOR TargetForce = {0, 0, 0};

static SVECTOR BulletPos = {5, -500, 80};

/*---------------------------------------------------------------------------*/

static void PutBlood( Work *work, int unit, int count )
{
    MATRIX  matrix;
    MATRIX *root;

    root = &work->body.objs->objs[ unit ].world;
    DG_SetPos(root);
    DG_MovePos(&BloodPos);
    DG_RotatePos(&BloodRot);
    ReadRotMatrix(&matrix);
    NewJeepBlood(&matrix, count, root);
}

static int VectorSize(SVECTOR *vec)
{
    return abs(vec->vx) + abs(vec->vy) + abs(vec->vz);
}

static int CheckPower(Work *work)
{
    SVECTOR sp10;
    TARGET *trg;
    int     len;

    trg = work->target1;
    if (trg->damaged & TARGET_POWER)
    {
        if (trg->a_mode == 1)
        {
            trg->force = DG_ZeroVector;

            if (trg->vital <= 0)
            {
                work->field_934 = 0;
                SetMode( work, s19b_jbullet_800C598C );
            }
            else
            {
                SetMode( work, s19b_jbullet_800C58CC );
            }
        }
        else
        {
            trg->force = DG_ZeroVector;
            trg->damage = 0;
            trg->damaged = 0;
            goto check_next;
        }

        trg->damage = 0;
        trg->damaged = 0;

        work->next = work->nodes[(rand() * work->n_nodes) >> 15];

        Takabe_JeepSystem.field_7C = 1;
        return 1;
    }

check_next:
    trg = work->target2;
    if (trg->damaged & TARGET_POWER)
    {
        if (trg->a_mode == 2)
        {
            sp10.vx = trg->force.vx;
            sp10.vy = 0;
            sp10.vz = trg->force.vz;

            len = VectorSize(&trg->force);
            GV_LenVec3(&sp10, &work->push, GV_VecLen3(&sp10), len / 4);

            work->pushed = 1;

            if (len < 100)
            {
                work->field_934 = 2;
            }
            else
            {
                work->field_934 = 1;
            }

            SetMode( work, s19b_jbullet_800C598C );

            work->target1->vital = 0;
        }
        else
        {
            trg->vital = 100;
            trg->force = DG_ZeroVector;
            return 0;
        }

        trg->damage = 0;
        trg->damaged = 0;
        return 1;
    }

    return 0;
}

static int CheckDamage( Work *work )
{
    return CheckPower( work ) != 0;
}

void s19b_jbullet_800C5278( Work *work )
{
    TARGET *trg;
    int vital;

    trg = work->target1;

    if ( GM_GameLevel > GM_LEVEL_EASY )
    {
        vital = 255 + GM_GameLevel * 64;
    }
    else
    {
        vital = 255;
    }

    GM_SetTarget( trg, (TARGET_POWER | TARGET_SEEK), ENEMY_SIDE, &TargetSize );
    GM_SetPowerTarget( trg, POWER_DECREASE, -1, vital, 7, &TargetForce );

    trg = work->target2;
    GM_SetTarget( trg, (TARGET_POWER | TARGET_SEEK), ENEMY_SIDE, &TargetSize );
    GM_SetPowerTarget( trg, POWER_DECREASE, -1, 100, 0, &TargetForce );
}

static int CheckPad( Work *work )
{
    if ( work->press & 0x4 )
    {
        SetMode( work, s19b_jbullet_800C5654 );
        return 1;
    }

    if ( work->press & 0x1 )
    {
        SetMode( work, s19b_jbullet_800C5714 );
        return 1;
    }

    if ( work->press & 0x100 )
    {
        SetMode( work, s19b_jbullet_800C5560 );
        return 1;
    }

    return 0;
}

static void ReviseReadyGun(Work *work)
{
    int height;
    int ang;

    height = GM_PlayerBody->objs->objs[6].world.t[1] - work->body.objs->objs[6].world.t[1];
    ang = (ratan2(work->sn_dis, height) & 0xFFF) - 1024;

    work->adjust[2].vx = ang;
    work->adjust[6].vx = ang;

    if (ang < 0)
    {
        work->adjust[7].vx = ang * 3;
    }
    else
    {
        work->adjust[7].vx = (ang * 3) / 2;
    }
}

static void PutBullet(Work *work)
{
    MATRIX  world;
    MATRIX *head;

    head = &work->body.objs->objs[4].world;

    DG_SetPos(head);
    DG_MovePos(&BulletPos);
    ReadRotMatrix(&world);
    RotMatrixY(GV_RandU(16), &world);

    NewJeepBullet2(&world, ENEMY_SIDE, 1, 0);
    GM_SeSet(&work->control.mov, SE_GUNCAM_SHOT);

    s19b_jblood_800C8128(head);
    s19b_jblood_800C7FB8(&world);
}

void s19b_jbullet_800C54D0( Work *work, int time )
{
    CONTROL *control;

    control = &work->control;

    if ( time == 0 )
    {
        SetAction( work, 0, 4 );
    }

    if ( !CheckDamage( work ) && !CheckPad( work ) )
    {
        control->turn.vy = work->dir;
        work->target1->class |= ( TARGET_POWER | TARGET_SEEK );
    }
}

void s19b_jbullet_800C5560(Work *work, int time)
{
    CONTROL *control;

    control = &work->control;

    if (time == 0)
    {
        SetAction( work, 4, 4 );
        AN_HeadMark(&work->body.objs->objs[6].world, 0);

        GM_SeSet2(0, 63, SE_ALERT_SIREN);

        if (Takabe_JeepSystem.field_7C == 0)
        {
            Voicesys_800CE2D0();
        }

        Takabe_JeepSystem.field_7C = 1;
    }

    work->target1->class |= ( TARGET_POWER | TARGET_SEEK );

    if (!CheckDamage(work))
    {
        control->turn.vy = work->dir;

        if (work->body.is_end)
        {
            SetMode( work, s19b_jbullet_800C54D0 );
        }
    }
}

void s19b_jbullet_800C5654(Work *work, int time)
{
    CONTROL *control;
    int      turn;

    control = &work->control;
    turn = work->dir;

    if (time == 0)
    {
        SetAction( work, 1, 4 );
    }

    work->target1->class |= ( TARGET_POWER | TARGET_SEEK );

    if (!CheckDamage(work))
    {
        if (!(work->press & 4))
        {
            if (!CheckPad(work))
            {
                SetMode( work, s19b_jbullet_800C54D0 );
            }
        }
        else
        {
            control->turn.vy = turn;
        }
    }
}

void s19b_jbullet_800C5714(Work *work, int time)
{
    int temp_s2;

    temp_s2 = work->press;

    if (time == 0)
    {
        SetAction( work, 2, 4 );
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    ReviseReadyGun(work);
    work->target1->class |= ( TARGET_POWER | TARGET_SEEK );

    if (!CheckDamage(work))
    {
        if (!(temp_s2 & 1))
        {
            SetMode( work, s19b_jbullet_800C54D0 );
        }
        else if (temp_s2 & 2)
        {
            SetMode( work, s19b_jbullet_800C57E8 );
        }
        else
        {
            work->control.turn.vy = work->sn_dir;
        }
    }
}

void s19b_jbullet_800C57E8(Work *work, int time)
{
    if (time == 0)
    {
        SetAction( work, 2, 4 );
        GM_ConfigMotionAdjust(&work->body, work->adjust);
    }

    if ((time == 5) || (time == 8) || (time == 11))
    {
        PutBullet(work);
    }

    work->target1->class |= ( TARGET_POWER | TARGET_SEEK );

    if (!CheckDamage(work))
    {
        ReviseReadyGun(work);
        work->control.turn.vy = work->sn_dir;

        if (time > 18)
        {
            SetMode( work, s19b_jbullet_800C5714 );
        }
    }
}

void s19b_jbullet_800C58CC(Work *work, int time)
{
    if (time > 8)
    {
        work->target1->class |= ( TARGET_POWER | TARGET_SEEK );
    }

    if (!CheckDamage(work))
    {
        if (time == 0)
        {
            SetAction( work, 5, 4 );
            GM_SeSet(&work->control.mov, SE_ENEMY_DAMAGE);
            PutBlood(work, 5, 1);
        }

        if (work->body.is_end)
        {
            SetMode( work, s19b_jbullet_800C54D0 );
        }
    }
}

void s19b_jbullet_800C598C(Work *work, int time)
{
    work->control.r_sphere = 500;
    work->control.step = work->target1->force;

    if (time == 0)
    {
        switch (work->field_934)
        {
        case 0:
            SetAction( work, 6, 4 );

            if (work->target1->vital <= 0)
            {
                PutBlood(work, 6, 1);
            }
            else
            {
                PutBlood(work, 5, 0);
            }

            work->field_938 = 46;
            break;
        case 2:
            SetAction( work, 7, 4 );
            PutBlood(work, 5, 0);
            work->field_938 = 14;
            break;
        case 1:
            SetAction( work, 8, 4 );
            PutBlood(work, 5, 0);
            work->field_938 = 22;
            break;
        }

        GM_SeSet(&work->control.mov, SE_ENEMY_DAMAGE);
        GM_EnemyKillCount++;
    }

    switch (work->field_934)
    {
    case 0:
        if (time == 24)
        {
            GM_SeSet(&work->control.mov, SE_ENEMY_COLLAPSE);
        }
        break;
    case 2:
        if (time == 17)
        {
            work->pushed = 0;
        }
        break;
    case 1:
        if (time == 37)
        {
            work->pushed = 0;
        }
        break;
    }

    if ((time > 16) && (work->control.grounded != 0))
    {
        work->control.step = DG_ZeroVector;
    }

    if (time == work->field_938)
    {
        GM_SeSet(&work->control.mov, SE_HIT_FLOOR);
    }

    if (work->body.is_end)
    {
        work->control.r_sphere = -1;
        work->target1->force = DG_ZeroVector;

        if (work->target1->vital <= 0)
        {
            SetMode( work, s19b_jbullet_800C5D18 );
        }
        else
        {
            SetMode( work, s19b_jbullet_800C5C50 );
        }
    }
}

void s19b_jbullet_800C5C50(Work *work, int time)
{
    work->target1->class |= ( TARGET_POWER | TARGET_SEEK );

    if (CheckDamage(work) == 0)
    {
        if (time == 0)
        {
            switch (work->field_934)
            {
            case 2:
                SetAction( work, 9, 4 );
                break;
            case 1:
                SetAction( work, 10, 4 );
                break;
            }
        }

        if (work->body.is_end)
        {
            SetMode( work, s19b_jbullet_800C54D0 );
        }
    }
}

void s19b_jbullet_800C5D18(Work *work, int time)
{
    work->hom->flag = 0;

    if (time == 0)
    {
        if (work->field_934 < 2)
        {
            if (work->field_934 == 0)
            {
                SetAction( work, 13, 4 );

            }
            else
            {
                SetAction( work, 11, 4 );
            }
        }
        else
        {
            SetAction( work, 12, 4 );
        }

        DG_InvisibleObjs(work->weapon.objs);
        GM_ConfigControlAttribute(&work->control, 0);
        work->target1->class = TARGET_AVAIL;
    }

    if (time & 0x2)
    {
        DG_InvisibleObjs(work->body.objs);
    }
    else
    {
        DG_VisibleObjs(work->body.objs);
    }

    if (time > 32)
    {
        SetMode( work, s19b_jbullet_800C5E40 );
    }
}

void s19b_jbullet_800C5E40(Work *work, int time)
{
    GV_DestroyActor(work);
}

/*---------------------------------------------------------------------------*/

void JEEP_EMY_Action( Work *work )
{
    CONTROL *control;
    OBJECT  *body;
    ACTION   action;
    int      time;

    control = &work->control;
    body = &work->body;

    work->target1->class = TARGET_AVAIL;

    action = work->action;
    time = work->time++;

    if (action == NULL)
    {
        s19b_jbullet_800C5278(work);
        action = s19b_jbullet_800C54D0;
        work->action = action;
    }

    action(work, time);
    control->height = body->height;

    if ((work->gravity < 0) && (control->grounded != 0))
    {
        work->gravity = 0;
    }

    work->gravity -= 16;
    control->step.vy = work->gravity;
}
