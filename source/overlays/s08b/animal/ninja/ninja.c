#include "ninja.h"

void s08b_ninja_800C811C(Work *work)
{
    TARGET *target = work->target;

    if (target->damaged & TARGET_PUSH)
    {
        GV_AddVec3(&target->offset, &work->control.step, &work->control.step);
        target->damaged &= ~TARGET_PUSH;
    }
}

int s08b_ninja_800C8170(void)
{
    HZD_EVT *evt = &GM_PlayerControl->evt;
    int      i;

    for (i = 0; i < evt->n_inside; i++)
    {
        if (evt->inside[i] == 65472)
        {
            return 1;
        }
    }

    return 0;
}

void s08b_ninja_800C81C8(Work *work)
{
    if (work->knock_timer == 0)
    {
        if (s08b_ninja_800C8170() && (GM_PlayerStatus & PLAYER_CHECK_WALL) &&
            GM_NoisePower == 100)
        {
            work->knock_timer = 90;
        }
    }
    else if (work->knock_timer == 75)
    {
        GM_SeSet(&work->control.mov, SE_V_ENE_GRABBED);
    }

    work->knock_timer--;
    if (work->knock_timer < 0)
    {
        work->knock_timer = 0;
    }
}

void s08b_ninja_800C8264(Work *work) // Act
{
    CONTROL *c = &work->control;

    s08b_ninja_800C811C(work);

    GM_ActControl(c);
    GM_ActObject2(&work->body);

    DG_GetLightMatrix2(&c->mov, work->light);

    s08b_bunsin2_800CDB10(work);

    if (work->field_7D8 == 0)
    {
        GM_MoveTarget(work->target, &work->control.mov);
        GM_PushTarget(work->target);
    }

    work->field_19D8++;

    if (work->field_7D8 == 0)
    {
        if (work->life < 0)
        {
            work->life = 0;
        }

        if (work->life < s08b_dword_800C338C)
        {
            s08b_dword_800C338C--;
        }

        MENU_DrawBar(16, 28, s08b_dword_800C338C << 2, work->life << 2, &s08b_dword_800C3380);
    }

    s08b_ninja_800C81C8(work);
}

void s08b_ninja_800C8354(Work *work)
{
    TARGET *t = work->target;

    GM_SetTarget(t, TARGET_FLAG, 2, &s08b_dword_800C3390);
    GM_SetPowerTarget(t, 1, -1, 0xFF, 0xFF, &s08b_dword_800C3398);
    GM_SetCaptureTarget(t, -1, 0xFF, NULL, NULL);
}

int s08b_ninja_800C83CC(Work *work, int name, int where)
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
    GM_ConfigControlAttribute(control, 5);
    control->seg_flag = 2;
    GM_ConfigControlInterp(control, 4);

    body = &work->body;
    GM_InitObject(body, GV_StrCode("nja_fist"), 813, GV_StrCode("nja_08b"));
    GM_ConfigObjectJoint(body);
    GM_ConfigMotionControl(body, &work->m_ctrl, GV_StrCode("nja_08b"), work->m_segs1, work->m_segs2,
                           control, work->rots);
    light = work->light;
    GM_ConfigObjectLight(body, light);

    weapon = &work->weapon;
    GM_InitObject(weapon, GV_StrCode("katana"), 109, 0);
    GM_ConfigObjectLight(weapon, light);
    GM_ConfigObjectRoot(weapon, body, 4);

    work->bunsin1 = NewBunsin2(body, 4, &work->bunsin_state);
    work->bunsin2 = NewBunsin2(body, 8, &work->bunsin_state);
    work->bunsin_state = 0;
    return 0;
}

int s08b_ninja_800C8558(Work *work)
{
    HZD_DEF    *def;
    HZD_PAT    *route;
    NinjaRoute *dst;
    HZD_PTP    *points;
    int         n_routes;
    int         i, j;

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
int s08b_ninja_800C8624(Work *work)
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

    s08b_bunsin2_800CD914(work, 2);
    return 0;
}

void s08b_ninja_800C8798(Work *work) // Die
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

    if (work->field_7D8 == 0)
    {
        GM_FreeTarget(work->target);
        GM_FreePrim(work->shadow_prim);
    }
}

void s08b_ninja_800C8848(Work *work)
{
    s08b_dword_800E4314 = &work->control;
    s08b_dword_800E4318 = &work->field_19EC;
    s08b_dword_800E431C = work;
    s08b_dword_800E4320 = 0;

    GM_SetCameraCallbackFunc(1, s08b_ninja_800C800C);

    GM_Camera.mode = 2;
    GM_Camera.time = 0;
    GM_Camera.rotate.vx = 0x280;
    GM_Camera.rotate.vz = 0;
    GM_Camera.rotate.vy = 0x800;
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

int s08b_ninja_800C8930(char *opt, int *out)
{
    int   count = 0;
    char *s;

    (void)opt;
    while ((s = GCL_NextStr()) != NULL)
    {
        *out = GCL_StrToInt(s);
        out++;
        count++;
    }
    return count;
}

int s08b_ninja_800C8988(Work *work)
{
    char *opt = GCL_GetOption('v');

    if (opt == NULL)
    {
        return 0;
    }
    if (s08b_ninja_800C8930(opt, work->vox) < 35)
    {
        return 0;
    }
    fprintf(0, "Err Err Err Sound Buff Over !!\n");
    return -1;
}

int s08b_ninja_800C89E8(char *opt, char *out)
{
    int   count = 0;
    char *s;

    (void)opt;
    while ((s = GCL_NextStr()) != NULL)
    {
        *out = GCL_StrToInt(s);
        out++;
        count++;
    }
    return count;
}

int s08b_ninja_800C8A40(Work *work)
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

        count = s08b_ninja_800C89E8(opt, (char *)work->damage);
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

        count = s08b_ninja_800C89E8(opt, (char *)&work->damage[2]);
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

int s08b_ninja_800C8BE8(Work *work, int name, int where) // GetResources
{
    SVECTOR svec1;
    SVECTOR svec2;

    if (s08b_ninja_800C83CC(work, name, where) < 0)
    {
        return -1;
    }

    if (s08b_ninja_800C8558(work) < 0)
    {
        return -1;
    }

    if (s08b_ninja_800C8988(work) < 0)
    {
        return -1;
    }

    if (s08b_ninja_800C8A40(work) < 0)
    {
        return -1;
    }

    if (work->field_7D8 == 0)
    {
        work->target = GM_AllocTarget();
        if (work->target == NULL)
        {
            return -1;
        }

        s08b_ninja_800C8354(work);
        s08b_ninja_800C8624(work);
        s08b_ninja_800C8848(work);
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
    s08b_bunsin2_800CD914(work, 1);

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
    work->flags = 0;

    if (work->field_7D8 == 0)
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
    work->field_8C0 = 0;
    work->field_19F0 = 0;
    work->field_1A84 = DG_ZeroVector;
    work->katana_state = 1;
    work->knock_timer = 0;
    work->field_1A14 = 0;
    return 0;
}
int s08b_ninja_800C8BE8(Work *work, int name, int where); // GetResources

void *NewNinjaBoss(int name, int where)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_PREV, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(work, s08b_ninja_800C8264, s08b_ninja_800C8798, "ninja.c");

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

        work->field_7D8 = 0;

        if (s08b_ninja_800C8BE8(work, name, where) < 0)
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

GV_ACT *Bunsin2_800C8F04(int name, int map, CONTROL *control, int type)
{
    return NULL;
}

void s08b_bunsin2_800C8F0C(Work *work)
{
    MATRIX world;

    world = DG_ZeroMatrix;
    world.t[0] = work->control.mov.vx;
    world.t[1] = 20;
    world.t[2] = work->control.mov.vz;

    switch (GM_GameLevel)
    {
    case GM_LEVEL_NORMAL:
        NewWindCircle2(&world, 200, 100, 300, 10);
        break;
    case GM_LEVEL_HARD:
    case GM_LEVEL_EXTREME:
        NewWindCircle2(&world, 200, 100, 400, 10);
        break;
    default:
        NewWindCircle2(&world, 200, 100, 200, 10);
        break;
    }
}
void s08b_bunsin2_800C8FF8(Work *work)
{
    MATRIX stackData;

    stackData = DG_ZeroMatrix;
    stackData.t[0] = work->control.mov.vx;
    stackData.t[1] = 20;
    stackData.t[2] = work->control.mov.vz;

    NewWindCircle2(&stackData, 200, 100, 200, 10);
}

void s08b_bunsin2_800C908C(Work *work)
{
    MATRIX stackData;

    stackData = DG_ZeroMatrix;
    stackData.t[0] = work->control.mov.vx;
    stackData.t[1] = 20;
    stackData.t[2] = work->control.mov.vz;

    NewWindCircle2(&stackData, 400, 400, 400, 10);
}

int s08b_bunsin2_800C9120(Work *work)
{
    switch (work->command)
    {
    case 1:
        work->action = s08b_bunsin2_800C9F74;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 2:
        work->action = s08b_bunsin2_800CA11C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 3:
        work->action = s08b_bunsin2_800CA298;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 4:
        work->action = s08b_bunsin2_800CA414;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 5:
        work->action = s08b_bunsin2_800CA5D8;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 6:
        work->action = s08b_bunsin2_800CA858;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 7:
        work->action = s08b_bunsin2_800CAA78;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 8:
        work->action = s08b_bunsin2_800CAB50;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 9:
        work->action = s08b_bunsin2_800CAC3C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 21:
        work->action = s08b_bunsin2_800CAD28;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 10:
        work->action = s08b_bunsin2_800CAE14;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 22:
        work->action = s08b_bunsin2_800CAF6C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 23:
        work->action = s08b_bunsin2_800CAFF8;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 24:
        work->action = s08b_bunsin2_800CB0A8;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 12:
        work->action = s08b_bunsin2_800CB52C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 13:
        work->action = s08b_bunsin2_800CB7A0;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 14:
        work->action = s08b_bunsin2_800CB914;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 15:
        work->action = s08b_bunsin2_800CBAA4;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 16:
        work->action = s08b_bunsin2_800CBCEC;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 17:
        work->action = s08b_bunsin2_800CBE30;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 18:
        work->action = s08b_bunsin2_800CC080;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 19:
        work->action = s08b_bunsin2_800CC2F8;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 20:
        work->action = s08b_bunsin2_800CC434;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 25:
        work->action = s08b_bunsin2_800CCA4C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 26:
        work->action = s08b_bunsin2_800CB158;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 27:
        work->action = s08b_bunsin2_800CB210;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 28:
        work->action = s08b_bunsin2_800CB2AC;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 29:
        work->action = s08b_bunsin2_800CB444;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    case 30:
        work->action = s08b_bunsin2_800CB38C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    return 0;
}

int s08b_bunsin2_800C933C(Work *work)
{
    TARGET *target = work->target;

    if (target->damaged & TARGET_POWER)
    {
        fprintf(1, "WEAPON=0x%x a_mode=0x%x \n", GM_Weapon, target->a_mode);
        switch (target->a_mode)
        {
        case 3:
            target->force = DG_ZeroVector;
            work->action = s08b_bunsin2_800CC578;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            break;
        case 4:
            work->action = s08b_bunsin2_800CC71C;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            break;
        case 1:
            target->force = DG_ZeroVector;
            if (work->field_1A08)
            {
                work->action = s08b_bunsin2_800CC578;
                work->time = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
            }
            else
            {
                work->action = s08b_bunsin2_800CCAF0;
                work->time = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
            }
            break;
        case 2:
            if (work->field_1A08)
            {
                work->action = s08b_bunsin2_800CC71C;
                work->time = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
            }
            else
            {
                work->field_19F0 = 30;
                work->action = s08b_bunsin2_800C9B38;
                work->time = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
            }
            break;
        }
        target->damage = 0;
        target->damaged = 0;
        return 1;
    }
    if (target->damaged & TARGET_CAPTURE)
    {
        if (target->a_mode == 36)
        {
            if (work->field_1A08)
            {
                work->action = s08b_bunsin2_800CC90C;
                work->time = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
            }
            else
            {
                work->action = s08b_bunsin2_800CC7EC;
                work->time = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
            }
        }
        else
        {
            target->captured = 0;
        }
        target->damaged = 0;
        return 1;
    }
    return 0;
}

int s08b_bunsin2_800C9514(Work *work)
{
    TARGET *target = work->target;

    if (target->damaged & TARGET_POWER)
    {
        target->damage = 0;
        target->damaged = 0;
        return target->a_mode;
    }

    return -1;
}

int s08b_bunsin2_800C9548(Work *work)
{
    if (s08b_bunsin2_800C933C(work))
    {
        work->target->class = TARGET_AVAIL;
        return 1;
    }
    return 0;
}

int s08b_bunsin2_800C9588(Work *work, int mode)
{
    SVECTOR vec;
    SVECTOR pos1 = {-200, 200, 200};
    SVECTOR pos2 = {-200, -500, 400};
    SVECTOR pos3 = {0, -500, 0};
    SVECTOR pos4 = {0, 0, 0};
    SVECTOR size1 = {500, 400, 800};
    SVECTOR size2 = {3000, 2000, 3000};
    SVECTOR size3 = {1000, 2000, 1000};
    SVECTOR size4 = {1500, 2000, 1500};
    SVECTOR size5 = {2000, 2000, 2000};
    SVECTOR force = {5, 0, 50};
    TARGET *target;

    if (work->field_7D8 != 0)
    {
        return 0;
    }

    DG_SetPos2(&work->control.mov, &work->control.rot);

    target = &work->field_8C8;
    if (mode == 5)
    {
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size2);
    }
    else if (mode == 6)
    {
        switch (GM_GameLevel)
        {
        case 1:
            GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size4);
            break;
        case 2:
        case 3:
            GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size5);
            break;
        default:
            GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size3);
            break;
        }
    }
    else
    {
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size1);
    }

    DG_RotVector(&force, &vec, 1);

    switch (mode)
    {
    case 0:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->damage[2], 1, &vec);
        DG_PutVector(&pos1, &vec, 1);
        break;
    case 1:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->damage[2], 1, &vec);
        DG_PutVector(&pos2, &vec, 1);
        break;
    case 2:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->damage[4], 1, &vec);
        DG_PutVector(&pos3, &vec, 1);
        break;
    case 3:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->damage[3], 1, &vec);
        DG_PutVector(&pos1, &vec, 1);
        break;
    case 4:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->damage[3], 1, &vec);
        DG_PutVector(&pos2, &vec, 1);
        break;
    case 5:
    case 6:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->damage[5], 1, &vec);
        DG_PutVector(&pos4, &vec, 1);
        break;
    default:
        GM_SetPowerTarget(target, POWER_ONCE, 2, 5, 1, &vec);
        DG_PutVector(&pos2, &vec, 1);
        break;
    }

    GM_MoveTarget(target, &vec);
    return GM_PowerTarget(target);
}

int s08b_bunsin2_800C9978(OBJECT *body)
{
    if ((GV_Time & 7) == 0)
    {
        switch (GV_RandU(8))
        {
        case 0:
            NewPlasma(body, 3, 1, 4, 0, 1000);
            return 1;
        case 1:
            NewPlasma(body, 5, 6, 4, 0, 1000);
            return 1;
        case 2:
            NewPlasma(body, 7, 8, 4, 0, 1000);
            break;
        case 3:
            NewPlasma(body, 8, 9, 4, 0, 1000);
            break;
        case 4:
            NewPlasma(body, 0, 5, 4, 0, 1000);
            break;
        case 5:
        case 6:
        case 7:
            break;
        }
    }
    return 0;
}
int s08b_bunsin2_800C9A58(OBJECT *parent)
{
    if ((GV_Time & 3) == 0)
    {
        NewPlasma(parent, 6, 0, 4, 4, 1000);
        NewPlasma(parent, 1, 9, 4, 4, 1000);
        NewPlasma(parent, 5, 4, 4, 4, 1000);
        NewPlasma(parent, 0, 15, 4, 4, 1000);
        NewPlasma(parent, 10, 12, 4, 4, 1000);
        return 1;
    }

    return 0;
}
void s08b_bunsin2_800C9B38(Work *work, int first)
{
    work->target->class |= TARGET_FLAG;

    if (first == 0)
    {
        work->motion = 0;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[0], 0, 4);
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (s08b_bunsin2_800C9120(work) != 0)
        {
            GM_ConfigObjectOverride(&work->body, s08b_dword_800C33A0[0], 0, 4, 0);
            work->action2 = 0;
            work->time2 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
        else if (work->dir >= 0)
        {
            work->action = s08b_bunsin2_800C9C74;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
    }
}
int s08b_bunsin2_800C9BF8(SVECTOR *pos)
{
    if ((unsigned int)((unsigned short)pos->vx - 5001) < 749 && pos->vz >= -499 && pos->vz < 6000)
    {
        return 1;
    }

    if ((unsigned short)(pos->vx + 3249) < 5749)
    {
        if (pos->vz >= -249)
        {
            if (pos->vz < 250)
            {
                return 1;
            }
        }
    }

    return 0;
}
void s08b_bunsin2_800C9C74(Work *work, int time)
{
    CONTROL *control;
    int      turn;

    if (work->field_19B8 != 3)
    {
        work->target->class |= TARGET_FLAG;
    }
    turn = work->dir;
    control = &work->control;
    if (time == 0)
    {
        switch (work->field_19B8)
        {
        case 1:
            if (work->field_8C0 == 1)
            {
                work->motion = 2;
                GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[2], 0, 4);
            }
            else
            {
                work->motion = 1;
                GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[1], 0, 4);
            }
            break;
        case 0:
            work->motion = 3;
            GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[3], 0, 4);
            break;
        case 2:
            work->motion = 8;
            GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[8], 0, 4);
            break;
        case 3:
            work->motion = 4;
            GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[4], 0, 4);
            break;
        }
    }
    switch (work->motion)
    {
    case 3:
        if (work->field_19B8 == 1)
        {
            if (work->field_8C0 == 1)
            {
                work->motion = 2;
                GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[2], 0, 4);
            }
            else
            {
                work->motion = 1;
                GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[1], 0, 4);
            }
        }
        else if (work->field_19B8 == 2)
        {
            work->motion = 8;
            GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[8], 0, 4);
        }
        break;
    case 1:
    case 2:
        if (work->field_19B8 == 0)
        {
            work->motion = 3;
            GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[3], 0, 4);
        }
        else if (work->field_19B8 == 2)
        {
            work->motion = 8;
            GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[8], 0, 4);
        }
        break;
    case 8:
        if (work->field_19B8 == 0)
        {
            work->motion = 3;
            GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[3], 0, 4);
        }
        else if (work->field_19B8 == 1)
        {
            work->motion = 1;
            GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[1], 0, 4);
        }
        break;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (s08b_bunsin2_800C9120(work) != 0)
        {
            GM_ConfigObjectOverride(&work->body, s08b_dword_800C33A0[0], 0, 4, 0);
            work->action2 = 0;
            work->time2 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
        else if (turn < 0)
        {
            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            GM_ConfigObjectOverride(&work->body, s08b_dword_800C33A0[0], 0, 4, 0);
            work->action2 = 0;
            work->time2 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
        else
        {
            if (work->body.objs->bound_mode == 0)
            {
                control->rot.vy = turn;
            }
            control->turn.vy = turn;
            turn = 1;
            if (s08b_bunsin2_800C9BF8(&control->mov) == 0)
            {
                work->sphere_mode = turn;
            }
        }
    }
}

void s08b_bunsin2_800C9F74(Work *work, int time)
{
    CONTROL *control;
    int      frame;
    int      v;

    control = &work->control;
    v = work->dir;
    frame = work->m_ctrl.info1.frame;

    if (time == 0)
    {
        work->motion = 5;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[5], 0, 4);
        work->origin = work->control.mov;
        control->turn.vy = v;
        printf(" jumpf ctrl turn vy =%d \n", control->turn.vy);
    }
    v = 26;
    if (time == v)
    {
        GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
        s08b_bunsin2_800C8FF8(work);
    }
    if (time == 13)
    {
        GM_SeSetMode(&control->mov, SE_P_SWING1, GM_SEMODE_BOMB);
    }
    if (time >= 8)
    {
        work->bunsin_state = 1;
    }
    if (work->body.is_end)
    {
        work->action = s08b_bunsin2_800C9B38;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->actend = 1;
        return;
    }
    if (frame >= 7 && frame < 26)
    {
        control->step.vx = (work->target_pos.vx - work->origin.vx) / 18;
        control->step.vz = (work->target_pos.vz - work->origin.vz) / 18;
        control->mov.vy = work->body.height;
        control->seg_flag = 4;
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
        control->mov.vy = work->body.height;
        control->seg_flag = 4;
    }
}
void s08b_bunsin2_800CA11C(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      frame = work->m_ctrl.info1.frame;

    work->bunsin_state = 1;

    if (time == 0)
    {
        work->motion = 7;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[7], 0, 4);
        work->origin = control->mov;
    }

    if (time == 18)
    {
        GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
        s08b_bunsin2_800C8FF8(work);
    }

    if (time == 8)
    {
        GM_SeSetMode(&control->mov, SE_P_SWING1, GM_SEMODE_BOMB);
    }

    if (work->body.is_end != 0)
    {
        work->action = s08b_bunsin2_800C9B38;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->actend = 1;
        return;
    }

    if ((unsigned int)(frame - 7) < 19)
    {
        control->step.vx = (work->target_pos.vx - work->origin.vx) / 18;
        control->step.vz = (work->target_pos.vz - work->origin.vz) / 18;
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
    }

    control->mov.vy = work->body.height;
    control->seg_flag = 4;
}
void s08b_bunsin2_800CA298(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      frame = work->m_ctrl.info1.frame;

    work->bunsin_state = 1;

    if (time == 0)
    {
        work->motion = 6;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[6], 0, 4);
        work->origin = control->mov;
    }

    if (time == 18)
    {
        GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
        s08b_bunsin2_800C8FF8(work);
    }

    if (time == 8)
    {
        GM_SeSetMode(&control->mov, SE_P_SWING1, GM_SEMODE_BOMB);
    }

    if (work->body.is_end != 0)
    {
        work->action = s08b_bunsin2_800C9B38;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->actend = 1;
        return;
    }

    if ((unsigned int)(frame - 7) < 19)
    {
        control->step.vx = (work->target_pos.vx - work->origin.vx) / 18;
        control->step.vz = (work->target_pos.vz - work->origin.vz) / 18;
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
    }

    control->mov.vy = work->body.height;
    control->seg_flag = 4;
}
void s08b_bunsin2_800CA414(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      frame = work->m_ctrl.info1.frame;

    work->bunsin_state = 1;

    if (time == 0)
    {
        work->motion = 20;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[20], 0, 4);
        work->origin = control->mov;
    }

    if (time == 17)
    {
        GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
        s08b_bunsin2_800C8FF8(work);
    }

    if (time == 40)
    {
        GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
        s08b_bunsin2_800C8FF8(work);
    }

    if (time == 17)
    {
        GM_SeSetMode(&control->mov, 182, GM_SEMODE_BOMB);
    }

    if (time == 8)
    {
        GM_SeSetMode(&control->mov, SE_P_SWING1, GM_SEMODE_BOMB);
    }
    else if (time == 28)
    {
        GM_SeSetMode(&control->mov, SE_P_SWING1, GM_SEMODE_BOMB);
    }

    if (work->body.is_end != 0)
    {
        work->action = s08b_bunsin2_800C9B38;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->actend = 1;
        return;
    }

    if (frame >= 7 && frame < 26)
    {
        control->step.vx = (work->target_pos.vx - work->origin.vx) / 18;
        control->step.vz = (work->target_pos.vz - work->origin.vz) / 18;
        control->mov.vy = work->body.height;
        control->seg_flag = 4;
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
        control->mov.vy = work->body.height;
        control->seg_flag = 4;
    }
}
void s08b_bunsin2_800CA5D8(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      angle = work->dir;

    if (time == 0)
    {
        work->motion = 5;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[5], 0, 4);
        work->origin = control->mov;
        control->turn.vy = angle;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (time == 7)
        {
            GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
        }

        if (time == 70)
        {
            GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
            s08b_bunsin2_800C8FF8(work);
        }

        if (time == 13 || time == 60)
        {
            GM_SeSetMode(&control->mov, 187, GM_SEMODE_BOMB);
        }

        if (time == 79)
        {
            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->actend = 1;
            return;
        }

        if (work->body.is_end != 0)
        {
            work->body.is_end = 0;
        }

        if ((unsigned int)(time - 7) < 62)
        {
            work->katana_state = 0;
            work->flags |= NINJA_FLAG_CLOAK;

            if (time == 9)
            {
                work->body.objs->flag |= DG_FLAG_INVISIBLE;
                work->shadow_prim->type |= DG_PRIM_INVISIBLE;
            }

            if (time == 65)
            {
                work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
                work->shadow_prim->type &= ~DG_PRIM_INVISIBLE;
            }
        }

        if (time == 39)
        {
            control->mov.vx = work->target_pos.vx;
            control->mov.vz = work->target_pos.vz;
        }

        if ((unsigned int)(time - 7) < 9 || (unsigned int)(time - 56) < 10)
        {
            control->mov.vy = control->levels[0] + work->body.height * 2;
        }
        else if ((unsigned int)(time - 16) < 40)
        {
            control->mov.vy = 6000;
            control->step.vy = 0;
        }
        else
        {
            control->mov.vy = work->body.height + control->levels[0];
        }

        if (time >= 67)
        {
            work->target->class |= TARGET_FLAG;
        }

        control->step.vx = 0;
        control->step.vz = 0;
    }
}
void s08b_bunsin2_800CA858(Work *work, int time)
{
    CONTROL *control = &work->control;

    work->bunsin_state = 1;

    if (time == 0)
    {
        work->motion = 5;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[5], 0, 4);
        work->origin = work->control.mov;
    }

    if (time == 7)
    {
        GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
    }

    if (time == 26)
    {
        GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
        s08b_bunsin2_800C8FF8(work);
    }

    if (time == 13)
    {
        GM_SeSetMode(&control->mov, 187, GM_SEMODE_BOMB);
    }

    if (time == 39)
    {
        work->actend = 1;
        work->action = s08b_bunsin2_800C9B38;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (work->body.is_end != 0)
    {
        work->body.is_end = 0;
    }

    if ((unsigned int)(time - 7) < 22)
    {
        work->flags |= NINJA_FLAG_CLOAK;

        if (time == 9)
        {
            work->body.objs->flag |= DG_FLAG_INVISIBLE;
            work->shadow_prim->type |= DG_PRIM_INVISIBLE;
        }

        if (time == 25)
        {
            work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
            work->shadow_prim->type &= ~DG_PRIM_INVISIBLE;
        }
    }

    if (time == 15)
    {
        control->mov.vx = work->target_pos.vx;
        control->mov.vz = work->target_pos.vz;
    }

    if ((unsigned int)(time - 9) < 17)
    {
        control->mov.vy = control->levels[0] + work->body.height * 2;
    }
    else
    {
        control->mov.vy = work->body.height + control->levels[0];
    }

    control->step.vx = 0;
    control->step.vz = 0;
}
void s08b_bunsin2_800CAA78(Work *work, int first)
{
    CONTROL *control = &work->control;
    int      damage;

    if (first == 0)
    {
        work->motion = 8;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[8], 0, 4);
    }

    if (work->dir >= 0)
    {
        control->turn.vy = work->dir;
    }

    damage = s08b_bunsin2_800C9514(work);
    if (damage > 0)
    {
        if (damage < 5)
        {
            if (damage >= 3)
            {
                GM_SeSetMode(&control->mov, 189, GM_SEMODE_BOMB);
            }
        }
    }

    if (work->command != 7)
    {
        work->action = s08b_bunsin2_800C9B38;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }

    work->target->class |= TARGET_FLAG;
}
void s08b_bunsin2_800CAB50(Work *work, int first)
{
    CONTROL *control = &work->control;

    work->target->class |= TARGET_FLAG;

    if (first == 0)
    {
        work->motion = 9;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[9], 0, 4);
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (work->dir >= 0)
        {
            control->turn.vy = work->dir;
        }

        if (work->command != 8)
        {
            if (s08b_bunsin2_800C9120(work) != 0)
            {
                GM_ConfigObjectOverride(&work->body, s08b_dword_800C33A0[0], 0, 4, 0);
                work->action2 = 0;
                work->time2 = 0;
            }
            else
            {
                work->action = s08b_bunsin2_800C9B38;
                work->time = 0;
            }

            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
    }
}
void s08b_bunsin2_800CAC3C(Work *work, int first)
{
    CONTROL *control = &work->control;

    work->target->class |= TARGET_FLAG;

    if (first == 0)
    {
        work->motion = 8;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[8], 0, 4);
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (work->dir >= 0)
        {
            control->turn.vy = work->dir;
        }

        if (work->command != 9)
        {
            if (s08b_bunsin2_800C9120(work) != 0)
            {
                GM_ConfigObjectOverride(&work->body, s08b_dword_800C33A0[0], 0, 4, 0);
                work->action2 = 0;
                work->time2 = 0;
            }
            else
            {
                work->action = s08b_bunsin2_800C9B38;
                work->time = 0;
            }

            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
    }
}
void s08b_bunsin2_800CAD28(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 31;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[31], 0, 4);
    }

    work->katana_state = 2;

    if ((unsigned int)(time - 1) < 6 || (unsigned int)(time - 20) < 16 || (unsigned int)(time - 101) < 5)
    {
        work->bunsin_state = 1;
    }

    if (time == 22 || time == 30 || time == 100)
    {
        GM_SeSet2(0, 63, 180);
    }

    if (s08b_bunsin2_800C9120(work) == 0 && work->body.is_end != 0)
    {
        work->action = s08b_bunsin2_800C9B38;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s08b_bunsin2_800CAE14(Work *work, int time)
{
    CONTROL *control = &work->control;

    work->bunsin_state = 1;

    if (time == 0)
    {
        work->motion = 30;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[30], 0, 4);
        GM_SeSet2(0, 63, 180);
    }

    if (time == 90)
    {
        work->motion = 0;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[0], 0, 15);
    }

    if (work->dir >= 0)
    {
        control->turn.vy = work->dir;
    }

    if ((unsigned int)(time - 21) < 13 || (unsigned int)(time - 57) < 13)
    {
        work->bunsin_state = 1;
    }

    if (time == 20)
    {
        GM_SeSet2(0, 63, 180);
    }

    if (time == 33)
    {
        GM_SeSet2(0, 63, 179);
        work->field_8C0 = 1;
    }

    if (time < 33)
    {
        work->katana_state = 2;
    }

    if (s08b_bunsin2_800C9120(work) == 0 && time == 104)
    {
        work->action = s08b_bunsin2_800C9B38;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s08b_bunsin2_800CAF6C(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        work->motion = 27;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[27], 0, 4);
    }

    if (work->command == 22)
    {
        control->step.vx = 0;
        control->step.vz = 0;
    }
    else if (s08b_bunsin2_800C9120(work) == 0)
    {
        work->action = s08b_bunsin2_800C9B38;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        control->step.vx = 0;
        control->step.vz = 0;
    }
}
void s08b_bunsin2_800CAFF8(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        work->motion = 28;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[28], 0, 4);
    }

    work->field_1A00 = 1;

    if (work->command != 23)
    {
        if (s08b_bunsin2_800C9120(work) == 0)
        {
            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
        work->target->class |= TARGET_FLAG;
    }
}
void s08b_bunsin2_800CB0A8(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        work->motion = 29;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[29], 0, 4);
    }

    work->field_1A00 = 1;

    if (work->command != 24)
    {
        if (s08b_bunsin2_800C9120(work) == 0)
        {
            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
        work->target->class |= TARGET_FLAG;
    }
}
void s08b_bunsin2_800CB158(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        work->motion = 32;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[32], 0, 4);
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        work->field_1A00 = 1;

        if (work->command == 26)
        {
            control->step.vx = 0;
            control->step.vz = 0;
            work->target->class |= TARGET_FLAG;
        }
        else if (s08b_bunsin2_800C9120(work) == 0)
        {
            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            control->step.vx = 0;
            control->step.vz = 0;
            work->target->class |= TARGET_FLAG;
        }
    }
}
void s08b_bunsin2_800CB210(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        work->motion = 27;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[27], 0, 4);
    }

    work->field_1A00 = 1;

    if (work->command == 27)
    {
        control->step.vx = 0;
        control->step.vz = 0;
    }
    else if (s08b_bunsin2_800C9120(work) == 0)
    {
        work->field_19F0 = 30;
        work->action = s08b_bunsin2_800C9B38;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        control->step.vx = 0;
        control->step.vz = 0;
    }
}
void s08b_bunsin2_800CB2AC(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        work->motion = 34;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[34], 0, 4);
        s08b_bunsin2_800C9588(work, 5);
        s08b_bunsin2_800C908C(work);
    }

    if ((time & 3) == 0)
    {
        GM_SeSetMode(&control->mov, 183, GM_SEMODE_BOMB);
        s08b_bunsin2_800C8F0C(work);
    }

    work->field_1A00 = 2;

    if (work->command != 28)
    {
        if (s08b_bunsin2_800C9120(work) != 0)
        {
            return;
        }

        work->action = s08b_bunsin2_800C9B38;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }

    s08b_bunsin2_800C9588(work, 6);
    control->step.vx = 0;
    control->step.vz = 0;
}
void s08b_bunsin2_800CB38C(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        work->motion = 35;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[35], 0, 4);
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        work->field_1A00 = 1;

        if (work->command == 30)
        {
            control->step.vx = 0;
            control->step.vz = 0;
            work->target->class |= TARGET_FLAG;
        }
        else if (s08b_bunsin2_800C9120(work) == 0)
        {
            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            control->step.vx = 0;
            control->step.vz = 0;
            work->target->class |= TARGET_FLAG;
        }
    }
}
void s08b_bunsin2_800CB444(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        work->motion = 34;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[34], 0, 4);
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if ((time & 3) == 0)
        {
            GM_SeSetMode(&control->mov, 183, GM_SEMODE_BOMB);
            s08b_bunsin2_800C8F0C(work);
        }

        if (work->command != 29)
        {
            if (s08b_bunsin2_800C9120(work) != 0)
            {
                return;
            }

            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }

        s08b_bunsin2_800C9588(work, 6);
        control->step.vx = 0;
        control->step.vz = 0;
        work->target->class |= TARGET_FLAG;
    }
}
void s08b_bunsin2_800CB52C(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      result = 0;

    work->katana_state = 2;

    if (time == 0)
    {
        work->motion = 10;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[10], 0, 4);
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
        work->field_1B26 = 1;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (time == 3)
        {
            GM_SeSetMode(&control->mov, SE_HIZA01, GM_SEMODE_BOMB);
        }

        if (time == 5)
        {
            GM_SeSetMode(&control->mov, 180, GM_SEMODE_BOMB);
        }

        if (time == 16)
        {
            GM_SeSetMode(&control->mov, SE_HIZA01, GM_SEMODE_BOMB);
        }

        if ((unsigned int)(time - 5) < 15)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 0);
        }

        if (result != 0 && work->field_1B26 != 0)
        {
            GM_SeSetMode(&control->mov, 177, GM_SEMODE_BOMB);
            work->field_1B26 = 0;
        }

        if (work->body.is_end != 0)
        {
            if (work->field_8C0 == 1)
            {
                GM_SeSet2(0, 63, 179);
            }

            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->actend = 1;
            return;
        }

        work->target->class |= TARGET_FLAG;

        switch (GM_GameLevel)
        {
        case GM_LEVEL_NORMAL:
            control->step.vx *= 2;
            control->step.vz *= 2;
            break;

        case GM_LEVEL_HARD:
            control->step.vx = control->step.vx * 3 / 2;
            control->step.vz = control->step.vz * 3 / 2;
            if ((time & 3) == 0)
            {
                control->turn.vy = work->player_dir;
            }
            break;

        case GM_LEVEL_EXTREME:
            control->step.vx *= 2;
            control->step.vz *= 2;
            control->turn.vy = work->player_dir;
            break;
        }
    }
}
void s08b_bunsin2_800CB7A0(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      result = 0;

    work->katana_state = 2;

    if (time == 0)
    {
        work->motion = 11;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[11], 0, 4);
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
        work->field_1B26 = 1;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (time == 6 || time == 17)
        {
            GM_SeSetMode(&control->mov, 180, GM_SEMODE_BOMB);
        }

        if ((unsigned int)(time - 7) < 23)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 0);
        }

        if (result != 0 && work->field_1B26 != 0)
        {
            GM_SeSetMode(&work->control.mov, 177, GM_SEMODE_BOMB);
            work->field_1B26 = 0;
        }

        if (work->body.is_end != 0)
        {
            if (work->field_8C0 == 1)
            {
                GM_SeSet2(0, 63, 179);
            }

            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->actend = 1;
        }
        else
        {
            work->target->class |= TARGET_FLAG;
        }
    }
}
void s08b_bunsin2_800CB914(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      result = 0;

    work->target->class |= TARGET_FLAG;

    if (time == 0)
    {
        work->motion = 12;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[12], 0, 4);
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
        work->field_1B26 = 1;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (time == 12 || time == 38 || time == 56)
        {
            GM_SeSetMode(&work->control.mov, SE_P_SWING1, GM_SEMODE_BOMB);
        }

        if ((unsigned int)(time - 13) < 5)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 3);
        }

        if ((unsigned int)(time - 39) < 3)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 3);
        }

        if ((unsigned int)(time - 57) < 3)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 4);
        }

        if (result != 0 && work->field_1B26 != 0)
        {
            GM_SeSetMode(&work->control.mov, SE_PUNCHIT1, GM_SEMODE_BOMB);
            work->field_1B26 = 0;
        }

        if (work->body.is_end != 0)
        {
            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->actend = 1;
        }
    }
}
void s08b_bunsin2_800CBAA4(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      result = 0;

    if (time == 0)
    {
        work->motion = 13;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[13], 0, 4);
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
        work->field_1B26 = 1;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (time == 13 || time == 21 || time == 34)
        {
            GM_SeSetMode(&work->control.mov, SE_P_SWING1, GM_SEMODE_BOMB);
        }

        if ((unsigned int)(time - 14) < 5)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 3);
        }

        if ((unsigned int)(time - 22) < 18)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 3);
        }

        if (result != 0 && work->field_1B26 != 0)
        {
            GM_SeSetMode(&work->control.mov, SE_PUNCHIT1, GM_SEMODE_BOMB);
            work->field_1B26 = 0;
        }

        if (work->body.is_end != 0)
        {
            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->actend = 1;
            return;
        }

        work->target->class |= TARGET_FLAG;

        switch (GM_GameLevel)
        {
        case GM_LEVEL_NORMAL:
            control->step.vx *= 2;
            control->step.vz *= 2;
            break;

        case GM_LEVEL_HARD:
            control->step.vx = control->step.vx * 3 / 2;
            control->step.vz = control->step.vz * 3 / 2;
            if ((time & 3) == 0)
            {
                control->turn.vy = work->player_dir;
            }
            break;

        case GM_LEVEL_EXTREME:
            control->step.vx *= 2;
            control->step.vz *= 2;
            control->turn.vy = work->player_dir;
            break;
        }
    }
}
void s08b_bunsin2_800CBCEC(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      result = 0;

    if (time == 0)
    {
        work->motion = 14;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[14], 0, 4);
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
        work->field_1B26 = 1;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (time == 13)
        {
            GM_SeSetMode(&control->mov, SE_P_SWING1, GM_SEMODE_BOMB);
        }

        if ((unsigned int)(time - 14) < 7)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 0);
        }

        if (result != 0 && work->field_1B26 != 0)
        {
            GM_SeSetMode(&control->mov, SE_PUNCHIT1, GM_SEMODE_BOMB);
            work->field_1B26 = 0;
        }

        if (work->body.is_end != 0)
        {
            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->actend = 1;
            return;
        }

        work->target->class |= TARGET_FLAG;
    }
}
void s08b_bunsin2_800CBE30(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      result = 0;

    if (time == 0)
    {
        work->motion = 15;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[15], 0, 4);
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
        work->field_1B26 = 1;
    }

    if (time == 6)
    {
        GM_SeSetMode(&control->mov, 182, GM_SEMODE_BOMB);
    }

    if (time == 10)
    {
        GM_SeSetMode(&control->mov, SE_K_SWING1, GM_SEMODE_BOMB);
    }

    if (time == 24)
    {
        GM_SeSetMode(&control->mov, 188, GM_SEMODE_BOMB);
    }

    if ((unsigned int)(time - 11) < 17)
    {
        result = s08b_bunsin2_800C9588(work, 0);
        work->bunsin_state = 1;
    }

    if (result != 0 && work->field_1B26 != 0)
    {
        GM_SeSetMode(&control->mov, SE_PUNCHIT1, GM_SEMODE_BOMB);
        work->field_1B26 = 0;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (work->body.is_end != 0)
        {
            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->actend = 1;
            return;
        }

        work->target->class |= TARGET_FLAG;

        switch (GM_GameLevel)
        {
        case GM_LEVEL_NORMAL:
            control->step.vx *= 2;
            control->step.vz *= 2;
            break;

        case GM_LEVEL_HARD:
            control->step.vx = control->step.vx * 3 / 2;
            control->step.vz = control->step.vz * 3 / 2;
            if ((time & 3) == 0)
            {
                control->turn.vy = work->player_dir;
            }
            break;

        case GM_LEVEL_EXTREME:
            control->step.vx *= 2;
            control->step.vz *= 2;
            control->turn.vy = work->player_dir;
            break;
        }
    }
}
void s08b_bunsin2_800CC080(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      result = 0;
    int      frame = work->m_ctrl.info1.frame;
    int      limit;
    unsigned short angle;

    if (time == 0)
    {
        work->motion = 16;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[16], 0, 4);
        work->origin = control->mov;
        angle = work->player_dir;
        control->rot.vy = angle;
        control->turn.vy = angle;
        work->field_1B26 = 1;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        limit = 60;
        if (GM_GameLevel != GM_LEVEL_NORMAL)
        {
            limit = 100;
            if (GM_GameLevel > GM_LEVEL_EASY)
            {
                if (GM_GameLevel < GM_LEVEL_EXTREME + 1)
                {
                    limit = 50;
                }
            }
        }

        if (work->body.is_end != 0 || limit < time)
        {
            work->actend = 1;
            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            return;
        }

        if (time == 10)
        {
            GM_SeSetMode(&work->control.mov, 187, GM_SEMODE_BOMB);
        }

        if (time == 39)
        {
            GM_SeSetMode(&work->control.mov, SE_K_SWING1, GM_SEMODE_BOMB);
        }

        if (time == 41)
        {
            GM_SeSetMode(&work->control.mov, 188, GM_SEMODE_BOMB);
            s08b_bunsin2_800C908C(work);
        }

        if ((unsigned int)(time - 21) < 22)
        {
            work->bunsin_state = 1;
        }

        if ((unsigned int)(time - 31) < 12)
        {
            result = s08b_bunsin2_800C9588(work, 2);
        }

        if (result != 0)
        {
            if (work->field_1B26 != 0)
            {
                GM_SeSetMode(&work->control.mov, SE_KICKHIT1, GM_SEMODE_BOMB);
                work->field_1B26 = 0;
            }
        }

        if ((unsigned int)(frame - 7) < 19)
        {
            control->step.vx = (GM_PlayerPosition.vx - work->origin.vx) / 18;
            control->step.vz = (GM_PlayerPosition.vz - work->origin.vz) / 18;
        }
        else
        {
            if (frame != 26)
            {
                work->target->class |= TARGET_FLAG;
            }

            control->step.vx = 0;
            control->step.vz = 0;
        }

        control->mov.vy = work->body.height;
    }
}
void s08b_bunsin2_800CC2F8(Work *work, int time)
{
    CONTROL *control = &work->control;
    int      result;

    if (time == 0)
    {
        work->motion = 17;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[17], 0, 4);
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
        work->field_1B26 = 1;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (time == 16)
        {
            GM_SeSetMode(&control->mov, SE_P_SWING1, GM_SEMODE_BOMB);
        }

        result = 0;
        if ((unsigned int)(time - 18) < 5)
        {
            work->bunsin_state = 1;
            result = s08b_bunsin2_800C9588(work, 0);
        }

        if (result != 0 && work->field_1B26 != 0)
        {
            GM_SeSetMode(&control->mov, SE_PUNCHIT1, GM_SEMODE_BOMB);
            work->field_1B26 = 0;
        }

        if (work->body.is_end != 0)
        {
            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->actend = 1;
            return;
        }

        work->target->class |= TARGET_FLAG;
    }
}
void s08b_bunsin2_800CC434(Work *work, int time)
{
    CONTROL *control = &work->control;
    MATRIX   mat;

    if (time == 0)
    {
        work->motion = 33;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[33], 0, 4);
    }

    work->bunsin_state = 1;

    if (time < 150)
    {
        DG_SetPos(&work->body.objs->objs[4].world);
        DG_RotatePos(&s08b_dword_800C33F0);
        ReadRotMatrix(&mat);
        NewBullet2(&mat, 2, 1, 0, 50, 3, 10000, 750);
        GM_SeSetMode(&control->mov, SE_SHOT_M02, GM_SEMODE_BOMB);
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (time >= 181)
        {
            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->actend = 1;
            return;
        }

        work->target->class |= TARGET_FLAG;
        control->step.vx = 0;
        control->step.vz = 0;
        control->rot.vy += 0x80;
        control->turn.vy += 128;
    }
}
void s08b_bunsin2_800CC578(Work *work, int time)
{
    CONTROL *control = &work->control;
    TARGET  *target;
    OBJECT  *body;
    int      rnd;
    int      arg2;

    work->bunsin_state = 1;

    if (s08b_bunsin2_800C9548(work) != 0)
    {
        work->combo++;
        return;
    }

    target = work->target;

    if (time == 0)
    {
        work->life -= work->damage[0];
        fprintf(1, "Punch Damage life = %d combo %d\n", work->life, work->combo);

        body = &work->body;
        work->motion = 18;
        GM_ConfigObjectAction(body, s08b_dword_800C33A0[18], 0, 4);
        GM_SeSetMode(&control->mov, SE_V_ENE_UNUSED10, GM_SEMODE_BOMB);

        if (target->a_mode != 1)
        {
            GM_SeSetMode(&control->mov, SE_PUNCHIT1, GM_SEMODE_BOMB);
        }

        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;

        rnd = GV_RandU(16);
        arg2 = rnd + 2;
        if (arg2 >= 16)
        {
            arg2 = rnd - 14;
        }

        NewPlasma(body, rnd, arg2, 4, 0, 0);
    }

    if (work->body.is_end != 0)
    {
        work->actend = 1;
        work->field_19F0 = 30;
        work->combo = 0;
        work->action = s08b_bunsin2_800C9B38;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }

    if (work->combo < 2)
    {
        if (time < 10)
        {
            work->target->class |= TARGET_FLAG;
        }
    }
}
void s08b_bunsin2_800CC71C(Work *work, int time)
{
    CONTROL *control = &work->control;

    if (time == 0)
    {
        work->motion = 19;
        work->life -= work->damage[1];
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[19], 0, 4);
        GM_SeSetMode(&control->mov, SE_V_ENE_FOOTPRINTS, GM_SEMODE_BOMB);
        GM_SeSetMode(&control->mov, SE_PUNCHIT1, GM_SEMODE_BOMB);
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
    }

    if (work->body.is_end != 0)
    {
        work->actend = 1;
        work->field_19F0 = 30;
        work->combo = 0;
        work->action = s08b_bunsin2_800C9B38;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s08b_bunsin2_800CC7EC(Work *work, int time)
{
    TARGET *target = work->target;

    if (time == 0)
    {
        work->motion = 21;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[21], 0, 4);
    }

    work->bunsin_state = 1;

    if (time == 30)
    {
        GM_SeSetMode(&work->control.mov, 181, GM_SEMODE_BOMB);
    }

    if (time == 36)
    {
        GM_SeSetMode(&work->control.mov, 182, GM_SEMODE_BOMB);
    }

    if (time == 60)
    {
        GM_SeSetMode(&work->control.mov, 188, GM_SEMODE_BOMB);
        s08b_bunsin2_800C8FF8(work);
    }

    if (work->body.is_end != 0)
    {
        work->action = s08b_bunsin2_800C9B38;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->actend = 1;
    }

    if (time < 24)
    {
        work->control.turn = *target->field_1C;
    }
}
void s08b_bunsin2_800CC90C(Work *work, int time)
{
    TARGET *target = work->target;

    if (time == 0)
    {
        work->motion = 22;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[22], 0, 4);
    }

    if (time == 24)
    {
        GM_SeSetMode(&work->control.mov, SE_DOWN0002, GM_SEMODE_BOMB);
    }

    if (time == 30)
    {
        work->motion = 38;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[38], 0, 4);
    }

    if (time == 60)
    {
        work->motion = 39;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[39], 0, 4);
    }

    if (time >= 61)
    {
        if (work->body.is_end != 0)
        {
            work->action = s08b_bunsin2_800C9B38;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->actend = 1;
        }
    }

    if (time < 24)
    {
        work->control.turn = *target->field_1C;
    }
}
void s08b_bunsin2_800CCA4C(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 26;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[26], 0, 4);
    }

    if (time == 60)
    {
        GM_SeSetMode(&work->control.mov, SE_DOWN0002, GM_SEMODE_BOMB);
    }

    if (s08b_bunsin2_800C9120(work) == 0 && work->body.is_end != 0)
    {
        work->actend = 1;
        work->action = s08b_bunsin2_800C9B38;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s08b_bunsin2_800CCAF0(Work *work, int time)
{
    CONTROL *control = &work->control;
    TARGET  *target;
    int      state;

    work->target->class |= TARGET_FLAG;
    work->bunsin_state = 1;
    work->katana_state = 2;

    target = work->target;
    work->flags &= ~NINJA_FLAG_CLOAK;

    if (time == 0)
    {
        GM_SeSetMode(&control->mov, 189, GM_SEMODE_BOMB);
        s08b_bunsin2_800CD544(work, 4);

        target->damage = 0;
        target->damaged = 0;
        target->vital = 30;

        if (GV_Time & 1)
        {
            work->motion = 23;
            GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[23], 0, 0);
        }
        else
        {
            work->motion = 24;
            GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[24], 0, 0);
        }
    }

    state = work->motion;

    if (target->damaged & TARGET_POWER)
    {
        target->force = DG_ZeroVector;
        target->vital = 30;
        target->damage = 0;
        target->damaged = 0;

        if (target->a_mode == 1)
        {
            GM_SeSetMode(&work->control.mov, 189, GM_SEMODE_BOMB);
        }
        else
        {
            GM_SeSetMode(&work->control.mov, 180, GM_SEMODE_BOMB);
        }

        s08b_bunsin2_800CD544(work, 4);

        if (state == 23)
        {
            work->motion = 24;
            GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[24], 0, 0);
        }
        else if (state == 24)
        {
            work->motion = 25;
            GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[25], 0, 0);
        }
        else
        {
            work->motion = 23;
            GM_ConfigObjectAction(&work->body, s08b_dword_800C33A0[23], 0, 0);
        }
    }

    if (work->body.is_end != 0)
    {
        work->actend = 1;
        s08b_bunsin2_800CD914(work, 3);
        work->action = s08b_bunsin2_800C9B38;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_SeSetMode(&work->control.mov, SE_NINJA02, GM_SEMODE_BOMB);
    }

    control->rot.vy = work->player_dir;
    control->turn.vy = work->player_dir;
}

void s08b_bunsin2_800CCD18(Work *work)
{
    sna_act_helper2_helper2_80033054(work->control.name, &work->adjust[6]);
}

void s08b_bunsin2_800CCD40(Work *work)
{
    work->tenmetu_force = 0;
    work->tenmetu_force = jimctrl_helper_80037F68(work->control.name) & 0xFF;
}

void s08b_bunsin2_800CCD74(Work *work)
{
    if (work->katana_state == 0)
    {
        DG_InvisibleObjs(work->weapon.objs);
    }
    else
    {
        DG_VisibleObjs(work->weapon.objs);
    }
}

void s08b_bunsin2_800CCDBC(Work *work)
{
    if (work->field_19F0 > 0)
    {
        if (work->field_19F0 & 2)
        {
            work->body.objs->flag |= DG_FLAG_INVISIBLE;
        }
        else
        {
            work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
        }
        work->target->class = TARGET_AVAIL;
        work->field_19F0 = work->field_19F0 - 1;
    }
    else
    {
        work->field_19F0 = 0;
    }
}
void s08b_bunsin2_800CCE34(Work *work)
{
    if (work->flags & NINJA_FLAG_CLOAK)
    {
        if (GM_GameStatus & STATE_THERMG)
        {
            if (work->kogaku != NULL)
            {
                GM_SeSetMode(&work->control.mov, SE_NINJA01, GM_SEMODE_BOMB);
                GV_DestroyActorQuick(work->kogaku);
                work->kogaku = NULL;
                work->hom->flag = 1;
                work->shadow_prim->type &= ~DG_PRIM_INVISIBLE;
            }
        }
        else if (work->kogaku == NULL)
        {
            GM_SeSetMode(&work->control.mov, SE_NINJA01, GM_SEMODE_BOMB);
            work->kogaku = NewKogaku2(&work->control, &work->body, 0);
            work->hom->flag = 0;
            work->shadow_prim->type |= DG_PRIM_INVISIBLE;
        }

        work->tenmetu_force = -1;
        return;
    }

    if (work->kogaku != NULL)
    {
        GM_SeSetMode(&work->control.mov, SE_NINJA01, GM_SEMODE_BOMB);
        GV_DestroyActorQuick(work->kogaku);
        work->kogaku = NULL;
        work->hom->flag = 1;
        work->shadow_prim->type &= ~DG_PRIM_INVISIBLE;
    }
}
void s08b_bunsin2_800CCF8C(Work *work)
{
    if (work->field_1A00 == 1)
    {
        if (s08b_bunsin2_800C9978(&work->body))
        {
            GM_SeSetMode(&work->control.mov, 178, GM_SEMODE_BOMB);
        }
    }
    else if (work->field_1A00 != 2 && work->life < 90)
    {
        work->field_1A00 = 1;
    }
}
void s08b_bunsin2_800CD000(Work *work)
{
    CONTROL     *control;
    OBJECT      *body;
    NinjaAction  action;
    int          time;
    int          height;

    work->target->class = TARGET_AVAIL;
    work->actend = 0;
    work->bunsin_state = 0;
    work->field_1A00 = 0;
    work->sphere_mode = 0;

    if (work->field_8C0 == 1)
    {
        work->katana_state = 0;
    }
    else
    {
        work->katana_state = 1;
    }

    control = &work->control;
    action = work->action;
    control->seg_flag = 2;

    time = work->time;
    body = &work->body;
    work->time = time + 1;

    if (action == NULL)
    {
        action = s08b_bunsin2_800C9B38;
        work->action = action;
    }

    action(work, time);

    action = work->action2;
    if (action != NULL)
    {
        time = work->time2;
        work->time2 = time + 1;
        action(work, time);
    }

    work->target->damaged = 0;

    if (work->field_1A14 != 0)
    {
        work->target->class &= ~TARGET_CAPTURE;
        work->bunsin_state = 0;
    }

    s08b_bunsin2_800CCD18(work);
    s08b_bunsin2_800CCD40(work);
    s08b_bunsin2_800CCD74(work);
    s08b_bunsin2_800CCDBC(work);
    s08b_bunsin2_800CCE34(work);
    s08b_bunsin2_800CCF8C(work);

    if (GM_GameStatus & STATE_THERMG)
    {
        work->bunsin_state = 0;
    }

    if (work->flags & NINJA_FLAG_CLONES)
    {
        if ((work->field_7D8 == 0 && work->clone1 == NULL && work->clone2 == NULL) ||
            work->field_7D8 == GV_Time % 3)
        {
            work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
        }
        else
        {
            work->body.objs->flag |= DG_FLAG_INVISIBLE;
        }
    }

    control->height = body->height;

    if (control->mov.vy >= 3801)
    {
        work->sphere_mode = 2;
    }

    switch (work->sphere_mode)
    {
    case 1:
        height = -1;
        break;

    case 2:
        height = -2;
        break;

    default:
        height = GV_NearExp2(control->r_sphere, 450);
        break;
    }

    control->r_sphere = height;

    if (work->step_vy < 0)
    {
        if (control->grounded != 0)
        {
            work->step_vy = 0;
        }

        work->step_vy = work->step_vy - 16;
    }
    else
    {
        work->step_vy = work->step_vy - 16;
    }

    control->step.vy = work->step_vy;
    work->target->captured = 0;
}

int s08b_bunsin2_800CD298(int a, int b, int c)
{
    if (b < a) b = a;
    if (c < b) c = b;
    return c;
}

int s08b_bunsin2_800CD2C0(int a, int b, int c)
{
    if (a < b) b = a;
    if (b < c) c = b;
    return c;
}

void s08b_bunsin2_800CD2E8(Work *work)
{
    SVECTOR  vecs[4];
    SVECTOR  rot;
    int      dz, dx;
    int      extent;
    SVECTOR *corners;

    vecs[0].vx = work->body.objs->objs[0].world.t[0];
    vecs[0].vy = work->body.objs->objs[0].world.t[1];
    vecs[0].vz = work->body.objs->objs[0].world.t[2];
    vecs[1].vx = work->body.objs->objs[6].world.t[0];
    vecs[1].vy = work->body.objs->objs[6].world.t[1];
    vecs[1].vz = work->body.objs->objs[6].world.t[2];
    vecs[2].vx = work->body.objs->objs[12].world.t[0];
    vecs[2].vy = work->body.objs->objs[12].world.t[1];
    vecs[2].vz = work->body.objs->objs[12].world.t[2];
    vecs[3].vx = work->body.objs->objs[15].world.t[0];
    vecs[3].vy = work->body.objs->objs[15].world.t[1];
    vecs[3].vz = work->body.objs->objs[15].world.t[2];

    vecs[0].vy = vecs[1].vy = vecs[2].vy = vecs[3].vy = 0;

    rot = DG_ZeroVector;
    rot.vy = -work->control.rot.vy;

    DG_SetPos2(&vecs[0], &rot);
    DG_RotVector(&vecs[1], &vecs[1], 3);

    extent = s08b_bunsin2_800CD298(vecs[1].vz, vecs[2].vz, vecs[3].vz);
    dz = (extent - s08b_bunsin2_800CD2C0(vecs[1].vz, vecs[2].vz, vecs[3].vz)) / 2;
    extent = s08b_bunsin2_800CD298(vecs[1].vx, vecs[2].vx, vecs[3].vx);
    dx = (extent - s08b_bunsin2_800CD2C0(vecs[1].vx, vecs[2].vx, vecs[3].vx)) / 2;

    corners = work->shadow_verts;

    if (dz >= 501)
    {
        dx += 100;

        corners[0].vx = corners[2].vx = -dx;
        corners[1].vx = corners[3].vx = dx;
        corners[0].vz = corners[1].vz = 10 - dz;
        corners[2].vz = corners[3].vz = dz + 50;
    }
    else
    {
        dx += 200;
        dz += 200;

        corners[0].vx = corners[2].vx = -dx;
        corners[1].vx = corners[3].vx = dx;
        corners[0].vz = corners[1].vz = -dz;
        corners[2].vz = corners[3].vz = dz;
    }
}
void s08b_bunsin2_800CD544(Work *work, int index)
{
    MATRIX mat;

    DG_SetPos(&work->body.objs->objs[index].world);
    DG_MovePos(&s08b_dword_800C33F8);
    DG_RotatePos(&s08b_dword_800C3400);
    ReadRotMatrix(&mat);
    NewSpark(&mat, 0);
}
void s08b_bunsin2_800CD5AC(Work *work, int index)
{
    MATRIX mat;

    DG_SetPos(&work->body.objs->objs[index].world);
    DG_MovePos(&s08b_dword_800C3408);
    DG_RotatePos(&s08b_dword_800C3410);
    ReadRotMatrix(&mat);
    NewBlood(&mat, 0);
}
void s08b_bunsin2_800CD614(Work *work)
{
    MATRIX  mat;
    MATRIX *world;

    world = &work->body.objs->objs[4].world;
    DG_SetPos(world);
    DG_MovePos(&s08b_dword_800C3430);
    ReadRotMatrix(&mat);
    GM_SeSet(&work->control.mov, SE_SHOT_M02);
    AN_SocomFlash(world, &mat, 0);
    s08b_bunsin2_800CD95C(work, s08b_bunsin2_800CD614);
}
void s08b_bunsin2_800CD690(Work *work)
{
    int se_left;
    int se_right;
    int frame;

    se_left = 185;
    se_right = 186;
    frame = work->m_ctrl.info1.frame;

    switch (work->motion)
    {
    case 3:
        if (frame == 27)
        {
            GM_SeSetMode(&work->control.mov, se_right, GM_SEMODE_BOMB);
        }
        else if (frame == 13)
        {
            GM_SeSetMode(&work->control.mov, se_left, GM_SEMODE_BOMB);
        }
        break;

    case 1:
    case 2:
        if (frame == 9)
        {
            GM_SeSetMode(&work->control.mov, se_right, GM_SEMODE_BOMB);
        }
        else if (frame == 18)
        {
            GM_SeSetMode(&work->control.mov, se_left, GM_SEMODE_BOMB);
        }
        break;

    case 4:
        if (frame == 22 || frame == 74 || frame == 120)
        {
            GM_SeSetMode(&work->control.mov, se_right, GM_SEMODE_BOMB);
        }
        else if (frame == 44 || frame == 90 || frame == 142)
        {
            GM_SeSetMode(&work->control.mov, se_left, GM_SEMODE_BOMB);
        }
        break;
    }
}
void s08b_bunsin2_800CD770(Work *work)
{
    SVECTOR rot;
    MATRIX *world;

    s08b_bunsin2_800CD2E8(work);

    rot = DG_ZeroVector;
    rot.vy = work->control.rot.vy;
    RotMatrixYXZ(&rot, &work->shadow_prim->world);

    world = &work->shadow_prim->world;
    world->t[0] = work->body.objs->world.t[0];
    world->t[1] = work->control.levels[0];
    world->t[2] = work->body.objs->world.t[2];
}
void s08b_bunsin2_800CD808(Work *work)
{
    if (!(s08b_dword_800C3438 & 1))
    {
        AN_NinjaEye(&work->body.objs->objs[6].world);
    }

    if (s08b_dword_800C3438 >= 8)
    {
        s08b_dword_800C3438 = 0;
        s08b_bunsin2_800CD95C(work, s08b_bunsin2_800CD808);
    }

    s08b_dword_800C3438++;
}

void s08b_bunsin2_800CD87C(Work *work)
{
    if (s08b_dword_800C343C == 8)
    {
        s08b_dword_800C343C = 0;
        s08b_bunsin2_800CD95C(work, s08b_bunsin2_800CD87C);
        work->field_8C0 = 1;
    }

    s08b_dword_800C343C++;
}

void s08b_bunsin2_800CD8D8(Work *work)
{
    DG_VisibleObjs(work->weapon.objs);
    s08b_bunsin2_800CD95C(work, s08b_bunsin2_800CD87C);
}

int s08b_bunsin2_800CD914(Work *work, int index)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->funcs[i] == NULL)
        {
            work->funcs[i] = s08b_dword_800C3418[index];
            return 1;
        }
    }

    return 0;
}

int s08b_bunsin2_800CD95C(Work *work, void *func)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->funcs[i] == func)
        {
            work->funcs[i] = NULL;
            return 1;
        }
    }

    return 0;
}

void s08b_bunsin2_800CD990(Work *work)
{
    int i;
    NinjaFunc f;

    for (i = 0; i < 8; i++)
    {
        f = work->funcs[i];
        if (f != NULL)
        {
            f(work);
        }
    }
}

void s08b_bunsin2_800CD9F0(Work *work)
{
    TARGET        *target = work->target;
    unsigned short flag   = target->damaged;

    work->damage_mode = 0;
    if (flag & TARGET_POWER)
    {
        work->damage_mode = target->a_mode;
        return;
    }
    if (flag & TARGET_CAPTURE)
    {
        if (target->a_mode == 36)
        {
            work->damage_mode = 6;
        }
    }
}

void s08b_bunsin2_800CDA40(Work *work)
{
    SVECTOR  diff;
    SVECTOR *pos;
    MAP     *map;

    pos = &work->control.mov;
    GV_SubVec3(&GM_PlayerPosition, pos, &diff);
    diff.vy = 0;
    work->player_dir = GV_VecDir2(&diff);
    work->player_dist = GV_VecLen3(&diff);
    work->player_visible = 0;

    if ((GV_Time & 3) == 0)
    {
        map = work->control.map;
        if (HZD_OnlineHazardCheck(map->hzd, &GM_PlayerPosition, pos, 0xF, 2) != 0 ||
            GM_OnlineTargetCheckAny(pos, &GM_PlayerPosition, map->index, &diff) != 0)
        {
            work->player_visible = 0;
            return;
        }

        work->player_visible = 1;
    }
}

void s08b_bunsin2_800CDB10(Work *work)
{
    s08b_bunsin2_800CDA40(work);
    s08b_bunsin2_800CD9F0(work);
    s08b_bunsin2_800D4ED0(work);
    s08b_bunsin2_800CD000(work);
    s08b_bunsin2_800CD990(work);
}

void s08b_bunsin2_800CDB54(int vox_code)
{
    if (GM_StreamStatus() == -1 &&
        GM_GameOverTimer == 0 &&
        GM_Vitality > 0)
    {
        GM_VoxStream(vox_code, 0);
    }
}
void s08b_bunsin2_800CDBAC(Work *work)
{
    if (s08b_dword_800C3440 % 12 == 1)
    {
        if (GM_StreamStatus() == -1)
        {
            if (GM_GameOverTimer == 0 && GM_Vitality > 0)
            {
                GM_VoxStream(work->vox[1], 0);
            }
            s08b_dword_800C3440 = s08b_dword_800C3440 + 1;
        }
    }
    else if (s08b_dword_800C3440 % 12 == 5)
    {
        if (GM_StreamStatus() == -1)
        {
            if (GM_GameOverTimer == 0 && GM_Vitality > 0)
            {
                GM_VoxStream(work->vox[2], 0);
            }
            s08b_dword_800C3440 = s08b_dword_800C3440 + 1;
        }
    }
    if (s08b_dword_800C3450 == 2)
    {
        if (GM_StreamStatus() == -1)
        {
            if (GM_GameOverTimer == 0 && GM_Vitality > 0)
            {
                GM_VoxStream(work->vox[15], 0);
            }
            s08b_dword_800C3450 = s08b_dword_800C3450 + 1;
        }
    }
    else if (s08b_dword_800C3450 == 4)
    {
        if (GM_StreamStatus() == -1)
        {
            if (GM_GameOverTimer == 0 && GM_Vitality > 0)
            {
                GM_VoxStream(work->vox[16], 0);
            }
            s08b_dword_800C3450 = s08b_dword_800C3450 + 1;
        }
    }
    else if (s08b_dword_800C3450 == 6)
    {
        if (GM_StreamStatus() == -1)
        {
            if (GM_GameOverTimer == 0 && GM_Vitality > 0)
            {
                GM_VoxStream(work->vox[14], 0);
            }
            s08b_dword_800C3450 = 0;
        }
    }
    s08b_dword_800C3588 = s08b_dword_800C3588 + 1;
}
void s08b_bunsin2_800CDDD8(Work *work)
{
    NinjaRoute *c = &work->routes[work->route];
    int i = work->route_point + 1;
    MAP *map;

    if (i >= c->n_points)
    {
        i = 0;
    }
    work->route_point = i;
    work->target_pos = c->points[i];
    map = work->control.map;
    work->target_addr = HZD_GetAddress(map->hzd, &work->target_pos, -1);
}
void s08b_bunsin2_800CDE74(Work *work)
{
    NinjaRoute *r;
    int         route;
    int         point;

    route = GV_Time % work->n_routes;
    r = &work->routes[route];
    work->route = route;

    point = GV_Time % r->n_points;
    work->route_point = point;

    work->target_pos = r->points[point];
    work->target_addr = HZD_GetAddress(work->control.map->hzd, &work->target_pos, -1);
}

void s08b_bunsin2_800CDF68(Work *work)
{
    work->target_pos = GM_PlayerPosition;
    work->target_addr = GM_PlayerAddress;
}

void s08b_bunsin2_800CDFA0(Work *work)
{
    work->saved_pos = work->target_pos;
    work->saved_addr = work->target_addr;
    work->target_pos = work->field_1980;
    work->target_addr = work->field_197C;
}

void s08b_bunsin2_800CDFF8(Work *work)
{
    work->target_pos = work->saved_pos;
    work->target_addr = work->saved_addr;
}

void s08b_bunsin2_800CE024(Work *work)
{
    work->target_pos = s08b_dword_800C358C;
    work->target_addr = s08b_dword_800C3594 | (s08b_dword_800C3594 << 8);
}

void s08b_bunsin2_800CE064(Work *work)
{
    work->target_pos = s08b_dword_800C3458;
    work->target_addr = s08b_dword_800C3454 | (s08b_dword_800C3454 << 8);
}

void s08b_bunsin2_800CE0A4(Work *work)
{
    int index;

    index = GV_Time % 6;
    if (GV_DiffVec3(&s08b_dword_800C3460[index], &GM_PlayerPosition) < 3000)
    {
        index++;
        if (index >= 6)
        {
            index = 0;
        }
    }

    work->target_pos = s08b_dword_800C3460[index];
    work->target_addr = HZD_GetAddress(work->control.map->hzd, &work->target_pos, -1);
}
void s08b_bunsin2_800CE180(Work *work)
{
    int time;
    int index;

    time = GV_Time;
    index = time % 4;
    index += work->field_7D8;
    if (index >= 4)
    {
        index -= 4;
    }

    work->target_pos = s08b_dword_800C3490[index];
    work->target_addr = HZD_GetAddress(work->control.map->hzd, &work->target_pos, -1);
}

void s08b_bunsin2_800CE21C(Work *work)
{
    int index;

    index = GV_Time % 4;
    if (GV_DiffVec3(&s08b_dword_800C34B0[index], &GM_PlayerPosition) < 3000)
    {
        index++;
        if (index >= 6)
        {
            index = 0;
        }
    }

    work->target_pos = s08b_dword_800C34B0[index];
    work->target_addr = HZD_GetAddress(work->control.map->hzd, &work->target_pos, -1);
}

void s08b_bunsin2_800CE2E8(Work *work)
{
    int dist1;
    int dist2;
    int index;

    dist1 = GV_DiffVec3(&s08b_dword_800C34B0[2], &GM_PlayerPosition);
    dist2 = GV_DiffVec3(&s08b_dword_800C34B0[3], &GM_PlayerPosition);

    if (dist1 < dist2)
    {
        index = 3;
    }
    else
    {
        index = 2;
    }

    work->target_pos = s08b_dword_800C34B0[index];
    work->target_addr = HZD_GetAddress(work->control.map->hzd, &work->target_pos, -1);
}

void s08b_bunsin2_800CE398(Work *work)
{
    CONTROL *control;
    int yaw;
    int direction;
    int i;

    control = &work->control;
    yaw = GM_PlayerControl->rot.vy / 512;
    direction = GV_Time % 4;
    if (direction >= 6)
    {
        direction = (yaw + 7) / 2;
    }
    else if (direction >= 3)
    {
        direction = (yaw + 5) / 2;
    }
    else if (direction > 0)
    {
        direction = (yaw + 3) / 2;
    }
    if (direction >= 4)
    {
        direction -= 4;
    }
    work->target_pos.vy = GM_PlayerPosition.vy;
    for (i = 0; i < 4; i++)
    {
        if (direction & 1)
        {
            work->target_pos.vx = GM_PlayerPosition.vx - (short)(direction / 2 * 2000 - 1000);
            work->target_pos.vz = GM_PlayerPosition.vz;
        }
        else
        {
            work->target_pos.vx = GM_PlayerPosition.vx;
            work->target_pos.vz = GM_PlayerPosition.vz - (short)(direction / 2 * 2000 - 1000);
        }
        if (HZD_OnlineHazardCheck(control->map->hzd, &GM_PlayerPosition, &work->target_pos, 15, 2) == 0)
        {
            break;
        }
        direction++;
        if (direction >= 4)
        {
            direction = 0;
        }
        if (i == 3)
        {
            work->target_pos = control->mov;
            break;
        }
    }
    work->target_addr = HZD_GetAddress(work->control.map->hzd, &work->target_pos, -1);
}

int s08b_bunsin2_800CE584(Work *work)
{
    SVECTOR  hit;
    SVECTOR  from;
    SVECTOR  to;
    CONTROL *control;
    int      direction;
    int      i;

    control = &work->control;
    direction = GV_Time % 4;
    work->target_pos.vy = 0;
    for (i = 0; i < 4; i++)
    {
        if (direction & 1)
        {
            work->target_pos.vx = control->mov.vx - (short)(direction / 2 * 6000 - 3000);
            work->target_pos.vz = control->mov.vz;
        }
        else
        {
            work->target_pos.vx = control->mov.vx;
            work->target_pos.vz = control->mov.vz - (short)(direction / 2 * 6000 - 3000);
        }
        from.vx = control->mov.vx;
        from.vy = 1000;
        from.vz = control->mov.vz;
        to.vx = work->target_pos.vx;
        to.vy = 1000;
        to.vz = work->target_pos.vz;
        if (HZD_OnlineHazardCheck(control->map->hzd, &from, &to, 15, 2) == 0)
        {
            if (direction & 1)
            {
                work->target_pos.vx = control->mov.vx - (short)(direction / 2 * 5600 - 2800);
            }
            else
            {
                work->target_pos.vz = control->mov.vz - (short)(direction / 2 * 5600 - 2800);
            }
            break;
        }
        if (GM_OnlineTargetCheckAny(&to, &from, control->map->index, &hit) != 0)
        {
            if (direction & 1)
            {
                work->target_pos.vx = control->mov.vx - (short)(direction / 2 * 5600 - 2800);
            }
            else
            {
                work->target_pos.vz = control->mov.vz - (short)(direction / 2 * 5600 - 2800);
            }
            break;
        }
        direction++;
        if (i == 3)
        {
            work->target_pos = control->mov;
            break;
        }
        if (direction >= 4)
        {
            direction = 0;
        }
    }
    work->target_addr = HZD_GetAddress(work->control.map->hzd, &work->target_pos, -1);
    return direction;
}
void s08b_bunsin2_800CE800(Work *work, int direction)
{
    int quadrant;
    int yaw;

    quadrant = work->control.rot.vy / 1024;
    yaw = quadrant * 1024;
    work->control.turn.vy = yaw;
    direction += 4;
    direction -= quadrant;
    if (direction >= 4)
    {
        direction -= 4;
    }

    switch (direction)
    {
    case 0:
        work->field_1B28 = yaw;
        work->command = 1;
        break;
    case 1:
        work->command = 2;
        break;
    case 2:
        work->command = 4;
        break;
    case 3:
        work->command = 3;
        break;
    }
}
int s08b_bunsin2_800CE8A0(Work *work)
{
    int n = ++work->field_19E0;
    int idx;

    if ((n + 1) % 6 == 0)
    {
        idx = (n + 1) / 6 - 1;
    }
    else
    {
        idx = (GV_Time + GM_PlayerPosition.vy) % 5;
    }

    work->target_pos = s08b_dword_800C34D0[idx];
    work->target_addr = HZD_GetAddress(work->control.map->hzd, &work->target_pos, -1);

    if (n % 6 == 0)
    {
        return 1;
    }
    return 0;
}

void s08b_bunsin2_800CE9BC(Work *work)
{
    int idx = work->field_19E0;
    MAP *map;

    work->field_19E0 = idx + 1;
    work->target_pos = s08b_dword_800C34F8[idx];
    map = work->control.map;
    work->target_addr = HZD_GetAddress(map->hzd, &work->target_pos, -1);
}
void s08b_bunsin2_800CE9BC(Work *work);

int s08b_bunsin2_800CEA34(Work *work, int address)
{
    HZD_HDL *hzd;
    HZD_ZON *zone;
    int      from;
    int      to;
    int      dist;
    int      zone_index;

    hzd = work->control.map->hzd;
    from = HZD_GetAddress(hzd, &work->target_pos, -1) & 0xFF;
    to = address & 0xFF;

    zone_index = HZD_FarZoneNavigate(hzd, from, to, &dist);
    if (dist < HZD_GetRoute(hzd, from, to))
    {
        return -1;
    }

    zone = HZD_GetZone(hzd, zone_index);
    work->target_pos.vx = zone->x;
    work->target_pos.vy = zone->y;
    work->target_pos.vz = zone->z;
    work->target_addr = (zone_index << 8) | zone_index;

    work->saved_pos = work->target_pos;
    work->saved_addr = work->target_addr;
    return dist;
}
void s08b_bunsin2_800CEB40(Work *work)
{
    HZD_ZON *zone;
    int      index;
    int      map;

    index = HZD_GetAddress(work->control.map->hzd, &work->control.mov, -1) & 0xFF;
    map = (unsigned char)GM_PlayerAddress;

    switch (index)
    {
    case 4:
        index = (map == 11 || map == 12) ? 40 : 20;
        break;
    case 68:
        index = (map == 60) ? 63 : 4;
        break;
    case 63:
        index = (map == 15) ? 68 : 20;
        break;
    case 20:
        index = (map == 16) ? 40 : 4;
        break;
    case 40:
        index = (map == 25 || map == 29 || map == 37) ? 68 : 20;
        break;
    default:
        index = 4;
        break;
    }

    zone = &work->control.map->hzd->def->zones[index];
    work->target_pos.vx = zone->x;
    work->target_pos.vy = zone->y;
    work->target_pos.vz = zone->z;
    work->target_addr = (index << 8) | index;
    work->saved_pos = work->target_pos;
    work->saved_addr = work->target_addr;
}

int s08b_bunsin2_800CECB4(Work *work)
{
    SVECTOR  delta;
    HZD_HDL *hzd;
    HZD_ZON *zone;
    int      address;
    int      target;
    int      reachable;
    int      index;

    hzd = work->control.map->hzd;
    target = work->target_addr;
    address = HZD_GetAddress(hzd, &work->control.mov, work->field_1978);
    work->field_1978 = address;
    reachable = HZD_ReachTo(hzd, address, work->field_197C);

    if (target != work->field_1974 || reachable <= 0)
    {
        work->field_1974 = target;
        if (HZD_ReachTo(hzd, address, target) < 2)
        {
            work->field_1980 = work->target_pos;
            work->field_197C = target;
            GV_SubVec3(&work->field_1980, &work->control.mov, &delta);
            work->dir = GV_VecDir2(&delta);
            return -1;
        }

        index = HZD_Navigate(hzd, address, target, &work->control.mov);
        zone = &hzd->def->zones[index];
        work->field_1980.vx = zone->x;
        work->field_1980.vy = zone->y;
        work->field_1980.vz = zone->z;
        index &= 0xFF;
        work->field_197C = index | (index << 8);
    }

    GV_SubVec3(&work->field_1980, &work->control.mov, &delta);
    return GV_VecDir2(&delta);
}

int s08b_bunsin2_800CEE18(Work *work)
{
    int ret;
    if ((work->count3 & 0x1F) == 0)
    {
        work->field_1978 = -1;
        work->field_1974 = -1;
        s08b_bunsin2_800CECB4(work);
    }
    ret = s08b_bunsin2_800CECB4(work);
    work->dir = ret;
    return (unsigned int)ret >> 31;
}

int s08b_bunsin2_800CEE68(Work *work)
{
    int ret;
    if ((work->count3 & 0x1F) == 0)
    {
        work->field_1978 = -1;
        work->field_1974 = -1;
        s08b_bunsin2_800CECB4(work);
    }
    ret = s08b_bunsin2_800CECB4(work);
    work->dir = ret;
    return (unsigned int)ret >> 31;
}

int s08b_bunsin2_800CEEB8(Work *work, int arg1)
{
    SVECTOR vec;
    int     dx, dz;

    dx = work->target_pos.vx - work->control.mov.vx;
    vec.vx = dx;
    dz = work->target_pos.vz - work->control.mov.vz;
    vec.vz = dz;

    if (dx > -arg1 && dx < arg1 && dz > -arg1 && dz < arg1)
    {
        return 1;
    }
    work->dir = GV_VecDir2(&vec);
    return 0;
}

int s08b_bunsin2_800CEF34(int a, int b)
{
    short *p;
    int    i;

    if (a > b)
    {
        SWAP(a, b);
    }
    p = s08b_dword_800C3510[0];
    for (i = 0; i < 2; i++, p += 2)
    {
        if (a == p[0] && b == p[1])
        {
            return 1;
        }
    }
    return 0;
}

int s08b_bunsin2_800CEF94(NinjaRoute *p, int n, int initial)
{
    int sum = 0;
    int i;
    for (i = 0; i < n; i++)
    {
        sum += p->n_points;
        p++;
    }
    return sum + initial;
}

void s08b_bunsin2_800CEFC0(NinjaRoute *routes, int val, short *out_count, short *out_rem)
{
    int cur = val;
    int count = -1;

    while (cur >= 0)
    {
        val = cur;
        count++;
        cur = val - routes->n_points;
        routes++;
    }
    *out_count = count;
    *out_rem = val;
}

void s08b_bunsin2_800CEFF4(Work *work)
{
    int value;
    int i;
    int count;
    int choice;

    value = s08b_bunsin2_800CEF94(work->routes, work->route, work->route_point);
    for (i = 0; i < 20; i++)
    {
        if (s08b_dword_800C3518[i].node == value)
        {
            count = 0;
            while (s08b_dword_800C3518[i].next[count++] >= 0 && count < 3);
            count--;
            choice = (GV_Time + GV_RandU(8)) % count;
            s08b_bunsin2_800CEFC0(work->routes, s08b_dword_800C3518[i].next[choice], &work->route, &work->route_point);
            work->target_pos = work->routes[work->route].points[work->route_point];
            break;
        }
    }
}
int s08b_bunsin2_800CF150(Work *work)
{
    CONTROL *control = &work->control;
    int      hit;

    if (work->player_dist < 1000 && GV_DiffDirAbs(control->rot.vy, work->player_dir) < 0x400)
    {
        if (HZD_OnlineHazardCheck(control->map->hzd, &GM_PlayerPosition, &control->mov, 0xF, 2) == 0)
        {
            if (GV_Time & 1)
            {
                return 13;
            }

            return 16;
        }

        return 0;
    }

    if (work->player_dist < 2000)
    {
        if (GV_DiffDirAbs(control->rot.vy, work->player_dir) < 0x200)
        {
            hit = HZD_OnlineHazardCheck(control->map->hzd, &GM_PlayerPosition, &control->mov, 0xF, 2);
            if (hit != 0)
            {
                return 18;
            }

            return 12;
        }

        return 0;
    }

    return 0;
}

int s08b_bunsin2_800CF254(Work *work)
{
    int state = work->damage_mode;

    if (state != 0)
    {
        switch (state)
        {
        case 2:
            s08b_bunsin2_800CE21C(work);
            work->think2 = 7;
            work->think3 = 5;
            work->last_damage_mode = state;
            break;

        case 1:
            work->think2 = 7;
            work->think3 = 23;
            work->last_damage_mode = state;
            break;

        case 3:
        case 4:
            work->think2 = 7;
            work->think3 = 23;
            work->last_damage_mode = 3;
            break;
        }

        return 1;
    }

    if ((unsigned int)(work->think3 - 3) >= 2 && (GM_GameStatus & STATE_CHAFF))
    {
        work->think2 = 9;
        work->think3 = 29;
        return 1;
    }

    return 0;
}

