#include "zako.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "mgstype.h"
#include "libdg/libdg.h"
#include "game/game.h"
#include "libgv/libgv.h"
#include "game/item.h"
#include "include/linkvar.h"
#include "anime/animconv/anime.h"

extern void *NewBlood(MATRIX *mat, int count);
extern void  AN_Breath(MATRIX *world);
extern void  AN_PunchFog(SVECTOR *pos);
extern void *AN_HeadMark(MATRIX *world, int flag);
extern void  NewLSight(SVECTOR *a0, SVECTOR *a1, int a2);
extern void  AN_BulletSmoke(MATRIX *mtx, int arg);
extern void *AN_FamasFlash(MATRIX *mtx);
extern void *NewBulletEx(int flag, MATRIX *world, int side, int color, int type,
                         int size, int damage, int length, int speed);

void s14e_800CA538(Work *work);
void s14e_800CA5D0(Work *work);
void s14e_800CA718(Work *work);
void s14e_800CA754(Work *work);

/* put.c-style data of the zako19 put helpers (0x800D1564..0x800D1C24) */
SVECTOR s19a_dword_800C3638 = {0, 0, 100};      /* blood pos */
SVECTOR s19a_dword_800C3640 = {-1024, 0, 0};    /* blood rot */
SVECTOR s19a_dword_800C3648 = {0, 0, 100};      /* fog pos */
SVECTOR s19a_dword_800C3650 = {-1024, 0, 0};    /* fog rot */

const char *s19a_dword_800C3658[] = {
    "RATION",
    "SOCOM/BULLET * 12",
    "FA-MAS/BULLET * 25",
};

PUTFUNC s19a_dword_800C3664[] = {
    s14e_800CA538,
    s14e_800CA5D0,
    s14e_800CA718,
    s14e_800CA754,
};

SVECTOR s19a_dword_800C3674 = {5, -500, 80};    /* bullet pos */

void s14e_800CA2E4(Work *work, int idx, int count)
{
    MATRIX mat;

    DG_SetPos(&work->body.objs->objs[idx].world);
    DG_MovePos(&s19a_dword_800C3638);
    DG_RotatePos(&s19a_dword_800C3640);
    ReadRotMatrix(&mat);
    NewBlood(&mat, count);
}

void s14e_800CA354(Work *work)
{
    MATRIX  mat;
    SVECTOR pos;

    DG_SetPos(&work->body.objs->objs[1].world);
    DG_MovePos(&s19a_dword_800C3648);
    DG_RotatePos(&s19a_dword_800C3650);
    ReadRotMatrix(&mat);
    pos.vx = mat.t[0];
    pos.vy = mat.t[1];
    pos.vz = mat.t[2];
    AN_PunchFog(&pos);
}

void s19a_800D1638(Work *work)
{
    SVECTOR   step;
    SVECTOR  *mov;
    ITEM_INFO item;
    int       rand;

    step = work->act.field_0C;
    rand = 10;
    mov = &work->control.mov;

    step.vx += GV_RandU(rand);
    step.vy += 100;
    rand = GV_RandU(rand);
    step.vz += rand;
    rand = GV_RandU(4);

    switch (rand)
    {
    case 0:
    case 1:
        item.type = 4;
        item.id = IT_Ration;
        item.num = 1;
        item.message = s19a_dword_800C3658[0];
        break;
    case 2:
        if (GM_SocomFlag < 0)
        {
            item.type = 4;
            item.id = IT_Ration;
            item.num = 1;
            item.message = s19a_dword_800C3658[0];
        }
        else
        {
            item.type = 2;
            item.id = WP_Socom;
            item.num = 12;
            item.message = s19a_dword_800C3658[1];
        }
        break;
    case 3:
        if (GM_FamasFlag < 0)
        {
            item.type = 4;
            item.id = IT_Ration;
            item.num = 1;
            item.message = s19a_dword_800C3658[0];
        }
        else
        {
            item.id = WP_Famas;
            item.type = 2;
            item.num = 25;
            item.message = s19a_dword_800C3658[2];
        }
        break;
    }

    item.time = 900;
    NewItemPut(mov, &step, &item);
}

void s14e_800CA49C(Work *work, int flag)
{
    MATRIX *world;

    if ((work->control.map->index & GM_PlayerMap) != 0)
    {
        world = &work->body.objs->objs[6].world;
        if (flag == 0)
        {
            GM_SeSet(&work->control.mov, 0x53);
        }
        if (work->mark_time != 0)
        {
            GV_DestroyActor(work->mark);
        }
        work->mark = AN_HeadMark(world, flag);
        work->mark_time = 30;
    }
}

void s14e_800CA538(Work *work)
{
    int a, b;
    int action;
    int frame;
    int id;

    id = work->param.index;
    action = work->act.motion1;
    frame = work->m_ctrl.info1.frame;

    a = ((signed char)(id % 4)) * 2 + 0xA0;
    b = ((signed char)(id % 4)) * 2 + 0xA1;

    if (action == 1)
    {
        if (frame == 22)
        {
            GM_SeSet(&work->control.mov, b);
        }
        else if (frame == 11)
        {
            GM_SeSet(&work->control.mov, a);
        }
    }
    else if (action == 2)
    {
        if (frame == 16)
        {
            GM_SeSet(&work->control.mov, b);
        }
        else if (frame == 8)
        {
            GM_SeSet(&work->control.mov, a);
        }
    }
}

void s14e_800CA5D0(Work *work)
{
    int frame;

    if (ZAKO14Command.alert_mode == 1)
    {
        return;
    }

    if ((work->control.map->index & GM_PlayerMap) == 0)
    {
        return;
    }

    if (work->act.motion2 == 20)
    {
        if (work->m_ctrl.info2.frame == 31)
        {
            AN_Breath(&work->body.objs->objs[6].world);
        }
    }
    else if (work->act.motion2 == 22)
    {
        frame = work->m_ctrl.info2.frame;

        if (frame == 15 || frame == 35 || frame == 50 || frame == 60 ||
            frame == 70 || frame == 74 || frame == 78)
        {
            AN_Breath(&work->body.objs->objs[6].world);
        }
    }
    else if (work->act.motion2 == 19)
    {
        frame = work->m_ctrl.info2.frame;

        if (frame == 30 || frame == 40 || frame == 50 || frame == 60 ||
            frame == 70 || frame == 80 || frame == 90 || frame == 95 ||
            frame == 100 || frame == 105)
        {
            AN_Breath(&work->body.objs->objs[6].world);
        }
    }
    else
    {
        if ((GV_Time % 64) == (work->param.index * 16))
        {
            AN_Breath(&work->body.objs->objs[6].world);
        }
    }
}

void s14e_800CA718(Work *work)
{
    if (work->vision.pad == 2)
    {
        NewLSight(&GM_PlayerPosition, &work->control.mov, 0x8F);
    }
}

void s14e_800CA754(Work *work)
{
    SVECTOR  rot;
    MATRIX   bullet_pos;
    MATRIX  *world;
    int      flag;

    rot = DG_ZeroVector;
    rot.vz = GV_RandU(128);

    world = &work->body.objs->objs[4].world;
    DG_SetPos(world);
    DG_MovePos(&s19a_dword_800C3674);
    DG_RotatePos(&rot);

    rot.vx = GV_RandS(16) + 1024;
    rot.vz = 0;
    DG_RotatePos(&rot);

    ReadRotMatrix(&bullet_pos);

    if (GV_Time & 3)
    {
        flag = 0x100;
        NewBulletEx(flag, &bullet_pos, 2, 1, 0, 10,
                    work->field_B82, 10000, 750);
    }
    else
    {
        flag = 0x100 | 0x1000;
        NewBulletEx(flag, &bullet_pos, 2, 1, 0, 10,
                    work->field_B82, 10000, 750);
    }

    GM_SeSetMode(&work->control.mov, 45, 1);
    AN_BulletSmoke(world, 0);
    AN_FamasFlash(&bullet_pos);

    s14e_800CA8D8(work, s14e_800CA754);
}

int s10a_800CB370(Work *work, int idx)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->putchar[i] == NULL)
        {
            work->putchar[i] = s19a_dword_800C3664[idx];
            return 1;
        }
    }
    return 0;
}

int s14e_800CA8D8(Work *work, void *func)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->putchar[i] == func)
        {
            work->putchar[i] = NULL;
            return 1;
        }
    }

    return 0;
}

void ZAKO11E_ExecPutChar_800D8080(Work *work)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->putchar[i] != NULL)
        {
            work->putchar[i](work);
        }
    }
}
