#include "valcan.h"

#include "takabe/fadeio.h"      // for NewFadeInOut

/*---------------------------------------------------------------------------*/

extern void AN_Breath(MATRIX *world);

SVECTOR ShadowPos[2] = {{500, 0, 1000}, {-500, 0, 1000}};

SVECTOR s15c_dword_800C35F0 = {500, 1000, 500};
SVECTOR s15c_dword_800C35F8 = {800, 2000, 800};

int SECTION(".bss") s15c_dword_800E345C[4];
int SECTION(".bss") s15c_dword_800E346C;
int SECTION(".bss") s15c_dword_800E3470;
SVECTOR SECTION(".bss") s15c_dword_800E3474;

/*---------------------------------------------------------------------------*/

static int GetDir(SVECTOR *from, SVECTOR *to)
{
    SVECTOR dis;

    GV_SubVec3(to, from, &dis);
    return ratan2(dis.vx, dis.vz) & 4095;
}

static void QueueSegment(Work *work, int flag)
{
    HZD_QueueDynamicSegment2(GM_GetMap(work->map)->hzd, &work->segment, flag);
}

static void DequeueSegment(Work *work)
{
    HZD_DequeueDynamicSegment(GM_GetMap(work->map)->hzd, &work->segment);
}

static void MoveSegment(Work *work)
{
    SVECTOR verts[2];

    verts[0].vx = -500;
    verts[0].vy = 0;
    verts[0].vz = -1000;

    verts[1].vx = 500;
    verts[1].vy = 0;
    verts[1].vz = -1000;

    DG_SetPos2(&work->control.mov, &work->control.rot);
    DG_PutVector(verts, verts, 2);

    work->segment.p1.y = 500;
    work->segment.p1.h = 1500;
    work->segment.p2.y = 500;
    work->segment.p2.h = 1500;

    work->segment.p1.x = verts[0].vx;
    work->segment.p2.x = verts[1].vx;
    work->segment.p1.z = verts[0].vz;
    work->segment.p2.z = verts[1].vz;

    HZD_SetDynamicSegment(&work->segment, &work->segment);
}

static void GetInts(char *opt, int *data)
{
    char *str;

    while ((str = GCL_NextStr()) != NULL)
    {
        *data = GCL_StrToInt(str);
        data++;
    }
}

static void MoveShadow(Work *work)
{
    SVECTOR pos[2];
    MATRIX rot;
    SVECTOR *verts;

    rot = DG_ZeroMatrix;
    RotMatrixYXZ_gte(&work->rot, &rot);

    DG_SetPos(&rot);
    DG_PutVector(ShadowPos, pos, 2);

    verts = work->shadow.vertices;

    verts[0].vx = work->pos.vx + pos[0].vx;
    verts[3].vx = work->pos.vx - pos[0].vx;
    verts[0].vz = work->pos.vz + pos[0].vz;
    verts[3].vz = work->pos.vz - pos[0].vz;

    verts[1].vx = work->pos.vx + pos[1].vx;
    verts[2].vx = work->pos.vx - pos[1].vx;
    verts[1].vz = work->pos.vz + pos[1].vz;
    verts[2].vz = work->pos.vz - pos[1].vz;

    verts[0].vy = verts[1].vy = verts[2].vy = verts[3].vy =
        work->pos.vy - work->control.height;
}

static void InitPack(POLY_FT4 *pack, DG_TEX *tex)
{
    setPolyFT4(pack);
    setSemiTrans(pack, 1);
    DG_SetPacketTexture4(pack, tex);
}

static void Act(Work *work)
{
    CONTROL *control;

    if (GM_Vitality <= 0)
    {
        GCL_ExecProc(work->field_8D4, NULL);
    }
    if (!(GV_Time & 3))
    {
        AN_Breath(&work->body.objs->objs[6].world);
    }
    if (work->stage != 2)
    {
        control = &work->control;
        GM_CurrentMap = work->map;
        Valcan_800D9B5C(work);
        MoveShadow(work);
        if (work->field_81C == 0)
        {
            GM_ActControl(control);
            GM_ActObject2(&work->body);
            GM_MoveTarget(work->target, &control->mov);
            GM_MoveTarget(work->push, &control->mov);
            GM_PushTarget(work->push);
            if (GM_Item == IT_ThermG)
            {
                DG_AmbientObjs(work->body.objs);
            }
            else
            {
                DG_UnAmbientObjs(work->body.objs);
            }
            DG_GetLightMatrix2(&control->mov, work->light);
        }
    }
    s15c_dword_800E3474 = work->control.mov;
    if (work->field_81C == 1)
    {
        work->field_81C = 2;
    }
    if (work->field_81C == 2)
    {
        work->field_81C = 3;
        work->field_8D8 = 30;
        NewFadeInOut(FADEIO_MODE_TOBLACK, 20);
    }
    if (work->field_81C == 3)
    {
        if (work->field_8D8-- < 0)
        {
            s15c_dword_800E346C = work->field_81C;
            GV_DestroyActor(&work->actor);
        }
    }
    DequeueSegment(work);
    MoveSegment(work);
    if (GV_DiffDirAbs(work->control.rot.vy,
                      GetDir(&work->control.mov, &GM_PlayerPosition)) < 1024)
    {
        QueueSegment(work, 0xdf);
    }
    else
    {
        QueueSegment(work, 0xdb);
    }
}

static int InitOption(Work *work, int name, int where)
{
    int      args[15];
    CONTROL *control;
    DG_PRIM *prim;
    DG_TEX  *tex;
    OBJECT  *body, *weapon;
    char    *opt;
    int      i, j;

    work->map = where;
    GM_CurrentMap = where;

    opt = GCL_GetOption('s');
    if (opt)
    {
        work->stage = GCL_StrToInt(opt);
    }
    else
    {
        work->stage = 1;
    }

    if (work->stage != 2)
    {
        control = &work->control;
        if (GM_InitControl(control, name, where) < 0) return -1;

        GM_ConfigControlAttribute(control, RADAR_VISIBLE | RADAR_SIGHT);
        GM_ConfigControlHazard(control, -1, -2, -1);
        GM_ConfigControlInterp(control, 4);

        opt = GCL_GetOption('h');
        if (opt)
        {
            work->life = GCL_StrToInt(opt);
            work->life = work->life / 8 * 8;
        }
        else
        {
            work->life = 1024;
        }

        for (i = 0; i < 4; i++)
        {
            for (j = 0; j < 4; j++)
            {
                work->positions[j][i].vx = j * 7000 - 10500;
                work->positions[j][i].vy = i * 6000 - 7500;
            }
        }

        opt = GCL_GetOption('p');
        if (opt)
        {
            GetInts(opt, args);
        }

        work->cur_pos_x = args[0];
        work->cur_pos_y = args[1];

        work->control.mov.vx = work->positions[work->cur_pos_x][work->cur_pos_y].vx;
        work->control.mov.vy = 0;
        work->control.mov.vz = work->positions[work->cur_pos_x][work->cur_pos_y].vy;

        opt = GCL_GetOption('q');
        if (opt)
        {
            GetInts(opt, args);
        }

        work->next_pos_x = args[0];
        work->next_pos_y = args[1];

        work->pos = work->control.mov;
        work->rot = work->control.rot;

        opt = GCL_GetOption('n');
        if (opt)
        {
            work->field_8D0 = GCL_StrToInt(opt);
        }

        opt = GCL_GetOption('i');
        if (opt)
        {
            work->field_8D4 = GCL_StrToInt(opt);
        }

        body = &work->body;
        GM_InitObject(body, BODY_DATA, BODY_FLAG, MOTION_DATA);
        GM_ConfigObjectJoint(body);
        GM_ConfigMotionControl(body, &work->m_ctrl, MOTION_DATA, work->m_segs, NULL, control, work->rots);
        GM_ConfigObjectLight(body, work->light);

        weapon = &work->weapon;
        GM_InitObject(weapon, WEAPON_DATA, WEAPON_FLAG, 0);
        GM_ConfigObjectLight(weapon, work->light);
        GM_ConfigObjectJoint(weapon);

        Valcan_800D9B3C(work);
        MoveShadow(work);

        work->shadow.prim = prim = GM_MakePrim(DG_PRIM_POLY_FT4, 1, work->shadow.vertices, NULL);
        if (work->shadow.prim == NULL) return -1;

        DG_RaisePrim(prim, 500);

        tex = DG_GetTexture(GV_StrCode("shadow"));
        if (tex == NULL) return -1;

        InitPack(prim->packs[0], tex);
        InitPack(prim->packs[1], tex);

        setRGB0((POLY_FT4 *)prim->packs[0], 150, 150, 150);
        setRGB0((POLY_FT4 *)prim->packs[1], 150, 150, 150);

        work->field_878 = GM_PlayerPosition;

        NewFadeInOut(FADEIO_MODE_FROMBLACK, 20);
    }

    QueueSegment(work, 0xDF);
    return 0;
}

static void Die(Work *work)
{
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body);
    GM_FreeObject(&work->weapon);
    GM_FreePrim(work->shadow.prim);
    GM_FreeTarget(work->target);
    GM_FreeTarget(work->push);
    GCL_ExecProc(work->field_8D0, NULL);
    DequeueSegment(work);
}

static int InitTarget(Work *work)
{
    TARGET *target;

    work->target = target = GM_AllocTarget();
    if (target == NULL) return -1;

    GM_SetTarget(target, TARGET_FLAG, ENEMY_SIDE, &s15c_dword_800C35F0);
    GM_SetPowerTarget(target, POWER_DECREASE, -1, work->life, 255, &DG_ZeroVector);
    work->life_total = work->life;

    work->push = target = GM_AllocTarget();
    if (work->push == NULL) return -1;

    GM_SetTarget(target, TARGET_PUSH, NO_SIDE, &s15c_dword_800C35F8);
    target->flag = 1;
    return 0;
}

static int GetResources(Work *work, int name, int where)
{
    s15c_dword_800E346C = 0;
    if (InitOption(work, name, where) < 0) return -1;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewVulcan(int name, int where)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_PREV, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, Act, Die, "valcan.c");
        if (GetResources(work, name, where) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
        if (InitTarget(work) < 0)
        {
            return NULL;
        }
    }
    return (void *)work;
}
