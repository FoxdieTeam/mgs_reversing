#include <stdio.h>
#include "liquid.h"
#include "linkvar.h"
#include "mts.h"
#include "libgcl.h"
#include "game/camera.h"
#include "menu/menuman.h"
#include "chara/snake/shadow.h"
#include "strcode.h"

extern void *NewBombLed(SVECTOR *pos);
extern int   GetCountdownTime(void);

#define BODY_FLAG   (DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE | DG_FLAG_GBOUND | DG_FLAG_AMBIENT | DG_FLAG_IRTEXTURE)
#define WEAPON_FLAG (DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE | DG_FLAG_GBOUND | DG_FLAG_ONEPIECE)

CONTROL *SECTION(".bss") s18a_dword_800E3ECC;
int     *SECTION(".bss") s18a_dword_800E3ED0;
Work    *SECTION(".bss") s18a_dword_800E3ED4;
int      SECTION(".bss") s18a_dword_800E3ED8;
int      SECTION(".bss") s18a_dword_800E3EDC;

MENU_BAR_CONF s18a_bar_800C3290 = {"LIQUID", {0x10, 0x6F, 0x9F}, {0x1F, 0xDF, 0x7F}, 0};
int           s18a_dword_800C329C = 255;
SVECTOR       s18a_svec_800C32A0 = {200, 1500, 200, 0};
SVECTOR       s18a_svec_800C32A8 = {0, 0, -1000, 0};

static void s18a_liquid_800C5108(short *a, short *b)
{
    a[0] = GV_NearRange(a[0], b[0], 0xFA);
    a[1] = GV_NearRange(a[1], b[1], 0x64);
    a[2] = GV_NearRange(a[2], b[2], 0xFA);
}

static void s18a_liquid_800C5170(short *out, short *from, short *to, int max, int cur)
{
    int i;

    for (i = 0; i < 3; i++)
    {
        *out = *from + ((*to - *from) / max) * cur;
        out++;
        from++;
        to++;
    }
}

static void s18a_liquid_800C51F0(SVECTOR *v, short x, short y, short z)
{
    v->vx = x;
    v->vy = y;
    v->vz = z;
}

void s18a_liquid_800C5200(int mode)
{
    *s18a_dword_800E3ED0 = mode;
    s18a_dword_800E3ED8 = 0;
}

static void s18a_liquid_800C521C(void)
{
    GM_Camera.type = 0;
    GM_Camera.position.vx = 0x94B;
    GM_Camera.position.vy = 0x30AD;
    GM_Camera.position.vz = -0x9C;
    GM_Camera.target.vx = 0x8EB;
    GM_Camera.target.vy = 0x30BF;
    GM_Camera.target.vz = -0x93;
    s18a_dword_800E3ED8++;
}

static void s18a_liquid_800C526C(void)
{
    SVECTOR pos1;
    SVECTOR trg1;
    SVECTOR pos2;
    SVECTOR trg2;

    GM_Camera.type = 0;
    s18a_liquid_800C51F0(&pos1, 0x98E, 0x3370, -0x93E);
    s18a_liquid_800C51F0(&pos2, 0x9EE, 0x3178, -0xD76);
    s18a_liquid_800C5170((short *)&GM_Camera.position, (short *)&pos1, (short *)&pos2, 200, s18a_dword_800E3ED8);

    s18a_liquid_800C51F0(&trg1, 0x995, 0x3346, -0x997);
    s18a_liquid_800C51F0(&trg2, 0x9F5, 0x314E, -0xDCF);
    s18a_liquid_800C5170((short *)&GM_Camera.target, (short *)&trg1, (short *)&trg2, 200, s18a_dword_800E3ED8);

    s18a_dword_800E3ED8++;
}

static void s18a_liquid_800C5350(void)
{
    SVECTOR pos1;
    SVECTOR trg1;
    SVECTOR pos2;
    SVECTOR trg2;

    GM_Camera.type = 0;
    if (s18a_dword_800E3ED8 < 30)
    {
        s18a_liquid_800C51F0(&GM_Camera.position, -0x199, 0x32CB, 0x3B8);
        s18a_liquid_800C51F0(&GM_Camera.target, 0xC60, 0x2F3C, -0x246);
    }
    else if (s18a_dword_800E3ED8 < 90)
    {
        s18a_liquid_800C51F0(&GM_Camera.position, -0x199, 0x32CB, 0x3B8);
        s18a_liquid_800C51F0(&trg1, 0xC60, 0x2F3C, -0x246);
        s18a_liquid_800C51F0(&trg2, 0x60C, 0x274A, 0xAFF);
        s18a_liquid_800C5170((short *)&GM_Camera.target, (short *)&trg1, (short *)&trg2, 60, s18a_dword_800E3ED8 - 30);
    }
    else if (s18a_dword_800E3ED8 < 135)
    {
    }
    else if (s18a_dword_800E3ED8 < 240)
    {
        s18a_liquid_800C51F0(&pos1, -0x887, 0xA58, 0x3B46);
        s18a_liquid_800C51F0(&pos2, 0x8A4, 0x6E12, 0x2F20);
        s18a_liquid_800C5170((short *)&GM_Camera.position, (short *)&pos1, (short *)&pos2, 150, s18a_dword_800E3ED8 - 135);

        s18a_liquid_800C51F0(&trg1, -0x57D, 0x1217, 0x2565);
        s18a_liquid_800C51F0(&trg2, 0x8A4, 0x5B6C, 0x20FC);
        s18a_liquid_800C5170((short *)&GM_Camera.target, (short *)&trg1, (short *)&trg2, 150, s18a_dword_800E3ED8 - 135);
    }
    s18a_dword_800E3ED8++;
}

static void s18a_liquid_800C54F4(void)
{
    GM_Camera.type = 2;
    if (s18a_dword_800E3ED8 <= 0)
    {
        GM_Camera.target.vx = (GM_PlayerPosition.vx + s18a_dword_800E3ED4->control.mov.vx) / 2;
        GM_Camera.target.vz = (GM_PlayerPosition.vz + s18a_dword_800E3ED4->control.mov.vz) / 2;
        GM_Camera.target.vy = GM_PlayerPosition.vy / 2 + s18a_dword_800E3ED4->control.mov.vy / 2;
        GM_Camera.track = 0xBB8;
        GM_Camera.rotate.vx = -0xC8;
        GM_Camera.rotate.vy = 0xB90;
    }
    else if (s18a_dword_800E3ED8 < 60)
    {
        GM_Camera.rotate.vy--;
    }
    else if (s18a_dword_800E3ED8 < 90)
    {
        GM_Camera.rotate.vy--;
    }
    else if (s18a_dword_800E3ED8 < 91)
    {
        GM_Camera.target.vx = (GM_PlayerPosition.vx + s18a_dword_800E3ED4->control.mov.vx) / 2;
        GM_Camera.target.vz = (GM_PlayerPosition.vz + s18a_dword_800E3ED4->control.mov.vz) / 2;
        GM_Camera.target.vy = GM_PlayerPosition.vy / 2 + s18a_dword_800E3ED4->control.mov.vy / 2;
        GM_Camera.track = 0xBB8;
        GM_Camera.rotate.vx = 0x32;
        GM_Camera.rotate.vy = 0x4B6;
    }
    else if (s18a_dword_800E3ED8 < 150)
    {
        GM_Camera.rotate.vy++;
    }
    else if (s18a_dword_800E3ED8 < 500)
    {
        GM_Camera.rotate.vy++;
    }
    else
    {
        *s18a_dword_800E3ED0 = 4;
        s18a_dword_800E3ED8 = 0;
    }
    s18a_dword_800E3ED8++;
}

static void s18a_liquid_800C5698(void)
{
    GM_Camera.rotate.vx = 0x1B8;
    GM_Camera.rotate.vy = 0x800;
    GM_Camera.rotate.vz = 0;
    GM_Camera.track = 0x19C8;
    GM_Camera.target.vx = GM_PlayerPosition.vx;
    GM_Camera.target.vz = GM_PlayerPosition.vz;
    GM_Camera.target.vy = GM_PlayerPosition.vy;
    GM_Camera.type = 2;
    *s18a_dword_800E3ED0 = 6;
    s18a_dword_800E3ED8 = 0;
}

static void s18a_liquid_800C5700(void)
{
    GM_Camera.type = 2;
    if (s18a_dword_800E3ED8 < 128)
    {
        GM_Camera.target.vx = (GM_PlayerPosition.vx + s18a_dword_800E3ED4->control.mov.vx) / 2;
        GM_Camera.target.vz = (GM_PlayerPosition.vz + s18a_dword_800E3ED4->control.mov.vz) / 2;
        GM_Camera.target.vy = GM_PlayerPosition.vy;
        GM_Camera.track = 0x1770;
        GM_Camera.rotate.vx = 0x2BC;
        GM_Camera.rotate.vy = s18a_dword_800E3ED8 * 24 + 0x800;
    }
    else if (s18a_dword_800E3ED8 < 280)
    {
        GV_NearExp8V(&GM_Camera.target, &GM_PlayerPosition, 3);
        GM_Camera.track += 15;
        if (GM_Camera.track > 0x19C8)
        {
            GM_Camera.track = 0x19C8;
        }
        GM_Camera.rotate.vx -= 10;
        if (GM_Camera.rotate.vx < 0x1B8)
        {
            GM_Camera.rotate.vx = 0x1B8;
        }
        GM_Camera.rotate.vy = s18a_dword_800E3ED8 * 24 + 0x800;
        if (GM_Camera.rotate.vy > 0x1800)
        {
            GM_Camera.rotate.vy = 0x1800;
        }
    }
    else
    {
        *s18a_dword_800E3ED0 = 6;
        s18a_dword_800E3ED8 = 0;
    }
    s18a_dword_800E3ED8++;
}

static void s18a_liquid_800C5880(void)
{
    SVECTOR vec;
    int     track;

    vec = GM_Camera.target;
    s18a_liquid_800C5108((short *)&vec, (short *)&GM_PlayerPosition);
    GV_NearExp4V(&GM_Camera.target, &vec, 3);

    track = s18a_dword_800E3ED4->field_9B0 + 0xFA0;
    if (track > 0x1F40)
    {
        track = 0x1F40;
    }

    if (GM_Camera.track < track)
    {
        GM_Camera.track = track;
    }
    else if (GM_Camera.track > track - 0x3E8)
    {
        GM_Camera.track = GV_NearExp8(GM_Camera.track, track);
    }

    s18a_dword_800E3EDC = (GM_Camera.track + 0x1400) / 256;
    GM_Camera.rotate.vx = 0x1B8;
    GM_Camera.rotate.vy = 0x800;

    if (GM_PlayerStatus & PLAYER_ACT_ONLY)
    {
        *s18a_dword_800E3ED0 = 8;
        s18a_dword_800E3ED8 = 0;
    }
}

static void s18a_liquid_800C59B0(void)
{
    if (s18a_dword_800E3ED8 == 0)
    {
        GM_Camera.rotate.vy = s18a_dword_800E3ED4->field_9AC;
    }
    GM_GameStatus |= STATE_PADRELEASE;
    GM_Camera.target = s18a_dword_800E3ED4->control.mov;
    GM_Camera.rotate.vx = 0x280;
    s18a_dword_800E3ED8++;
}

static void s18a_liquid_800C5A34(void)
{
    GV_NearExp8V(&GM_Camera.target, &GM_PlayerPosition, 3);
    GM_Camera.rotate.vx = GV_NearExp8(GM_Camera.rotate.vx, 0x1B8);
    GM_Camera.rotate.vy = GV_NearExp8(GM_Camera.rotate.vy, 0x800);
    GM_Camera.track = GV_NearExp8(GM_Camera.track, 0x1770);
    if (!(GM_PlayerStatus & PLAYER_ACT_ONLY))
    {
        GM_Camera.rotate.vx = 0x1B8;
        GM_Camera.rotate.vy = 0x800;
        GM_Camera.track = 0x1770;
        *s18a_dword_800E3ED0 = 6;
    }
    s18a_dword_800E3ED8++;
}

static void s18a_liquid_800C5AEC(void)
{
    if (s18a_dword_800E3ED8 == 0)
    {
        GM_Camera.target = s18a_dword_800E3ED4->control.mov;
        GM_Camera.track = 0x1388;
        GM_Camera.rotate.vx = 0x3E8;
        GM_Camera.rotate.vy = s18a_dword_800E3ED4->control.rot.vy + 0x200;
        GM_Camera.track = 0xBB8;
    }
    if (s18a_dword_800E3ED8 == 16)
    {
        GM_Camera.rotate.vy = s18a_dword_800E3ED4->control.rot.vy - 0x200;
        GM_Camera.track = 0x7D0;
    }
    if (s18a_dword_800E3ED8 == 48)
    {
        GM_Camera.rotate.vy = s18a_dword_800E3ED4->control.rot.vy + 0x800;
        GM_Camera.track = 0x1F4;
    }
    s18a_dword_800E3ED8++;
}

static int s18a_liquid_800C5BCC(SVECTOR *pos)
{
    int z = pos->vz;
    int x = pos->vx;

    if (z >= 0x128F)
    {
        return 0;
    }
    if (z < -0x4E2)
    {
        return 4;
    }
    if (x < -0x2EE)
    {
        return 3;
    }
    if (x < 0x4E2)
    {
        return 2;
    }
    if (x < 0x9C4)
    {
        return 1;
    }
    if (x < 0xCB2)
    {
        return 7;
    }
    if (x < 0x157C)
    {
        return 6;
    }
    return 5;
}

static void s18a_liquid_800C5C4C(void)
{
    int area;

    if (GM_Camera.flag & 1)
    {
        s18a_dword_800E3ED8 = 0;
    }
    if (s18a_dword_800E3ED8 == 0)
    {
        area = s18a_liquid_800C5BCC(&GM_PlayerPosition);
        GM_Camera.target = GM_PlayerPosition;
        GM_Camera.rotate.vy = (s18a_dword_800E3ED4->field_9AC - 0x800) & 0xFFF;
        GM_Camera.rotate.vx = 0xF0;
        GM_Camera.track = 0x1388;

        switch (area)
        {
        case 0:
            GM_Camera.rotate.vx = -0xF0;
            GM_Camera.track = 0x1388;
            break;

        case 1:
            GM_Camera.rotate.vx = 0;
            GM_Camera.track = 0xFA0;
            break;

        case 2:
            GM_Camera.rotate.vx = -0x64;
            GM_Camera.track = 0x1388;
            break;

        case 3:
            GM_Camera.rotate.vx = 0x1C2;
            GM_Camera.track = 0x1388;
            break;

        case 4:
            GM_Camera.rotate.vy = 0x800;
            GM_Camera.rotate.vx = 0x258;
            GM_Camera.track = 0x1388;
            break;

        case 5:
            GM_Camera.rotate.vx = 0x3E8;
            GM_Camera.track = 0x1388;
            break;

        case 6:
            if (GM_Camera.rotate.vy < 0x76C)
            {
                GM_Camera.rotate.vy = 0x76C;
            }
            GM_Camera.rotate.vx = -0xB4;
            GM_Camera.track = 0x9C4;
            break;
        }
    }

    if (GM_PlayerBody->action == 2)
    {
        *s18a_dword_800E3ED0 = 9;
        s18a_dword_800E3ED8 = 0;
    }
    s18a_dword_800E3ED8++;
}

static void liquid_cam_800C5E20(void)
{
    switch (*s18a_dword_800E3ED0)
    {
    case 0:
        s18a_liquid_800C521C();
        break;
    case 1:
        s18a_liquid_800C526C();
        break;
    case 2:
        s18a_liquid_800C5350();
        break;
    case 3:
        s18a_liquid_800C54F4();
        break;
    case 4:
        s18a_liquid_800C5698();
        break;
    case 5:
        s18a_liquid_800C5700();
        break;
    case 6:
        s18a_liquid_800C5880();
        break;
    case 7:
        s18a_liquid_800C59B0();
        break;
    case 8:
        s18a_liquid_800C5C4C();
        break;
    case 9:
        s18a_liquid_800C5A34();
        break;
    case 10:
        s18a_liquid_800C5AEC();
        break;
    }
}

static void Act(Work *work)
{
    CONTROL *control;
    MATRIX   mtx;
    int      alert;
    int      time;

    control = &work->control;
    GM_ActControl(control);
    GM_ActObject2(&work->body);
    DG_GetLightMatrix(&control->mov, work->light);
    s18a_l_think_800CC7BC(work);
    GM_MoveTarget(work->target, &control->mov);
    GM_MoveTarget(work->target2, &control->mov);

    work->field_978--;
    if (work->field_978 < 0)
    {
        work->field_978 = 0;
    }

    alert = (work->field_978 + 29) / 30;
    if (alert > 256)
    {
        alert = 256;
    }
    if (GM_AlertMax < alert)
    {
        GM_AlertMax = alert;
    }

    if (work->field_988 < s18a_dword_800C329C)
    {
        s18a_dword_800C329C--;
    }

    if (work->field_95C != 0)
    {
        MENU_DrawBar2(28, s18a_dword_800C329C * 3, work->field_988 * 3, 768, &s18a_bar_800C3290);
    }

    if (work->field_95C != 0 && work->field_9BC == 0 && GetCountdownTime() == 0)
    {
        work->field_9BC = 1;
        mtx = DG_ZeroMatrix;
        mtx.t[0] = 0xD9B;
        mtx.t[1] = 0x2E22;
        mtx.t[2] = -0x10CC;
        GM_GameStatus |= STATE_PADRELEASE;
        NewLensFlare(&mtx, 20);
        if (GM_GameOverTimer == 0 && GM_Vitality > 0)
        {
            if (work->field_9E4 >= 0)
            {
                GCL_ExecProc(work->field_9E4, NULL);
            }
            GM_GameOver();
            GM_GameOverTimer = -2;
        }
    }

    if (work->field_9BC > 0)
    {
        if (work->field_9BC >= 31 && GM_GameOverTimer == -2)
        {
            GM_GameOverTimer = 1;
        }
        if (work->field_9BC == 600)
        {
            GM_GameOverTimer = 0;
            GM_GameOver();
        }
        work->field_9BC++;
    }

    time = GetCountdownTime();
    if (time != 0 && time < 5400 && (time % 30) == 0)
    {
        if (time < 900)
        {
            GM_SeSet2(0, 63, 0xB9);
        }
        else
        {
            GM_SeSet2(0, 63, 0xB7);
        }
    }
}

static void s18a_liquid_800C6204(Work *work)
{
    s18a_dword_800E3ECC = &work->control;
    s18a_dword_800E3ED0 = &work->field_998;
    s18a_dword_800E3ED4 = work;
    s18a_dword_800E3ED8 = 0;

    GM_SetCameraCallbackFunc(1, liquid_cam_800C5E20);

    GM_Camera.mode = 2;
    GM_Camera.time = 4;
    GM_Camera.rotate.vx = 0x1B8;
    GM_Camera.rotate.vy = 0x800;
    GM_Camera.rotate.vz = 0;
    GM_Camera.track = 4000;
    GM_Camera.type = 2;
    GM_Camera.flag |= 2;

    work->field_998 = 0;
}

static void s18a_liquid_800C62A4(Work *work)
{
    TARGET *target;

    target = work->target;
    GM_SetTarget(target, TARGET_AVAIL | TARGET_CAPTURE | TARGET_POWER | TARGET_SEEK, ENEMY_SIDE, &s18a_svec_800C32A0);
    GM_SetPowerTarget(target, POWER_DECREASE, -1, 255, 255, &s18a_svec_800C32A8);
    GM_SetCaptureTarget(target, -1, 255, 0, 0);

    GM_SetTarget(work->target2, TARGET_PUSH, NO_SIDE, &s18a_svec_800C32A0);
}

static int s18a_liquid_800C6348(unsigned char *opt, int *out)
{
    int            count;
    unsigned char *param;

    count = 0;
    while ((param = (unsigned char *)GCL_NextStr()) != NULL)
    {
        *out = GCL_StrToInt(param);
        out++;
        count++;
    }
    return count;
}

static int s18a_liquid_800C63A0(Work *work)
{
    unsigned char *opt;
    int            count;

    opt = GCL_GetOption('v');
    if (opt != NULL)
    {
        count = s18a_liquid_800C6348(opt, work->sound);
        printf("@@@@ num=%d \n", count);
        if (count >= 20)
        {
            fprintf(0, "Err Err Err Sound Buff Over !!\n");
            return -1;
        }
    }
    return 0;
}

static int s18a_liquid_800C6414(unsigned char *opt, unsigned char *out)
{
    int            count;
    unsigned char *param;

    count = 0;
    while ((param = (unsigned char *)GCL_NextStr()) != NULL)
    {
        *out = GCL_StrToInt(param);
        out++;
        count++;
    }
    return count;
}

static int s18a_liquid_800C646C(Work *work)
{
    unsigned char *opt;
    int            count;
    int            count2;

    work->dmg_y[0] = 5;
    work->dmg_y[1] = 8;
    work->dmg_y[2] = 4;

    opt = GCL_GetOption('y');
    if (opt != NULL)
    {
        count = s18a_liquid_800C6414(opt, work->dmg_y);
        printf("@@@@ num=%d \n", count);
        if (count != 3)
        {
            fprintf(0, "Err Err Err Sound Buff Over !!\n");
            return -1;
        }
    }

    printf(" punch damage=%d \n", work->dmg_y[0]);
    printf(" kick damage=%d \n", work->dmg_y[1]);
    printf(" through damage=%d \n", work->dmg_y[2]);

    work->dmg_z[0] = 28;
    work->dmg_z[1] = 56;
    work->dmg_z[2] = 64;
    work->dmg_z[3] = 32;
    work->dmg_z[4] = 64;

    opt = GCL_GetOption('z');
    if (opt != NULL)
    {
        count2 = s18a_liquid_800C6414(opt, work->dmg_z);
        printf("@@@@ num=%d \n", count2);
        if (count2 != 5)
        {
            fprintf(0, "Err Err Err Sound Buff Over !!\n");
            return -1;
        }
    }

    printf(" punch damage=%d \n", work->dmg_z[0]);
    printf(" kick damage=%d \n", work->dmg_z[1]);
    printf(" okiagari damage=%d \n", work->dmg_z[2]);
    printf(" fumituke damage=%d \n", work->dmg_z[3]);
    printf(" tackle damage=%d \n", work->dmg_z[4]);
    return 0;
}

static int s18a_liquid_800C65DC(Work *work, int name, int where)
{
    CONTROL *control;
    OBJECT  *body;
    OBJECT  *weapon;
    int      model;
    int      motion;
    SVECTOR  indices;

    control = &work->control;
    if (GM_InitControl(control, name, where) < 0)
    {
        return -1;
    }

    GM_ConfigControlString(control, GCL_GetOption('p'), GCL_GetOption('d'));
    GM_ConfigControlAttribute(control, RADAR_VISIBLE | RADAR_SIGHT);
    control->seg_flag = HZD_SEG_NO_PLAYER;
    GM_ConfigControlInterp(control, 4);

    body = &work->body;
    model = GV_StrCode("liquid");
    motion = GV_StrCode("lqd_18a");
    GM_InitObject(body, model, BODY_FLAG, motion);
    GM_ConfigObjectJoint(body);
    GM_ConfigMotionControl(body, &work->m_ctrl, GV_StrCode("lqd_18a"),
                           work->m_segs1, work->m_segs2, control, work->rots);
    GM_ConfigObjectLight(body, work->light);

    weapon = &work->weapon;
    GM_InitObject(weapon, GV_StrCode("b_switch"), WEAPON_FLAG, 0);
    GM_ConfigObjectLight(weapon, work->light);
    GM_ConfigObjectRoot(weapon, body, 4);

    indices.vx = 0;
    indices.vy = 6;
    indices.vz = 12;
    indices.pad = 15;
    work->shadow = NewHumanShadow(control, body, indices);
    if (work->shadow == NULL)
    {
        return -1;
    }
    if (s18a_liquid_800C63A0(work) < 0)
    {
        return -1;
    }
    if (s18a_liquid_800C646C(work) < 0)
    {
        return -1;
    }
    return 0;
}

static void Die(Work *work)
{
    GM_ResetHomingTarget(work->hom);
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body);
    GM_FreeTarget(work->target);
    GM_FreeTarget(work->target2);
    GM_FreeObject(&work->weapon);
    GV_DestroyActor(work->shadow);
}

static int GetResources(Work *work, int name, int where)
{
    CONTROL       *control;
    SVECTOR        pos;
    unsigned char *opt;

    if (s18a_liquid_800C65DC(work, name, where) < 0)
    {
err:
        return -1;
    }

    control = &work->control;
    work->target = GM_AllocTarget();
    if (work->target == NULL)
    {
        goto err;
    }

    work->target2 = GM_AllocTarget();
    if (work->target2 == NULL)
    {
        goto err;
    }

    s18a_liquid_800C62A4(work);
    s18a_l_think_800CC660(work, 2);

    work->hom = GM_SetHomingTarget(&work->body.objs->objs[6].world, control);
    work->hom->flag = 0;

    pos.vx = 0xD9B;
    pos.vy = 0x2E22;
    pos.vz = -0x10CC;
    NewBombLed(&pos);

    s18a_liquid_800C6204(work);

    work->field_9BE = 0;
    opt = GCL_GetOption('m');
    if (opt != NULL)
    {
        work->field_9BE = GCL_StrToInt(opt);
    }
    else
    {
        where = 0;
    }

    control->mov.vx = 1000;
    control->mov.vy = 12000;
    control->mov.vz = 0;
    work->field_988 = 255;
    work->field_934 = 0;
    work->field_938 = 0;
    work->field_92C = 0;
    work->field_930 = 0;
    work->field_95C = 0;
    work->field_960 = 0;
    work->field_964 = 0;
    work->field_968 = 0;
    work->field_948 = 0;
    work->field_9BC = 0;
    work->field_978 = 0;
    work->field_990 = 0;
    work->field_994 = 0;
    work->field_980 = 1;
    work->field_984 = 0;
    work->field_958 = 0;
    work->field_99C = 0;
    work->field_9A0 = 0;
    work->field_9A4 = 0;
    return 0;
}

void *NewLiquid(int name, int where, int argc, char **argv)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_PREV, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, Act, Die, "liquid.c");

        if (GCL_GetOption('e'))
        {
            work->field_9E0 = GCL_StrToInt((unsigned char *)GCL_NextStr());
        }
        else
        {
            work->field_9E0 = -1;
        }

        if (GCL_GetOption('b'))
        {
            work->field_9E4 = GCL_StrToInt((unsigned char *)GCL_NextStr());
        }
        else
        {
            work->field_9E4 = -1;
        }

        if (GCL_GetOption('s'))
        {
            work->field_9E8 = GCL_StrToInt((unsigned char *)GCL_NextStr());
        }
        else
        {
            work->field_9E8 = -1;
        }

        if (GetResources(work, name, where) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }
    return work;
}
