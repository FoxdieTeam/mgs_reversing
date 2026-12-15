#include <stdio.h>
#include <string.h>
#include "mgrex.h"
#include "libgcl/libgcl.h"
#include "takabe/thing.h"
#include "takabe/fadeio.h"

#define EXEC_LEVEL 5

#define CLAMP_RGB(v) (((v) > 0 && (v) >= 255) ? 255 : ((v) > 0 ? (v) : 0))

/* saved REX state, restored by s17a_800DA894 / s17a_800DB210 / s17a_800DB478 */
MGRexWork s17a_800C36D4 = { { 0 } };
char      s17a_800C51CC[] = "MG-REX";

int SECTION(".bss") s17a_800E5E30;
int SECTION(".bss") s17a_800E5E34;
int SECTION(".bss") s17a_800E5E38[ 8 ];     /* unreferenced */

extern void s17a_800DA29C(MGRexWork *work);
extern void s17a_800DA894(MGRexWork *work);
extern int  s17a_800DEBB4(MGRexWork *work, int action, int arg);
extern void s17a_800E37D4(MGRexWork *work, HZD_SEG *segs);
extern void s17a_800E3B00(MGRexWork *work, HZD_SEG *segs);

void *s17a_800D7B38(int name, int where, int argc, char **argv)
{
    MGRexWork     *work;
    char          *str;
    int            i;
    int            val;
    SVECTOR        size;
    MENU_BAR_CONF *bar;

    if (name != 0x4754)
    {
        GV_ZeroMemory(&s17a_800C36D4, sizeof(MGRexWork));
        printf("mem clear ok!\n");
        return (void *)-1;
    }

    work = (MGRexWork *)GV_NewActor(EXEC_LEVEL, sizeof(MGRexWork));
    if (work == NULL)
    {
        return NULL;
    }

    GV_SetNamedActor(&work->actor, (GV_ACTFUNC)s17a_800DA29C, (GV_ACTFUNC)s17a_800DA894, "mgrex.c");

    work->field_0388 = name;
    work->field_038C = where;

    if (GM_InitControl(&work->control, 0, where) < 0)
    {
        GV_DestroyActor(&work->actor);
        return NULL;
    }

    work->light.t[0] = s17a_800C36D4.light.t[0];
    work->light.t[1] = s17a_800C36D4.light.t[1];
    work->light.t[2] = s17a_800C36D4.light.t[2];
    if (GCL_GetOption('a'))
    {
        work->light.t[0] = 16;
        work->light.t[1] = 16;
        work->light.t[2] = 16;
        if ((str = GCL_NextStr())) work->light.t[0] = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->light.t[1] = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->light.t[2] = GCL_StrToInt(str);
    }

    work->field_05AC = s17a_800C36D4.field_05AC;
    work->field_05B0 = s17a_800C36D4.field_05B0;
    work->field_05B4 = s17a_800C36D4.field_05B4;
    work->field_05B8 = s17a_800C36D4.field_05B8;
    if (GCL_GetOption('e'))
    {
        if ((str = GCL_NextStr())) work->field_05AC = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_05B0 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_05B4 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_05B8 = GCL_StrToInt(str);
    }

    work->field_05D4 = s17a_800C36D4.field_05D4;
    work->field_05D8 = s17a_800C36D4.field_05D8;
    work->field_05DC = s17a_800C36D4.field_05DC;
    work->field_05E0 = s17a_800C36D4.field_05E0;
    if (GCL_GetOption('c'))
    {
        if ((str = GCL_NextStr())) work->field_05D4 = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_05D8 = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_05DC = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_05E0 = GCL_StrToInt(str) * 1000;
    }

    work->field_05BC = s17a_800C36D4.field_05BC;
    work->field_05C0 = s17a_800C36D4.field_05C0;
    work->field_05C4 = s17a_800C36D4.field_05C4;
    work->field_05C8 = s17a_800C36D4.field_05C8;
    work->field_05CC = s17a_800C36D4.field_05CC;
    work->field_05D0 = s17a_800C36D4.field_05D0;
    if (GCL_GetOption('d'))
    {
        if ((str = GCL_NextStr())) work->field_05BC = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_05C0 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_05C4 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_05C8 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_05CC = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_05D0 = GCL_StrToInt(str);
    }

    work->field_05E4 = s17a_800C36D4.field_05E4;
    work->field_05E8 = s17a_800C36D4.field_05E8;
    work->field_05EC = s17a_800C36D4.field_05EC;
    if (GCL_GetOption('s'))
    {
        if ((str = GCL_NextStr())) work->field_05E4 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_05E8 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_05EC = GCL_StrToInt(str) * 4096 / 360;
    }

    work->field_05F0 = s17a_800C36D4.field_05F0;
    work->field_05F4 = s17a_800C36D4.field_05F4;
    work->field_05F8 = s17a_800C36D4.field_05F8;
    work->field_05FC = s17a_800C36D4.field_05FC;
    work->field_0600 = s17a_800C36D4.field_0600;
    work->field_0604 = s17a_800C36D4.field_0604;
    work->field_0608 = s17a_800C36D4.field_0608;
    work->field_060C = s17a_800C36D4.field_060C;
    work->field_0610 = s17a_800C36D4.field_0610;
    work->field_0614 = s17a_800C36D4.field_0614;
    work->field_0618 = s17a_800C36D4.field_0618;
    work->field_061C = s17a_800C36D4.field_061C;
    work->field_0620 = s17a_800C36D4.field_0620;
    if (GCL_GetOption('g'))
    {
        if ((str = GCL_NextStr())) work->field_05F0 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_05F4 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_05F8 = GCL_StrToInt(str) + 1;
        if ((str = GCL_NextStr())) work->field_05FC = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0600 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0604 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0608 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_060C = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0610 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0614 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0618 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_061C = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_0620 = GCL_StrToInt(str) * 1000000 / 108000;
    }

    work->field_0624 = s17a_800C36D4.field_0624;
    work->field_0628 = s17a_800C36D4.field_0628;
    work->field_062C = s17a_800C36D4.field_062C;
    work->field_0630 = s17a_800C36D4.field_0630;
    work->field_0634 = s17a_800C36D4.field_0634;
    work->field_0638 = s17a_800C36D4.field_0638;
    work->field_063C = s17a_800C36D4.field_063C;
    work->field_0640 = s17a_800C36D4.field_0640;
    work->field_0644 = s17a_800C36D4.field_0644;
    work->field_0648 = s17a_800C36D4.field_0648;
    work->field_064C = s17a_800C36D4.field_064C;
    work->field_0650 = s17a_800C36D4.field_0650;
    work->field_0654 = s17a_800C36D4.field_0654;
    work->field_0658 = s17a_800C36D4.field_0658;
    work->field_065C = s17a_800C36D4.field_065C;
    if (GCL_GetOption('l'))
    {
        if ((str = GCL_NextStr())) work->field_0624 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0628 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_062C = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0630 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0634 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0638 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_063C = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0640 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0644 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0648 = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_064C = GCL_StrToInt(str) * 1000000 / 108000;
        if ((str = GCL_NextStr())) work->field_0650 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0654 = CLAMP_RGB(GCL_StrToInt(str));
        if ((str = GCL_NextStr())) work->field_0658 = CLAMP_RGB(GCL_StrToInt(str));
        if ((str = GCL_NextStr())) work->field_065C = CLAMP_RGB(GCL_StrToInt(str));
    }

    work->field_0660 = s17a_800C36D4.field_0660;
    work->field_0664 = s17a_800C36D4.field_0664;
    work->field_0668 = s17a_800C36D4.field_0668;
    work->field_066C = s17a_800C36D4.field_066C;
    work->field_0670 = s17a_800C36D4.field_0670;
    work->field_0674 = s17a_800C36D4.field_0674;
    work->field_0678 = s17a_800C36D4.field_0678;
    work->field_067C = s17a_800C36D4.field_067C;
    work->field_0680 = s17a_800C36D4.field_0680;
    work->field_0684 = s17a_800C36D4.field_0684;
    if (GCL_GetOption('m'))
    {
        work->field_0684 = NULL;
        if ((str = GCL_NextStr())) work->field_0660 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0664 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0668 = GCL_StrToInt(str) + 1;
        if ((str = GCL_NextStr())) work->field_066C = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0670 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0674 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0678 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_067C = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_0680 = GCL_StrToInt(str) * 1000000 / 108000;
        if ((str = GCL_NextStr()))
        {
            if (GCL_StrToInt(str) == 1)
            {
                work->field_0684 = &GM_PlayerPosition;
            }
        }
    }

    work->control.mov  = s17a_800C36D4.control.mov;
    work->control.turn = s17a_800C36D4.control.turn;
    work->field_0688   = s17a_800C36D4.field_0688;
    work->field_0690   = s17a_800C36D4.field_0690;
    work->field_0698   = s17a_800C36D4.field_0698;
    work->field_06A0   = s17a_800C36D4.field_06A0;
    work->field_06A8   = s17a_800C36D4.field_06A8;
    work->field_06B0   = s17a_800C36D4.field_06B0;
    if (GCL_GetOption('p'))
    {
        if ((str = GCL_NextStr())) work->control.mov.vx = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->control.mov.vy = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->control.mov.vz = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->control.turn.vx = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->control.turn.vy = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->control.turn.vz = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0688.pad = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0688.vx  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_0688.vy  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_0688.vz  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_0690.pad = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0690.vx  = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0690.vy  = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0690.vz  = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0698.pad = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0698.vx  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_0698.vy  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_0698.vz  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_06A0.pad = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_06A0.vx  = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_06A0.vy  = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_06A0.vz  = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_06A8.pad = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_06A8.vx  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_06A8.vy  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_06A8.vz  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_06B0.pad = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_06B0.vx  = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_06B0.vy  = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_06B0.vz  = GCL_StrToInt(str) * 4096 / 360;
    }
    else
    {
        if (work->field_0698.pad)
        {
            work->control.mov = s17a_800C36D4.field_0698;
        }
        if (work->field_06A0.pad)
        {
            work->control.turn = s17a_800C36D4.field_06A0;
        }
    }

    if (GCL_GetOption('z'))
    {
        work->field_1764 = -1;
        work->field_1768 = -1;
        if ((str = GCL_NextStr())) work->field_1768 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_1764 = GCL_StrToInt(str);
    }
    else
    {
        work->field_1764 = s17a_800C36D4.field_1764;
        work->field_1768 = s17a_800C36D4.field_1768;
    }

    if (work->field_05BC > 0)
    {
        work->field_196C = 0;
    }
    else
    {
        work->field_196C = 3;
    }

    if (GCL_GetOption('b'))
    {
        val = GCL_StrToInt(GCL_NextStr());
        if (val == 0)
        {
            work->field_196C = 0;
        }
        else if (val == 1)
        {
            work->field_196C = 3;
        }
        else if (val == 2)
        {
            work->field_196C = 5;
        }
    }

    work->control.r_sphere = -2;
    work->control.interp = 0;
    GM_ConfigControlAttribute(&work->control, 5);

    GM_InitObject(&work->body[0], GV_StrCode("mgrexw"), 0x11D, 0);
    GM_ConfigObjectJoint(&work->body[0]);
    GM_ConfigMotionControl(&work->body[0], &work->m_ctrl0, GV_StrCode("mgrexw"),
                           work->m_seg0_a, work->m_seg0_b, (CONTROL *)work->pad_0B30, work->rots0);
    GM_ConfigMotionAdjust(&work->body[0], work->adjust0);
    GM_ConfigObjectLight(&work->body[0], &work->light);
    work->m_ctrl0.rot = &work->control.rot;
    work->body[0].objs->waist_rot = NULL;

    GM_InitObject(&work->body[1], GV_StrCode("mgrexll"), 0x11D, 0);
    GM_ConfigObjectJoint(&work->body[1]);
    GM_ConfigMotionControl(&work->body[1], &work->m_ctrl1, GV_StrCode("mgrexll"),
                           work->m_seg1_a, work->m_seg1_b, (CONTROL *)work->pad_108C, work->rots1);
    GM_ConfigMotionAdjust(&work->body[1], work->adjust1);
    GM_ConfigObjectLight(&work->body[1], &work->light);
    GM_ConfigObjectRoot(&work->body[1], &work->body[0], 0);
    work->body[1].objs->waist_rot = NULL;

    GM_InitObject(&work->body[2], GV_StrCode("mgrexrl"), 0x11D, 0);
    GM_ConfigObjectJoint(&work->body[2]);
    GM_ConfigMotionControl(&work->body[2], &work->m_ctrl2, GV_StrCode("mgrexrl"),
                           work->m_seg2_a, work->m_seg2_b, (CONTROL *)work->pad_1618, work->rots2);
    GM_ConfigMotionAdjust(&work->body[2], work->adjust2);
    GM_ConfigObjectLight(&work->body[2], &work->light);
    GM_ConfigObjectRoot(&work->body[2], &work->body[0], 0);
    work->body[2].objs->waist_rot = NULL;

    work->field_0390 = 1;
    work->field_0710 = 1;
    work->control.rot.vx = work->control.turn.vx;
    work->control.rot.vy = work->control.turn.vy;
    work->control.rot.vz = work->control.turn.vz;
    work->field_075C = work->field_05F8 / 2;
    work->field_0760 = work->field_05F8 / 2;
    work->field_0768 = work->field_0668 / 2;
    work->field_0778 = work->field_05F0;
    work->field_077C = work->field_05F0;

    work->field_07AC = work->field_061C;
    work->field_07AC = (work->field_07AC < work->field_0648) ? work->field_07AC : work->field_0648;
    work->field_07AC = (work->field_07AC < work->field_067C) ? work->field_07AC : work->field_067C;

    work->field_07B0 = work->field_061C;
    work->field_07B0 = (work->field_07B0 > work->field_0648) ? work->field_07B0 : work->field_0648;
    work->field_07B0 = (work->field_07B0 > work->field_067C) ? work->field_07B0 : work->field_067C;

    work->field_07B4 = (work->field_07AC + work->field_07B0) / 2;

    work->field_07B8 = work->field_061C - work->field_05D8;
    work->field_07B8 = (work->field_07B8 < work->field_0648 - work->field_05DC)
                           ? work->field_07B8
                           : (work->field_0648 - work->field_05DC);
    work->field_07B8 = (work->field_07B8 < work->field_067C - work->field_05E0)
                           ? work->field_07B8
                           : (work->field_067C - work->field_05E0);

    work->field_07BC = work->field_061C - work->field_05D8;
    work->field_07BC = (work->field_07BC > work->field_0648 - work->field_05DC)
                           ? work->field_07BC
                           : (work->field_0648 - work->field_05DC);
    work->field_07BC = (work->field_07BC > work->field_067C - work->field_05E0)
                           ? work->field_07BC
                           : (work->field_067C - work->field_05E0);

    work->field_07C0 = (work->field_07B8 + work->field_07BC) / 2;

    work->field_0398 = (work->body[1].objs->objs[8].model->uz - work->body[1].objs->objs[8].model->lz) / 2;

    size.vx = work->field_0398;
    size.vy = work->field_0398 + 500;
    size.vz = work->field_0398;

    GM_SetTarget(&work->target[0], TARGET_AVAIL, NO_SIDE, &size);
    GM_SetTarget(&work->target[1], TARGET_AVAIL, NO_SIDE, &size);
    GM_SetPowerTarget(&work->target[0], POWER_DECREASE, -1, work->field_05E4, 0, &DG_ZeroVector);
    GM_SetPowerTarget(&work->target[1], POWER_DECREASE, -1, work->field_05E4, 0, &DG_ZeroVector);
    work->target[0].weapon = 10;
    work->target[1].weapon = 10;

    size.vy = work->field_0398 * 2;
    work->field_1948 = GM_AllocTarget();
    work->field_194C = GM_AllocTarget();
    GM_SetTarget(work->field_1948, TARGET_AVAIL | TARGET_PUSH, NO_SIDE, &size);
    GM_SetPowerTarget(work->field_1948, POWER_CONST, -1, 0, 0, &DG_ZeroVector);
    GM_SetTarget(work->field_194C, TARGET_AVAIL | TARGET_PUSH, NO_SIDE, &size);
    GM_SetPowerTarget(work->field_194C, POWER_CONST, -1, 0, 0, &DG_ZeroVector);

    work->field_06B8.vx = (work->body[0].objs->objs[2].model->ux - work->body[0].objs->objs[2].model->lx) * 5 / 16;
    work->field_06B8.vy = (work->body[0].objs->objs[2].model->uy - work->body[0].objs->objs[2].model->ly) / 5;
    work->field_06C0.vx = -((work->body[0].objs->objs[2].model->ux - work->body[0].objs->objs[2].model->lx) * 5 / 16);
    work->field_06C0.vy = (work->body[0].objs->objs[2].model->uy - work->body[0].objs->objs[2].model->ly) / 5;

    work->field_06C8 = work->field_05FC + work->field_060C;
    work->field_06CC = work->field_0600 + work->field_060C;
    work->field_06D0 = work->field_0604;
    work->field_06D4 = work->field_0608 + work->field_0610;

    work->field_06D8.vy = (work->body[0].objs->objs[9].model->ly - work->body[0].objs->objs[9].model->uy) / 2;
    work->field_06D8.vz = (work->body[0].objs->objs[9].model->uz - work->body[0].objs->objs[9].model->lz) * 3 / 4;

    work->field_06E0 = work->field_062C + work->field_0638;
    work->field_06E4 = work->field_0630 + work->field_0638;
    work->field_06E8 = work->field_0634 + work->field_063C;

    work->field_06EC.vy = -((work->body[1].objs->objs[1].model->uy - work->body[1].objs->objs[1].model->ly) / 5);
    work->field_06EC.vz = (work->body[1].objs->objs[1].model->uz - work->body[1].objs->objs[1].model->lz) * 6 / 7;
    work->field_06F4.vy = -((work->body[2].objs->objs[1].model->uy - work->body[2].objs->objs[1].model->ly) / 5);
    work->field_06F4.vz = (work->body[2].objs->objs[1].model->uz - work->body[2].objs->objs[1].model->lz) * 6 / 7;

    for (i = 0; i < 10; i++)
    {
        work->body[0].objs->objs[i].world = DG_ZeroMatrix;
    }
    for (i = 0; i < 13; i++)
    {
        work->body[1].objs->objs[i].world = DG_ZeroMatrix;
    }
    for (i = 0; i < 13; i++)
    {
        work->body[2].objs->objs[i].world = DG_ZeroMatrix;
    }

    work->field_1A9C = work->body[0].objs->objs[3].model->ty;

    if (work->field_196C == 0)
    {
        work->field_1960 = 1;
        work->field_1954 = -1;
        s17a_800DEBB4(work, 12, 0);
        GM_ConfigObjectAction(&work->body[0], 47, 0, 0);
        GM_ConfigObjectAction(&work->body[1], 47, 0, 0);
        GM_ConfigObjectAction(&work->body[2], 47, 0, 0);
        work->field_1ABC = work->field_1AC0 = work->field_1AC4 = work->field_05BC;
    }
    else if (work->field_196C == 3)
    {
        s17a_800DEBB4(work, 0, 0);
        GM_ConfigObjectAction(&work->body[0], 0, 0, 0);
        GM_ConfigObjectAction(&work->body[1], 0, 0, 0);
        GM_ConfigObjectAction(&work->body[2], 0, 0, 0);
        work->field_1ABC = work->field_1AC0 = work->field_1AC4 = work->field_05C4;
        work->body[0].objs->objs[3].model->ty -= 500;
    }
    else
    {
        work->field_1960 = 1;
        work->field_1954 = -1;
        s17a_800DEBB4(work, 13, 0);
        GM_ConfigObjectAction(&work->body[0], 49, 0, 0);
        GM_ConfigObjectAction(&work->body[1], 49, 0, 0);
        GM_ConfigObjectAction(&work->body[2], 49, 0, 0);
        work->body[0].objs->objs[3].model->ty -= 500;
    }

    work->bar.name = s17a_800C51CC;
    bar = &work->bar;
    bar->left[0] = 0x10;
    bar->left[1] = 0x6F;
    bar->left[2] = 0x9F;
    bar->right[0] = 0x1A;
    bar->right[1] = 0xBB;
    bar->right[2] = 0x8A;

    GM_InitObjectNoRots(&work->pit_t, GV_StrCode("pit_t"), 0x15D, 0);
    GM_ConfigObjectLight((OBJECT *)&work->pit_t, &work->light);
    GM_ConfigObjectRoot((OBJECT *)&work->pit_t, &work->body[0], 2);

    GM_InitObjectNoRots(&work->pit_u, GV_StrCode("pit_u"), 0x15D, 0);
    GM_ConfigObjectLight((OBJECT *)&work->pit_u, &work->light);
    GM_ConfigObjectRoot((OBJECT *)&work->pit_u, &work->body[0], 3);

    GM_InitObject(&work->pit_liq, GV_StrCode("pit_liq"), 0x31D, 0);
    GM_ConfigObjectRoot(&work->pit_liq, &work->body[0], 3);
    GM_ConfigObjectLight(&work->pit_liq, &work->light2);
    GM_ConfigObjectJoint(&work->pit_liq);

    if (work->field_196C == 0)
    {
        GM_InitObjectNoRots(&work->radar, GV_StrCode("radar_f1"), 0x15D, 0);
        DG_InvisibleObjs(work->pit_t.objs);
        DG_InvisibleObjs(work->pit_liq.objs);
        DG_InvisibleObjs(work->pit_u.objs);
        work->field_1A28 = &work->body[0].objs->objs[6];
    }
    else if (work->field_196C == 3 || work->field_196C == 5)
    {
        GM_InitObjectNoRots(&work->radar, GV_StrCode("radar_f3"), 0x15D, 0);
        work->field_1A28 = &work->pit_liq.objs->objs[1];
    }

    GM_ConfigObjectLight((OBJECT *)&work->radar, &work->light);
    GM_ConfigObjectRoot((OBJECT *)&work->radar, &work->body[0], 6);

    GM_InitControl(&work->control2, name, where);
    GM_ConfigControlAttribute(&work->control2, 0);
    work->control2.r_sphere = -2;
    GM_ConfigControlRadarparam(&work->control2, 0, 20000, 200, 0);

    if (work->field_196C == 0)
    {
        work->field_1970 = 0;
        work->field_1974 = 0;
        work->field_1978 = 0;
        work->field_197C = 0;
    }
    else
    {
        work->field_1970 = s17a_800C36D4.field_1970;
        work->field_1974 = s17a_800C36D4.field_1974;
        work->field_1978 = s17a_800C36D4.field_1978;
        work->field_197C = s17a_800C36D4.field_197C;
    }

    GM_InitObjectNoRots(&work->l_hatch, GV_StrCode("l_hatch1") + work->field_1970, 0x15D, 0);
    GM_ConfigObjectLight((OBJECT *)&work->l_hatch, &work->light);
    GM_ConfigObjectRoot((OBJECT *)&work->l_hatch, &work->body[1], 1);

    GM_InitObjectNoRots(&work->r_hatch, GV_StrCode("r_hatch1") + work->field_1974, 0x15D, 0);
    GM_ConfigObjectLight((OBJECT *)&work->r_hatch, &work->light);
    GM_ConfigObjectRoot((OBJECT *)&work->r_hatch, &work->body[2], 1);

    s17a_800C36D4 = *work;

    work->field_1AA0 = GV_Malloc(sizeof(HZD_SEG) * 45);
    s17a_800E37D4(work, work->field_1AA0);
    for (i = 0; i < 37; i++)
    {
        HZD_QueueDynamicSegment2(work->control.map->hzd, &work->field_1AA0[i], 0x7F);
    }

    work->field_1AA4 = &work->field_1AA0[37];
    s17a_800E3B00(work, work->field_1AA4);
    for (i = 0; i < 8; i++)
    {
        HZD_QueueDynamicSegment2(work->control.map->hzd, &work->field_1AA4[i], 0x51);
    }

    work->field_1980 = 1;
    work->field_1984 = 255;
    work->field_1A2C = GM_PlayerPosition;
    work->field_06FC = 2;
    work->field_1ACC = 3;
    s17a_800E5E30 = 0;
    work->field_1964 = 0;
    s17a_800E5E34 = 0;
    work->field_176C = work->rots0[0].vy;
    GM_GameStatus &= ~0x80000000;

    return &work->actor;
}
