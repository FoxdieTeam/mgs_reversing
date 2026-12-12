#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "bullet/blast.h"
#include "okajima/red_alrt.h"   // for NewEnvironmentLight
#include "takabe/fadeio.h"

#define N_OBJECTS   16
#define N_SEGMENTS  40
#define N_PACKS     (N_OBJECTS * N_SEGMENTS)

#define BODY_DATA   GV_StrCode("stn_fr")
#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_GBOUND \
                    | DG_FLAG_ONEPIECE )

typedef struct _Work {
    GV_ACT   actor;
    int      name;
    int      map;
    DG_PRIM *prim;
    SVECTOR  vertices[N_PACKS * 4];
    int      trail_count[N_OBJECTS];
    OBJECT   objects[N_OBJECTS];
    MATRIX   light[2];
    int      state[N_OBJECTS];
    SVECTOR  pos[N_OBJECTS];
    SVECTOR  speed[N_OBJECTS];
    int      rot1[N_OBJECTS];
    int      rot2[N_OBJECTS];
    int      shade[N_PACKS];
    SVECTOR  start;
    SVECTOR  goal;
    SVECTOR  eye_goal;
    SVECTOR  center_goal;
    SVECTOR  eye;
    SVECTOR  center;
    char     pad1[8];
    int      mode;
    int      timer;
    int      f6AEC;
    int      f6AF0;
    char     pad2[8];
    int      count;
    int      proc_id;
    int      vibtime;
    int      se_index;
} Work;

extern void NewAnime_8005E774(SVECTOR *pos);
extern void *NewBlastLine(int arg0, int arg1, int arg2, SVECTOR *arg3, SVECTOR *arg4);

static VECTOR BodyScale = {4096, 4096, 4096};

static void InitPacks(Work *work, POLY_FT4 *packs, int n_packs, DG_TEX *tex)
{
    int *shade;

    shade = work->shade;
    while (--n_packs >= 0)
    {
        *shade++ = 0;

        setPolyFT4(packs);
        setSemiTrans(packs, 1);
        setRGB0(packs, 0, 0, 0);
        DG_SetPacketTexture4(packs, tex);
        packs->tpage |= (1 << 5);
        packs++;
    }
}

static void UpdateShade(Work *work)
{
    POLY_FT4 *packs;
    int i, shade;

    packs = work->prim->packs[GV_Clock];
    for (i = 0; i < N_PACKS; i++)
    {
        if (work->shade[i] <= 0)
        {
            work->shade[i] = 0;
            shade = 0;
        }
        else
        {
            shade = work->shade[i] * 255 / N_SEGMENTS;
            work->shade[i]--;
        }

        setRGB0(packs, shade, shade, shade);
        packs++;
    }
}

static int InitPrim(Work *work)
{
    DG_TEX *tex;
    DG_PRIM *prim;

    tex = DG_GetTexture(GV_StrCode("plasma"));
    if (tex == NULL) return -1;

    work->prim = prim = GM_MakePrim(DG_PRIM_POLY_FT4, N_PACKS, work->vertices, NULL);
    if (prim == NULL) return -1;

    DG_RaisePrim(prim, 200);

    InitPacks(work, prim->packs[0], N_PACKS, tex);
    InitPacks(work, prim->packs[1], N_PACKS, tex);
    return 0;
}

static void GetDirXY(SVECTOR *from, SVECTOR *to, SVECTOR *dir)
{
    SVECTOR diff;
    int dy;

    GV_SubVec3(to, from, &diff);
    dir->vy = ratan2(diff.vx, diff.vz) & 4095;
    dy = diff.vy;
    diff.vy = 0;

    dir->vx = ratan2(GV_VecLen3(&diff), dy) & 4095;
    dir->vz = 0;
}

static void Approach(SVECTOR *from, SVECTOR *to, int len)
{
    from->vx = (from->vx * (len - 1) + to->vx) / len;
    from->vy = (from->vy * (len - 1) + to->vy) / len;
    from->vz = (from->vz * (len - 1) + to->vz) / len;
}

static void SetCamera(Work *work)
{
    DG_MakeCameraMatrix(DG_Chanl(0), &work->eye, &work->center, 320);
    GM_Camera.interp_mode = 0;
    GM_Camera.zoom = 320;
    gUnkCameraStruct2.position = work->eye;
    gUnkCameraStruct2.target = work->center;
}

static void Flash(void)
{
    SVECTOR from, to;

    setVector(&from, 32, 32, 32);
    setVector(&to, 8, 8, 8);
    NewEnvironmentLight(0, 1, &from, &to, 1, 15);
}

static void PlaySound(SVECTOR *pos, int se_id)
{
    GM_SeSetMode(pos, se_id, GM_SEMODE_BOMB);
}

static void AddTrail(Work *work, SVECTOR *pos, int index)
{
    SVECTOR *verts;
    SVECTOR *prev;
    int      count;
    int      i, j;
    count = work->trail_count[index];
    i = index * N_SEGMENTS + count;
    work->shade[i] = N_SEGMENTS;
    j = i * 4;
    verts = &work->vertices[j];

    if (count == 0)
    {
        j = ((index + 1) * N_SEGMENTS - 1) * 4;
    }
    else
    {
        j -= 4;
    }

    prev = &work->vertices[j];

    if (++work->trail_count[index] >= N_SEGMENTS)
    {
        work->trail_count[index] = 0;
    }

    *verts++ = *pos;
    *verts++ = *prev;
    *verts = *pos;
    verts->vy -= 100;
    prev += 2;
    verts[1] = *prev;
}

static void Act(Work *work)
{
    SVECTOR  vec;
    SVECTOR  rot;
    SVECTOR  color;
    SVECTOR  rot2;
    SVECTOR  pos2;
    SVECTOR *pos;
    SVECTOR *speed;
    OBJECT  *body;
    int     *state;
    int     *rot1;
    int     *rot2p;
    int      i;
    int      temp;
    int      temp2;

    GM_SetCurrentMap(work->map);

    switch (work->mode)
    {
    case 0:
        GM_SeSet2(0, 63, SE_ALERT_SIREN);
        work->timer = 40;

        work->eye_goal.vx = 4045;
        work->eye_goal.vy = 1117;
        work->eye_goal.vz = 26881;

        work->center_goal.vx = -6287;
        work->center_goal.vy = 8057;
        work->center_goal.vz = 15429;

        work->mode = 1;

        work->eye = gUnkCameraStruct2.position;
        work->center = gUnkCameraStruct2.target;

        PlaySound(&work->center_goal, 190);
        /* fallthrough */
    case 1:
        if (work->timer > 20)
        {
            GM_PadVibration = GV_RandU(2);
            GM_PadVibration2 = (work->timer - 20) * 12;
        }

        if (GV_RandU(128) == 0)
        {
            PlaySound(&work->center_goal, 189);
        }

        Approach(&work->eye, &work->eye_goal, 8);
        Approach(&work->center, &work->center_goal, 8);

        if (work->timer < 0)
        {
            PlaySound(&work->center_goal, 190);

            work->mode = 2;
            work->timer = 90;

            work->center_goal.vx = -10418;
            work->center_goal.vy = 13712;
            work->center_goal.vz = 15869;

            work->eye_goal.vx = -11662;
            work->eye_goal.vy = 15703;
            work->eye_goal.vz = 29801;
        }
        break;
    case 2:
        if (GV_RandU(128) == 0)
        {
            PlaySound(&work->center_goal, 189);
        }

        Approach(&work->eye, &work->eye_goal, 16);
        Approach(&work->center, &work->center_goal, 16);

        work->eye_goal.vx -= 30;
        work->center_goal.vx += 50;
        work->eye_goal.vy -= 35;
        work->center_goal.vy -= 40;
        work->eye_goal.vz -= 100;
        work->center_goal.vz -= 100;

        if (work->timer < 0)
        {
            PlaySound(&work->center_goal, 190);

            work->mode = 3;
            work->timer = 41;

            work->center_goal = GM_PlayerPosition;

            work->eye_goal.vx = 9200;
            work->eye_goal.vy = 4000;
            work->eye_goal.vz = 29000;

            color.vx = 255;
            color.vy = 255;
            color.vz = 255;

            NewFadeInOut(2, 40);
        }
        break;
    case 3:
        Approach(&work->eye, &work->eye_goal, 16);
        Approach(&work->center, &work->center_goal, 8);

        if (work->timer < 0)
        {
            GV_DestroyActor(work);
        }
        break;
    }

    pos = work->pos;
    speed = work->speed;
    body = work->objects;
    state = work->state;
    rot1 = work->rot1;
    rot2p = work->rot2;

    rot = DG_ZeroVector;

    for (i = 0; i < N_OBJECTS;)
    {
        switch (*state)
        {
        case 0:
            DG_InvisibleObjs(body->objs);

            if (GV_RandU(32) == 0 || work->mode >= 3)
            {
                *state = 1;
                PlaySound(pos, 180);
                work->trail_count[i] = 0;

                switch (work->se_index)
                {
                case 0:
                    PlaySound(&work->center_goal, 188);
                    work->se_index++;
                    break;
                case 1:
                    PlaySound(&work->center_goal, 193);
                    work->se_index++;
                    break;
                case 2:
                    PlaySound(&work->center_goal, 194);
                    work->se_index = 0;
                    break;
                }
            }
            break;
        case 1:
            DG_VisibleObjs(body->objs);

            rot.vz = *rot1 + *rot2p;

            temp = i / 2 + 10;
            *rot1 += temp;

            temp2 = i + 25;
            *rot2p += temp2;

            pos->vx += speed->vx;
            pos->vy += speed->vy;
            pos->vz += speed->vz;

            pos2 = *pos;
            pos2.vx += speed->vx;
            pos2.vy += speed->vy;
            pos2.vz += speed->vz;

            vec.vx = i * 10 + 60;
            vec.vy = 0;
            vec.vz = 0;

            DG_SetPos2(pos, &rot);
            DG_PutVector(&vec, pos, 1);
            NewAnime_8005E774(pos);

            rot.vz = *rot1 + *rot2p;

            DG_SetPos2(&pos2, &rot);
            DG_PutVector(&vec, &pos2, 1);

            pos2.vy -= 50;

            GetDirXY(&pos2, pos, &rot2);

            DG_SetPos2(&pos2, &rot2);
            GM_ActObject2(body);

            if (GV_RandU(2) != 0)
            {
                body->objs->light->t[0] = 255;
                body->objs->light->t[1] = 255;
                body->objs->light->t[2] = 255;
            }
            else
            {
                body->objs->light->t[0] = 128;
                body->objs->light->t[1] = 128;
                body->objs->light->t[2] = 128;
            }

            ScaleMatrix(&body->objs->world, &BodyScale);
            AddTrail(work, pos, i);

            if (pos->vz < 6800 && pos->vx < 3000 && pos->vx > -5000)
            {
                *state = 2;

                Flash();
                DG_InvisibleObjs(body->objs);

                vec.vx = ((i * 1348) % 2048) + 4000;
                vec.vy = ((i * 1933) % 2048) + 4000;
                vec.vz = 0;

                rot.vy = (i * 1633) % 4096;

                DG_SetPos2(&DG_ZeroVector, &rot);
                DG_PutVector(&vec, &vec, 1);

                DG_SetPos2(pos, &rot2);
                DG_PutVector(&vec, &vec, 1);

                vec.vy -= 3000;
                NewBlastLine(4, 16, 3000, pos, &vec);

                work->vibtime = GV_RandU(16) + 20;

                PlaySound(pos, 192);
                PlaySound(pos, SE_EXPLOSION);
            }
            else if (pos->vz < 6800)
            {
                *state = 2;

                Flash();
                DG_InvisibleObjs(body->objs);

                vec.vx = ((i * 1433) % 1024) - 512;
                vec.vy = ((i * 1133) % 1024) - 512;
                vec.vz = 0;

                rot.vy = (i * 1933) % 4096;

                DG_SetPos2(pos, &rot);
                DG_PutVector(&vec, &vec, 1);
                AN_Blast_Single(&vec);
            }
            break;
        case 2:
            DG_InvisibleObjs(body->objs);

            if (GV_RandU(64) == 0)
            {
                GM_SeSet2(0, 255, 187);
            }

            if (GV_RandU(128) == 0)
            {
                GM_SeSet2(0, 255, SE_RICOCHET_WEAK);
            }

            if (GV_RandU(256) == 0)
            {
                GM_SeSet2(0, 255, SE_RICOCHET_STRONG);
            }
            break;
        }

        i++;
        pos++;
        body++;
        speed++;
        state++;
        rot1++;
        rot2p++;
    }

    UpdateShade(work);

    if (work->vibtime > 0)
    {
        work->vibtime--;
        GM_PadVibration = GV_RandU(2);
        GM_PadVibration2 = (work->vibtime * 255) / 42;
    }

    SetCamera(work);

    work->count++;
    work->timer--;
}

static void Die(Work *work)
{
    int i;

    GM_FreePrim(work->prim);

    for (i = 0; i < N_OBJECTS; i++)
    {
        GM_FreeObject(&work->objects[i]);
    }

    GM_GameStatus &= ~STATE_PADRELEASE;
    GCL_ForceExecProc(work->proc_id, NULL);
}

static int GetResources(Work *work, int name, int map)
{
    SVECTOR  goal;
    SVECTOR  verts[4];
    SVECTOR *vert;
    SVECTOR *pos;
    OBJECT  *body;
    SVECTOR *speed;
    int     *state;
    int     *rot1;
    int     *rot2;
    int     *shade;
    int      i, j;
    char    *opt;

    vert = work->vertices;
    pos = work->pos;
    speed = work->speed;
    body = work->objects;
    state = work->state;
    rot1 = work->rot1;
    rot2 = work->rot2;
    shade = work->shade;

    GM_CurrentMap = map;

    work->start.vx = -18000;
    work->start.vz = 26000;

    work->goal.vx = -3000;
    work->goal.vy = 4000;

    work->name = name;
    work->map = map;

    work->goal.vz = 5000;

    for (i = 0; i < N_OBJECTS;)
    {
        GM_InitObject(body, BODY_DATA, BODY_FLAG, 0);
        GM_ConfigObjectJoint(body);
        GM_ConfigObjectLight(body, work->light);

        *state = 0;
        *rot1 = (i * 633) % 4096;
        *rot2 = (i * 733) % 4096;
        *shade = 0;

        work->start.vx += i * 50;
        work->start.vy = ((i * 1433) % 4096) + 17000;

        *pos = work->start;

        goal = work->goal;
        goal.vx += (i * 1223) % 4096;
        goal.vx -= 2048;

        goal.vy += i * 512;

        goal.vz += (i * 1493) % 4096;
        goal.vz -= 2048;

        speed->vx = (goal.vx - pos->vx) / (i + 50);
        speed->vy = (goal.vy - pos->vy) / (i + 50);
        speed->vz = (goal.vz - pos->vz) / (i + 50);

        verts[0] = work->start;
        verts[1] = work->start;

        verts[2] = work->start;
        verts[2].vy -= 100;

        verts[3] = work->start;
        verts[3].vy -= 100;

        for (j = 0; j < N_SEGMENTS; j++)
        {
            *vert++ = verts[0];
            *vert++ = verts[1];
            *vert++ = verts[2];
            *vert++ = verts[3];
        }

        i++;
        pos++;
        speed++;
        body++;
        state++;
        rot1++;
        // rot2++;
        shade++;
    }

    work->goal.vz = -30000;

    opt = GCL_GetOption('p');
    if (opt)
    {
        work->proc_id = GCL_StrToInt(opt);
    }

    work->count = 0;
    work->mode = 0;
    work->timer = 0;
    work->f6AEC = 0;
    work->f6AF0 = 0;
    work->vibtime = 0;

    GM_GameStatus |= STATE_PADRELEASE;
    GM_GameStatus |= STATE_RADAR_OFF | STATE_MENU_DISABLE | STATE_LIFE_OFF;

    if (InitPrim(work) < 0) return -1;

    if (GM_Item == IT_Scope  ||
        GM_Item == IT_Camera ||
        GM_Item == IT_NVG    ||
        GM_Item == IT_ThermG) GM_Item = IT_None;

    if (GM_Weapon == WP_Rifle ||
        GM_Weapon == WP_Stinger) GM_Weapon = WP_None;

    work->se_index = 0;
    return 0;
}

void *NewStage11BDemo(int name, int where)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_PREV, sizeof(Work));
    if (work)
    {
        GV_SetNamedActor(work, Act, Die, "11b_demo.c");

        if (GetResources(work, name, where) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }
    return (void *)work;
}
