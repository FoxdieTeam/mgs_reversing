#include "liquid.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "mts.h"                // for fprintf
#include "chara/snake/shadow.h" // for NewHumanShadow

/*---------------------------------------------------------------------------*/

#define BODY_DATA   GV_StrCode("liquid")
#define WEAPON_DATA GV_StrCode("b_switch")
#define MOTION_DATA GV_StrCode("lqd_18a")

#define BODY_FLAG   (DG_FLAG_TEXT|DG_FLAG_TRANS|DG_FLAG_SHADE|DG_FLAG_GBOUND\
                    |DG_FLAG_AMBIENT|DG_FLAG_IRTEXTURE)
#define WEAPON_FLAG (DG_FLAG_TEXT|DG_FLAG_TRANS|DG_FLAG_SHADE|DG_FLAG_GBOUND\
                    |DG_FLAG_ONEPIECE)

#define RADAR_ATR   (RADAR_VISIBLE|RADAR_SIGHT)

/*---------------------------------------------------------------------------*/

extern void *NewBombLed(SVECTOR *pos);
extern void *NewLensFlare(MATRIX *world, int time);
extern int GetCountdownTime(void);

static MENU_BAR_CONF Lifebar = {
    "LIQUID",
    {16, 111, 159},
    {31, 223, 127},
    0
};

static int LifePrev = 255;

static SVECTOR TargetSize = {200, 1500, 200};
static SVECTOR TargetForce = {0, 0, -1000};

CONTROL    *SECTION(".bss") s18a_dword_800E3ECC;
int        *SECTION(".bss") s18a_dword_800E3ED0;
Work *SECTION(".bss") s18a_dword_800E3ED4;
int         SECTION(".bss") s18a_dword_800E3ED8;
int         SECTION(".bss") s18a_dword_800E3EDC;

/*---------------------------------------------------------------------------*/

static void NearRange3(SVECTOR *from, SVECTOR *to)
{
    from->vx = GV_NearRange(from->vx, to->vx, 250);
    from->vy = GV_NearRange(from->vy, to->vy, 100);
    from->vz = GV_NearRange(from->vz, to->vz, 250);
}

static void LerpVec3(short *out, short *from, short *to, int range, int t)
{
    int i;

    for (i = 0; i < 3; i++)
    {
        *out = *from + ((*to - *from) / range) * t;
        out++;
        from++;
        to++;
    }
}

static void SetVec3(SVECTOR *vec, short x, short y, short z)
{
    vec->vx = x;
    vec->vy = y;
    vec->vz = z;
}

void LIQUID_SetCameraMode(int mode)
{
    *s18a_dword_800E3ED0 = mode;
    s18a_dword_800E3ED8 = 0;
}

static void s18a_liquid_800C521C(void)
{
    GM_Camera.type = 0;
    GM_Camera.position.vx = 2379;
    GM_Camera.position.vy = 12461;
    GM_Camera.position.vz = -156;
    GM_Camera.target.vx = 2283;
    GM_Camera.target.vy = 12479;
    GM_Camera.target.vz = -147;
    s18a_dword_800E3ED8++;
}

static void s18a_liquid_800C526C(void)
{
    SVECTOR from1, from2, to1, to2;

    GM_Camera.type = 0;
    SetVec3(&from1, 2446, 13168, -2366);
    SetVec3(&to1, 2542, 12664, -3446);
    LerpVec3((short *)&GM_Camera.position, (short *)&from1, (short *)&to1, 200, s18a_dword_800E3ED8);
    SetVec3(&from2, 2453, 13126, -2455);
    SetVec3(&to2, 2549, 12622, -3535);
    LerpVec3((short *)&GM_Camera.target, (short *)&from2, (short *)&to2, 200, s18a_dword_800E3ED8);
    s18a_dword_800E3ED8++;
}

static void s18a_liquid_800C5350(void)
{
    SVECTOR from1, from2, to1, to2;

    GM_Camera.type = 0;
    if (s18a_dword_800E3ED8 < 30)
    {
        SetVec3(&GM_Camera.position, -409, 13003, 952);
        SetVec3(&GM_Camera.target, 3168, 12092, -582);
    }
    else if (s18a_dword_800E3ED8 < 90)
    {
        SetVec3(&GM_Camera.position, -409, 13003, 952);
        SetVec3(&from2, 3168, 12092, -582);
        SetVec3(&to2, 1548, 10058, 2815);
        LerpVec3((short *)&GM_Camera.target, (short *)&from2, (short *)&to2, 60, s18a_dword_800E3ED8 - 30);
    }
    else if (s18a_dword_800E3ED8 < 135)
    {
    }
    else if (s18a_dword_800E3ED8 < 240)
    {
        SetVec3(&from1, -2183, 2648, 15174);
        SetVec3(&to1, 2212, 28178, 12064);
        LerpVec3((short *)&GM_Camera.position, (short *)&from1, (short *)&to1, 150, s18a_dword_800E3ED8 - 135);
        SetVec3(&from2, -1405, 4631, 9573);
        SetVec3(&to2, 2212, 23404, 8444);
        LerpVec3((short *)&GM_Camera.target, (short *)&from2, (short *)&to2, 150, s18a_dword_800E3ED8 - 135);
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
        GM_Camera.track = 3000;
        GM_Camera.rotate.vx = -200;
        GM_Camera.rotate.vy = 2960;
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
        GM_Camera.track = 3000;
        GM_Camera.rotate.vx = 50;
        GM_Camera.rotate.vy = 1206;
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
    GM_Camera.rotate.vx = 440;
    GM_Camera.rotate.vy = 2048;
    GM_Camera.track = 6600;
    GM_Camera.rotate.vz = 0;
    GM_Camera.type = 2;
    GM_Camera.target.vx = GM_PlayerPosition.vx;
    GM_Camera.target.vz = GM_PlayerPosition.vz;
    GM_Camera.target.vy = GM_PlayerPosition.vy;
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
        GM_Camera.track = 6000;
        GM_Camera.rotate.vx = 700;
        GM_Camera.rotate.vy = s18a_dword_800E3ED8 * 24 + 2048;
    }
    else if (s18a_dword_800E3ED8 < 280)
    {
        GV_NearExp8V(&GM_Camera.target, &GM_PlayerPosition, 3);

        GM_Camera.track += 15;
        if (GM_Camera.track > 6600)
        {
            GM_Camera.track = 6600;
        }

        GM_Camera.rotate.vx -= 10;
        if (GM_Camera.rotate.vx < 440)
        {
            GM_Camera.rotate.vx = 440;
        }

        GM_Camera.rotate.vy = s18a_dword_800E3ED8 * 24 + 2048;
        if (GM_Camera.rotate.vy > 6144)
        {
            GM_Camera.rotate.vy = 6144;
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
    SVECTOR target;
    int     track;

    target = GM_Camera.target;
    NearRange3(&target, &GM_PlayerPosition);
    GV_NearExp4V(&GM_Camera.target, &target, 3);

    track = s18a_dword_800E3ED4->player_dist + 4000;
    if (track > 8000)
    {
        track = 8000;
    }

    if (GM_Camera.track < track)
    {
        GM_Camera.track = track;
    }
    else if (GM_Camera.track > track - 1000)
    {
        GM_Camera.track = GV_NearExp8(GM_Camera.track, track);
    }

    s18a_dword_800E3EDC = (GM_Camera.track + 5120) / 256;

    GM_Camera.rotate.vx = 440;
    GM_Camera.rotate.vy = 2048;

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
        GM_Camera.rotate.vy = s18a_dword_800E3ED4->player_dir;
    }

    GM_GameStatus |= STATE_PADRELEASE;
    GM_Camera.target = s18a_dword_800E3ED4->control.mov;
    GM_Camera.rotate.vx = 640;
    s18a_dword_800E3ED8++;
}

static void s18a_liquid_800C5A34(void)
{
    GV_NearExp8V(&GM_Camera.target, &GM_PlayerPosition, 3);
    GM_Camera.rotate.vx = GV_NearExp8(GM_Camera.rotate.vx, 440);
    GM_Camera.rotate.vy = GV_NearExp8(GM_Camera.rotate.vy, 2048);
    GM_Camera.track = GV_NearExp8(GM_Camera.track, 6000);

    if (!(GM_PlayerStatus & PLAYER_ACT_ONLY))
    {
        GM_Camera.rotate.vx = 440;
        GM_Camera.rotate.vy = 2048;
        GM_Camera.track = 6000;
        *s18a_dword_800E3ED0 = 6;
    }

    s18a_dword_800E3ED8++;
}

static void s18a_liquid_800C5AEC(void)
{
    if (s18a_dword_800E3ED8 == 0)
    {
        GM_Camera.target = s18a_dword_800E3ED4->control.mov;
        GM_Camera.track = 5000;
        GM_Camera.rotate.vx = 1000;
        GM_Camera.rotate.vy = s18a_dword_800E3ED4->control.rot.vy + 512;
        GM_Camera.track = 3000;
    }

    if (s18a_dword_800E3ED8 == 16)
    {
        GM_Camera.rotate.vy = s18a_dword_800E3ED4->control.rot.vy - 512;
        GM_Camera.track = 2000;
    }

    if (s18a_dword_800E3ED8 == 48)
    {
        GM_Camera.rotate.vy = s18a_dword_800E3ED4->control.rot.vy + 2048;
        GM_Camera.track = 500;
    }

    s18a_dword_800E3ED8++;
}

static int GetClimbArea(SVECTOR *pos)
{
    int x, z;

    x = pos->vx;
    z = pos->vz;

    if (z >= 4751)
    {
        return 0;
    }

    if (z < -1250)
    {
        return 4;
    }

    if (x < -750)
    {
        return 3;
    }

    if (x < 1250)
    {
        return 2;
    }

    if (x < 2500)
    {
        return 1;
    }

    if (x < 3250)
    {
        return 7;
    }

    if (x < 5500)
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
        area = GetClimbArea(&GM_PlayerPosition);
        GM_Camera.target = GM_PlayerPosition;
        GM_Camera.rotate.vy = (s18a_dword_800E3ED4->player_dir - 2048) & 4095;
        GM_Camera.rotate.vx = 240;
        GM_Camera.track = 5000;

        switch (area)
        {
        case 0:
            GM_Camera.rotate.vx = -240;
            GM_Camera.track = 5000;
            break;
        case 1:
            GM_Camera.rotate.vx = 0;
            GM_Camera.track = 4000;
            break;
        case 2:
            GM_Camera.rotate.vx = -100;
            GM_Camera.track = 5000;
            break;
        case 3:
            GM_Camera.rotate.vx = 450;
            GM_Camera.track = 5000;
            break;
        case 4:
            GM_Camera.rotate.vy = 2048;
            GM_Camera.rotate.vx = 600;
            GM_Camera.track = 5000;
            break;
        case 5:
            GM_Camera.rotate.vx = 1000;
            GM_Camera.track = 5000;
            break;
        case 6:
            if (GM_Camera.rotate.vy < 1900)
            {
                GM_Camera.rotate.vy = 1900;
            }
            GM_Camera.rotate.vx = -180;
            GM_Camera.track = 2500;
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

static void s18a_liquid_800C5E20(void)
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
    MATRIX   world;
    int      alert;
    int      time;

    control = &work->control;
    GM_ActControl(control);
    GM_ActObject2(&work->body);
    DG_GetLightMatrix(&control->mov, work->light);

    LiquidActionMain(work);

    GM_MoveTarget(work->target, &control->mov);
    GM_MoveTarget(work->target2, &control->mov);

    if (--work->alert_time < 0)
    {
        work->alert_time = 0;
    }

    alert = (work->alert_time + 29) / 30;
    if (alert > 256)
    {
        alert = 256;
    }

    if (GM_AlertMax < alert)
    {
        GM_AlertMax = alert;
    }

    if (work->life < LifePrev)
    {
        LifePrev--;
    }

    if (work->think1 != 0)
    {
        MENU_DrawBar2(28, LifePrev * 3, work->life * 3, 768, &Lifebar);

        if (work->think1 != 0 && work->field_9BC == 0 && GetCountdownTime() == 0)
        {
            work->field_9BC = 1;

            world = DG_ZeroMatrix;
            world.t[0] = 3483;
            world.t[1] = 11810;
            world.t[2] = -4300;

            GM_GameStatus |= STATE_PADRELEASE;
            NewLensFlare(&world, 20);

            if (GM_GameOverTimer == 0 && GM_Vitality > 0)
            {
                if (work->proc_b >= 0)
                {
                    GCL_ExecProc(work->proc_b, NULL);
                }

                GM_GameOver();
                GM_GameOverTimer = -2;
            }
        }
    }

    if (work->field_9BC > 0)
    {
        if (work->field_9BC > 30 && GM_GameOverTimer == -2)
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
    if (time != 0 && time < 5400 && time % 30 == 0)
    {
        if (time < 900)
        {
            GM_SeSet2(0, 63, 185);
        }
        else
        {
            GM_SeSet2(0, 63, 183);
        }
    }
}

static void InitCamera(Work *work)
{
    s18a_dword_800E3ECC = &work->control;
    s18a_dword_800E3ED0 = &work->camera_mode;
    s18a_dword_800E3ED4 = work;
    s18a_dword_800E3ED8 = 0;

    GM_SetCameraCallbackFunc(1, s18a_liquid_800C5E20);

    GM_Camera.mode = 2;
    GM_Camera.time = 4;
    GM_Camera.rotate.vx = 440;
    GM_Camera.rotate.vy = 2048;
    GM_Camera.rotate.vz = 0;
    GM_Camera.track = 4000;
    GM_Camera.type = 2;
    GM_Camera.flag |= 2;

    work->camera_mode = 0;
}

static void InitTarget(Work *work)
{
    TARGET *trg;

    trg = work->target;
    GM_SetTarget(trg, TARGET_FLAG, ENEMY_SIDE, &TargetSize);
    GM_SetPowerTarget(trg, 1, -1, 255, 255, &TargetForce);
    GM_SetCaptureTarget(trg, -1, 255, NULL, NULL);
    GM_SetTarget(work->target2, TARGET_PUSH, NO_SIDE, &TargetSize);
}

static int GetInts(char *opt, int *out)
{
    int count;
    char *str;

    count = 0;
    while ((str = GCL_NextStr()) != NULL)
    {
        *out = GCL_StrToInt(str);
        out++;
        count++;
    }
    return count;
}

static int InitVoice(Work *work)
{
    char *opt;

    opt = GCL_GetOption('v');
    if (opt != NULL)
    {
        int count;

        count = GetInts(opt, work->vox);
        printf("@@@@ num=%d \n", count);

        if (count >= 20)
        {
            fprintf(0, "Err Err Err Sound Buff Over !!\n");
            return -1;
        }
    }

    return 0;
}

static int GetChars(char *opt, char *out)
{
    int count;
    char *str;

    count = 0;
    while ((str = GCL_NextStr()) != NULL)
    {
        *out = GCL_StrToInt(str);
        out++;
        count++;
    }
    return count;
}

static int InitDamage(Work *work)
{
    char *opt;

    work->damage[0] = 5;
    work->damage[1] = 8;
    work->damage[2] = 4;

    opt = GCL_GetOption('y');
    if (opt != NULL)
    {
        int count;

        count = GetChars(opt, (char *)work->damage);
        printf("@@@@ num=%d \n", count);

        if (count != 3)
        {
            fprintf(0, "Err Err Err Sound Buff Over !!\n");
            return -1;
        }
    }

    printf(" punch damage=%d \n", work->damage[0]);
    printf(" kick damage=%d \n", work->damage[1]);
    printf(" through damage=%d \n", work->damage[2]);

    work->damage[3] = 28;
    work->damage[4] = 56;
    work->damage[5] = 64;
    work->damage[6] = 32;
    work->damage[7] = 64;

    opt = GCL_GetOption('z');
    if (opt != NULL)
    {
        int count;

        count = GetChars(opt, (char *)&work->damage[3]);
        printf("@@@@ num=%d \n", count);

        if (count != 5)
        {
            fprintf(0, "Err Err Err Sound Buff Over !!\n");
            return -1;
        }
    }

    printf(" punch damage=%d \n", work->damage[3]);
    printf(" kick damage=%d \n", work->damage[4]);
    printf(" okiagari damage=%d \n", work->damage[5]);
    printf(" fumituke damage=%d \n", work->damage[6]);
    printf(" tackle damage=%d \n", work->damage[7]);
    return 0;
}

static int InitObject(Work *work, int name, int where)
{
    CONTROL *control;
    OBJECT  *body;
    OBJECT  *weapon;
    MATRIX  *light;
    SVECTOR  indices;

    control = &work->control;
    if (GM_InitControl(control, name, where) < 0)
    {
        return -1;
    }

    GM_ConfigControlString(control, GCL_GetOption('p'), GCL_GetOption('d'));
    GM_ConfigControlAttribute(control, RADAR_ATR);
    control->seg_flag = HZD_SEG_NO_PLAYER;
    GM_ConfigControlInterp(control, 4);

    body = &work->body;
    GM_InitObject(body, BODY_DATA, BODY_FLAG, MOTION_DATA);
    GM_ConfigObjectJoint(body);
    GM_ConfigMotionControl(body, &work->m_ctrl, MOTION_DATA, work->m_segs1, work->m_segs2, control, work->rots);
    light = work->light;
    GM_ConfigObjectLight(body, light);

    weapon = &work->weapon;
    GM_InitObject(weapon, WEAPON_DATA, WEAPON_FLAG, 0);
    GM_ConfigObjectLight(weapon, light);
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

    if (InitVoice(work) < 0)
    {
        return -1;
    }

    if (InitDamage(work) < 0)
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
    SVECTOR  pos;
    CONTROL *control;
    char    *opt;

    if (InitObject(work, name, where) < 0)
    {
        return -1;
    }

    control = &work->control;

    work->target = GM_AllocTarget();
    if (work->target != NULL)
    {
        work->target2 = GM_AllocTarget();
        if (work->target2 != NULL)
        {
            InitTarget(work);
            LIQUID_SetPutChar(work, 2);

            work->hom = GM_SetHomingTarget(&work->body.objs->objs[6].world, control);
            work->hom->flag = 0;

            pos.vx = 3483;
            pos.vy = 11810;
            pos.vz = -4300;
            NewBombLed(&pos);

            InitCamera(work);

            work->field_9BE = 0;
            opt = GCL_GetOption('m');
            if (opt != NULL)
            {
                work->field_9BE = GCL_StrToInt(opt);
            }
        }
        else
        {
            return -1;
        }
    }
    else
    {
        return -1;
    }

    control->mov.vx = 1000;
    control->mov.vy = 12000;
    control->mov.vz = 0;

    work->life = 255;
    work->time = 0;
    work->time2 = 0;
    work->action = NULL;
    work->action2 = NULL;
    work->think1 = 0;
    work->think2 = 0;
    work->think3 = 0;
    work->count3 = 0;
    work->field_948 = 0;
    work->field_9BC = 0;
    work->alert_time = 0;
    work->route = NULL;
    work->route_point = 0;
    work->field_980 = 1;
    work->field_984 = 0;
    work->field_958 = 0;
    work->field_99C = 0;
    work->field_9A0 = 0;
    work->field_9A4 = 0;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewLiquid(int name, int where)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_PREV, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, Act, Die, "liquid.c");

        if (GCL_GetOption('e'))
        {
            work->proc_e = GCL_StrToInt(GCL_NextStr());
        }
        else
        {
            work->proc_e = -1;
        }
        if (GCL_GetOption('b'))
        {
            work->proc_b = GCL_StrToInt(GCL_NextStr());
        }
        else
        {
            work->proc_b = -1;
        }
        if (GCL_GetOption('s'))
        {
            work->proc_s = GCL_StrToInt(GCL_NextStr());
        }
        else
        {
            work->proc_s = -1;
        }

        if (GetResources(work, name, where) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }
    return (void *)work;
}
