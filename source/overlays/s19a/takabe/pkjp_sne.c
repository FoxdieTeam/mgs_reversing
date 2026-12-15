#include "linkvar.h"
#include "game/game.h"
#include "game/camera.h"
#include "mgstype.h"
#include "libdg/libdg.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "libgv/libgv.h"


typedef struct _Work
{
    GV_ACT         actor;
    CONTROL       *root_ctrl;
    MATRIX        *root_mat;
    CONTROL        control;
    OBJECT         body;
    MOTION_CONTROL m_ctrl;
    MOTION_SEGMENT m_segs1[16 + 1];
    MOTION_SEGMENT m_segs2[16 + 1];
    SVECTOR        rots[16];          /* 0x6A0 */
    SVECTOR        adjust[16];        /* 0x720 */
    MATRIX         light[2];          /* 0x7A0 */

    SVECTOR        field_7E0;         /* 0x7E0 */

    OBJECT         weapon;            /* 0x7E8 */

    SVECTOR        field_8CC;         /* 0x8CC */
    SVECTOR        field_8D4;         /* 0x8D4 */
    char           pad_8E4[0x8E4 - 0x8D4 - sizeof(SVECTOR)];
    MATRIX         field_8E4;         /* 0x8E4 */
    int            field_904;         /* 0x904 */
    int            field_908;         /* 0x908 */
    int            field_90C;         /* 0x90C */
    char           pad_910[0x910 - 0x90C - sizeof(int)];

    TARGET        *target;            /* 0x910 */

    char           pad_918[0x918 - 0x910 - sizeof(TARGET *)];
    void          *field_918;         /* 0x918 */
    char           pad_920[0x920 - 0x918 - sizeof(void *)];
    int            field_920;         /* 0x920 */
    char           pad3a[0x928 - 0x920 - sizeof(int)];
    int            field_928;         /* 0x928 */
    int            field_92C;         /* 0x92C */
    char           pad3b[0x93C - 0x92C - sizeof(int)];

    int            hp;                /* 0x93C */

    int            field_940;         /* 0x940 */
    int            field_944;         /* 0x944 */
    int            field_948;         /* 0x948 */
    char           pad_950[0x950 - 0x948 - sizeof(int)];
    int            field_950;         /* 0x950 */
    char           pad4[0x958 - 0x950 - sizeof(int)];
} Work;

#define EXEC_LEVEL  GV_ACTOR_AFTER

#define MOTION_DATA GV_StrCode("sne_19b")
#define BODY_DATA   GV_StrCode("snake")

#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE | DG_FLAG_GBOUND )

/* .data of this object and of its 0x800DA798..0x800DAE40 neighbours */
VECTOR  s19a_dword_800C3894 = { 2048, 2048, 2048 };   /* body scale */
int     s19a_dword_800C38A4 = -1;                     /* last hzd address */
SVECTOR s19a_dword_800C38A8 = { 150, 750, 150 };      /* target size */
short   s19a_dword_800C38B0[] = { 0, 1, 2, 3, 4, 5, 6 };   /* motions */
u_char  s19a_dword_800C38C0[] = { 0x7F, 0x04, 0x00, 0x00 };
u_char  s19a_dword_800C38C4[] = { 0xE1, 0x01, 0xFF, 0x02, 0x00, 0x00, 0x00, 0x00 };
u_char  s19a_dword_800C38CC[] = { 0x7F, 0x01, 0x00, 0x00 };
u_char  s19a_dword_800C38D0[] = { 0x9B, 0x03, 0x00, 0x00 };
SVECTOR s19a_dword_800C38D4 = { 0, 0, 100 };
SVECTOR s19a_dword_800C38DC = { -1024, 0, 0 };
SVECTOR s19a_dword_800C38E4 = { 0, 286, 574 };
SVECTOR s19a_dword_800C38EC = { 3072, 0, 0 };
SVECTOR s19a_dword_800C38F4 = { 0, 1435, -925 };      /* pivot */
SVECTOR s19a_dword_800C38FC = { 180, -932, -340 };    /* offset */
int     s19a_dword_800C3904 = 0;                      /* reflex counter */

extern GM_SnakeCameraWork GM_SnakeCamera;

extern void s07b_800D0F94(void *work);
extern void DG_SetPos(MATRIX *);
extern void NewBlood(MATRIX *, int);

void s19a_800DA004(Work *work)
{
    int      health;
    int      temp;
    SVECTOR  sp10;
    SVECTOR  sp18;
    OBJECT  *body;
    CONTROL *control;

    body = &work->body;
    control = &work->control;
    sp10 = work->control.rot;
    work->control.rot = DG_ZeroVector;
    GM_ActMotion(body);
    work->control.rot = sp10;

    work->field_7E0.vx += work->control.step.vx;
    work->field_7E0.vz += work->control.step.vz;
    work->field_7E0.vy = work->body.height - 0x1F7;

    GM_ActControl(control);
    GM_ActObject(body);
    ScaleMatrix((MATRIX *)work->body.objs, &s19a_dword_800C3894);
    DG_GetLightMatrix(&work->control.mov, work->light);
    s07b_800D0F94(work);

    GM_PlayerPosition = work->control.mov;

    sp18 = work->control.mov;
    sp18.vy = 0;
    GM_PlayerAddress = s19a_dword_800C38A4 = HZD_GetAddress(work->control.map->hzd, &sp18, s19a_dword_800C38A4);

    GM_SnakeCamera.position.vx = work->body.objs->objs[6].world.t[0];
    GM_SnakeCamera.position.vy = work->body.objs->objs[6].world.t[1];
    GM_SnakeCamera.position.vz = work->body.objs->objs[6].world.t[2];

    if (GM_GameOverTimer == 0)
    {
        if (GM_PlayerStatus & 0x00800000)
        {
            work->target->vital = work->hp;
        }

        temp = work->target->vital;
        temp += GM_Vitality - work->hp;
        if (temp > GM_VitalityMax)
        {
            temp = GM_VitalityMax;
        }
        health = (work->target->vital = temp);
        work->hp = health;
        GM_Vitality = health;

        if (health <= 0)
        {
            if (GM_Item == 0xD && GM_RationFlag != 0)
            {
                GM_RationFlag--;
                if (GM_RationFlag == 0)
                {
                    GM_Item = -1;
                }

                GM_Vitality = work->hp = (work->target->vital = (GM_GameLevel <= 0) ? 0x180 : 0x100);
                if (GM_GameLevel < 0)
                {
                    GM_Vitality = work->hp = (work->target->vital = GM_VitalityMax);
                }
                GM_SeSet2(0, 0x3F, 0xC);
                GM_RationUseCount++;
            }
            else
            {
                GM_Vitality = 0;
                GM_GameOver();
                GM_GameOverTimer = -1;
                work->field_950 = 1;
                GM_SeSet(0, 0x1A);
                work->control.skip_flag |= 2;
                GM_GameStatus |= 0x10000000;
            }
        }
    }

    GM_MoveTarget(work->target, &work->control.mov);

    if (work->field_944 == 0)
    {
        work->target->class = 0x14;
        work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
    }
    else
    {
        work->target->class = 1;
        if (work->field_944 & 2)
        {
            work->body.objs->flag |= DG_FLAG_INVISIBLE;
        }
        else
        {
            work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
        }
        work->field_944--;
    }

    if (work->field_948 != 0)
    {
        work->body.objs->flag |= DG_FLAG_INVISIBLE;
    }
}

void s19a_800DA3EC(Work *work)
{
    TARGET *target;
    int     hp;

    target = work->target;
    hp = GM_Vitality;

    GM_SetTarget(target, ( TARGET_POWER | TARGET_SEEK ), PLAYER_SIDE, &s19a_dword_800C38A8);
    GM_SetPowerTarget(target, POWER_DECREASE, -1, hp, 0, &DG_ZeroVector);
    target->map = work->root_ctrl->map->index;
}

int s19a_800DA480(Work *work, int name)
{
    CONTROL *control;
    OBJECT  *body;

    control = &work->control;
    if (GM_InitControl(control, name, work->root_ctrl->map->index) < 0)
    {
        return -1;
    }

    work->control.mov = work->root_ctrl->mov;
    work->control.rot = work->root_ctrl->rot;

    GM_ConfigControlInterp(control, 4);
    GM_ConfigControlHazard(control, 750, 450, 450);
    GM_ConfigControlAttribute(control, RADAR_VISIBLE);
    GM_ConfigControlTrapCheck(control);

    GM_PlayerStatus = 0;

    body = &work->body;

    GM_InitObject(body, BODY_DATA, BODY_FLAG, MOTION_DATA);
    GM_ConfigMotionControl(body, &work->m_ctrl, MOTION_DATA, work->m_segs1, work->m_segs2, control, work->rots);

    GM_ConfigObjectLight(body, work->light);
    GM_ConfigObjectAction(body, 0, 0, 0);

    work->target = GM_AllocTarget();

    s19a_800DA3EC(work);

    control->r_sphere = -2;

    GM_PlayerBody = body;
    GM_PlayerControl = control;

    work->hp = GM_Vitality;
    return 0;
}

void s19a_800DA638(Work *work)
{
    GM_FreeTarget(work->target);
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body);
    GM_PlayerControl = NULL;
    GM_PlayerBody = NULL;
}

void *s19a_800DA684(CONTROL *root_ctrl, MATRIX *root_mat)
{
    Work *work;

    work = GV_NewActor(EXEC_LEVEL, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(work, s19a_800DA004, s19a_800DA638, "pkjp_sne.c");

        work->root_ctrl = root_ctrl;
        work->root_mat = root_mat;

        if (s19a_800DA480(work, GV_StrCode("スネーク")) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }

    return work;
}

void s19a_800DA728(Work *work, int model, int arg2)
{
    MATRIX mtx;

    DG_SetPos(&work->body.objs->objs[model].world);
    DG_MovePos(&s19a_dword_800C38D4);
    DG_RotatePos(&s19a_dword_800C38DC);
    ReadRotMatrix(&mtx);
    NewBlood(&mtx, arg2);
}


typedef struct _SneWork1
{
    GV_ACT   actor;
    char     pad_20[0x54];
    SVECTOR  turn;
    char     pad_7C[0x894];
    TARGET  *target;
    int      field_914;
    void    *action;
    int      field_91C;
    int      time;
} SneWork1;

extern void *NewPadVibration(unsigned char *data, int mode);
extern unsigned char s19a_dword_800C38C0[];
extern unsigned char s19a_dword_800C38C4[];
extern void s19a_800DAA9C(char *work, int arg1);

int s19b_jlamp2_800D50F4(SneWork1 *work)
{
    TARGET *target;

    target = work->target;
    if (target->damaged & 4)
    {
        target->force = DG_ZeroVector;
        work->action = (void *)s19a_800DAA9C;
        work->time = 0;
        work->turn.vz = 0;
        work->turn.vx = 0;
        target->damage = 0;
        target->damaged = 0;
        NewPadVibration(s19a_dword_800C38C0, 1);
        NewPadVibration(s19a_dword_800C38C4, 2);
        return 1;
    }
    return 0;
}



extern SVECTOR s19a_dword_800C38EC;
extern SVECTOR s19a_dword_800C38E4;
extern void    s19a_800DC0D4(MATRIX *mat);
extern void   *NewBullet(MATRIX *pMtx, int a2, int a3, int noiseLen);

int s19a_800DA840(char *work)
{
    if (s19b_jlamp2_800D50F4((SneWork1 *)work))
    {
        (*(TARGET **)(work + 0x910))->class = 1;
        *(int *)(work + 0x944) = 4;
        *(int *)(work + 0x908) += GV_RandS(0x200);
        return 1;
    }
    return 0;
}

void s19a_800DA8A0(char *work)
{
    MATRIX  mat;
    SVECTOR pos;
    long    flag;

    RotMatrix(&s19a_dword_800C38EC, &mat);
    MulMatrix0((MATRIX *)(work + 0x8E4), &mat, &mat);
    DG_SetPos((MATRIX *)(work + 0x8E4));
    RotTrans(&s19a_dword_800C38E4, (VECTOR *)mat.t, &flag);
    NewBullet(&mat, 1, 1, 0);
    pos.vx = mat.t[0];
    pos.vy = mat.t[1];
    pos.vz = mat.t[2];
    GM_SeSet(&pos, 0x2E);
    s19a_800DC0D4(&mat);
}


extern short s19a_dword_800C38B0[];
extern int   s19a_800DA840(char *work);
extern void  s19a_800DA8A0(char *work);

void s19b_jlamp2_800D5328(char *work, int time)
{
    int flags;

    flags = *(int *)(work + 0x92C);

    if (s19a_800DA840(work) != 0)
    {
        return;
    }

    if (flags & 1)
    {
        s19a_800DA8A0(work);
    }

    if (time == 0)
    {
        if (*(int *)(work + 0x928) != 0)
        {
            *(int *)(work + 0x928) = 0;
            GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[0], 0, 4);
            *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
        }
    }

    if (flags & 2)
    {
        if (*(int *)(work + 0x928) != 2)
        {
            *(int *)(work + 0x928) = 2;
            GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[2], 0, 4);
            *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
        }
    }
    else if (flags & 4)
    {
        if (*(int *)(work + 0x928) != 3)
        {
            *(int *)(work + 0x928) = 3;
            GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[3], 0, 4);
            *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
        }
    }
    else
    {
        if (*(int *)(work + 0x928) != 0)
        {
            *(int *)(work + 0x928) = 0;
            GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[0], 0, 4);
            *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
        }
    }
}


extern short s19a_dword_800C38B0[];
extern short linkvarbuf[];
extern void  s19b_jlamp2_800D5328(char *work, int time);
extern void  s19b_jlamp2_800D571C(char *work, int time);

void s19a_800DAA9C(char *work, int arg1)
{
    int mode;

    *(int *)(work + 0x944) = 4;

    if (arg1 == 0)
    {
        mode = *(int *)(work + 0x928);
        *(int *)(work + 0x940) = 1;

        if (mode != 1)
        {
            *(int *)(work + 0x928) = 1;
            GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[1], 0, 4);
            *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
        }

        s19a_800DA728((Work *)work, 5, 0);

        if (linkvarbuf[0xB] > 0)
        {
            GM_SeSet((SVECTOR *)(work + 0x28), 0x88);
        }
    }

    if (*(short *)(work + 0xBE) != 0)
    {
        if (*(int *)(work + 0x950) == 0)
        {
            *(void **)(work + 0x918) = (void *)s19b_jlamp2_800D5328;
            *(int *)(work + 0x920) = 0;
            *(short *)(work + 0x78) = 0;
            *(short *)(work + 0x74) = 0;

            if (*(int *)(work + 0x928) != 0)
            {
                *(int *)(work + 0x928) = 0;
                GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[0], 0, 4);
                *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
            }

            *(int *)(work + 0x940) = 0;
            *(int *)(work + 0x944) = 0x2D;
        }
        else
        {
            *(void **)(work + 0x918) = (void *)s19b_jlamp2_800D571C;
            *(int *)(work + 0x920) = 0;
            *(short *)(work + 0x78) = 0;
            *(short *)(work + 0x74) = 0;
        }
    }
}


extern short         s19a_dword_800C38B0[];
extern unsigned char s19a_dword_800C38CC[];
extern unsigned char s19a_dword_800C38D0[];
extern void          Voicesys_800CE310(void);
extern void          Voicesys_800CE5F8(int a0, int a1);
extern void          Voicesys_800CE734(void);
extern void          s19b_jlamp2_800D5820(char *work, int flag);
extern void         *NewPadVibration(unsigned char *data, int mode);
extern int           GM_GameOverTimer;

void s19b_jlamp2_800D571C(char *work, int time)
{
    if (time == 0)
    {
        if (*(int *)(work + 0x928) != 4)
        {
            *(int *)(work + 0x928) = 4;
            GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[4], 0, 4);
            *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
        }
        Voicesys_800CE310();
        Voicesys_800CE5F8(12, 1);
        Voicesys_800CE734();
    }

    if (time == 0x3D)
    {
        NewPadVibration(s19a_dword_800C38CC, 1);
        NewPadVibration(s19a_dword_800C38D0, 2);
        GM_SeSetMode((SVECTOR *)(work + 0x28), 0x33, 1);
    }

    if (*(short *)(work + 0xBE) != 0)
    {
        GM_GameOverTimer = 1;
        *(void **)(work + 0x918) = (void *)s19b_jlamp2_800D5820;
        *(int *)(work + 0x920) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
    }
}


extern short s19a_dword_800C38B0[];

void s19b_jlamp2_800D5820(char *work, int flag)
{
    if (flag == 0 && *(int *)(work + 0x928) != 5)
    {
        *(int *)(work + 0x928) = 5;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[5], 0, 4);
        *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
    }
}


extern short s19a_dword_800C38B0[];
extern void  s19b_jlamp2_800D5328(char *work, int time);

void s19b_jlamp2_800D5894(char *work)
{
    void (*fn)(char *, int);
    int old;

    (*(TARGET **)(work + 0x910))->class = 1;

    old = *(int *)(work + 0x920);
    fn = (void (*)(char *, int))*(int *)(work + 0x918);
    *(int *)(work + 0x920) = old + 1;

    if (fn == NULL)
    {
        fn = s19b_jlamp2_800D5328;
        *(void **)(work + 0x918) = (void *)fn;

        if (*(int *)(work + 0x928) != 0)
        {
            *(int *)(work + 0x928) = 0;
            GM_ConfigObjectAction((OBJECT *)(work + 0xA4), s19a_dword_800C38B0[0], 0, 4);
            *(SVECTOR *)(work + 0x7E0) = DG_ZeroVector;
        }
    }

    fn(work, old);

    if (GM_PlayerStatus & 0x800000)
    {
        (*(TARGET **)(work + 0x910))->class = 1;
    }
}

/* source/overlays/s19a/s19a_800DAE40.c
 *
 * Takabe jeep-sne act (0x800DAE40, 436 instructions, frame 0xC0).  Port of
 * source/overlays/s19b/takabe/jeep_sne/jeep_sne.c : s19b_jlamp2_800D596C
 * with the s19a revision differences:
 *   - no Takabe_JeepSystem.field_4C 0xFFFF0000 / 0x2 blocks
 *   - no GM_ActObject2/weapon update; the composed matrix (field_8E4) is
 *     copied straight into the 32-byte matrix behind the pointer global at
 *     0x800E0E10 (s19b stores it through work->weapon.objs->world)
 *   - no Takabe_JeepSystem.field_5C store in the homing-tail branch
 *   - the two 12-byte "pivot" constants are at 0x800C38F4 (rot) and
 *     0x800C38FC (offset add) instead of 0x800C3A48 / 0x800C3A50
 *   - the 0x800C3904 reflex counter replaces s19b_dword_800C3A58
 *
 * Work layout is identical to the s19b jeep_sne Work (verified against the
 * disassembly): field_7E0 0x7E0, field_8CC 0x8CC, field_8D4 0x8D4,
 * field_8E4 0x8E4 (MATRIX), field_904/908/90C 0x904/0x908/0x90C,
 * target 0x910, field_918 0x918, field_920 0x920, field_928 0x928,
 * field_92C 0x92C, hp 0x93C, field_940/944/948 0x940/0x944/0x948,
 * field_950 0x950.
 */


typedef struct _SneWork2
{
    GV_ACT         actor;              /* 0x000 */
    CONTROL       *root_ctrl;          /* 0x020 */
    MATRIX        *root_mat;           /* 0x024 */
    CONTROL        control;            /* 0x028 */
    OBJECT         body;               /* 0x0A4 */
    MOTION_CONTROL m_ctrl;
    MOTION_SEGMENT m_segs1[ 16 + 1 ];
    MOTION_SEGMENT m_segs2[ 16 + 1 ];
    SVECTOR        rots[ 16 ];
    SVECTOR        adjust[ 16 ];
    MATRIX         light[ 2 ];
    SVECTOR        field_7E0;
    OBJECT         weapon;
    SVECTOR        field_8CC;
    SVECTOR        field_8D4;
    char           pad_8E4[ 0x8E4 - 0x8D4 - sizeof( SVECTOR ) ];
    MATRIX         field_8E4;
    int            field_904;
    int            field_908;
    int            field_90C;
    char           pad_910[ 0x910 - 0x90C - sizeof( int ) ];
    TARGET        *target;
    char           pad_918[ 0x918 - 0x910 - sizeof( TARGET * ) ];
    void          *field_918;
    char           pad_920[ 0x920 - 0x918 - sizeof( void * ) ];
    int            field_920;
    char           pad3a[ 0x928 - 0x920 - sizeof( int ) ];
    int            field_928;
    int            field_92C;
    char           pad3b[ 0x93C - 0x92C - sizeof( int ) ];
    int            hp;
    int            field_940;
    int            field_944;
    int            field_948;
    char           pad_950[ 0x950 - 0x948 - sizeof( int ) ];
    int            field_950;
    char           pad4[ 0x958 - 0x950 - sizeof( int ) ];
    SVECTOR        pos;
} SneWork2;

extern SVECTOR     s19a_dword_800C38F4;      /* 0x800C38F4 pivot          */
extern SVECTOR     s19a_dword_800C38FC;      /* 0x800C38FC offset         */
extern int         s19a_dword_800C3904;      /* 0x800C3904 reflex counter */
extern MATRIX     *s19a_dword_800E0E10;      /* 0x800E0E10 composed matrix */

extern void        GM_CheckShukanReverse( unsigned short *pInput );
extern void        GM_CheckShukanReverseAnalog( unsigned char *pInput );
extern MATRIX     *RotMatrixZYX( SVECTOR *r, MATRIX *m );
extern MATRIX     *CompMatrix( MATRIX *m0, MATRIX *m1, MATRIX *m2 );
extern void        ReadRotMatrix( MATRIX *m );
extern VECTOR     *Square0( VECTOR *v0, VECTOR *v1 );
extern long        SquareRoot0( long a );
extern long        ratan2( long y, long x );
extern void        GM_GetHomingTarget2( MATRIX *world, int ang, int *yaw, int *pitch,
                                        int map, int max_dist, int max_ang );

void s19a_800DAE40( SneWork2 *work )
{
    SVECTOR  rot;
    MATRIX   mat;
    SVECTOR  vec1;
    SVECTOR  rot2;
    MATRIX   rmat;
    SVECTOR  vec2;
    SVECTOR  vec3;
    VECTOR   vec4;
    int      buttons;
    int      dy;
    int      yaw;
    int      pitch;
    int      dx;
    int      flag;
    int      fp;
    int      thresh;
    int      ang;
    int      dir;
    GV_PAD  *pad;
    DG_OBJ  *obj;
    DG_OBJS *objs;

    dx = 0;
    dy = 0;
    work->field_92C = 0;

    if ( work->field_950 == 0 )
    {
        pad     = GV_PadData;
        buttons = pad->status;

        if ( pad->analog == GV_PAD_ANALOG )
        {
            dx = pad->left_dx;
            dy = pad->left_dy;

            if ( dx >= 0x80 )
            {
                dx -= 0xC0;
                if ( dx < 0 )
                {
                    dx = 0;
                }
            }
            else
            {
                dx -= 0x40;
                if ( dx > 0 )
                {
                    dx = 0;
                }
            }

            if ( dy >= 0x80 )
            {
                dy -= 0xC0;
                if ( dy < 0 )
                {
                    dy = 0;
                }
            }
            else
            {
                dy -= 0x40;
                if ( dy > 0 )
                {
                    dy = 0;
                }
            }

            dx *= 2;
            dy *= 2;
        }

        if ( dx == 0 && dy == 0 )
        {
            if ( buttons & PAD_L )
            {
                dx = -0x80;
            }
            if ( buttons & PAD_R )
            {
                dx = 0x7F;
            }
            if ( buttons & PAD_U )
            {
                dy = -0x80;
            }
            if ( buttons & PAD_D )
            {
                dy = 0x7F;
            }
        }

        if ( GM_PlayerStatus & PLAYER_WATCH )
        {
            GM_CheckShukanReverse( (unsigned short *)&buttons );
            dy += 0x80;
            GM_CheckShukanReverseAnalog( (unsigned char *)&dy );
            dy -= 0x80;
        }
    }
    else
    {
        buttons = 0;
        dy      = 0;
    }

    fp = GM_Camera.first_person;
    if ( fp == 0 )
    {
        if ( s19a_dword_800C3904 > 0 )
        {
            s19a_dword_800C3904--;
        }
        thresh = 0x12;
    }
    else
    {
        if ( s19a_dword_800C3904 < 0xF )
        {
            s19a_dword_800C3904++;
        }
        thresh = 0xD;
    }

    if ( s19a_dword_800C3904 < thresh )
    {
        work->field_948 = 0;
    }
    else
    {
        work->field_948 = 1;
    }

    rot = s19a_dword_800C38F4;
    work->field_8CC.vy = ( work->field_8D4.vy + work->root_ctrl->rot.vy ) & 0xFFF;
    DG_SetPos2( &rot, &work->field_8D4 );
    RotMatrixZYX( &work->field_8D4, &mat );
    mat.t[ 0 ] = rot.vx;
    mat.t[ 1 ] = rot.vy;
    mat.t[ 2 ] = rot.vz;
    CompMatrix( work->root_mat, &mat, &work->field_8E4 );
    *s19a_dword_800E0E10 = work->field_8E4;

    flag = buttons;
    if ( work->field_940 != 0 && work->field_950 == 0 )
    {
        flag &= ~PAD_UDLR;
        dx = 0;
        dy = 0;
        if ( GM_Camera.first_person )
        {
            flag |= 0x10;
        }
        else
        {
            flag &= ~0x10;
        }
    }

    work->field_908 -= dx / 4;
    if ( dx < 0 )
    {
        work->field_92C |= 2;
    }
    else if ( dx > 0 )
    {
        work->field_92C |= 4;
    }

    work->field_8D4.vy = GV_NearExp4P( work->field_8D4.vy, work->field_908 );

    if ( fp == 1 )
    {
        work->field_90C = GV_NearExp4P( work->field_90C, ( dy * 300 ) / 128 );
    }
    else
    {
        work->field_90C = GV_NearExp4P( work->field_90C, 0 );
    }

    if ( work->field_904 != 0 )
    {
        work->field_904--;
    }

    if ( ( buttons & 0x80 ) && work->field_904 == 0 )
    {
        work->field_904 = 3;
        work->field_92C |= 1;
    }

    if ( flag & 0x10 )
    {
        GM_Camera.first_person = 1;
        GM_PlayerStatus |= PLAYER_WATCH;
    }
    else
    {
        GM_Camera.first_person = 0;
        GM_PlayerStatus &= ~PLAYER_WATCH;
    }

    rot2 = s19a_dword_800C38F4;

    if ( fp == 0 )
    {
        GM_PlayerControl->rot = work->field_8CC;
        GM_SnakeCamera.subject_rotate.vy = work->field_8CC.vy;
    }
    else
    {
        GM_PlayerControl->rot.vy = work->field_8CC.vy;
        obj      = &GM_PlayerBody->objs->objs[ 6 ];
        vec3.vx  = obj->world.m[ 0 ][ 2 ];
        vec3.vy  = 0;
        vec3.vz  = obj->world.m[ 2 ][ 2 ];
        ang      = obj->world.m[ 1 ][ 2 ];
        GM_SnakeCamera.subject_rotate.vx = work->field_90C - ratan2( ang, GV_VecLen3( &vec3 ) );
        GM_SnakeCamera.subject_rotate.vy = work->field_8CC.vy;
    }

    vec2    = GM_PlayerControl->rot;
    vec2.vy -= work->root_ctrl->rot.vy;
    DG_SetPos2( &DG_ZeroVector, &vec2 );
    GV_AddVec3( &s19a_dword_800C38FC, &work->field_7E0, &vec1 );
    DG_RotVector( &vec1, &vec1, 1 );
    GV_AddVec3( &vec1, &rot2, &vec1 );
    DG_SetPos2( &vec1, &vec2 );
    ReadRotMatrix( &rmat );
    CompMatrix( work->root_mat, &rmat, (MATRIX *)GM_PlayerBody->objs );

    GM_PlayerControl->mov.vx = work->body.objs->world.t[ 0 ];
    GM_PlayerControl->mov.vy = work->body.objs->world.t[ 1 ];
    GM_PlayerControl->mov.vz = work->body.objs->world.t[ 2 ];

    GM_GetHomingTarget2( (MATRIX *)s19a_dword_800E0E10, work->field_8CC.vy,
                         &yaw, &pitch, GM_CurrentMap, 0x1770, 0x80 );

    objs     = GM_PlayerBody->objs;
    vec4.vx  = objs->world.m[ 0 ][ 2 ];
    vec4.vy  = 0;
    vec4.vz  = objs->world.m[ 2 ][ 2 ];
    Square0( &vec4, &vec4 );
    dir = -ratan2( objs->world.m[ 1 ][ 2 ], SquareRoot0( vec4.vx + vec4.vz ) );

    if ( yaw == -1 )
    {
        work->field_8D4.vx = GV_NearExp4( work->field_8D4.vx, 0 );
    }
    else
    {
        work->field_8D4.vx = GV_NearExp4( work->field_8D4.vx, pitch - dir );
    }
}

void s07b_800D0F94(void *a0)
{
    s19a_800DAE40((SneWork2 *)a0);
    s19b_jlamp2_800D5894((char *)a0);
}
