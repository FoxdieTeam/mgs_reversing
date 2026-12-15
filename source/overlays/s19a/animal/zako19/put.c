#include "zako19.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "mgstype.h"
#include "libdg/libdg.h"
#include "game/game.h"
#include "libgv/libgv.h"
#include "game/item.h"
#include "include/linkvar.h"

/* Forward declarations */
void s14e_800CA2E4(char *work, int idx, int count);
void s14e_800CA354(char *work);
void s19a_800D1638(char *work);
void s14e_800CA49C(char *work, int flag);
void s14e_800CA538(char *work);
void s14e_800CA5D0(char *work);
void s14e_800CA718(char *work);
void s14e_800CA754(char *work);
int s10a_800CB370(char *work, int idx);
int s14e_800CA8D8( Work *work, void *func );
void ZAKO11E_ExecPutChar_800D8080(char *work);



extern void   *NewBlood(MATRIX *mat, int count);

void s14e_800CA538(char *work);
void s14e_800CA5D0(char *work);
void s14e_800CA718(char *work);
void s14e_800CA754(char *work);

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

void *s19a_dword_800C3664[] = {
    s14e_800CA538,
    s14e_800CA5D0,
    s14e_800CA718,
    s14e_800CA754,
};

SVECTOR s19a_dword_800C3674 = {5, -500, 80};    /* bullet pos */

void s14e_800CA2E4(char *work, int idx, int count)
{
    MATRIX mat;

    DG_SetPos(&((OBJECT *)(work + 0x9C))->objs->objs[idx].world);
    DG_MovePos(&s19a_dword_800C3638);
    DG_RotatePos(&s19a_dword_800C3640);
    ReadRotMatrix(&mat);
    NewBlood(&mat, count);
}


extern SVECTOR s19a_dword_800C3648;
extern SVECTOR s19a_dword_800C3650;
extern void    AN_PunchFog(SVECTOR *pos);

void s14e_800CA354(char *work)
{
    MATRIX  mat;
    SVECTOR pos;

    DG_SetPos(&((OBJECT *)(work + 0x9C))->objs->objs[1].world);
    DG_MovePos(&s19a_dword_800C3648);
    DG_RotatePos(&s19a_dword_800C3650);
    ReadRotMatrix(&mat);
    pos.vx = mat.t[0];
    pos.vy = mat.t[1];
    pos.vz = mat.t[2];
    AN_PunchFog(&pos);
}


extern const char *s19a_dword_800C3658[3];

void s19a_800D1638(char *work)
{
    SVECTOR   step;
    SVECTOR  *mov;
    ITEM_INFO item;
    int       rand;

    step = *(SVECTOR *)(work + 0x8D4);
    rand = 10;
    mov = (SVECTOR *)(work + 0x20);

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


extern int   GM_PlayerMap;
extern void *AN_HeadMark(MATRIX *world, int flag);

void s14e_800CA49C(char *work, int flag)
{
    MATRIX *world;

    if (((*(MAP **)(work + 0x4C))->index & GM_PlayerMap) != 0)
    {
        world = &((OBJECT *)(work + 0x9C))->objs->objs[6].world;
        if (flag == 0)
        {
            GM_SeSet((SVECTOR *)(work + 0x20), 0x53);
        }
        if (*(int *)(work + 0xB68) != 0)
        {
            GV_DestroyActor(*(GV_ACT **)(work + 0xB60));
        }
        *(void **)(work + 0xB60) = AN_HeadMark(world, flag);
        *(int *)(work + 0xB68) = 30;
    }
}


void s14e_800CA538(char *work)
{
    int a, b;
    int action;
    int frame;
    int id;

    id = *(signed char *)(work + 0xB74);
    action = *(short *)(work + 0x8E0);
    frame = *(short *)(work + 0x192);

    a = ((signed char)(id % 4)) * 2 + 0xA0;
    b = ((signed char)(id % 4)) * 2 + 0xA1;

    if (action == 1)
    {
        if (frame == 22)
        {
            GM_SeSet((SVECTOR *)(work + 0x20), b);
        }
        else if (frame == 11)
        {
            GM_SeSet((SVECTOR *)(work + 0x20), a);
        }
    }
    else if (action == 2)
    {
        if (frame == 16)
        {
            GM_SeSet((SVECTOR *)(work + 0x20), b);
        }
        else if (frame == 8)
        {
            GM_SeSet((SVECTOR *)(work + 0x20), a);
        }
    }
}


typedef struct
{
    char pad00[0x20];
    int  alert_mode;
} ZAKO_COMMAND;

extern void         AN_Breath(MATRIX *world);

void s14e_800CA5D0(char *work)
{
    int frame;

    if (ZAKO14Command.alert_mode == 1)
    {
        return;
    }

    if (((*(MAP **)(work + 0x4C))->index & GM_PlayerMap) == 0)
    {
        return;
    }

    if (*(short *)(work + 0x8E2) == 20)
    {
        if (*(short *)(work + 0x1AA) == 31)
        {
            AN_Breath(&((OBJECT *)(work + 0x9C))->objs->objs[6].world);
        }
    }
    else if (*(short *)(work + 0x8E2) == 22)
    {
        frame = *(short *)(work + 0x1AA);

        if (frame == 15 || frame == 35 || frame == 50 || frame == 60 ||
            frame == 70 || frame == 74 || frame == 78)
        {
            AN_Breath(&((OBJECT *)(work + 0x9C))->objs->objs[6].world);
        }
    }
    else if (*(short *)(work + 0x8E2) == 19)
    {
        frame = *(short *)(work + 0x1AA);

        if (frame == 30 || frame == 40 || frame == 50 || frame == 60 ||
            frame == 70 || frame == 80 || frame == 90 || frame == 95 ||
            frame == 100 || frame == 105)
        {
            AN_Breath(&((OBJECT *)(work + 0x9C))->objs->objs[6].world);
        }
    }
    else
    {
        if ((GV_Time % 64) == (*(signed char *)(work + 0xB74) * 16))
        {
            AN_Breath(&((OBJECT *)(work + 0x9C))->objs->objs[6].world);
        }
    }
}


extern SVECTOR GM_PlayerPosition;
extern void NewLSight(SVECTOR *a0, void *a1, int a2);

void s14e_800CA718(char *work)
{
    if (*(short *)(work + 0xB8E) == 2)
    {
        NewLSight(&GM_PlayerPosition, work + 0x20, 0x8F);
    }
}


extern SVECTOR s19a_dword_800C3674;

extern void  AN_BulletSmoke(MATRIX *mtx, int arg);
extern void *AN_FamasFlash(MATRIX *mtx);
extern void *NewBulletEx(int flag, MATRIX *world, int side, int color, int type,
                         int size, int damage, int length, int speed);

void s14e_800CA754(char *work)
{
    SVECTOR  rot;
    MATRIX   bullet_pos;
    MATRIX  *world;
    int      flag;

    rot = DG_ZeroVector;
    rot.vz = GV_RandU(128);

    world = &((OBJECT *)(work + 0x9C))->objs->objs[4].world;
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
                    *(short *)(work + 0xB82), 10000, 750);
    }
    else
    {
        flag = 0x100 | 0x1000;
        NewBulletEx(flag, &bullet_pos, 2, 1, 0, 10,
                    *(short *)(work + 0xB82), 10000, 750);
    }

    GM_SeSetMode((SVECTOR *)(work + 0x20), 45, 1);
    AN_BulletSmoke(world, 0);
    AN_FamasFlash(&bullet_pos);

    s14e_800CA8D8((Work *)work, s14e_800CA754);
}

extern void *s19a_dword_800C3664[];

int s10a_800CB370(char *work, int idx)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (((int *)(work + 0xB00))[i] == 0)
        {
            ((void **)(work + 0xB00))[i] = s19a_dword_800C3664[idx];
            return 1;
        }
    }
    return 0;
}


int s14e_800CA8D8( Work *work, void *func )
{
    int i;

    for ( i = 0; i < 8; i++ )
    {
        if ( work->putchar[ i ] == func )
        {
            work->putchar[ i ] = NULL;
            return 1;
        }
    }

    return 0;
}

typedef void (*Fn)(void *);

void ZAKO11E_ExecPutChar_800D8080(char *work)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (((Fn *)(work + 0xB00))[i] != 0)
        {
            ((Fn *)(work + 0xB00))[i](work);
        }
    }
}
