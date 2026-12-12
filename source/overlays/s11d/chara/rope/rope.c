#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "chara/snake/shadow.h" // for NewHumanShadow
#include "game/vibrate.h"       // for NewPadVibration
#include "okajima/blood.h"      // for NewBlood

/*---------------------------------------------------------------------------*/

#define MOTION_DATA GV_StrCode( "sne_11d" )
#define BODY_DATA   GV_StrCode( "snake" )

#define TARGET_FLAG ( TARGET_AVAIL | TARGET_POWER | TARGET_SEEK )
#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND )

typedef struct _RopeAxis {
    int speed;
    int saved_angle;
    int dir;
    int step;
    int f10;
    int dx;
    int dz;
    int angle;
    int f20;
    int f24;
    int f28;
    int f2C;
    int target;
    short *pos;
    short *rot;
} RopeAxis;

struct _Work;

typedef void (*ACTION)(struct _Work *, int);

typedef struct _Work {
    GV_ACT         actor;
    CONTROL        control;
    OBJECT         body;
    MOTION_CONTROL m_ctrl;
    MOTION_SEGMENT m_segs1[17];
    MOTION_SEGMENT m_segs2[17];
    SVECTOR        rots[16];
    SVECTOR        adjust[16];

    char           pad_798[4];

    MATRIX         light[2];
    DG_PRIM       *prim;

    char           pad2c[0x20];

    void          *shadow;
    TARGET        *target;
    SVECTOR        field_808;
    DG_PRIM       *field_810;

    char           pad3a1[0x200];

    DG_PRIM       *field_A14;

    char           pad3a2[0x488];

    int            field_EA0;
    short         *field_EA4;
    GV_PAD        *pad;
    ACTION         action;
    int            time;
    int            field_EB4;
    int            field_EB8;
    short          field_EBC;
    short          field_EBE;

    char           pad3c[0x8];

    RopeAxis       axis[2];
    int            field_F40;
    short          field_F44;

    char           pad3d00b[0x2];

    int            field_F48;
    int            field_F4C;
    SVECTOR        field_F50;
    SVECTOR        field_F58;
    int            field_F60;
    int            field_F64;
    int            field_F68;
    int            field_F6C;
    int            field_F70;
    int            field_F74;
    int            field_F78;
    int            field_F7C;

    char           pad5[0x4];

    SVECTOR        field_F84[3];
    int            field_F9C;
    int            field_FA0;
    int            field_FA4[16];
    SVECTOR        field_FE4[16];

    char           pad6a4[0x14];

    int            end_proc;
    int            field_107C[3];
    int            field_1088[4];
} Work;

extern void TortureInfoKill(void);

extern const char s11d_aTosi_800D1D5C[]; // "to_s11i"

extern u_char s11d_dword_800C328C[];
extern u_char s11d_dword_800C3290[];

void s11d_rope_800C44A4(Work *work);
void s11d_rope_800C44F0(Work *work);
void s11d_rope_800C4574(Work *work);
void s11d_rope_800C45F8(Work *work);
void s11d_rope_800C4648(Work *work);
void s11d_rope_800C481C(Work *work);
void s11d_rope_800C48EC(Work *work);
void s11d_rope_800C4B78(Work *work);
void s11d_rope_800C4ECC(Work *work);
void s11d_rope_800C502C(Work *work);
void s11d_rope_800C5348(Work *work);
void s11d_rope_800C5410(void);
void s11d_rope_800C5B10(Work *work);
void s11d_rope_800C5E74(Work *work);
void s11d_rope_800C6478(Work *work);
void s11d_rope_800C650C(void);
void s11d_rope_800C6834(Work *work, int time);
void s11d_rope_800C7138(Work *work, int time);
void s11d_rope_800C766C(Work *work, int time);
void s11d_rope_800C8364(Work *work);
void s11d_rope_800C868C(Work *work);
void s11d_rope_800C6CD4(Work *work, int time);
void s11d_rope_800C7530(Work *work, int time);
void s11d_rope_800C7EC4(Work *work, int time);
void s11d_rope_800C7F8C(Work *work, int time);
void s11d_rope_800C7320(Work *work, int time);
void s11d_rope_800C6F28(Work *work, int time);

static u_char s11d_dword_800C32B4[] = {127, 1, 0, 0};
static u_char s11d_dword_800C32B8[] = {210, 2, 0, 0};

static SVECTOR BloodPos = {0, 0, 100};
static SVECTOR BloodRot = {-1024, 0, 0};
static SVECTOR TargetSize = {300, 900, 300};

int SECTION(".bss") s11d_dword_800D1F78;
short SECTION(".bss") s11d_dword_800D1F7C[2];
short SECTION(".bss") s11d_dword_800D1F80[2];
int SECTION(".bss") s11d_dword_800D1F84;

/*---------------------------------------------------------------------------*/

int s11d_rope_800C3D50(CONTROL *control, int arg1)
{
    if (arg1 == 0)
    {
        return 0;
    }

    HZD_GetNearHazard(control->segs);
    HZD_GetNearVector(control->vecs);

    if (control->vecs[0].vx != 0)
    {
        arg1--;

        if (arg1 == 1)
        {
            control->vecs[0] = control->vecs[1];
            control->segs[0] = control->segs[1];

            if (control->vecs[0].vx != 0)
            {
                arg1 = 0;
            }
        }
    }

    return arg1;
}

void s11d_rope_800C3DF0(CONTROL *control, HZD_HDL *hzd)
{
    if (!(control->skip_flag & CTRL_SKIP_TRAP))
    {
        control->evt.coord = control->mov;
        control->evt.coord.pad = control->rot.vy;
        HZD_EnterTrap(hzd, &control->evt);
    }
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C3E50.s")

void s11d_rope_800C4274(Work *work)
{
    DG_SetPos2(&work->control.mov, &work->control.rot);
    if (work->field_F70 & 0x80)
    {
        SVECTOR vec;
        vec.vz = 0;
        vec.vx = 0;
        vec.vy = work->control.turn.vy;
        GV_NearExp4PV(&work->field_F58, &vec, 3);
        DG_SetPos2(&work->control.mov, &work->field_F58);
    }
}

void s11d_rope_800C42F4(DG_OBJS *objs, VECTOR *out)
{
    MATRIX   mat;
    MATRIX   rot;
    SVECTOR *rots;
    DG_OBJ  *obj;
    DG_MDL  *mdl;
    int      i;

    mat = objs->world;
    rots = objs->rots;
    obj = objs->objs;

    for (i = 0; i < 5; i++)
    {
        mdl = obj->model;
        RotMatrixZYX(rots, &rot);
        rot.t[0] = mdl->tx;
        rot.t[1] = mdl->ty;
        rot.t[2] = mdl->tz;
        CompMatrix(&mat, &rot, &mat);
        obj++;
        rots++;
    }

    out->vx = mat.t[0];
    out->vy = mat.t[1];
    out->vz = mat.t[2];
}

void s11d_rope_800C4404(Work *work)
{
    int target_y;
    int delta;
    int field_98_val;

    if (work->field_F60 < 0)
    {
        return;
    }
    if (work->action == s11d_rope_800C7138)
    {
        return;
    }

    field_98_val = work->control.levels[0];

    if (work->target->size.vy == 200)
    {
        target_y = work->control.mov.vy - 250;
    }
    else
    {
        target_y = work->control.mov.vy - 950;
    }

    delta = target_y - field_98_val;

    if (delta > 0 && delta < 500)
    {
        work->control.mov.vy -= delta;
        return;
    }
    if (delta >= 0)
    {
        return;
    }
    if (delta < -499)
    {
        return;
    }
    work->control.mov.vy += delta;
}

void s11d_rope_800C44A4(Work *work)
{
    int flag = work->field_F74 & ~2;

    work->field_F74 = flag;
    if (work->field_F70 & 0x2000)
    {
        return;
    }
    if (work->field_EA4[2] > work->field_F84[0].vz)
    {
        work->field_F74 = flag | 2;
    }
}

void s11d_rope_800C44F0(Work *work)
{
    if (work->field_F78 != 0)
    {
        if (work->field_F78 > 0)
        {
            if (GM_Camera.first_person == 0 && --work->field_F78 == 0)
            {
                DG_VisibleObjs(work->body.objs);
            }
        }
        else
        {
            if (GM_Camera.first_person != 0 && ++work->field_F78 == 0)
            {
                DG_InvisibleObjs(work->body.objs);
            }
        }
    }
}

void s11d_rope_800C4574(Work *work)
{
    GV_PAD *pad;
    u_char *analog;
    int     i;

    work->field_F74 &= ~0x8000;

    pad = work->pad;
    if (pad->analog == 0)
    {
        return;
    }

    if (!(pad->status & PAD_UDLR))
    {
        return;
    }

    analog = &pad->right_dx;
    for (i = 0; i < 4; i++)
    {
        if ((u_char)(*analog - 64) > 128)
        {
            work->field_F74 |= 0x8000;
            break;
        }
        analog++;
    }
}

void s11d_rope_800C45F8(Work *work)
{
    int diff;

    diff = 3000 - work->control.mov.vy;
    if (diff < 0)
    {
        work->field_A14->prim_count = 32;
    }
    else
    {
        diff /= 500;
        work->field_A14->prim_count = 32 - diff;
    }
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C4648.s")

void s11d_rope_800C481C(Work *work)
{
    GM_SnakeCamera.rotate.vy = work->axis[0].dx / 48 + 2048;
    GM_SetCameraRotate(&GM_SnakeCamera.rotate);
}

void s11d_rope_800C486C(Work *work)
{
    TARGET *target = work->target;
    work->field_F7C = 32;
    work->field_F70 |= 0x8000;
    target->class &= ~(TARGET_POWER | TARGET_SEEK);

}

void s11d_rope_800C4898(Work *work, int arg1)
{
    TARGET *target = work->target;
    work->field_F7C = arg1;
    work->field_F70 |= 0x8000;
    target->class &= ~(TARGET_POWER | TARGET_SEEK);
}

void s11d_rope_800C48C0(Work *work)
{
    TARGET *target = work->target;
    work->field_F70 &= ~0x8000;
    target->class |= (TARGET_POWER | TARGET_SEEK);
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C48EC.s")
#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C4B78.s")

int s11d_rope_800C4DE0(Work *work)
{
    int flags;
    int newflags;

    flags = work->field_F74;
    newflags = flags & ~0x1020000;
    work->field_F74 = newflags;

    if (!(flags & 0x10))
    {
        return 0;
    }
    if (newflags & 0x00200000)
    {
        return 0;
    }
    if (work->field_F6C >= 0)
    {
        return 0;
    }

    work->field_F74 = newflags | 0x00200000;
    work->field_EB4 = 0;

    if (work->pad->status & PAD_RIGHT)
    {
        work->field_EB4 = 1;
    }
    else if (work->pad->status & PAD_LEFT)
    {
        work->field_EB4 = -1;
    }

    if (work->pad->status & PAD_DOWN)
    {
        work->field_F74 |= 0x00020000;
    }
    else if (work->pad->status & PAD_UP)
    {
        work->field_F74 |= 0x01000000;
    }

    if (work->field_F7C != 0)
    {
        return 1;
    }
    s11d_rope_800C4898(work, 0);
    return 1;
}

void s11d_rope_800C4ECC(Work *work)
{
    int flags = work->field_F70;

    if (flags & 0x6033)
    {
        return;
    }

    if (work->pad->status & PAD_TRIANGLE)
    {
        if (GM_Camera.first_person == 0)
        {
            work->field_F70 = flags | 0x1000;
            work->field_F78 = -4;
            GM_Camera.first_person = 1;
            work->field_F50 = GM_SnakeCamera.subject_rotate;
        }
    }
    else
    {
        if (GM_Camera.first_person != 0)
        {
            work->field_F70 = flags & ~0x1000;
            work->field_F78 = 4;
            GM_Camera.first_person = 0;
        }
    }
}

int s11d_rope_800C4F84(Work *work)
{
    if (!(work->pad->status & (PAD_LEFT | PAD_RIGHT)))
    {
        return 0;
    }

    if (work->pad->status & PAD_RIGHT)
    {
        work->field_EB4 = 1;
    }
    else
    {
        work->field_EB4 = -1;
    }
    return 1;
}

int s11d_rope_800C4FC8(Work *work)
{
    if (!(work->pad->status & PAD_RIGHT) && work->field_EB4 == 1)
    {
        return 1;
    }

    if (!(work->pad->status & PAD_LEFT) && work->field_EB4 == -1)
    {
        return 1;
    }

    return 0;
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C502C.s")

int s11d_rope_800C5298(Work *work)
{
    if (!(work->field_F74 & 0x4000))
    {
        return 0;
    }

    if (work->field_F74 & 0x1000)
    {
        return 0;
    }

    if (work->field_F74 & 0x400000)
    {
        return 0;
    }

    if (work->pad->status & PAD_CIRCLE)
    {
        work->field_F74 |= 0x400000;
        return 1;
    }

    return 0;
}

int s11d_rope_800C52F0(Work *work)
{
    if (work->field_F74 & PAD_RIGHT)
    {
        return 0;
    }
    else if (!(work->pad->status & ( PAD_LEFT | PAD_RIGHT )))
    {
        return 0;
    }
    else if (work->pad->status & PAD_RIGHT)
    {
        work->field_EB4 = 1;
    }
    else
    {
        work->field_EB4 = -1;
    }

    return 1;
}

void s11d_rope_800C5348(Work *work)
{
    int     code;
    u_short *names;
    int     count;
    TARGET *target;

    code = GV_StrCode(s11d_aTosi_800D1D5C);

    names = work->control.evt.inside;
    count = work->control.evt.n_inside;
    target = work->target;

    while (count > 0)
    {
        count--;
        if (*names == code)
        {
            s11d_rope_800C4898(work, 0);
            target->vital += target->damage;
            target->damage = 0;
            target->faint = 0;
            target->damaged &= ~4;
            target->force = DG_ZeroVector;
            return;
        }
        names++;
    }
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C5410.s")

void s11d_rope_800C54CC(Work *work)
{
    CONTROL **wherelist;
    int      i;
    u_short  target_name;
    CONTROL *ctrl;

    if (work->field_EA4)
    {
        return;
    }
    if (!work->field_EA0)
    {
        return;
    }

    wherelist = GM_WhereList;
    i = GM_N_WhereList;
    target_name = (u_short)work->field_EA0;
    if (i <= 0)
    {
        return;
    }
    do
    {
        ctrl = *wherelist++;
        if (ctrl->name == target_name)
        {
            work->field_EA4 = (short *)ctrl;
            return;
        }
    } while (--i > 0);
}

void s11d_rope_800C5538(Work *work)
{
    RopeAxis *axis1;
    RopeAxis *axis2;

    axis1 = &work->axis[0];
    axis2 = &work->axis[1];

    axis2->saved_angle = 0;
    axis1->saved_angle = 0;
    axis1->f20 = 0;
    axis1->f10 = 0;
    axis1->dir = 0;
    axis1->speed = 0;
    axis2->f20 = 0;
    axis2->f10 = 0;
    axis2->dir = 0;
    axis2->speed = 0;
    axis1->f2C = 0;
    axis1->f28 = 0;
    axis1->f24 = 0;
    axis2->f2C = 0;
    axis2->f28 = 0;
    axis2->f24 = 0;
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C5584.s")
#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C5B10.s")
#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C5E74.s")

void s11d_rope_800C61D8(Work *work, int unit)
{
    MATRIX *world;
    MATRIX local;

    world = &work->body.objs->objs[unit].world;
    DG_SetPos(world);
    DG_MovePos(&BloodPos);
    DG_RotatePos(&BloodRot);
    ReadRotMatrix(&local);
    NewBlood(&local, 1);
}

void s11d_rope_800C6240(Work *work)
{
    work->control.turn.vy = 2048;
    work->control.rot.vz = 0;
    work->control.rot.vx = 0;
    work->field_F70 &= ~0x80;
}

void s11d_rope_800C6264(Work *work)
{
    RopeAxis *axis = &work->axis[0];
    int  val = axis->angle;
    int  abs_val = (val < 0) ? -val : val;
    int  flag;


    if (abs_val <= 32)
    {
        return;
    }

    axis->dir = (axis->dx > 0) ? -1 : 1;
    axis->speed = 0x18;
    axis->saved_angle = axis->angle;
    work->field_F60 = -8;
    flag = work->field_F74 | 0x100;
    work->field_F74 = flag;

    if (flag & 0x1000)
    {
        work->field_F64 = -8;
    }
}

void s11d_rope_800C62E0(Work *work)
{
    RopeAxis *axis;

    axis = &work->axis[1];

    if (work->field_F74 & 0x4000)
    {
        return;
    }

    axis->dir = (work->field_F74 & 0x10) ? 1 : -1;
    axis->speed = 48;
    work->field_F74 |= 0x200;
    axis->saved_angle = axis->angle;


    work->field_F60 = -8;
    work->field_F68 = -8;

    if (work->field_F74 & 0x1000)
    {
        work->field_F64 = -8;
    }
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C634C.s")

void s11d_rope_800C6478(Work *work)
{
    if (work->pad->press & PAD_CROSS)
    {
        work->field_F6C = -8;
    }

    if (work->field_F6C < 0)
    {
        work->field_F6C++;
    }

    if (!(work->pad->status & PAD_CROSS))
    {
        work->field_F74 &= ~0x200000;
    }

    if (!(work->pad->status & PAD_CIRCLE))
    {
        work->field_F74 &= ~0x400000;
    }
}

void s11d_rope_800C650C(void)
{
    NewPadVibration(s11d_dword_800C32B4, 1);
    NewPadVibration(s11d_dword_800C32B8, 2);
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C6544.s")
void s11d_rope_800C6544(Work *work, int time);

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C6834.s")
#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C697C.s")

void s11d_rope_800C6B18(Work *work, int time)
{
    if (time == 0)
    {
        work->field_F74 |= 0x10000;

        work->field_F70 &= ~0xFF;
        work->field_F70 |= 0x1;

        if (work->body.action != 7)
       {
            GM_ConfigObjectAction(&work->body, 7, 0, 4);
        }

        work->field_EB8 = 0;
        work->field_EB4 = 0;
        work->target->size.vy = 200;
        work->control.turn.vy = 2048;
        work->field_F44 = 450;
    }

    if (time < 4)
    {
        work->field_EBC++;
        work->control.step.vy += 80;
    }

    if (work->body.is_end != 0)
    {
        work->action = s11d_rope_800C6CD4;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (!(work->pad->status & PAD_CIRCLE))
    {
        work->field_F68 = -4;

        if (work->field_EBC > 4)
        {
            work->field_EBC = 4;
        }

        work->field_EBE = 1;
    }

    if (work->field_EBE == 1)
    {
        work->control.step.vy -= 80;

        if (--work->field_EBC == 0)
        {
            work->target->size.vy = 900;

            if (work->field_F74 & 0x2000)
            {
                GM_SeSetMode(&work->control.mov, 178, 1);
                s11d_rope_800C650C();
                work->action = s11d_rope_800C6834;
                work->time = 0;
                work->field_EBE = 0;
                work->field_EBC = 0;
            }
            else
            {
                work->action = s11d_rope_800C7530;
                work->time = 0;
                work->field_EBE = 0;
                work->field_EBC = 0;
            }
        }
    }

    work->control.step.vz -= 108;
}

void s11d_rope_800C6CD4(Work *work, int time)
{
    int up;
    int down;
    int mask_up = PAD_UP;
    int mask_down = PAD_DOWN;

    if (time == 0)
    {
        if (work->body.action != 8)
        {
            GM_ConfigObjectAction(&work->body, 8, 0, 4);
        }
        work->field_EB8 = 0;
        work->field_EB4 = 0;
        work->field_F74 |= 0x10000;
        work->target->size.vy = 0xC8;
        work->control.turn.vy = 0x800;
        work->field_EBC = 4;
        work->field_F44 = 0x1C2;
    }

    if (s11d_rope_800C4DE0(work))
    {
        work->target->size.vy = 0x384;
        work->action = s11d_rope_800C766C;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        work->field_F74 &= 0xFFBFFFFF;
        return;
    }

    up = work->field_F74;
    if (up & 0x1000)
    {
        up = 0;
    }
    else
    {
        up = (work->pad->status & mask_up) != 0;
    }
    if (up)
    {
        work->target->size.vy = 0x384;
        work->action = s11d_rope_800C7138;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    down = work->field_F74;
    if (down & 0x2000)
    {
        down = 0;
    }
    else
    {
        down = (work->pad->status & mask_down) != 0;
    }
    if (down)
    {
        work->target->size.vy = 0x384;
        work->action = s11d_rope_800C7320;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (s11d_rope_800C52F0(work))
    {
        work->target->size.vy = 0x384;
        work->action = s11d_rope_800C6F28;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (!(work->pad->status & PAD_CIRCLE))
    {
        work->field_F68 = -4;
        work->field_EBE = 1;
    }

    if (work->field_EBE == 1)
    {
        work->field_EBC--;
        if (work->field_EBC == 0)
        {
            work->target->size.vy = 0x384;

            if (work->field_F74 & 0x2000)
            {
                GM_SeSetMode(&work->control.mov, 0xb2, 1);
                s11d_rope_800C650C();
                work->action = s11d_rope_800C6834;
            }
            else
            {
                work->action = s11d_rope_800C7530;
            }

            work->time = 0;
            work->field_EBE = 0;
            work->field_EBC = 0;
        }
    }

    work->control.step.vz -= 0x6C;
}

void s11d_rope_800C6F28(Work *work, int time)
{
    SVECTOR pos;
    int     dir;
    int     action;
    int     outside;
    int     pad;
    int     dx;

    dir = work->field_EB4;

    if (time == 0)
    {
        work->field_F74 |= 0x10000;
        work->field_F70 = (work->field_F70 & ~0xFF) | 0x10;
        action = 3;
        if (dir == 1)
        {
            action = 2;
        }
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
        work->field_F44 = 0x1C2;
    }

    if (s11d_rope_800C4DE0(work))
    {
        work->action = s11d_rope_800C766C;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (!s11d_rope_800C52F0(work))
    {
        if (work->field_F74 & 0x2000)
        {
            GM_SeSetMode(&work->control.mov, 0xb2, 1);
            s11d_rope_800C650C();
            work->action = s11d_rope_800C6834;
        }
        else
        {
            work->action = s11d_rope_800C6CD4;
        }
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    dir = work->field_EB4;
    action = 3;
    if (dir == 1)
    {
        action = 2;
    }
    if (work->body.action != action)
    {
        GM_ConfigObjectAction(&work->body, action, 0, 4);
    }

    if (!(work->pad->status & PAD_CIRCLE))
    {
        work->action = s11d_rope_800C7530;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (!(work->field_F74 & 0x1000))
    {
        dx = dir * 64;
        pos.vx = work->control.mov.vx + dx;
        if (pos.vx < work->field_F84[0].vx || work->field_F84[1].vx < pos.vx)
        {
            outside = 1;
        }
        else
        {
            outside = 0;
        }
        if (!outside)
        {
            work->control.step.vx += dx;
            work->control.step.vz -= 0x6C;
            pad = work->pad->status;
            if (pad & PAD_UP)
            {
                work->control.step.vy += 12;
            }
            else if (pad & PAD_DOWN)
            {
                work->control.step.vy -= 12;
            }
        }
    }
}

void s11d_rope_800C7138(Work *work, int time)
{
    int up;
    int mask = PAD_UP;
    int dir;
    int angle;
    int scale;

    if (time == 0)
    {
        work->field_F74 |= 0x10000;
        work->field_F70 = (work->field_F70 & ~0xFF) | 0x20;
        if (work->body.action != 0x10)
        {
            GM_ConfigObjectAction(&work->body, 0x10, 0, 4);
        }
        work->field_F44 = 0;
    }

    if (s11d_rope_800C4DE0(work))
    {
        work->action = s11d_rope_800C766C;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (s11d_rope_800C52F0(work))
    {
        work->action = s11d_rope_800C6F28;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    up = work->field_F74;
    if (up & 0x1000)
    {
        up = 0;
    }
    else
    {
        up = (work->pad->status & mask) != 0;
    }
    if (!up)
    {
        work->action = s11d_rope_800C6CD4;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (!(work->pad->status & PAD_CIRCLE))
    {
        if (work->field_F74 & 0x2000)
        {
            GM_SeSetMode(&work->control.mov, 0xb2, 1);
            s11d_rope_800C650C();
            work->action = s11d_rope_800C6834;
        }
        else
        {
            work->action = s11d_rope_800C7530;
        }
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    dir = work->axis[0].dir;
    angle = work->axis[0].angle;
    scale = 12;
    if (work->field_F40 > 0x2710)
    {
        work->control.step.vx += dir * scale * rsin(angle) / 4096;
        work->control.step.vy += rcos(angle) * scale / 4096;
    }
    work->control.step.vz -= 0x6C;
}

void s11d_rope_800C7320(Work *work, int time)
{
    int down;
    int mask = PAD_DOWN;
    int dir;
    int angle;
    int scale;

    if (time == 0)
    {
        work->field_F74 |= 0x10000;
        work->field_F70 = (work->field_F70 & ~0xFF) | 0x20;
        if (work->body.action != 0x11)
        {
            GM_ConfigObjectAction(&work->body, 0x11, 0, 4);
        }
        work->field_F44 = 0;
    }

    if (s11d_rope_800C4DE0(work))
    {
        work->action = s11d_rope_800C766C;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (s11d_rope_800C52F0(work))
    {
        work->action = s11d_rope_800C6F28;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    down = work->field_F74;
    if (down & 0x2000)
    {
        down = 0;
    }
    else
    {
        down = (work->pad->status & mask) != 0;
    }

    if (!down)
    {
        if (work->field_F74 & 0x2000)
        {
            GM_SeSetMode(&work->control.mov, 0xb2, 1);
            s11d_rope_800C650C();
            work->action = s11d_rope_800C6834;
        }
        else
        {
            work->action = s11d_rope_800C6CD4;
        }
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (!(work->pad->status & PAD_CIRCLE))
    {
        if (s11d_rope_800C4DE0(work))
        {
            work->target->size.vy = 0x384;
            work->action = s11d_rope_800C766C;
        }
        else
        {
            work->action = s11d_rope_800C7530;
        }
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    angle = work->axis[0].angle / 2;
    dir = work->axis[0].dir;
    scale = 12;
    work->control.step.vx += dir * scale * rsin(angle) / 4096;
    work->control.step.vy -= rcos(angle) * scale / 4096;
    work->control.step.vz -= 0x6C;
}

void s11d_rope_800C7530(Work *work, int time)
{
    if (time == 0)
    {
        work->field_F74 &= ~0x10000;
        work->field_F70 &= ~0xFF;

        if (work->body.action != 1)
        {
            GM_ConfigObjectAction(&work->body, 1, 0, 4);
        }

        work->field_F44 = 0;
    }

    if (!(work->field_F74 & 0x300))
    {
        if (work->body.action != 1)
        {
            GM_ConfigObjectAction(&work->body, 1, 0, 4);
        }

        if (work->pad->status & PAD_LEFT)
        {
            work->control.turn.vy = 1536;
        }
        else if (work->pad->status & PAD_RIGHT)
        {
            work->control.turn.vy = -1536;
        }
    }

    if (work->field_F74 & 0x2000)
    {
        GM_SeSetMode(&work->control.mov, 178, GM_SEMODE_BOMB);
        s11d_rope_800C650C();
        work->action = s11d_rope_800C6834;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (s11d_rope_800C5298(work))
    {
        work->action = s11d_rope_800C6B18;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (s11d_rope_800C4DE0(work))
    {
        work->action = s11d_rope_800C766C;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C766C.s")

void s11d_rope_800C7A4C(Work *work, int time)
{
    if (time == 0)
    {
        work->field_F74 &= ~0x600000;
        work->field_F74 |= 0x10000;

        GM_SeSetMode(&work->control.mov, SE_PLAYER_DAMAGE2, GM_SEMODE_BOMB);

        work->field_F70 |= 0x100;

        if (work->body.action != 9)
        {
            GM_ConfigObjectAction(&work->body, 9, 0, 4);
        }

        work->control.turn.vy = 2048;
        s11d_rope_800C4898(work, 0);
    }

    if (work->body.is_end != 0)
    {
        s11d_rope_800C486C(work);
        work->action = s11d_rope_800C6834;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        work->field_F70 &= ~0x100;
    }

    work->control.step.vy -= 128;
}

void s11d_rope_800C7B2C(Work *work, int time)
{
    if (time == 0)
    {
        work->field_F74 &= ~0x600000;
        work->field_F74 &= ~0x10000;

        GM_SeSetMode(&work->control.mov, SE_PLAYER_DAMAGE2, GM_SEMODE_BOMB);

        work->field_F70 |= 0x100;

        if (work->body.action != 9)
        {
            GM_ConfigObjectAction(&work->body, 9, 0, 4);
        }

        work->control.turn.vy = 2048;
        s11d_rope_800C4898(work, 0);
    }

    if (work->field_F74 & 0x2000)
    {
        if (work->field_EBC == 0)
        {
            work->field_EBC = 1;
        }
    }

    if (work->field_EBC == 1)
    {
        work->field_EBC = 2;
        work->field_F74 |= 0x10000;
        work->control.step.vy -= 128;
    }

    if (work->field_F74 & 0x2000)
    {
        s11d_rope_800C486C(work);
        work->field_F70 &= ~0x100;

        GM_SeSetMode(&work->control.mov, 178, GM_SEMODE_BOMB);

        s11d_rope_800C650C();
        work->action = s11d_rope_800C6834;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (s11d_rope_800C5298(work))
    {
        s11d_rope_800C486C(work);
        work->field_F70 &= ~0x100;

        GM_SeSetMode(&work->control.mov, 183, GM_SEMODE_BOMB);

        work->action = s11d_rope_800C6B18;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (s11d_rope_800C4DE0(work))
    {
        s11d_rope_800C486C(work);
        work->action = s11d_rope_800C766C;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        work->field_F70 &= ~0x100;
        return;
    }

    if (work->body.is_end)
    {
        s11d_rope_800C486C(work);
        work->action = s11d_rope_800C7530;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        work->field_F70 &= ~0x100;
    }
}

void s11d_rope_800C7D20(Work *work, int time)
{
    if (time == 0)
    {
        if (work->body.action != 13)
        {
            GM_ConfigObjectAction(&work->body, 13, 0, 4);
        }

        work->field_F44 = 450;

        if (work->control.mov.vy < -6000)
        {
            GM_SeSetMode(&work->control.mov, 179, GM_SEMODE_BOMB);
        }
        else
        {
            GM_SeSetMode(&work->control.mov, 177, GM_SEMODE_BOMB);
        }

        NewPadVibration(s11d_dword_800C328C, 1);
        NewPadVibration(s11d_dword_800C3290, 2);
        work->field_F74 |= 0x2000000;
    }

    if (work->control.mov.vy > -14000)
    {
        work->control.step.vz = 48;
    }
    else
    {
        work->control.step.vz = 0;
    }

    if (time >= 10)
    {
        work->control.step.vy = -128;
    }
    else
    {
        work->control.step.vy = -32;
    }

    if (!(work->control.grounded & 0x1))
    {
        work->control.turn.vx = -1024;
    }

    if (work->body.height < -work->control.step.vy)
    {
        work->control.step.vy = 8 - work->body.height;
    }

    if (time == 16)
    {
        if (work->control.mov.vy < -16000)
        {
            work->action = s11d_rope_800C7EC4;
            work->time = 0;
            work->field_EBE = 0;
            work->field_EBC = 0;
        }
        else
        {
            work->action = s11d_rope_800C7F8C;
            work->time = 0;
            work->field_EBE = 0;
            work->field_EBC = 0;
            work->field_F74 &= ~0x2000000;
        }
    }

    work->control.step.vy /= 2;
}

void s11d_rope_800C7EC4(Work *work, int time)
{
    if (time == 0)
    {
        work->field_F74 |= 0x2000000;

        work->control.turn.vz = 0;
        work->control.turn.vx = 0;

        GM_Vitality = 0;

        if (work->body.action != 14)
        {
            GM_ConfigObjectAction(&work->body, 14, 0, 4);
        }
    }

    work->control.step.vy -= 32;

    if (time == 8)
    {
        GM_PlayerPosition = work->control.mov;
    }

    if (time == 24)
    {
        GM_GameOver();
    }
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C7F8C.s")

void s11d_rope_800C8200(Work *work, int enable)
{
    if (enable == 0)
    {
        DG_InvisibleObjs(work->body.objs);
        DG_InvisiblePrim(work->prim);
        GM_GameOver();
    }
}

void s11d_rope_800C8250(Work *work)
{
    work->control.step = DG_ZeroVector;

    s11d_rope_800C54CC(work);
    s11d_rope_800C44A4(work);
    s11d_rope_800C4648(work);
    s11d_rope_800C481C(work);
    s11d_rope_800C4574(work);
    s11d_rope_800C44F0(work);
    s11d_rope_800C5348(work);
    s11d_rope_800C48EC(work);
    s11d_rope_800C4B78(work);
    s11d_rope_800C4ECC(work);
    s11d_rope_800C45F8(work);
    s11d_rope_800C6478(work);
    s11d_rope_800C5B10(work);

    work->action(work, work->time++);

    s11d_rope_800C5E74(work);
    s11d_rope_800C502C(work);

    s11d_dword_800D1F84 = (work->field_F70 & 2) > 0;

    GM_PlayerAction = work->body.action;
    GM_PlayerFrame = work->m_ctrl.info1.frame;

    s11d_rope_800C5410();
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C8364.s")

void s11d_rope_800C868C(Work *work)
{
    TortureInfoKill();

    GV_DestroyActor(work->shadow);
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body);
    GM_FreeTarget(work->target);
    GM_FreePrim(work->field_810);
    GM_FreePrim(work->field_A14);
    GM_FreePrim(work->prim);

    GM_GameStatus &= ~STATE_MENU_DISABLE;

    if (GM_PlayerControl == &work->control)
    {
        GM_PlayerControl = NULL;
    }

    if (GM_PlayerBody == &work->body)
    {
        GM_PlayerBody = NULL;
    }

    GM_VoxInit();
}

int s11d_rope_800C879C(Work *work)
{
    TARGET *target;
    int vital;

    work->target = target = GM_AllocTarget();
    if (work->target == NULL) return -1;

    GM_SetTarget(target, TARGET_FLAG, PLAYER_SIDE, &TargetSize);
    vital = GM_VitalityMax;
    GM_SetPowerTarget(target, POWER_DECREASE, -1, vital, 0, &DG_ZeroVector);
    GM_Vitality = vital;
    return 0;
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C882C.s")
int s11d_rope_800C882C(Work *work);

void s11d_rope_800C8C04(Work *work)
{
    RopeAxis *axis1;
    RopeAxis *axis2;

    s11d_rope_800C5538(work);

    axis1 = &work->axis[0];
    axis2 = &work->axis[1];

    axis1->dz = 0;
    axis1->dx = 0;
    axis2->dz = 0;
    axis2->dx = 0;
    axis1->step = 24;
    axis2->step = 64;
    axis1->target = work->field_F84[2].vx;
    axis2->target = work->field_F84[2].vz;
    axis1->pos = &work->control.mov.vx;
    axis2->pos = &work->control.mov.vz;
    axis1->rot = &work->control.turn.vz;
    axis2->rot = &work->control.turn.vx;
}

#pragma INCLUDE_ASM("asm/overlays/s11d/s11d_rope_800C8C88.s")
int s11d_rope_800C8C88(Work *work);

void s11d_rope_800C8EE4(Work *work)
{
    SVECTOR *vec;
    char *opt;

    vec = work->field_F84;

    opt = GCL_GetOption('a');
    if (opt)
    {
        GCL_StrToSV(opt, (short *)&vec[1]);
    }
    else
    {
        vec[1].vx = 6000;
        vec[1].vy = 26000;
    }

    s11d_dword_800D1F7C[0] = vec[1].vy;
    s11d_dword_800D1F80[0] = vec[1].vx;

    opt = GCL_GetOption('i');
    if (opt != NULL)
    {
        GCL_StrToSV(opt, (short *)&vec[0]);
    }
    else
    {
        vec[0].vx = -7000;
        vec[0].vy = -12500;
        vec[0].vz = 0;
    }

    s11d_dword_800D1F7C[1] = vec[0].vy;
    s11d_dword_800D1F80[1] = vec[0].vx;

    opt = GCL_GetOption('r');
    if (opt)
    {
        GCL_StrToSV(opt, (short *)&vec[2]);
    }
    else
    {
        vec[2].vx = -3000;
        vec[2].vy = 30000;
        vec[2].vz = 600;
    }
}

static int s11d_rope_800C8FDC(Work *work)
{
    int i, j, *p2;
    SVECTOR *p1;
    char *str;

    i = j = 0;

    if (GCL_GetOption('c'))
    {
        p1 = work->field_FE4;
        while (GCL_NextStr())
        {
            if (i == 16) break;
            GCL_StrToSV(GCL_NextStr(), (short *)p1);
            p1++;
            i++;
        }
    }

    if (GCL_GetOption('h'))
    {
        p2 = work->field_FA4;
        while ((str = GCL_NextStr()) != NULL)
        {
            if (j == 16) break;
            *p2 = GCL_StrToInt(str);
            p2++;
            j++;
        }
    }

    work->field_F9C = i;
    work->field_FA0 = 0;
    return 0;
}

static void s11d_rope_800C90BC(Work *work)
{
    int i, *p;
    char *str;

    if (GCL_GetOption('w') == NULL) return;

    i = 0;
    p = work->field_107C;
    while ((str = GCL_NextStr()) != NULL)
    {
        if (i == 3) break;
        *p = GCL_StrToInt(str);
        p++;
        i++;
    }
}

static void s11d_rope_800C9134(Work *work)
{
    int i, *p;
    char *str;

    if (GCL_GetOption('v') == NULL) return;

    i = 0;
    p = work->field_1088;
    while ((str = GCL_NextStr()) != NULL)
    {
        if (i == 4) break;
        *p = GCL_StrToInt(str);
        p++;
        i++;
    }
}

static int GetResources(Work *work, int name, int where)
{
    SVECTOR indices;
    CONTROL *ctrl;
    OBJECT *body;

    work->pad = &GV_PadData[2];

    ctrl = &work->control;
    if (GM_InitControl(ctrl, name, where) < 0) return -1;

    GM_ConfigControlString(ctrl, GCL_GetOption('p'), GCL_GetOption('d'));
    GM_ConfigControlHazard(ctrl, 0, 450, 450);
    work->field_F44 = 450;
    ctrl->seg_flag = HZD_SEG_NO_COLLIDE;
    GM_ConfigControlAttribute(ctrl, RADAR_VISIBLE);
    GM_ConfigControlTrapCheck(ctrl);

    GM_PlayerControl = ctrl;
    GM_PlayerPosition = work->control.mov;

    body = &work->body;
    GM_InitObject(body, BODY_DATA, BODY_FLAG, MOTION_DATA);
    GM_ConfigObjectJoint(body);
    GM_ConfigMotionControl(body, &work->m_ctrl, MOTION_DATA, work->m_segs1, work->m_segs2, ctrl, work->rots);
    GM_ConfigObjectLight(body, work->light);
    GM_ConfigObjectAction(body, 0, 0, 0);
    work->body.objs->objs[0].raise = 500;
    work->body.objs->objs[1].raise = 500;

    if (s11d_rope_800C879C(work) < 0) return -1;
    if (s11d_rope_800C882C(work) < 0) return -1;
    if (s11d_rope_800C8C88(work) < 0) return -1;
    if (s11d_rope_800C8FDC(work) < 0) return -1;

    s11d_rope_800C8EE4(work);
    s11d_rope_800C90BC(work);
    s11d_rope_800C9134(work);

    if (GCL_GetOption('n') != NULL)
    {
        work->field_EA0 = GCL_StrToInt(GCL_NextStr());
    }
    else
    {
        work->field_EA0 = 0;
    }

    if (GCL_GetOption('e') != 0)
    {
        work->end_proc = GCL_StrToInt(GCL_NextStr());
    }
    else
    {
        work->end_proc = -1;
    }

    GM_PlayerBody = body;

    work->action = s11d_rope_800C6544;
    work->time = 0;
    work->field_EB8 = 0;
    work->field_EB4 = 0;
    work->field_EBE = 0;
    work->field_EBC = 0;

    s11d_rope_800C8C04(work);

    work->field_F50 = DG_ZeroVector;
    work->field_808 = work->control.mov;
    work->field_F40 = 10000;
    work->field_F44 = 450;
    work->field_F4C = -1;
    work->field_F48 = 0;
    work->field_F70 = 0;
    work->field_F74 = 0;
    work->field_F78 = 0;
    work->field_F7C = 0;
    work->field_F60 = 0;
    work->field_F64 = 0;
    work->field_F68 = 0;

    indices.vx = 0;
    indices.vy = 6;
    indices.vz = 12;
    indices.pad = 15;

    work->shadow = NewHumanShadow(ctrl, body, indices);
    if (work->shadow == NULL) return -1;

    s11d_dword_800D1F84 = 0;
    GM_GameStatus |= STATE_NOSLOW;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewRope(int name, int where)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_USER, sizeof(Work));
    if (work == NULL) return NULL;

    GV_SetNamedActor(work, s11d_rope_800C8364, s11d_rope_800C868C, "rope.c");

    if (GetResources(work, name, where) < 0)
    {
        GV_DestroyActor(work);
        return NULL;
    }

    return (void *)work;
}
