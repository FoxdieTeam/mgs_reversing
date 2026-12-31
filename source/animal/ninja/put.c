#include "ninja.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "anime/animconv/anime.h"
#include "okajima/blood.h"
#include "okajima/spark.h"

/*---------------------------------------------------------------------------*/

extern void AN_NinjaEye(MATRIX *);

static void GunShoot( Work *work );
static void PutFootNoise( Work *work );
static void PutShadow( Work *work );
static void PutEye( Work *work );
static void PutMelee( Work *work );
static void PutWeapon( Work *work );

static int UnsetPutChar( Work *work, PUTCHAR putchar );

static SVECTOR SparkPos = {0, 0, 100};
static SVECTOR SparkRot = {-1024, 0, 0};
static SVECTOR BloodPos = {0, 0, 100};
static SVECTOR BloodRot = {-1024, 0, 0};

static void *PutChars[] = {
    GunShoot,
    PutFootNoise,
    PutShadow,
    PutEye,
    PutMelee,
    PutWeapon
};

static SVECTOR GunShootPos = {5, -500, 80};
static int EyeTime = 0;
static int MeleeTime = 0;

/*---------------------------------------------------------------------------*/

static int Max3(int a, int b, int c)
{
    if (b < a) b = a;
    if (c < b) c = b;
    return c;
}

static int Min3(int a, int b, int c)
{
    if (a < b) b = a;
    if (b < c) c = b;
    return c;
}

static void SetShadowVertices(Work *work)
{
    SVECTOR vecs[4];
    SVECTOR rot;
    int dz, dx;
    int extent;
    SVECTOR *vert;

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

    extent = Max3(vecs[1].vz, vecs[2].vz, vecs[3].vz);
    dz = (extent - Min3(vecs[1].vz, vecs[2].vz, vecs[3].vz)) / 2;
    extent = Max3(vecs[1].vx, vecs[2].vx, vecs[3].vx);
    dx = (extent - Min3(vecs[1].vx, vecs[2].vx, vecs[3].vx)) / 2;

    vert = work->shadow_verts;
    if (dz > 500)
    {
        dx += 100;
        vert[0].vx = vert[2].vx = -dx;
        vert[1].vx = vert[3].vx = dx;
        vert[0].vz = vert[1].vz = 10 - dz;
        vert[2].vz = vert[3].vz = dz + 50;
    }
    else
    {
        dx += 200;
        dz += 200;
        vert[0].vx = vert[2].vx = -dx;
        vert[1].vx = vert[3].vx = dx;
        vert[0].vz = vert[1].vz = -dz;
        vert[2].vz = vert[3].vz = dz;
    }
}

/*---------------------------------------------------------------------------*/

void NINJA_PutSpark(Work *work, int unit)
{
    MATRIX world;

    DG_SetPos(&work->body.objs->objs[unit].world);
    DG_MovePos(&SparkPos);
    DG_RotatePos(&SparkRot);
    ReadRotMatrix(&world);
    NewSpark(&world, 0);
}

void NINJA_PutBlood(Work *work, int unit)
{
    MATRIX world;

    DG_SetPos(&work->body.objs->objs[unit].world);
    DG_MovePos(&BloodPos);
    DG_RotatePos(&BloodRot);
    ReadRotMatrix(&world);
    NewBlood(&world, 0);
}

/*---------------------------------------------------------------------------*/

static void GunShoot(Work *work)
{
    MATRIX local;
    MATRIX *world;

    world = &work->body.objs->objs[4].world;
    DG_SetPos(world);
    DG_MovePos(&GunShootPos);
    ReadRotMatrix(&local);
    GM_SeSet(&work->control.mov, SE_SHOT_M02);
    AN_SocomFlash(world, &local, 0);

    UnsetPutChar(work, GunShoot);
}

static void PutFootNoise(Work *work)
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

static void PutShadow(Work *work)
{
    SVECTOR rot;
    MATRIX *world;

    SetShadowVertices(work);

    rot = DG_ZeroVector;
    rot.vy = work->control.rot.vy;
    RotMatrixYXZ(&rot, &work->shadow_prim->world);

    world = &work->shadow_prim->world;
    world->t[0] = work->body.objs->world.t[0];
    world->t[1] = work->control.levels[0];
    world->t[2] = work->body.objs->world.t[2];
}

static void PutEye(Work *work)
{
    if (!(EyeTime & 0x1))
    {
        AN_NinjaEye(&work->body.objs->objs[6].world);
    }

    if (EyeTime > 7)
    {
        EyeTime = 0;
        UnsetPutChar(work, PutEye);
    }

    EyeTime++;
}

static void PutMelee(Work *work)
{
    if (MeleeTime == 8)
    {
        MeleeTime = 0;
        UnsetPutChar(work, PutMelee);
        work->force_melee = 1;
    }

    MeleeTime++;
}

static void PutWeapon(Work *work)
{
    DG_VisibleObjs(work->weapon.objs);
    UnsetPutChar(work, PutMelee);
}

/*---------------------------------------------------------------------------*/

int NINJA_SetPutChar(Work *work, int index)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->putchars[i] == NULL)
        {
            work->putchars[i] = PutChars[index];
            return 1;
        }
    }

    return 0;
}

/*---------------------------------------------------------------------------*/

static int UnsetPutChar(Work *work, PUTCHAR putchar)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->putchars[i] == putchar)
        {
            work->putchars[i] = NULL;
            return 1;
        }
    }

    return 0;
}

/*---------------------------------------------------------------------------*/

void NINJA_ExecPutChars(Work *work)
{
    int i;
    PUTCHAR f;

    for (i = 0; i < 8; i++)
    {
        f = work->putchars[i];
        if (f != NULL)
        {
            f(work);
        }
    }
}
