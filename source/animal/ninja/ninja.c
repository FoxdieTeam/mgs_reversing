#include "ninja.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "mts.h"        // for fprintf

/*---------------------------------------------------------------------------*/

#define BODY_DATA   GV_StrCode("nja_fist")
#define WEAPON_DATA GV_StrCode("katana")

#define MOTION_DATA GV_StrCode("nja_08b")

#define BODY_FLAG   (DG_FLAG_TEXT|DG_FLAG_TRANS|DG_FLAG_SHADE|DG_FLAG_GBOUND\
                    |DG_FLAG_AMBIENT|DG_FLAG_IRTEXTURE)
#define WEAPON_FLAG (DG_FLAG_TEXT|DG_FLAG_TRANS|DG_FLAG_SHADE|DG_FLAG_GBOUND\
                    |DG_FLAG_ONEPIECE)

#define RADAR_ATR   (RADAR_VISIBLE|RADAR_SIGHT)

/*---------------------------------------------------------------------------*/

extern void *AN_NinjaEye(MATRIX *);
extern void *NewBunsin2(OBJECT *, int , int *);
extern void *NewTenmetu(MATRIX *, int *);
extern void *NewKatana(MATRIX *, SVECTOR *, SVECTOR *, int *);

static MENU_BAR_CONF Lifebar = {
    "NINJA",
    {16, 111, 159},
    {31, 223, 127},
    0
};

static int LifePrev = 255;

static SVECTOR TargetSize = {300, 1500, 300};
static SVECTOR TargetForce = {0, 0, -1000};

CONTROL *SECTION(".bss") s08b_dword_800E4314;
int     *SECTION(".bss") s08b_dword_800E4318;
Work    *SECTION(".bss") s08b_dword_800E431C;
int      SECTION(".bss") s08b_dword_800E4320;
int      SECTION(".bss") s08b_dword_800E4324;
int      SECTION(".bss") s08b_dword_800E4328;
int      SECTION(".bss") s08b_dword_800E432C;
int      SECTION(".bss") s08b_dword_800E4330;
int      SECTION(".bss") s08b_dword_800E4334[3];
int      SECTION(".bss") s08b_dword_800E4340;

/*---------------------------------------------------------------------------*/

static void Sub3(short *a, short *b, short *out)
{
    int i, diff;

    for (i = 0; i < 3; i++, a++, b++, out++)
    {
        diff = *a - *b;

        if (diff != (short)diff)
        {
            diff = (diff < 0) ? 0x8000 : 0x7FFF;
        }

        *out = diff;
    }
}

static void NearRange3(SVECTOR *from, SVECTOR *to)
{
    from->vx = GV_NearRange(from->vx, to->vx, 250);
    from->vy = GV_NearRange(from->vy, to->vy, 100);
    from->vz = GV_NearRange(from->vz, to->vz, 250);
}

/*---------------------------------------------------------------------------*/

void NINJA_SetCameraMode(int mode)
{
    *s08b_dword_800E4318 = mode;
    s08b_dword_800E4320 = 0;
}

/*---------------------------------------------------------------------------*/

static void s08b_ninja_800C79F0(void)
{
    GM_Camera.type = 0;
    GM_Camera.position.vx = -6843;
    GM_Camera.position.vy = 1193;
    GM_Camera.position.vz = -675;
    GM_Camera.target.vx = -7935;
    GM_Camera.target.vy = 1193;
    GM_Camera.target.vz = -2797;
    s08b_dword_800E4320++;
}

static int s08b_ninja_800C7A3C(void)
{
    int ret = 1;

    if (s08b_dword_800E4320 < 31)
    {
        GM_Camera.rotate.vx = 640;
        GM_Camera.rotate.vy = 2048;
        GM_Camera.rotate.vz = 0;
        GM_Camera.track = 8000;
        GM_Camera.target = s08b_dword_800E431C->target_pos;
        if (s08b_dword_800E431C->target_pos.vx >= -1999)
        {
            s08b_dword_800E4324 = 0;
        }
        else
        {
            s08b_dword_800E4324 = 1;
        }
    }
    else
    {
        GM_Camera.type = 0;
        if (s08b_dword_800E4324 == 0)
        {
            GM_Camera.position.vx = 2400;
            GM_Camera.position.vy = 607;
            GM_Camera.position.vz = -575;
            GM_Camera.target.vx = 4297;
            GM_Camera.target.vy = 2299;
            GM_Camera.target.vz = -8156;
        }
        else
        {
            GM_Camera.position.vx = -4315;
            GM_Camera.position.vy = 680;
            GM_Camera.position.vz = 77;
            GM_Camera.target.vx = -8415;
            GM_Camera.target.vy = 2384;
            GM_Camera.target.vz = -6574;
        }
        ret = 0;
    }
    s08b_dword_800E4320++;
    return ret;
}

static void s08b_ninja_800C7B68(void)
{
    GM_Camera.track = 8000;
    GM_Camera.target = s08b_dword_800E431C->target_pos;
    GM_Camera.rotate.vx = 640;
    GM_Camera.rotate.vy = 2048;
    GM_Camera.rotate.vz = 0;
    s08b_dword_800E4320++;
}

static int s08b_ninja_800C7BC8(void)
{
    int ret = 1;

    if (s08b_dword_800E4320 < 31)
    {
        GM_Camera.rotate.vx = 640;
        GM_Camera.rotate.vy = 2048;
        GM_Camera.rotate.vz = 0;
        GM_Camera.track = 8000;
        GM_Camera.target = s08b_dword_800E431C->target_pos;
        if (s08b_dword_800E431C->target_pos.vx >= -1999)
        {
            s08b_dword_800E4324 = 0;
        }
        else
        {
            s08b_dword_800E4324 = 1;
        }
    }
    else
    {
        GM_Camera.type = 0;
        if (s08b_dword_800E4324 == 0)
        {
            GM_Camera.position.vx = 1823;
            GM_Camera.position.vy = 832;
            GM_Camera.position.vz = -1083;
            GM_Camera.target.vx = 2495;
            GM_Camera.target.vy = 1015;
            GM_Camera.target.vz = -1924;
        }
        else
        {
            GM_Camera.position.vx = -4856;
            GM_Camera.position.vy = 559;
            GM_Camera.position.vz = 229;
            GM_Camera.target.vx = -6304;
            GM_Camera.target.vy = 2222;
            GM_Camera.target.vz = -4878;
        }
        ret = 0;
    }
    s08b_dword_800E4320++;
    return ret;
}

static int s08b_ninja_800C7CF4(void)
{
    int ret = 1;

    if (s08b_dword_800E4320 < 61)
    {
        GM_Camera.rotate.vx = 640;
        GM_Camera.rotate.vy = 2048;
        GM_Camera.rotate.vz = 0;
        GM_Camera.track = 8000;
        GM_Camera.target = s08b_dword_800E431C->target_pos;
    }
    if (s08b_dword_800E4320 >= 46)
    {
        GM_Camera.type = 0;
        if (s08b_dword_800E431C->target_pos.vx >= -1999)
        {
            GM_Camera.position.vx = 2284;
            GM_Camera.position.vy = 150;
            GM_Camera.position.vz = -976;
            GM_Camera.target.vx = 2336;
            GM_Camera.target.vy = 173;
            GM_Camera.target.vz = -1055;
        }
        else
        {
            GM_Camera.position.vx = -6231;
            GM_Camera.position.vy = 117;
            GM_Camera.position.vz = -131;
            GM_Camera.target.vx = 115;
            GM_Camera.target.vy = 2873;
            GM_Camera.target.vz = -8294;
        }
        ret = 0;
    }
    s08b_dword_800E4320++;
    return ret;
}

static void s08b_ninja_800C7E14(void)
{
    SVECTOR vec;

    vec = GM_Camera.target;
    NearRange3(&vec, &GM_PlayerPosition);
    GV_NearExp4V(&GM_Camera.target, &vec, 3);
    GM_Camera.rotate.vx = 640;
    GM_Camera.rotate.vy = GV_NearExp2(GM_Camera.rotate.vy, 2048);
    GM_Camera.rotate.vz = 0;
    GM_Camera.track = GV_NearExp2(GM_Camera.track, 4000);
    if (s08b_dword_800E4320 >= 64)
    {
        NINJA_SetCameraMode(2);
    }
    else
    {
        s08b_dword_800E4320++;
    }
}

static void s08b_ninja_800C7ED8(void)
{
    SVECTOR vec;

    vec = GM_Camera.target;
    NearRange3(&vec, &GM_PlayerPosition);
    GV_NearExp4V(&GM_Camera.target, &vec, 3);
    GM_Camera.track = 8000;
    GM_Camera.rotate.vx = 640;
    GM_Camera.rotate.vy = 2048;
    GM_Camera.rotate.vz = 0;
    s08b_dword_800E4320++;
}

static void s08b_ninja_800C7F74(void)
{
    GV_NearExp8V(&GM_Camera.target, &GM_PlayerPosition, 3);
    GM_Camera.rotate.vx = GV_NearExp4(GM_Camera.rotate.vx, 640);
    GM_Camera.rotate.vy = GV_NearExp4(GM_Camera.rotate.vy, 2048);
    GM_Camera.rotate.vz = 0;
    GM_Camera.track = GV_NearExp2(GM_Camera.track, 8000);
    if (s08b_dword_800E4320 >= 32)
    {
        NINJA_SetCameraMode(1);
    }
    else
    {
        s08b_dword_800E4320++;
    }
}

static void s08b_ninja_800C800C(void)
{
    SVECTOR dir;
    int ret;

    ret = 1;

    switch (*s08b_dword_800E4318)
    {
    case 0:
        s08b_ninja_800C79F0();
        ret = 0;
        break;
    case 1:
        s08b_ninja_800C7ED8();
        break;
    case 3:
        s08b_ninja_800C7E14();
        break;
    case 5:
        ret = s08b_ninja_800C7A3C();
        break;
    case 6:
        s08b_ninja_800C7B68();
        break;
    case 7:
        ret = s08b_ninja_800C7BC8();
        break;
    case 8:
        ret = s08b_ninja_800C7CF4();
        break;
    case 2:
        s08b_ninja_800C7F74();
        break;
    }

    if (ret != 0)
    {
        GM_Camera.type = 0;
        GV_DirVec3(&GM_Camera.rotate, GM_Camera.track, &dir);
        Sub3((short *)&GM_Camera.target, (short *)&dir, (short *)&GM_Camera.position);
        GM_CameraBoundTrace(0);
        GM_CameraLimitTrace(0);
    }
}

/*---------------------------------------------------------------------------*/

static void CheckTarget(Work *work)
{
    TARGET *trg;

    trg = work->target;
    if (trg->damaged & TARGET_PUSH)
    {
        GV_AddVec3(&trg->offset, &work->control.step, &work->control.step);
        trg->damaged &= ~TARGET_PUSH;
    }
}

static int s08b_ninja_800C8170(void)
{
    HZD_EVT *evt;
    int i;

    evt = &GM_PlayerControl->evt;
    for (i = 0; i < evt->n_inside; i++)
    {
        /* FIXME: find the name of this trap */
        if (evt->inside[i] == 0xffc0)
        {
            return 1;
        }
    }

    return 0;
}

static void s08b_ninja_800C81C8(Work *work)
{
    if (work->knock_timer == 0)
    {
        if (s08b_ninja_800C8170() && (GM_PlayerStatus & PLAYER_CHECK_WALL) && GM_NoisePower == 100)
        {
            work->knock_timer = 90;
        }
    }
    else if (work->knock_timer == 75)
    {
        GM_SeSet(&work->control.mov, 143);
    }

    if (--work->knock_timer < 0)
    {
        work->knock_timer = 0;
    }
}

static void Act(Work *work)
{
    CONTROL *ctrl;

    ctrl = &work->control;
    CheckTarget(work);

    GM_ActControl(ctrl);
    GM_ActObject2(&work->body);

    DG_GetLightMatrix2(&ctrl->mov, work->light);

    NinjaActionMain(work);

    if (work->index == 0)
    {
        GM_MoveTarget(work->target, &work->control.mov);
        GM_PushTarget(work->target);
    }

    work->field_19D8++;

    if (work->index == 0)
    {
        if (work->life < 0)
        {
            work->life = 0;
        }

        if (work->life < LifePrev)
        {
            LifePrev--;
        }

        MENU_DrawBar(16, 28, LifePrev << 2, work->life << 2, &Lifebar);
    }

    s08b_ninja_800C81C8(work);
}

static void InitTarget(Work *work)
{
    TARGET *trg;

    trg = work->target;
    GM_SetTarget(trg, TARGET_FLAG, ENEMY_SIDE, &TargetSize);
    GM_SetPowerTarget(trg, 1, -1, 255, 255, &TargetForce);
    GM_SetCaptureTarget(trg, -1, 255, NULL, NULL);
}

static int InitObject(Work *work, int name, int where)
{
    CONTROL *control;
    OBJECT  *body;
    OBJECT  *weapon;
    MATRIX  *light;

    control = &work->control;
    if (GM_InitControl(control, name, where) < 0)
    {
        return -1;
    }

    GM_ConfigControlString(control, GCL_GetOption('p'), GCL_GetOption('d'));
    GM_ConfigControlAttribute(control, RADAR_ATR);
    control->seg_flag = HZD_SEG_NO_NAVIGATE;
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

    work->bunsin1 = NewBunsin2(body, 4, &work->bunsin_state);
    work->bunsin2 = NewBunsin2(body, 8, &work->bunsin_state);
    work->bunsin_state = 0;
    return 0;
}

static int InitRoute(Work *work)
{
    HZD_DEF *def;
    HZD_PAT *route;
    ROUTE   *dst;
    HZD_PTP *points;
    int      n_routes;
    int      i, j;

    def = work->control.map->hzd->def;
    n_routes = def->n_routes;
    route = def->routes;
    dst = work->routes;

    if (n_routes >= 17)
    {
        return -1;
    }

    work->n_routes = n_routes;

    for (i = 0; i < n_routes; i++)
    {
        dst->n_points = route->n_points;
        if ((unsigned int)(dst->n_points - 1) >= 32)
        {
            return -1;
        }

        points = route->points;
        for (j = 0; j < dst->n_points; j++)
        {
            dst->points[j].vx = points->x;
            dst->points[j].vy = points->y;
            dst->points[j].vz = points->z;
            dst->points[j].pad = points->command;
            points++;
        }

        dst++;
        route++;
    }

    return 0;
}

static int InitShadow(Work *work)
{
    DG_PRIM  *prim;
    DG_TEX   *tex;
    POLY_FT4 *poly;
    SVECTOR  *v0, *v1, *v2, *v3;
    int       i;

    v0 = &work->shadow_verts[0];
    v1 = &work->shadow_verts[1];
    v2 = &work->shadow_verts[2];
    v3 = &work->shadow_verts[3];
    v0->vx = -500;
    v0->vy = 0;
    v0->vz = -500;
    v1->vx = 500;
    v1->vy = 0;
    v1->vz = -500;
    v2->vx = -500;
    v2->vy = 0;
    v2->vz = 500;
    v3->vx = 500;
    v3->vy = 0;
    v3->vz = 500;

    prim = GM_MakePrim(18, 1, v0, NULL);
    work->shadow_prim = prim;
    if (prim == NULL)
    {
        return -1;
    }

    tex = DG_GetTexture(GV_StrCode("shadow"));
    if (tex == NULL)
    {
        return -1;
    }

    for (i = 0; i < 2; i++)
    {
        poly = prim->packs[i];
        setPolyFT4(poly);
        setSemiTrans(poly, 1);
        setRGB0(poly, 52, 52, 52);
        DG_SetPacketTexture4(poly, tex);
    }

    NINJA_SetPutChar(work, 2);
    return 0;
}

static void Die(Work *work)
{
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body);
    GM_FreeObject(&work->weapon);
    GM_ResetHomingTarget(work->hom);
    GV_DestroyActorQuick(work->bunsin1);
    GV_DestroyActorQuick(work->bunsin2);

    if (work->kogaku != NULL)
    {
        GV_DestroyActorQuick(work->kogaku);
    }

    if (work->index == 0)
    {
        GM_FreeTarget(work->target);
        GM_FreePrim(work->shadow_prim);
    }
}

static void InitCamera(Work *work)
{
    s08b_dword_800E4314 = &work->control;
    s08b_dword_800E4318 = &work->field_19EC;
    s08b_dword_800E431C = work;
    s08b_dword_800E4320 = 0;

    GM_SetCameraCallbackFunc(1, s08b_ninja_800C800C);

    GM_Camera.mode = 2;
    GM_Camera.time = 0;
    GM_Camera.rotate.vx = 640;
    GM_Camera.rotate.vz = 0;
    GM_Camera.rotate.vy = 2048;
    GM_Camera.type = 0;
    GM_Camera.track = 4000;
    GM_Camera.bound2[0].vx = -8830;
    GM_Camera.flag |= 2;
    GM_Camera.bound2[0].vy = -30000;
    GM_Camera.bound2[0].vz = -30000;
    GM_Camera.bound1[0].vx = 4115;
    GM_Camera.limit2[0].vx = -8830;
    GM_Camera.limit2[0].vy = -8830;
    GM_Camera.bound1[0].vy = 30000;
    GM_Camera.bound1[0].vz = 6315;
    GM_Camera.limit1[0].vx = 4115;
    GM_Camera.limit1[0].vy = 30000;
    GM_Camera.limit2[0].vz = -8830;
    GM_Camera.limit1[0].vz = 5415;

    work->field_19EC = 1;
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
    if (opt == NULL) return 0;

    if (GetInts(opt, work->vox) < 35)
    {
        return 0;
    }

    fprintf(0, "Err Err Err Sound Buff Over !!\n");
    return -1;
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

    switch (GM_GameLevel)
    {
    case GM_LEVEL_NORMAL:
        work->damage[0] = 3;
        work->damage[1] = 6;
        work->damage[2] = 200;
        work->damage[3] = 80;
        work->damage[4] = 200;
        work->damage[5] = 150;
        break;
    case GM_LEVEL_HARD:
    case GM_LEVEL_EXTREME:
        work->damage[0] = 3;
        work->damage[1] = 6;
        work->damage[2] = 255;
        work->damage[3] = 100;
        work->damage[4] = 255;
        work->damage[5] = 150;
        break;
    default:
        work->damage[0] = 4;
        work->damage[1] = 8;
        work->damage[2] = 162;
        work->damage[3] = 50;
        work->damage[4] = 128;
        work->damage[5] = 50;
        break;
    }

    opt = GCL_GetOption('y');
    if (opt != NULL)
    {
        int count;

        count = GetChars(opt, (char *)work->damage);
        printf("@@@@ num=%d \n", count);

        if (count != 2)
        {
            fprintf(0, "Err Err Err Sound Buff Over !!\n");
            return -1;
        }
    }

    printf(" punch damage=%d \n", work->damage[0]);
    printf(" kick damage=%d \n", work->damage[1]);

    opt = GCL_GetOption('z');
    if (opt != NULL)
    {
        int count;

        count = GetChars(opt, (char *)&work->damage[2]);
        printf("@@@@ num=%d \n", count);

        if (count != 4)
        {
            fprintf(0, "Err Err Err Sound Buff Over !!\n");
            return -1;
        }
    }

    printf(" slash damage=%d \n", work->damage[2]);
    printf(" punch damage=%d \n", work->damage[3]);
    printf(" jump damage=%d \n", work->damage[4]);
    printf(" ele damage=%d \n", work->damage[5]);
    return 0;
}

static int GetResources(Work *work, int name, int where)
{
    SVECTOR svec1;
    SVECTOR svec2;

    if (InitObject(work, name, where) < 0)
    {
        return -1;
    }

    if (InitRoute(work) < 0)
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

    if (work->index == 0)
    {
        work->target = GM_AllocTarget();
        if (work->target == NULL)
        {
            return -1;
        }

        InitTarget(work);
        InitShadow(work);
        InitCamera(work);
    }

    work->hom = GM_SetHomingTarget(&work->body.objs->objs[6].world, &work->control);
    GM_ConfigMotionAdjust(&work->body, work->adjust);

    svec1.vx = 0;
    svec1.vy = -65;
    svec1.vz = -883;
    svec2.vx = 0;
    svec2.vy = -65;
    svec2.vz = -45;
    NewKatana(&work->body.objs->objs[4].world, &svec1, &svec2, &work->katana_state);
    NewTenmetu(&work->body.objs->objs[6].world, &work->tenmetu_force);
    NINJA_SetPutChar(work, 1);

    work->control.mov = work->routes[0].points[0];
    work->control.mov.vx = -7525;
    work->control.mov.vz = -2063;

    work->route = 0;
    work->route_point = 0;
    work->time = 0;
    work->time2 = 0;
    work->action = 0;
    work->action2 = 0;
    work->kogaku = NULL;
    work->flag = 0;

    if (work->index == 0)
    {
        work->think1 = 0;
    }
    else
    {
        work->think1 = 5;
    }

    work->life = 0xFF;
    work->think2 = 0;
    work->think3 = 0;
    work->count3 = 0;
    work->field_19D8 = 0;
    work->field_19DC = 0;
    work->field_19B8 = 1;
    work->combo = 0;
    work->force_melee = 0;
    work->field_19F0 = 0;
    work->field_1A84 = DG_ZeroVector;
    work->katana_state = 1;
    work->knock_timer = 0;
    work->field_1A14 = 0;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewNinjaBoss(int name, int where)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_PREV, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(work, Act, Die, "ninja.c");

        if (GCL_GetOption('e'))
        {
            work->param_e = GCL_StrToInt(GCL_NextStr());
        }
        else
        {
            work->param_e = -1;
        }
        if (GCL_GetOption('w'))
        {
            work->proc_w = GCL_StrToInt(GCL_NextStr());
        }
        else
        {
            work->proc_w = -1;
        }
        if (GCL_GetOption('b'))
        {
            work->proc_b = GCL_StrToInt(GCL_NextStr());
        }
        else
        {
            work->proc_b = -1;
        }

        work->index = 0;

        if (GetResources(work, name, where) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }

        s08b_dword_800E4340 = 0;
        s08b_dword_800E4334[0] = 1;
        s08b_dword_800E4334[1] = 0;
        s08b_dword_800E4334[2] = 0;
    }
    return (void *)work;
}

void *NewNinjaClone(int name, int map, CONTROL *control, int type)
{
    return NULL;
}
