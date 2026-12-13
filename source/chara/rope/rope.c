#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "chara/snake/shadow.h"   // for NewHumanShadow
#include "chara/snake/sna_init.h" // for GM_CheckShukanReverse, etc.
#include "game/vibrate.h"         // for NewPadVibration
#include "okajima/blood.h"        // for NewBlood
#include "takabe/cineutil.h"      // for OpenCinemaScreen, etc.

/*---------------------------------------------------------------------------*/

#define MOTION_DATA GV_StrCode( "sne_11d" )
#define BODY_DATA   GV_StrCode( "snake" )

#define TARGET_FLAG ( TARGET_AVAIL | TARGET_POWER | TARGET_SEEK )
#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND )

typedef struct _WIRE {
    DG_PRIM *prim1;
    SVECTOR  vertices1[64];
    DG_PRIM *prim2;
    SVECTOR  vertices2[128];
    int      field_E18[32];
    int      field_E98;
    int      field_E9C;
} WIRE;

typedef struct _AXIS {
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
} AXIS;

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
    char           pad1[4];
    MATRIX         light[2];
    DG_PRIM       *prim;
    SVECTOR        vertices[4];
    void          *shadow;
    TARGET        *target;
    SVECTOR        field_808;
    WIRE           wire;
    int            root_name;
    CONTROL       *root_ctrl;
    GV_PAD        *pad;
    ACTION         action;
    int            time;
    int            field_EB4;
    int            field_EB8;
    short          field_EBC;
    short          field_EBE;
    short          field_EC0;
    short          field_EC2;
    short          field_EC4;
    AXIS           axis[2];
    int            field_F40;
    short          field_F44;
    short          field_F46;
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
    char           pad2[4];
    SVECTOR        field_F84[3];
    int            field_F9C;
    int            field_FA0;
    int            field_FA4[16];
    SVECTOR        field_FE4[16];
    char           pad3[16];
    short          field_1074;
    short          field_1076;
    int            end_proc;
    int            proc[3];
    int            voice[4];
} Work;

extern void TortureInfoKill( void );
extern void AN_DamageSmoke1( SVECTOR *pos );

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
void s11d_rope_800C5584(Work *work, AXIS *axis, int);
void s11d_rope_800C5B10(Work *work);
void s11d_rope_800C5E74(Work *work);
void s11d_rope_800C61D8(Work *work, int unit);
void s11d_rope_800C6264(Work *work);
void s11d_rope_800C62E0(Work *work);
void s11d_rope_800C6478(Work *work);
void s11d_rope_800C650C(void);
void s11d_rope_800C6544(Work *work, int time);
void s11d_rope_800C6834(Work *work, int time);
void s11d_rope_800C697C(Work *work, int time);
void s11d_rope_800C6B18(Work *work, int time);
void s11d_rope_800C6CD4(Work *work, int time);
void s11d_rope_800C6F28(Work *work, int time);
void s11d_rope_800C7138(Work *work, int time);
void s11d_rope_800C7B2C(Work *work, int time);
void s11d_rope_800C7320(Work *work, int time);
void s11d_rope_800C7530(Work *work, int time);
void s11d_rope_800C766C(Work *work, int time);
void s11d_rope_800C7A4C(Work *work, int time);
void s11d_rope_800C7EC4(Work *work, int time);
void s11d_rope_800C7F8C(Work *work, int time);
void s11d_rope_800C8200(Work *work, int time);

static u_char s11d_dword_800C3260[] = {0x7F, 0x04, 0x00, 0x00};
static u_char s11d_dword_800C3264[] = {0xE1, 0x01, 0xFF, 0x02, 0x00, 0x00};
static u_char s11d_dword_800C326C[] = {0x7F, 0x06, 0x00, 0x00};
static u_char s11d_dword_800C3270[] = {0xE1, 0x01, 0xFF, 0x04, 0xE1, 0x02, 0x4B, 0x08, 0x00, 0x00};
static u_char s11d_dword_800C327C[] = {0x7F, 0x01, 0x00, 0x00};
static u_char s11d_dword_800C3280[] = {0xAF, 0x04, 0x28, 0x03, 0x23, 0x03, 0x1E, 0x0C, 0x00, 0x00};
static u_char s11d_dword_800C328C[] = {0x7F, 0x06, 0x00, 0x00};
static u_char s11d_dword_800C3290[] = {0xFF, 0x06, 0x00, 0x02, 0xA5, 0x06, 0x37, 0x08, 0x73, 0x02, 0x00, 0x00};
static u_char s11d_dword_800C329C[] = {0x00, 0x01, 0x7F, 0x01, 0x00, 0x00};
static u_char s11d_dword_800C32A4[] = {0x96, 0x02, 0x46, 0x04, 0x32, 0x03, 0x1E, 0x02, 0x00, 0x00};
static u_char s11d_dword_800C32B0[] = {0xAA, 0x03, 0x00, 0x00};
static u_char s11d_dword_800C32B4[] = {127, 1, 0, 0};
static u_char s11d_dword_800C32B8[] = {210, 2, 0, 0};

static SVECTOR BloodPos = {0, 0, 100};
static SVECTOR BloodRot = {-1024, 0, 0};
static SVECTOR TargetSize = {300, 900, 300};

int SECTION(".bss") s11d_dword_800D1F78;
short SECTION(".bss") s11d_dword_800D1F7C;
short SECTION(".bss") s11d_dword_800D1F7E;
short SECTION(".bss") s11d_dword_800D1F80;
short SECTION(".bss") s11d_dword_800D1F82;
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

/* FIXME: Check why this is needed */
static inline void CopyVector( SVECTOR *dst, SVECTOR *src )
{
    *dst = *src;
}

void s11d_rope_800C3E50( CONTROL *ctrl, OBJECT *body, int height )
{
    SVECTOR rot;
    HZD_HDL *hzd;
    int touch, interp, grounded, y, level, floor, ceil;

    GM_SetCurrentMap( ctrl->map->index );

    hzd = ctrl->map->hzd;
    s11d_rope_800C3DF0( ctrl, hzd );

    ctrl->mov.vx += ctrl->step.vx;
    ctrl->mov.vz += ctrl->step.vz;
    ctrl->n_touches = 0;

    if ( ctrl->r_sphere > 0 )
    {
        SVECTOR react, level, upper, lower;

        CopyVector( &level, &ctrl->mov );
        CopyVector( &lower, &level );
        CopyVector( &upper, &lower );

        s11d_dword_800D1F78 = 0;

        upper.vy += 496;
        lower.vy -= 496;

        if ( ctrl->n_touches == 0 )
        {
            touch = HZD_NearHazardCheck( hzd, &lower, 500, HZD_CHK_SEGMENT, ctrl->seg_flag );
            touch = s11d_rope_800C3D50( ctrl, touch );

            if ( touch == 0 )
            {
                touch = HZD_NearHazardCheck( hzd, &level, 500, HZD_CHK_SEGMENT, ctrl->seg_flag );
                touch = s11d_rope_800C3D50( ctrl, touch );
            }
            else
            {
                s11d_dword_800D1F78 = 1;
            }

            if ( touch == 0 )
            {
                touch = HZD_NearHazardCheck( hzd, &upper, 500, HZD_CHK_SEGMENT, ctrl->seg_flag );
                touch = s11d_rope_800C3D50( ctrl, touch );
            }

            if ( touch > 0 )
            {
                ctrl->n_touches = touch;
                HZD_HazardReaction( ctrl->vecs, touch, ctrl->r_sphere, &react );
                ctrl->mov.vx += react.vx;
                if ( react.vz > 0 )
                {
                    ctrl->mov.vz += react.vz;
                }
            }
        }

        if ( ctrl->mov.vx < s11d_dword_800D1F82 )
        {
            ctrl->mov.vx = s11d_dword_800D1F82;
        }
        else if ( ctrl->mov.vx > s11d_dword_800D1F80 )
        {
            ctrl->mov.vx = s11d_dword_800D1F80;
        }
    }

    interp = ctrl->interp;
    if ( interp == 0 )
    {
        GV_NearExp4PV( &ctrl->rot, &ctrl->turn, 3 );
    }
    else
    {
        GV_NearTimePV( &ctrl->rot, &ctrl->turn, interp, 3 );
        ctrl->interp = interp - 1;
    }

    grounded = 0;

    if ( ctrl->r_sphere >= -1 )
    {
        int levels[2];

        height = ctrl->height;
        ctrl->grounded = 0;

        y = ctrl->mov.vy + ctrl->step.vy;
        level = HZD_LevelHazardCheck( hzd, &ctrl->mov, HZD_CHK_FLOOR );
        HZD_GetLevelHeight( levels );

        if ( !(level & 0x1) )
        {
            levels[ 0 ] = s11d_dword_800D1F7E;
        }

        if ( !(level & 0x2) )
        {
            levels[ 1 ] = s11d_dword_800D1F7C;
        }

        /* FIXME: probably an inline */
        floor = (short)height;

        if ( level & 0x1 )
        {
            floor += levels[ 0 ];
        }

        if ( y < floor )
        {
            y = floor;
            ctrl->grounded |= 0x1;
            grounded = 1;
        }

        if ( level & 0x2 )
        {
            ceil = levels[ 1 ] - height * 3 / 4;
            if ( y > ceil )
            {
                y = ceil;
                ctrl->grounded |= 0x2;
                grounded |= 2;

            }
        }

        ctrl->levels[ 0 ] = levels[ 0 ];
        ctrl->levels[ 1 ] = levels[ 1 ];

        if ( y > s11d_dword_800D1F7C )
        {
            y = s11d_dword_800D1F7C;
            ctrl->grounded |= 0x2;
            grounded |= 0x2;
        }
        else if ( y < s11d_dword_800D1F7E )
        {
            y = s11d_dword_800D1F7E;
        }

        ctrl->mov.vy = y;

        if ( grounded == 3 )
        {
            ctrl->mov.vx -= ctrl->step.vx;
        }
    }
    else
    {
        ctrl->mov.vy += ctrl->step.vy;
    }

    rot = ctrl->rot;
    rot.vy = 2048;
    DG_SetPos2( &ctrl->mov, &rot );
}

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
    if (work->root_ctrl->mov.vz > work->field_F84[0].vz)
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

void s11d_rope_800C45F8( Work *work )
{
    int diff;

    diff = 3000 - work->control.mov.vy;
    if ( diff < 0 )
    {
        work->wire.prim2->prim_count = 32;
    }
    else
    {
        diff /= 500;
        work->wire.prim2->prim_count = 32 - diff;
    }
}

void s11d_rope_800C4648( Work *work )
{
    SVECTOR pos, dir;
    int next, index;

    if ( work->action == s11d_rope_800C6544 ) return;
    if ( work->field_F70 & 0x1000 ) return;

    next = -1;
    index = work->field_FA0;

    if ( index != work->field_F9C - 1 )
    {
        next = index + 1;
    }

    if ( work->field_FA4[ index ] < work->control.mov.vy )
    {
        if (index > 0) index--;
    }
    else if ( next != -1 )
    {
        next = index + 1;

        if ( work->control.mov.vy < work->field_FA4[ next ] )
        {
            index = next;
        }
    }

    work->field_FA0 = index;

    pos = GM_SnakeCamera.rotate;
    pos.vz = GM_SnakeCamera.track;
    GV_SubVec3( &work->field_FE4[ index ], &pos, &dir );

    if ( abs( dir.vz ) > 64 )
    {
        dir.vz = ( dir.vz > 0 ) ? 64 : -64;
    }

    GM_SnakeCamera.track += dir.vz;
    GM_SetCameraTrack( GM_SnakeCamera.track );

    dir.vz = 0;

    if ( abs( dir.vx ) > 8 )
    {
        dir.vx = ( dir.vx > 0 ) ? 8 : -8;
    }

    if ( abs( dir.vy ) > 8 )
    {
        dir.vy = ( dir.vy > 0 ) ? 8 : -8;
    }

    GV_AddVec3( &GM_SnakeCamera.rotate, &dir, &GM_SnakeCamera.rotate );
    GM_SetCameraRotate( &GM_SnakeCamera.rotate );
}

void s11d_rope_800C481C(Work *work)
{
    GM_SnakeCamera.rotate.vy = work->axis[ 0 ].dx / 48 + 2048;
    GM_SetCameraRotate( &GM_SnakeCamera.rotate );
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

void s11d_rope_800C48EC( Work *work )
{
    TARGET *target;
    int damaged;

    if ( work->field_F70 & 0x2100 ) return;

    target = work->target;
    damaged = target->damaged;

    if ( (work->field_F70 & 0x8000) && work->field_F7C > 0 )
    {
        if ( --work->field_F7C > 0 )
        {
            if ( !(work->field_F70 & 0x1000) )
            {
                if ( work->field_F7C & 0x3 )
                {
                    DG_VisibleObjs( work->body.objs );
                }
                else
                {
                    DG_InvisibleObjs( work->body.objs );
                }
            }
            else
            {
                GM_SnakeCamera.position.vy += GV_RandU( 16 ) * work->field_F7C;
            }

            return;
        }

        if ( !(work->field_F70 & 0x1000) )
        {
            DG_VisibleObjs( work->body.objs );
        }

        s11d_rope_800C48C0( work );
    }

    if ( !(damaged & TARGET_POWER) ) return;

    if ( target->a_mode == 2 )
    {
        AN_DamageSmoke1( &work->control.mov );
        NewPadVibration( s11d_dword_800C3260, 1 );
        NewPadVibration( s11d_dword_800C3264, 2 );
    }
    else
    {
        NewPadVibration( s11d_dword_800C326C, 1 );
        NewPadVibration( s11d_dword_800C3270, 2 );
        s11d_rope_800C61D8( work, GV_RandU( 16 ) );
    }

    work->field_F44 = 0;

    target->damage = 0;
    target->faint = 0;
    target->damaged &= ~TARGET_POWER;
    target->force = DG_ZeroVector;

    if ( target->vital <= 0 )
    {
        work->action = s11d_rope_800C7F8C;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        GM_GameStatus |= STATE_RADIO_OFF;
        return;
    }

    if ( work->field_F70 & 0x1000 )
    {
        s11d_rope_800C486C( work );
        GM_SeSet( &work->control.mov, SE_PLAYER_DAMAGE2 );
        return;
    }

    if ( work->field_F74 & 0x2000 )
    {
        work->action = s11d_rope_800C7A4C;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
    else
    {
        work->action = s11d_rope_800C7B2C;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }

    work->target->size.vy = 900;
}

void s11d_rope_800C4B78( Work *work )
{
    CONTROL *ctrl;
    AXIS *axis1, *axis2;
    int dx, dy, dz, dir;

    ctrl = &work->control;
    work->field_F74 &= ~0x107000;

    if (work->field_F60 < 0)
    {
        work->field_F60++;
    }

    if ( (ctrl->grounded & 0x1) && work->field_F60 == 0 )
    {
        work->field_F74 |= 0x2000;
    }

    if ( work->field_F64 < 0 )
    {
        work->field_F64++;
    }

    if ( (ctrl->grounded & 0x2) && work->field_F64 == 0 )
    {
        work->field_F74 |= 0x1000;
    }

    if ( work->field_F68 < 0 )
    {
        work->field_F68++;
    }

    if ( ctrl->n_touches != 0 && work->field_F68 == 0 )
    {
        work->field_F74 |= 0x4000;
        if ( ctrl->mov.vz >= ctrl->segs[ 0 ]->p1.z
             && work->field_F84[ 0 ].vz < ctrl->segs[ 0 ]->p1.z )
        {
            work->field_F74 |= 0x100000;
        }
    }

    work->field_F74 |= 0x30;

    axis1 = &work->axis[ 0 ];
    axis2 = &work->axis[ 1 ];

    dy = work->field_F84[ 2 ].vy - ctrl->mov.vy;

    dx = *axis1->pos - axis1->target;
    dir = ratan2( dx, dy );

    if ( !(work->field_F74 & 0x4000) )
    {
        work->field_F74 &= ~0x20;
    }

    axis1->angle = dir;
    axis1->dx = dx;
    axis1->dz = dy;
    *axis1->rot = -dir;

    dz = *axis2->pos - axis2->target;
    dir = ratan2( dz, dy );

    if ( !(work->field_F74 & 0x4000) )
    {
        work->field_F74 &= ~0x10;
    }

    axis2->angle = dir;
    axis2->dx = dz;
    axis2->dz = dy;
    *axis2->rot = dir;

    work->field_F40 = SquareRoot0( ( dx >> 2 ) * ( dx >> 2 )
                                   + ( dy >> 2 ) * ( dy >> 2 )
                                   + ( dz >> 2 ) * ( dz >> 2 ) ) * 4;
}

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

void s11d_rope_800C502C(Work *work)
{
    AXIS *axis1, *axis2;
    int status;

    axis1 = &work->axis[ 0 ];
    axis2 = &work->axis[ 1 ];

    if ( work->field_F74 & 0x10000 )
    {
        work->field_F74 &= ~0x800000;
        work->field_EC2 = 0;
    }

    if ( work->field_F74 & 0x800000 )
    {
        if ( work->body.action != 15 )
        {
            GM_ConfigObjectAction( &work->body, 15, 0, 0 );
        }

        if ( --work->field_EC2 == 0 )
        {
            work->field_F74 &= ~0x800000;
            work->field_F74 |= 0x100;

            if ( axis1->dir != 0 )
            {
                work->control.turn.vy = -( axis1->dir * 1536 );
            }
        }
    }

    if ( work->field_F74 & 0x810000 )
    {
        if ( work->field_F74 & 0x10000 )
        {
            work->field_F74 &= ~0xF00;
            axis1->speed = 0;
            axis1->dir = 0;
        }
        else
        {
            work->field_F74 &= ~0x500;
            axis2->speed = 0;
            axis2->dir = 0;
        }
    }
    else
    {
        if ( !(work->field_F74 & 0x100) )
        {
            s11d_rope_800C6264( work );
        }

        if ( !(work->field_F74 & 0x200) )
        {
            s11d_rope_800C62E0( work );
        }
    }

    if ( work->field_F74 & 0x300 )
    {
        if ( work->body.action != 5
             && work->body.action != 7
             && work->body.action != 9 )
        {
            if ( work->body.action != 1 )
            {
                GM_ConfigObjectAction( &work->body, 1, 0, 4 );
            }

            status = work->pad->status;
            if ( status & ( PAD_LEFT | PAD_RIGHT ) )
            {
                work->control.turn.vy = ( status & PAD_LEFT ) ? 1536 : -1536;
            }
        }
    }

    if ( work->field_F74 & 0x100 )
    {
        s11d_rope_800C5584( work, &work->axis[ 0 ], 0 );
    }

    if ( work->field_F74 & 0x200 )
    {
        s11d_rope_800C5584( work, &work->axis[ 1 ], 1 );
    }

    if ( work->field_F74 & 0x400 )
    {
        axis1->dir = 0;
        axis1->speed = 0;
        work->field_F74 &= ~0x400;
    }

    if ( work->field_F74 & 0x800 )
    {
        axis2->dir = 0;
        axis2->speed = 0;
        work->field_F74 &= ~0x800;
    }
}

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

    code = GV_StrCode("to_s11i");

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

void s11d_rope_800C5410( void )
{
    int frame, id;

    frame = GM_PlayerFrame;
    id = 0;

    switch ( GM_PlayerAction )
    {
    case 2:
    case 3:
        if ( frame == 9 ) id = 2;
        if ( frame == 17 ) id = 3;
        break;
    case 12:
        if ( frame == 8 ) id = 3;
        if ( frame == 16 ) id = 2;
        break;
    case 16:
    case 17:
        if ( frame == 14 ) id = 3;
        if ( frame == 27 ) id = 2;
        break;
    }

    if ( id != 0 )
    {
        GM_SeSetMode( &GM_PlayerPosition, id, GM_SEMODE_BOMB );
    }
}

void s11d_rope_800C54CC(Work *work)
{
    CONTROL **list;
    u_short name;
    int i;
    CONTROL *ctrl;

    if ( work->root_ctrl != NULL ) return;
    if ( work->root_name == 0 ) return;

    list = GM_WhereList;
    name = work->root_name;
    for ( i = GM_N_WhereList; i > 0; i-- )
    {
        ctrl = *list++;
        if ( ctrl->name == name )
        {
            work->root_ctrl = ctrl;
            break;
        }
    }
}

void s11d_rope_800C5538(Work *work)
{
    AXIS *axis1;
    AXIS *axis2;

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

/* FIXME: needs a lot of cleaning */
void s11d_rope_800C5584( Work *work, AXIS *axis, int index )
{
    SVECTOR probe;
    CONTROL *ctrl;
    int cosine;
    int magnitude;
    int force;
    int axis_step;
    int saved_angle;
    int angle;
    int axis_value;
    int reaction;
    int step_xz;
    int step_y;
    int speed;
    int energy_delta;
    int outside;

    ctrl = &work->control;
    angle = axis->angle;
    speed = axis->speed;
    axis_step = axis->step;
    force = work->field_F40;

    saved_angle = axis->saved_angle;
    cosine = rcos( angle );
    force *= 2;

    energy_delta = axis_step * force * ( cosine - rcos( saved_angle ) );
    magnitude = energy_delta / 4096 + speed * speed;
    if ( magnitude < 0 ) magnitude = 0;
    magnitude = SquareRoot0( magnitude );

    if ( index == 0 )
    {
        axis_value = axis->f20;
        if ( ( angle * axis_value ) <= 0 && axis_value != 0 )
        {
            axis->f2C = 8;
            speed = speed * 700 / 1000;
            axis->f24 = speed;
            axis->f28 = saved_angle * 850 / 1000;
        }

        if ( axis->f2C != 0 )
        {
            axis->speed = GV_NearTime( axis->speed, axis->f24, axis->f2C );
            axis->saved_angle = GV_NearTime( axis->saved_angle, axis->f28, axis->f2C );

            if ( axis->speed < 16 && abs( axis->saved_angle ) < 32 )
            {
                work->field_F74 |= 0x400;
                work->field_F74 &= ~0x100;
                axis->f2C = 0;
                return;
            }

            axis->f2C--;
        }
    }
    else if ( axis->dir == -1 && (work->field_F74 & 0x4000) )
    {
        work->control.turn.vy = 2048;
        GM_SeSet( &ctrl->mov, 183 );
        work->field_EC2 = 2;
        work->field_F74 |= 0x800800;
        work->field_F74 &= ~0x200;
    }

    magnitude = magnitude * axis->dir;
    step_xz = magnitude * rcos( angle ) / 4096;
    step_y = magnitude * rsin( angle ) / 4096;

    reaction = 0;
    if ( ( abs( step_xz ) + abs( step_y ) ) < 16 )
    {
        reaction = 1;
    }
    else if ( index == 0 && (work->field_F74 & 0x1000) )
    {
        if ( work->control.mov.vy != s11d_dword_800D1F7C )
        {
            GM_SeSet( &work->control.mov, 183 );
        }

        reaction = 2;
    }
    else
    {
        probe = ctrl->mov;
        probe.vx += axis->dir * 225;

        if ( index == 0 )
        {
            if ( probe.vx < work->field_F84[ 0 ].vx
                 || probe.vx > work->field_F84[ 1 ].vx )
            {
                outside = 1;
            }
            else
            {
                outside = 0;
            }

            if ( outside != 0 )
            {
                GM_SeSet( &work->control.mov, 183 );
                reaction = 2;
            }
        }
    }

    axis_value = axis->f20;

    if ( reaction != 0 )
    {
        magnitude = abs( axis->f10 );
        angle = axis_value;

        if ( reaction == 1 )
        {
            if ( index == 0 )
            {
                axis->dir = ( axis->dx > 0 ) ? -1 : 1;
            }
            else
            {
                axis->dir = -1;
            }
        }
        else if ( reaction == 2 )
        {
            if ( work->control.mov.vy != s11d_dword_800D1F7C )
            {
                GM_SeSet( &work->control.mov, 184 );
            }

            axis->f20 = angle;
            axis->dir = -axis->dir;
            axis->f10 = -magnitude;
            axis->speed = speed * 750 / 1000;
            axis->saved_angle = saved_angle * 850 / 1000;

            if ( abs( magnitude ) > 64 )
            {
                NewPadVibration( s11d_dword_800C32B0, 2 );
            }
        }

        magnitude = magnitude * axis->dir;
        step_xz = magnitude * rcos( angle ) / 4096;
        step_y = magnitude * rsin( angle ) / 4096;
    }
    else
    {
        axis->f20 = angle;
        axis->f10 = magnitude;
    }

    if ( index == 0 )
    {
        ctrl->step.vx += step_xz;
    }
    else
    {
        ctrl->step.vz += step_xz;
    }

    ctrl->step.vy += step_y;
}

/* FIXME: needs a lot of cleaning */
void s11d_rope_800C5B10( Work *work )
{
    short status, angle;
    char dy, amount;
    SVECTOR *camera_angles;
    int pressed, release;
    GV_PAD *pad;

    if ( work->field_F70 & 0x1000 )
    {
        status = work->pad->status;

        dy = work->pad->left_dy;
        camera_angles = &work->field_F50;
        GM_CheckShukanReverse( &status );
        GM_CheckShukanReverseAnalog( &dy );

        pressed = work->pad->press;
        angle = 0;

        if ( status & 0x1000 )
        {
            amount = ( work->field_F74 & 0x8000 ) ? ( 64 - dy ) : 1;
            release = ( work->field_F74 & 0x8000 ) ? 64 : 1;
            angle -= amount * 768 / release;
        }
        else if ( status & 0x4000 )
        {
            amount = ( work->field_F74 & 0x8000 ) ? ( dy + 64 ) : 1;
            release = ( work->field_F74 & 0x8000 ) ? 63 : 1;
            angle += amount * 768 / release;
        }

        GV_NearExp8V( camera_angles, &angle, 1 );

        if ( status & 0xA000 )
        {
            angle = camera_angles->vy;

            if ( status & 0x8000 )
            {
                amount = ( work->field_F74 & 0x8000 ) ? ( 64 - work->pad->left_dx ) : 1;
                release = ( work->field_F74 & 0x8000 ) ? 64 : 1;
                angle += amount * 48 / release;
            }
            else
            {
                amount = ( work->field_F74 & 0x8000 ) ? ( work->pad->left_dx + 64 ) : 1;
                release = ( work->field_F74 & 0x8000 ) ? 63 : 1;
                angle -= amount * 48 / release;
            }

            camera_angles->vy = angle & 0xFFF;
        }

        GM_SnakeCamera.subject_rotate = *camera_angles;


        pad = work->pad;

        /* FIXME */
        asm("" : "+r"(pad));

        release = work->pad->release;
        release &= 0xF1F;
        status = status & 0xF1F;
        pad->press = pressed & 0xF1F;

        pad = work->pad;
        pad->status = status;
        work->pad->release = release;
    }
}

/* FIXME: needs a lot of cleaning */
void s11d_rope_800C5E74( Work *work )
{
    VECTOR saved_pos;
    SVECTOR *verts, *pos, *last_pos;
    int *dir;
    DG_PRIM *prim;
    int step, dx, dy, scale, i, x, y;
    int right_offset;
    int offset;
    int clamped_step;

    verts = work->wire.vertices2;
    dir = work->wire.field_E18;
    prim = work->wire.prim2;
    step = work->wire.field_E9C;
    pos = &work->control.mov;

    saved_pos = *(VECTOR *)prim->world.t;
    prim->world = DG_ZeroMatrix;
    *(VECTOR *)prim->world.t = saved_pos;

    dx = work->control.mov.vx - work->field_808.vx;
    last_pos = &work->field_808;

    if (abs( dx ) <= abs( step ) )
    {
        dx = step * 80 / 100;
    }

    if ( dx == 0 )
    {
        dx = work->wire.field_E9C;
        if ( abs( dx ) > 4 )
        {
            clamped_step = ( dx > 0 ) ? 4 : -4;
        }
        else
        {
            clamped_step = dx;
        }

        work->wire.field_E9C -= clamped_step;
        dx = work->wire.field_E9C;
    }
    else
    {
        work->wire.field_E9C = dx;
    }

    *last_pos = *pos;
    *dir = -dx;

    scale = 96;
    for ( i = 31; i > 0; i-- )
    {
        if ( i < 8 ) scale = 108;
        dir[ i ] = dir[ i - 1 ] * scale / 100;
    }

    verts += 2;
    y = -500;
    x = 0;

    for ( i = 0; i < 31; i++ )
    {
        dx = rsin( *dir ) * 500 / 4096;
        dy = rcos( *dir ) * 500 / 4096;

        offset = x - 34;
        verts[ 0 ].vx = verts[ 2 ].vx = dx + offset;
        verts[ 0 ].vy = verts[ 2 ].vy = y - dy;
        verts++;

        right_offset = x + 34;
        verts[ 0 ].vx = verts[ 2 ].vx = dx + right_offset;
        verts[ 0 ].vy = verts[ 2 ].vy = y - dy;

        y -= dy;
        x += dx;
        dir++;
        verts += 3;
    }

    dx = rsin( *dir ) * 500 / 4096;
    dy = rcos( *dir ) * 500 / 4096;

    offset = x - 34;
    verts->vx = dx + offset;
    verts->vy = y - dy;
    verts++;

    offset = x + 34;
    verts->vx = dx + offset;
    verts->vy = y - dy;
}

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
    AXIS *axis = &work->axis[0];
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
    AXIS *axis;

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

void s11d_rope_800C634C( Work *work )
{
    AXIS *axis1, *axis2;
    int dir, vel, speed;

    axis1 = &work->axis[ 0 ];
    axis2 = &work->axis[ 1 ];

    dir = work->field_EB4;
    if ( dir != 0 )
    {
        if ( axis1->dir == 0 )
        {
            axis1->dir = dir;
        }

        if ( ( axis1->dir * dir ) < 0 )
        {
            vel = -128;
        }
        else
        {
            vel = 128;
        }

        speed = vel + axis1->speed;
        if ( speed < 0 )
        {
            axis1->dir = -axis1->dir;
            speed = -speed;
        }

        if ( speed < 16 ) speed = 16;
        if ( speed > 180 ) speed = 180;
        axis1->speed = speed;

        work->field_F74 |= 0x100;

        axis1->saved_angle = axis1->angle;
        work->control.turn.vy = -( dir * 1536 );
        work->field_EC0 = 0;
    }
    else if ( axis1->angle != 0 )
    {
        work->control.turn.vy = 2048;
    }

    speed = 128;

    work->field_F74 |= 0x200;
    axis2->speed = speed;
    axis2->dir = 1;
    axis2->saved_angle = axis2->angle;
    work->field_F60 = -8;

    if ( work->field_F74 & 0x4000 )
    {
        work->field_F68 = -8;
    }

    if ( work->field_F74 & 0x1000 )
    {
        work->field_F64 = -8;
    }
}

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

void s11d_rope_800C6544( Work *work, int time )
{
    SVECTOR rot;
    int z;

    if ( time == 0 )
    {
        work->field_F74 |= 0x10000;
        GM_GameStatus |= ( STATE_LIFE_OFF | STATE_PADRELEASE );
        OpenCinemaScreen( 1, 30000 );

        rot.vx = -680;
        rot.vy = 2048;
        rot.vz = 0;

        GM_SetCameraRotate( &rot );
        GM_SetCameraTrack( 2300 );

        work->field_F70 |= 2;

        if ( work->body.action != 17 )
        {
            GM_ConfigObjectAction( &work->body, 17, 0, 4 );
        }

        work->field_EBE = 2300;
        s11d_rope_800C4898( work, 0 );

        GM_VoxInit();
        GM_VoxQueueDelay( work->voice[ 1 ], 4 );

        DG_RaisePrim( work->wire.prim1, 500 );
        DG_RaisePrim( work->wire.prim2, 500 );
    }

    GM_VoxTick();

    switch ( work->field_EBC )
    {
    case 0:
        if ( work->field_EBE < 16000 )
        {
            work->field_EBE += 96;
            GM_SetCameraTrack( work->field_EBE );
        }

        if ( work->field_F74 & 0x2000 )
        {
            DG_RaisePrim( work->wire.prim1, 1500 );
            DG_RaisePrim( work->wire.prim2, 1500 );

            s11d_rope_800C650C();
            GM_SeSetMode( &work->control.mov, 178, GM_SEMODE_BOMB );

            if ( work->body.action != 11 )
            {
                GM_ConfigObjectAction( &work->body, 11, 0, 4 );
            }

            work->field_EBE = 0;
            work->field_F44 = 0;
            work->field_EBC++;
        }

        work->control.step.vy -= 12;
        break;
    case 1:
        z = work->field_F84[ 2 ].vz;
        GV_NearExp4V( &work->control.mov.vz, &z, 1 );

        if ( ++work->field_EBE == 60 )
        {
            GCL_ExecProc( work->proc[ 0 ], NULL );
            work->field_EBC++;
        }
        break;
    case 2:
        if ( ++work->field_EBE == 190 )
        {
            GCL_ExecProc( work->proc[ 1 ], NULL );
        }

        if ( work->field_EBE == 196 )
        {
            GM_SeSetMode( &work->root_ctrl->mov, 188, GM_SEMODE_BOMB );
        }

        if ( work->field_EBE == 100 )
        {
            GM_VoxQueue( work->voice[ 3 ] );
        }

        if ( work->field_EBE == 280 )
        {
            GCL_ExecProc( work->proc[ 2 ], NULL );
            GM_GameStatus &= ~( STATE_LIFE_OFF | STATE_PADRELEASE );
            GM_GameStatus |= STATE_SHOW_LIFEBAR;

            work->action = s11d_rope_800C6834;
            work->time = 0;
            work->field_EBE = 0;
            work->field_EBC = 0;

            CloseCinemaScreen();
            s11d_rope_800C48C0( work );
        }
        break;
    }
}

void s11d_rope_800C6834( Work *work, int time )
{
    short z;

    if ( time == 0 )
    {
        work->field_F74 |= 0x10000;

        work->field_F58 = work->control.rot;

        work->field_F70 &= ~0xFF;
        work->field_F70 |= 0x80;
        work->field_F74 &= ~0xF00;

        s11d_rope_800C5538( work );

        if ( work->body.action != 11 )
        {
            GM_ConfigObjectAction( &work->body, 11, 0, 4 );
        }

        work->field_F44 = 0;
    }

    z = work->field_F84[ 2 ].vz;
    GV_NearExp4V( &work->control.mov.vz, &z, 1 );

    if ( s11d_rope_800C5298( work ) )
    {
        s11d_rope_800C6240( work );
        GM_SeSetMode( &work->control.mov, 183, GM_SEMODE_BOMB );
        work->action = s11d_rope_800C6B18;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if ( s11d_rope_800C4DE0( work ) )
    {
        s11d_rope_800C6240( work );
        work->action = s11d_rope_800C766C;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if ( s11d_rope_800C4F84( work ) )
    {
        work->action = s11d_rope_800C697C;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    work->control.step.vy -= 128;
}

void s11d_rope_800C697C( Work *work, int time )
{
    SVECTOR pos;
    short z;
    int out;

    if ( time == 0 )
    {
        work->field_F74 |= 0x10000;

        work->field_F70 &= ~0xFF;
        work->field_F70 |= 0x80;

        if ( work->body.action != 12 )
        {
            GM_ConfigObjectAction( &work->body, 12, 0, 4 );
        }

        if ( work->field_EB4 == 1 )
        {
            work->control.turn.vy = 1024;
        }
        else
        {
            work->control.turn.vy = -1024;
        }

        work->field_F44 = 0;
    }

    z = work->field_F84[ 2 ].vz;
    GV_NearExp4V( &work->control.mov.vz, &z, 1 );

    if ( s11d_rope_800C4DE0( work ) )
    {
        s11d_rope_800C6240( work );
        work->action = s11d_rope_800C766C;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if ( s11d_rope_800C4FC8( work ) )
    {
        work->action = s11d_rope_800C6834;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if ( s11d_rope_800C5298( work ) )
    {
        s11d_rope_800C6240( work );
        GM_SeSetMode( &work->control.mov, 183, 1 );
        work->action = s11d_rope_800C6B18;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    work->control.step.vy -= 128;
    pos.vx = work->control.mov.vx + work->field_EB4 * 80;

    if ( pos.vx < work->field_F84[ 0 ].vx
         || pos.vx > work->field_F84[ 1 ].vx )
    {
        out = 1;
    }
    else
    {
        out = 0;
    }

    if ( out == 0 )
    {
        work->control.step.vx += work->field_EB4 * 80;
    }
}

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

void s11d_rope_800C766C( Work *work, int time )
{
    int move_time, move_dir;
    int dir, ang, num;

    if ( time == 0 )
    {
        work->field_F74 &= ~0x10000;
        work->field_F70 &= ~0xFF;

        if ( work->body.action != 5 )
        {
            GM_ConfigObjectAction( &work->body, 5, 0, 4 );
        }

        work->field_F60 = -8;
        work->field_F68 = -8;
        work->field_F64 = -8;
        work->field_EC4 = 0;
        work->field_F44 = 450;
        work->field_1076 = 0;
        work->field_1074 = 0;
        NewPadVibration( s11d_dword_800C329C, 1 );
        NewPadVibration( s11d_dword_800C32A4, 2 );
    }

    if ( time == 1 )
    {
        s11d_rope_800C634C( work );
        GM_SeSetMode( &work->control.mov, 128, GM_SEMODE_BOMB );
        GM_SeSetMode( &work->control.mov, 178, GM_SEMODE_BOMB );
    }

    if ( time == 16 && work->field_F7C == 0 )
    {
        s11d_rope_800C48C0( work );
    }

    if ( work->body.is_end && work->body.action == 5 )
    {
        GM_ConfigObjectAction( &work->body, 1, 0, 4 );
    }

    if ( time != 0 && (work->field_F74 & 0x2000) )
    {
        GM_SeSetMode( &work->control.mov, 178, GM_SEMODE_BOMB );
        GM_SeSet2( 0, 63, 128 );

        s11d_rope_800C650C();
        work->action = s11d_rope_800C6834;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if ( s11d_rope_800C5298( work ) )
    {
        work->action = s11d_rope_800C6B18;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if ( time >= 4 )
    {
        move_time = work->field_1076;
        move_dir = work->field_1074;

        if ( work->field_1076 > 0 )
        {
            work->field_1076++;
        }

        if ( move_time < 32 )
        {
            if ( (work->pad->status & PAD_D) && move_dir >= 0 )
            {
                if ( move_time == 0 )
                {
                    GM_SeSetMode( &work->control.mov, 185, GM_SEMODE_BOMB );
                    work->field_1076 = 1;
                    work->field_1074 = 1;
                }

                work->field_EBC += 4;
                if ( work->field_EBC > 42 ) work->field_EBC = 42;
            }
            else
            {
                work->field_EBC -= 4;
                if ( work->field_EBC < 0 ) work->field_EBC = 0;
            }

            if ( (work->pad->status & PAD_U) && move_dir <= 0 )
            {
                if ( move_time == 0 )
                {
                    GM_SeSetMode( &work->control.mov, 185, GM_SEMODE_BOMB );
                    work->field_1076 = 1;
                    work->field_1074 = -1;
                }

                work->field_EBE += 4;
                if ( work->field_EBE > 24 ) work->field_EBE = 24;
            }
            else
            {
                work->field_EBE -= 4;
                if ( work->field_EBE < 0 ) work->field_EBE = 0;
            }
        }
        else
        {
            work->field_EBC -= 4;
            if ( work->field_EBC < 0 ) work->field_EBC = 0;

            work->field_EBE -= 4;
            if ( work->field_EBE < 0 ) work->field_EBE = 0;
        }

        dir = work->axis[ 0 ].dir;
        ang = work->axis[ 0 ].angle / 2;
        num = work->field_EBC - work->field_EBE;

        work->control.step.vx += dir * num * rsin( ang ) / 4096;
        work->control.step.vy -= num * rcos( ang ) / 4096;

        if ( time == 56 )
        {
            work->field_1076 = 0;
            work->field_1074 = 0;
            work->action = s11d_rope_800C7530;
            work->time = 0;
            work->field_EBE = 0;
            work->field_EBC = 0;
        }
    }
}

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


void s11d_rope_800C7F8C( Work *work, int time )
{
    GV_MSG msg;
    int out;

    if ( time == 0 )
    {
        s11d_dword_800D1F7E = -30000;

        work->field_F74 |= 0x10000;

        work->control.r_sphere = -1;
        work->control.skip_flag |= CTRL_SKIP_TRAP;

        work->field_F70 &= ~0xFF;

        if ( !(work->field_F70 & 0x2000) )
        {
            NewPadVibration( s11d_dword_800C327C, 1 );
            NewPadVibration( s11d_dword_800C3280, 2 );
            GM_SeSet2( 0, 63, SE_PLAYEROUT );
        }

        work->field_F70 |= 0x2000;
        work->target->class = 0;

        if ( work->body.action != 10 )
        {
            GM_ConfigObjectAction( &work->body, 10, 0, 4 );
        }

        if ( GM_Camera.first_person )
        {
            work->field_F78 = 4;
            work->field_F70 &= ~0x1000;
            GM_Camera.first_person = 0;
        }

        DG_InvisiblePrim( work->prim );

        if ( work->root_name != 0 )
        {
            msg.address = work->root_name;
            msg.message[ 0 ] = 0x983F; /* trace */
            msg.message[ 1 ] = 0;
            msg.message_len = 2;
            GV_SendMessage( &msg );
        }
    }

    if ( work->control.mov.vx < work->field_F84[ 0 ].vx
         || work->control.mov.vx > work->field_F84[ 1 ].vx )
    {
        out = 1;
    }
    else
    {
        out = 0;
    }

    if ( out == 0 )
    {
        work->field_EB4 = GV_NearExp8( work->field_EB4, 0 );
        work->control.step.vx = work->field_EB4;
    }

    if ( work->control.grounded & 0x1 )
    {
        work->control.step.vy = 0;
        work->action = s11d_rope_800C7D20;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if ( work->control.mov.vy <= s11d_dword_800D1F7E )
    {
        work->action = s11d_rope_800C8200;
        work->time = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    work->control.turn.vx += 64;
    work->control.turn.vy += 64;
    work->control.turn.vz += 64;

    work->control.step.vy -= 128;
    work->control.step.vy -= time * 6;
    if ( work->control.step.vy < -1078 ) work->control.step.vy = -1078;

    work->control.step.vy /= 2;
}

void s11d_rope_800C8200( Work *work, int time )
{
    if ( time == 0 )
    {
        DG_InvisibleObjs( work->body.objs );
        DG_InvisiblePrim( work->prim );
        GM_GameOver();
    }
}

static void s11d_rope_800C8250(Work *work)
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

static void Act( Work *work )
{
    VECTOR pos;
    MATRIX world;
    u_short height;
    long *head;

    GM_PlayerPosition = work->control.mov;
    GM_GameStatus |= STATE_MENU_DISABLE;

    GM_ActMotion( &work->body );

    if ( work->target->vital <= 0 )
    {
        work->control.skip_flag |= CTRL_SKIP_TRAP;
    }

    if ( work->field_F74 & 0x2000000 )
    {
        height = work->body.height;
    }
    else
    {
        height = 1086;
    }

    work->control.height = height;
    s11d_rope_800C3E50( &work->control, &work->body, height );

    if ( !(work->field_F70 & 0x2000) )
    {
        DG_PutPrim( work->wire.prim1 );
        DG_PutPrim( work->wire.prim2 );
    }
    else
    {
        DG_InvisiblePrim( work->wire.prim1 );
    }

    s11d_rope_800C4274(work);

    if ( work->field_F44 > 0 || work->field_F46 > 0 )
    {
        ReadRotMatrix( &world );
        work->field_F46 = GV_NearExp4( work->field_F46, work->field_F44 );
        world.t[ 2 ] += work->field_F46;
        DG_SetPos( &world );
    }

    GM_ActObject( &work->body );
    DG_GetLightMatrix( &work->control.mov, work->light );
    GM_MoveTarget( work->target, &work->control.mov );

    s11d_rope_800C4404( work );

    DG_COPY_VEC( (VECTOR *)work->prim->world.t, &work->control.mov );
    work->prim->world.t[ 2 ] = work->field_F84[ 0 ].vz;

    if ( ( work->field_F84[ 0 ].vz + 1250 ) < work->control.mov.vz )
    {
        DG_RaisePrim( work->prim, 1000 );
    }
    else
    {
        DG_RaisePrim( work->prim, 250 );
    }

    if ( !(work->field_F70 & 0x2000) )
    {
        s11d_rope_800C42F4( work->body.objs, &pos );
        DG_COPY_VEC( (VECTOR *)work->wire.prim1->world.t, &pos );
        DG_COPY_VEC( (VECTOR *)work->wire.prim2->world.t, &pos );
    }

    head = work->body.objs->objs[ 6 ].world.t;
    DG_COPY_VEC( &GM_SnakeCamera.position, (VECTOR *)head );
    GM_SnakeCamera.position.vy -= work->target->size.vy;
    GM_SnakeCamera.position.vz += 500;

    GM_SnakeCamera.subject_rotate = work->control.rot;

    GM_Vitality = work->target->vital;
    if ( GM_Vitality < 0 ) GM_Vitality = 0;

    s11d_rope_800C8250( work );
}

static void Die( Work *work )
{
    TortureInfoKill();

    GV_DestroyActor( work->shadow );
    GM_FreeControl( &work->control );
    GM_FreeObject( &work->body );
    GM_FreeTarget( work->target );
    GM_FreePrim( work->wire.prim1 );
    GM_FreePrim( work->wire.prim2 );
    GM_FreePrim( work->prim );

    GM_GameStatus &= ~STATE_MENU_DISABLE;

    if ( GM_PlayerControl == &work->control )
    {
        GM_PlayerControl = NULL;
    }

    if ( GM_PlayerBody == &work->body )
    {
        GM_PlayerBody = NULL;
    }

    GM_VoxInit();
}

static int s11d_rope_800C879C(Work *work)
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

static int s11d_rope_800C882C( Work *work )
{
    WIRE *wire;
    DG_PRIM *prim;
    DG_TEX *tex1, *tex2;
    SVECTOR *verts;
    POLY_FT4 *packs;
    int i, j, k, height;

    wire = &work->wire;

    prim = GM_MakePrim( DG_PRIM_POLY_FT4, 16, wire->vertices1, NULL );
    DG_RaisePrim( prim, 1500 );
    if ( prim == NULL ) return -1;

    tex1 = DG_GetTexture( GV_StrCode( "wire" ) );
    if ( tex1 == NULL ) return -1;

    verts = wire->vertices1;
    for ( i = 0; i < 2; i++ )
    {
        height = 500;
        packs = prim->packs[ i ];
        for ( j = 0; j < 16; j++ )
        {
            setPolyFT4( packs );
            setRGB0( packs, 48, 48, 48 );
            SetSemiTrans( packs, 1 );
            DG_SetPacketTexture4( packs, tex1 );
            if ( i == 0 )
            {
                for ( k = 0; k < 4; k++ )
                {
                    verts->vz = 0;
                    verts->vy = ( k & 2 ) ? height : height - 500;
                    verts->vx = ( k & 1 ) ? 34 : -34;
                    verts++;
                }

                height += 500;
            }

            packs++;
        }
    }

    wire->prim1 = prim;

    verts = wire->vertices2;
    prim = GM_MakePrim( DG_PRIM_POLY_FT4, 32, verts, NULL );
    if ( prim == NULL ) return -1;
    DG_RaisePrim( prim, 1500 );

    tex2 = DG_GetTexture( GV_StrCode( "wire" ) );
    if ( tex2 == NULL ) return -1;

    for ( i = 0; i < 2; i++ )
    {
        height = 0;
        packs = prim->packs[ i ];

        for ( j = 0; j < 32; j++ )
        {
            setPolyFT4( packs );
            setRGB0( packs, 48, 48, 48 );
            SetSemiTrans( packs, 1 );
            DG_SetPacketTexture4( packs, tex2 );

            if ( i == 0 )
            {
                for ( k = 0; k < 4; k++ )
                {
                    verts->vz = 0;
                    verts->vy = ( k & 2 ) ? height - 500 : height;
                    verts->vx = ( k & 1 ) ? 34 : -34;
                    verts++;
                }

                height -= 500;
            }

            packs++;
        }
    }

    for ( i = 0; i < 32; i++ )
    {
        wire->field_E18[ i ] = 0;
    }

    wire->prim2 = prim;
    wire->field_E9C = 0;
    wire->field_E98 = 0;
    return 0;
}

static void s11d_rope_800C8C04(Work *work)
{
    AXIS *axis1;
    AXIS *axis2;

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

static int s11d_rope_800C8C88( Work *work )
{
    DG_PRIM *prim;
    DG_TEX *tex;
    int i, j, x, y, w, h, height;
    POLY_FT4 *packs;
    SVECTOR *verts;

    prim = GM_MakePrim( DG_PRIM_POLY_FT4, 1, work->vertices, NULL );
    if ( prim == NULL ) return -1;

    DG_RaisePrim( prim, 250 );

    tex = DG_GetTexture( GV_StrCode( "shadow" ) );
    if ( tex == NULL ) return -1;

    for ( i = 0; i < 2; i++ )
    {
        packs = prim->packs[ i ];
        for ( j = 0; j < 1; j++, packs++ )
        {
            setPolyFT4( packs );
            SetSemiTrans( packs, 1 );
            setRGB0( packs, 72, 72, 72 );

            x = tex->off_x;
            w = tex->w;
            packs->u0 = packs->u2 = x;
            packs->u1 = packs->u3 = w + x;

            y = tex->off_y;
            h = tex->h + 1;
            packs->v0 = packs->v1 = y + h * j;
            packs->v2 = packs->v3 = y + h * ( j + 1 ) - 1;

            packs->tpage = tex->tpage;
            packs->clut = tex->clut;
        }
    }

    verts = work->vertices;
    height = -700;
    for ( i = 0; i < 1; i++ )
    {
        verts[ 0 ].vx = -400;
        verts[ 0 ].vy = height;
        verts[ 0 ].vz = 0;
        verts[ 1 ].vx = 400;
        verts[ 1 ].vy = height;
        verts[ 1 ].vz = 0;
        verts[ 2 ].vx = -400;
        verts[ 2 ].vy = height + 1500;
        verts[ 2 ].vz = 0;
        verts[ 3 ].vx = 400;
        verts[ 3 ].vy = height + 1500;
        verts[ 3 ].vz = 0;
        verts += 4;
        height += 500;
    }

    for ( i = 0; i < 3; i++ )
    {
        for ( j = 0; j < 3; j++ )
        {
            prim->world.m[ i ][ j ] = ( i == j ) ? 4096 : 0;
        }
    }

    work->prim = prim;
    return 0;
}

static void s11d_rope_800C8EE4(Work *work)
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

    s11d_dword_800D1F7C = vec[1].vy;
    s11d_dword_800D1F80 = vec[1].vx;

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

    s11d_dword_800D1F7E = vec[0].vy;
    s11d_dword_800D1F82 = vec[0].vx;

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
    p = work->proc;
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
    p = work->voice;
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
        work->root_name = GCL_StrToInt(GCL_NextStr());
    }
    else
    {
        work->root_name = 0;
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

void *NewRope( int name, int where )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof(Work) );
    if ( work == NULL ) return NULL;

    GV_SetNamedActor( work, Act, Die, "rope.c" );

    if ( GetResources( work, name, where ) < 0 )
    {
        GV_DestroyActor( work );
        return NULL;
    }

    return (void *)work;
}
