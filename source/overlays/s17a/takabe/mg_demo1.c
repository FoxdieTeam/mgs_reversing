#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libgcl/libgcl.h"
#include "game/game.h"
#include "takabe/thing.h"

extern void GM_CheckShukanReverse(unsigned short *pInput);
extern void GM_CheckShukanReverseAnalog(unsigned char *pInput);

extern CONTROL       *GM_PlayerControl;
extern OBJECT        *GM_PlayerBody;
extern int            GM_NoisePower;
extern int            GM_NoiseLength;
extern int            GM_GameStatus;
extern int            GV_PadMask;
extern int            DG_UnDrawFrameCount;
extern GM_CameraSystemWork GM_Camera;
extern short          linkvarbuf[];
extern int            tenage_ctrls_count_800BDD70;
extern CONTROL       *tenage_ctrls_800BDD30[16];

extern void           Voicesys_800CE2D0(void);
extern void           Voicesys_800CE310(void);
unsigned char  s17a_800C3598[4] = { 0x88, 0x89, 0x8A, 0x00 };
unsigned char  s17a_800C359C[4] = { 0x84, 0x85, 0x87, 0x00 };

static SVECTOR s17a_800C35A0 = { 500, 500, 500, 0 };

typedef struct _MgDemo1Work
{
    GV_ACT         actor;
    int            map;
    int            name;
    int            field_28;
    int            field_2C;
    int            field_30;
    int            field_34;
    int            se_timer;
    int            stream_flag;
    int            buttons;
    int            dx;
    int            dy;
    int            base_rot_y;
    int            rot_y_off;
    int            saved_weapon;
    int            saved_item;
    CONTROL        control;
    OBJECT         body;
    MOTION_CONTROL m_ctrl;
    MOTION_SEGMENT m_segs1[17];
    SVECTOR        rots[17];
    MATRIX         light[2];
    TARGET        *target;
    int            proc;
} MgDemo1Work;

static void ReadPad(MgDemo1Work *work)
{
    GV_PAD *pad;
    int     buttons;
    int     dx;
    int     dy;

    pad = GV_PadData;
    buttons = pad->status;
    dx = 0;
    dy = 0;

    if (pad->analog == GV_PAD_ANALOG)
    {
        dx = pad->left_dx;
        dy = pad->left_dy;
        if (dx >= 0x80)
        {
            dx -= 0xC0;
            if (dx < 0)
            {
                dx = 0;
            }
        }
        else
        {
            dx -= 0x40;
            if (dx > 0)
            {
                dx = 0;
            }
        }
        if (dy >= 0x80)
        {
            dy -= 0xC0;
            if (dy < 0)
            {
                dy = 0;
            }
        }
        else
        {
            dy -= 0x40;
            if (dy > 0)
            {
                dy = 0;
            }
        }
        dx *= 2;
        dy *= 2;
    }

    if (dx == 0 && dy == 0)
    {
        if (buttons & PAD_LEFT)
        {
            dx = -0x80;
        }
        if (buttons & PAD_RIGHT)
        {
            dx = 0x7F;
        }
        if (buttons & PAD_UP)
        {
            dy = -0x80;
        }
        if (buttons & PAD_DOWN)
        {
            dy = 0x7F;
        }
    }

    if (GM_PlayerStatus & PLAYER_WATCH)
    {
        GM_CheckShukanReverse((unsigned short *)&buttons);
        dy += 0x80;
        GM_CheckShukanReverseAnalog((unsigned char *)&dy);
        dy -= 0x80;
    }

    work->buttons = buttons;
    work->dx = dx;
    work->dy = dy;
}

static void Act(MgDemo1Work *work)
{
    int se;
    int val;
    int status;

    se = 0;
    ReadPad(work);

    work->field_28++;
    work->field_2C++;

    val = GM_PlayerControl->turn.vx;
    val += work->dy / 4;
    if (val > -100)
    {
        val = -100;
    }
    if (val < -400)
    {
        val = -400;
    }
    GM_PlayerControl->turn.vx = val;

    val = work->rot_y_off;
    val -= work->dx / 4;
    if (val > 150)
    {
        val = 150;
    }
    if (val < -150)
    {
        val = -150;
    }
    work->rot_y_off = val;

    GM_PlayerControl->turn.vy = work->base_rot_y + work->rot_y_off;

    status = GM_StreamStatus();
    if (status == 2)
    {
        if (GV_PadData[0].release & PAD_SQUARE)
        {
            if (work->se_timer == 0)
            {
                if (linkvarbuf[21] <= 0)
                {
                    switch (GV_RandU(2))
                    {
                    case 0:
                        se = s17a_800C3598[0];
                        s17a_800C3598[0] = s17a_800C3598[3];
                        s17a_800C3598[3] = se;
                        break;
                    case 1:
                        se = s17a_800C3598[1];
                        s17a_800C3598[1] = s17a_800C3598[3];
                        s17a_800C3598[3] = se;
                        break;
                    }
                }
                else
                {
                    switch (GV_RandU(2))
                    {
                    case 0:
                        se = s17a_800C359C[0];
                        s17a_800C359C[0] = s17a_800C359C[3];
                        s17a_800C359C[3] = se;
                        break;
                    case 1:
                        se = s17a_800C359C[1];
                        s17a_800C359C[1] = s17a_800C359C[3];
                        s17a_800C359C[3] = se;
                        break;
                    }
                }
                GM_SeSet(NULL, se);
                work->se_timer = 60;
            }
        }
    }
    else if (work->field_28 < 30)
    {
        if (work->field_28 == 20)
        {
            GV_PadMask = 0xF080;
            GM_PlayerStatus |= 0x20000000;
        }
        if (work->field_28 < 5)
        {
            GM_PlayerControl->rot.vy = work->base_rot_y;
            GM_PlayerControl->turn.vy = work->base_rot_y;
            GM_PlayerBody->objs->flag |= DG_FLAG_INVISIBLE;
            GM_NoisePower = 0;
            GM_NoiseLength = 0;
        }
        if (work->field_28 == 3)
        {
            GV_PadMask = 0;
            GM_GameStatus = (GM_GameStatus & ~0x104A2000) | 0x08001000;
            work->saved_item = linkvarbuf[14];
            linkvarbuf[14] = 4;
            work->saved_weapon = linkvarbuf[15];
            linkvarbuf[15] = -1;
        }
    }
    else if (work->stream_flag == 0 && status == 1)
    {
        Voicesys_800CE2D0();
        work->stream_flag = status;
        GM_GameStatus &= ~0x80000000;
    }
    else if (work->stream_flag == 1 && status == -1)
    {
        if (work->proc != 0)
        {
            GV_PadMask = 0;
            DG_UnDrawFrameCount = 8;
            linkvarbuf[15] = work->saved_weapon;
            linkvarbuf[14] = work->saved_item;
            GM_PlayerStatus &= ~0x20000000;
            GM_GameStatus &= ~0x1000;
            GCL_ExecProc(work->proc, NULL);
            GV_PadData[0].status = 0;
            GV_PadData[0].press = 0;
            GV_PadData[0].release = 0;
            Voicesys_800CE310();
            GV_DestroyActor(&work->actor);
            return;
        }
    }

    if (work->se_timer != 0)
    {
        work->se_timer--;
    }
    DG_GetLightMatrix2(&work->control.mov, work->light);
    GM_ActMotion(&work->body);
}

static void Die(MgDemo1Work *work)
{
    GM_FreeTarget(work->target);
    GM_FreeObject(&work->body);
    GM_FreeControl(&work->control);
}

static int GetResources(MgDemo1Work *work, int name, int where)
{
    CONTROL *control;
    OBJECT  *body;
    TARGET  *target;

    if (GCL_GetOption('e'))
    {
        work->proc = GCL_StrToInt(GCL_NextStr());
    }

    GM_PlayerStatus = 0;
    GV_PadMask = 0;
    GV_PadData[0].status = GV_PadData[0].press = GV_PadData[0].release = 0;
    linkvarbuf[16] = 0;
    GM_GameStatus |= 0x184A2000;
    GM_Camera.first_person = 2;

    work->base_rot_y = THING_Gcl_GetInt('r');

    control = &work->control;
    GM_InitControl(control, 1, where);
    GM_ConfigControlHazard(control, 0, -2, 0);

    if (GCL_GetOption('n'))
    {
        GCL_StrToSV(GCL_NextStr(), (short *)&control->mov);
        GCL_StrToSV(GCL_NextStr(), (short *)&control->turn);
        control->rot = control->turn;
    }

    body = &work->body;
    GM_InitObject(body, 0x7571, 0x32D, 0);
    GM_ConfigMotionControl(body, &work->m_ctrl, 0xC2C9, work->m_segs1, work->m_segs1, control, work->rots);
    GM_ConfigObjectLight(body, work->light);
    GM_ConfigObjectAction(body, 0, 0, 0);
    GM_ActMotion(body);

    control->mov.vy += body->height;
    GM_ActControl(control);
    GM_ActObject(body);

    target = GM_AllocTarget();
    work->target = target;
    GM_SetTarget(target, 4, 2, (SVECTOR *)&s17a_800C35A0);
    GM_MoveTarget(target, &control->mov);

    if (tenage_ctrls_count_800BDD70 != 0)
    {
        CONTROL **ctrl = tenage_ctrls_800BDD30;
        int       i;

        for (i = 16; i > 0; i--, ctrl++)
        {
            if (*ctrl != NULL)
            {
                (*ctrl)->mov.pad = 1;
            }
        }
    }

    GM_NoisePower = 0;
    GM_NoiseLength = 0;
    return 0;
}

void *s17a_800D1EC4(int name, int where, int argc, char **argv)
{
    MgDemo1Work *work;

    work = (MgDemo1Work *)GV_NewActor(4, sizeof(MgDemo1Work));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, (GV_ACTFUNC)Act, (GV_ACTFUNC)Die, "mg_demo1.c");
        if (GetResources(work, name, where) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
        work->map = where;
        work->name = name;
    }
    return (void *)work;
}
