#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "mgstype.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "libgcl/libgcl.h"
#include "anime/animconv/anime.h"
#include "strcode.h"
#include "takabe/thing.h"

/* s19a_800DB53C.c  —  parked / cutscene jeep ("pkjp_mrl.c", s19a copy)
 *
 *   0x800DB53C  s19a_800DB53C   act                      [xdef]
 *   0x800DB668  s19a_800DB668   initialise (variant 0 = meryl, 1 = otacon)
 *
 * Same skeleton as source/overlays/s19b/takabe/jeep_mrl/jeep_mrl.c; only the
 * strings/model ids and the missing objs[6] snapshot differ.  The state
 * handlers (.c 0x800DBA54, 0x800DB89C ... 0x800DBFB8) and the dispatcher
 * (0x800DC028 / 0x800DC0A0 in s19a_800DC028.c) live in the neighbouring TUs.
 */


extern MATRIX *CompMatrix(MATRIX *m0, MATRIX *m1, MATRIX *m2);
extern void    sna_act_helper2_helper2_80033054(int id, SVECTOR *vec);
SVECTOR s19a_dword_800C3908 = {345, 915, -440};   /* jeep start position */
extern int     s19a_dword_800E0E20;
struct _JeepWork;
void    s19a_800DC0A0(void *work);

/* also used by the pkjp_mrl.c constructor in s19a_800DB89C.c */
const char s19a_aMeryl_800E0380[] = "meryl";

typedef struct _Work
{
    GV_ACT   actor;                                     /* 0x000 */
    CONTROL *root_ctrl;                                 /* 0x020 */
    MATRIX  *root_mat;                                  /* 0x024 */
    CONTROL  control;                                   /* 0x028 */
    OBJECT   body;                                      /* 0x0A4 */
    char     pad_188[0x750 - 0x0A4 - sizeof(OBJECT)];
    SVECTOR  field_750;                                 /* 0x750 */
    char     pad_758[0x7A0 - 0x758];
    MATRIX   field_7A0;                                 /* 0x7A0 */
    char     pad_7C0[0x7E0 - 0x7C0];
    int      field_7E0;                                 /* 0x7E0 */
    int      field_7E4;                                 /* 0x7E4 */
    TARGET  *target;                                    /* 0x7E8 */
    void   (*field_7EC)(struct _Work *, int);           /* 0x7EC */
    char     pad_7F0[0x7F4 - 0x7F0];
    int      field_7F4;                                 /* 0x7F4 frame counter */
    char     pad_7F8[0x7FC - 0x7F8];
    int      field_7FC;                                 /* 0x7FC action id */
    int      field_800;                                 /* 0x800 flags */
    char     pad_804[0x818 - 0x804];
    short    field_818;                                 /* 0x818 */
    short    field_81A;                                 /* 0x81A */
    short    field_81C;                                 /* 0x81C */
    short    field_81E;                                 /* 0x81E */
} Work;

typedef struct _MerylMotionLayout
{
    char            pad_188[0x188];
    MOTION_CONTROL  m_ctrl;                             /* 0x188 */
    MOTION_SEGMENT  m_segs1[17];                        /* 0x1D8 */
    char            pad_43C[0x43C - 0x1D8 - sizeof(MOTION_SEGMENT[17])];
    MOTION_SEGMENT  m_segs2[17];                        /* 0x43C */
    char            pad_6A0[0x6A0 - 0x43C - sizeof(MOTION_SEGMENT[17])];
    SVECTOR         rots[16];                           /* 0x6A0 */
    SVECTOR         adjust[16];                         /* 0x720 */
    MATRIX          light;                              /* 0x7A0 */
} MerylMotionLayout;

void s19a_800DB53C(Work *work)
{
    CONTROL *control;
    OBJECT  *body;
    DG_OBJS *objs;

    control = &work->control;

    s19a_800DC0A0(work);

    body = &work->body;
    GM_ActMotion(body);
    sna_act_helper2_helper2_80033054(work->field_7E0, &work->field_750);
    work->field_750.vy = GV_NearSpeed(work->field_750.vy, work->field_7E4, 200);

    control->turn = DG_ZeroVector;
    control->rot = control->turn;
    control->mov = s19a_dword_800C3908;

    GM_ActControl(control);
    GM_ActObject(body);

    objs = body->objs;
    CompMatrix(work->root_mat, (MATRIX *)objs, (MATRIX *)objs);
    control->mov.vx = objs->world.t[0];
    control->mov.vy = objs->world.t[1];
    control->mov.vz = objs->world.t[2];
    DG_GetLightMatrix(&control->mov, &work->field_7A0);
    GM_MoveTarget(work->target, &control->mov);
}

int s19a_800DB668(Work *work, int name, int variant)
{
    CONTROL           *control;
    OBJECT            *body;
    MerylMotionLayout *motion;
    int                archive;

    control = &work->control;
    if (GM_InitControl(control, name, GM_CurrentMap) < 0)
    {
        return -1;
    }

    control->mov = work->root_ctrl->mov;
    control->rot = work->root_ctrl->rot;
    GM_ConfigControlInterp(control, 4);

    body = &work->body;
    if (variant == 0)
    {
        GM_InitObject(body, GV_StrCode(s19a_aMeryl_800E0380), 0x2D, GV_StrCode("mel_19a"));
        /* EUC-JP: \xa5\xe1\xa5\xea\xa5\xeb  ==  "メリル" */
        work->field_7E0 = GV_StrCode("\xa5\xe1\xa5\xea\xa5\xeb");
        work->field_818 = 0x82;
        work->field_81A = 0x83;
        work->field_81C = 0x84;
        work->field_81E = 0x82;
    }
    else
    {
        GM_InitObject(body, GV_StrCode("otacom"), 0x2D, GV_StrCode("mel_19a"));
        work->field_7E0 = GV_StrCode("\xa5\xe1\xa5\xea\xa5\xeb");
        work->field_818 = 0x85;
        work->field_81A = 0x86;
        work->field_81C = 0x87;
        work->field_81E = 0x85;
    }

    motion = (MerylMotionLayout *)work;
    GM_ConfigObjectJoint(body);
    archive = GV_StrCode("mel_19a");
    GM_ConfigMotionControl(body, &motion->m_ctrl, archive, motion->m_segs1,
                           motion->m_segs2, control, motion->rots);
    GM_ConfigObjectLight(body, &motion->light);
    GM_ConfigObjectAction(body, 14, 0x1C, 0);
    GM_ActMotion(&work->body);
    GM_ConfigMotionAdjust(body, motion->adjust);
    work->target = GM_AllocTarget();

    control->r_sphere = -2;
    return 0;
}


typedef struct _PkjpMrlDieWork
{
    GV_ACT   actor;
    CONTROL *root_ctrl;
    MATRIX  *root_mat;
    CONTROL  control;
    OBJECT   body;
    char     pad[0x7E8 - 0xA4 - sizeof(OBJECT)];
    TARGET  *target;
} PkjpMrlDieWork;

void s19b_jeep_mrl_800D4098( PkjpMrlDieWork *work )
{
    GM_FreeTarget( work->target );
    GM_FreeControl( &work->control );
    GM_FreeObject( &work->body );
}


extern const char s19a_aMeryl_800E0380[];

void *s19b_jeep_mrl_800D40D4(int a0, int a1, void *a2)
{
    char *work;

    work = (char *)GV_NewActor(GV_ACTOR_AFTER, 0x820);
    if (work != NULL)
    {
        GV_SetNamedActor((GV_ACT *)work, (GV_ACTFUNC)s19a_800DB53C, (GV_ACTFUNC)s19b_jeep_mrl_800D4098, "pkjp_mrl.c");
        *(int *)(work + 0x20) = a0;
        *(int *)(work + 0x24) = a1;
        if (s19a_800DB668((Work *)work, GV_StrCode(s19a_aMeryl_800E0380), (int)a2) < 0)
        {
            GV_DestroyActor((GV_ACT *)work);
            return NULL;
        }
    }
    return (void *)work;
}


extern void s19a_800DBA54(char *work, int flag);
extern void s19a_800DBC28(char *work, int flag);
extern void s19b_jeep_sne_800D4414(char *work, int flag);
extern void s19b_jeep_sne_800D4574(char *work, int flag);
extern void s19b_jeep_sne_800D46D4(char *work, int flag);

extern void s19b_jeep_sne_800D424C(char *work, int flag);
extern void s19b_jeep_sne_800D4488(char *work, int flag);

int s19a_800DB950(char *work)
{
    int flag;

    flag = *(int *)(work + 0x800);

    if (flag & 0x2)
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D46D4;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
        return 1;
    }

    if (flag & 0x1)
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D424C;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
        return 1;
    }

    if (flag & 0x20)
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D4414;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
        return 1;
    }

    if (flag & 0x200)
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D4574;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
        return 1;
    }

    if (flag & 0x1000)
    {
        *(void **)(work + 0x7EC) = (void *)s19a_800DBA54;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
        return 1;
    }

    if (flag & 0x2000)
    {
        *(void **)(work + 0x7EC) = (void *)s19a_800DBC28;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
        return 1;
    }

    return 0;
}


void s19b_jeep_sne_800D424C(char *work, int flag)
{
    if (flag == 0)
    {
        *(int *)(work + 0x7FC) = 0;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 0, 0, 4);
    }
    s19a_800DB950(work);
}

/* s19a_800DBA54.c */

/* pjeep/gate .bss state (asm/overlays/s19a/s19a_bss_800E0E10.s) */
extern int  s19a_dword_800E0E18;
extern int  s19a_dword_800E0E1C;

void s19a_800DBB44(char *work, int mode);

void s19a_800DBA54(char *work, int mode)
{
    SVECTOR svec;

    if (mode == 0)
    {
        *(int *)(work + 0x7FC) = 0xE;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 0xE, 0, 4);
    }

    if (mode == 1)
    {
        svec.vx = *(u_short *)&(*(DG_OBJS **)(work + 0xA4))->objs[4].world.t[0];
        svec.vy = *(u_short *)&(*(DG_OBJS **)(work + 0xA4))->objs[4].world.t[1];
        svec.vz = *(u_short *)&(*(DG_OBJS **)(work + 0xA4))->objs[4].world.t[2];
        GM_SeSet(&svec, 0xB2);
    }

    if ((mode & 3) == 2)
    {
        s19a_dword_800E0E1C = 0xFF;
    }

    if (*(short *)(work + 0xBE) != 0)
    {
        if (*(int *)(work + 0x800) & 0x10000)
        {
            *(void **)(work + 0x7EC) = (void *)s19a_800DBB44;
            *(int *)(work + 0x7F4) = 0;
            *(short *)(work + 0x78) = 0;
            *(short *)(work + 0x74) = 0;
        }
        else
        {
            *(int *)(work + 0x7F4) = 0;
        }
    }
}

void s19a_800DBB44(char *work, int mode)
{
    SVECTOR svec;

    if (mode == 0)
    {
        *(int *)(work + 0x7FC) = 0xE;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 0xE, 0, 4);
    }

    if (mode == 1)
    {
        svec.vx = *(u_short *)&(*(DG_OBJS **)(work + 0xA4))->objs[4].world.t[0];
        svec.vy = *(u_short *)&(*(DG_OBJS **)(work + 0xA4))->objs[4].world.t[1];
        svec.vz = *(u_short *)&(*(DG_OBJS **)(work + 0xA4))->objs[4].world.t[2];
        GM_SeSet(&svec, 0xB1);
    }

    if ((mode & 3) == 2)
    {
        s19a_dword_800E0E1C = 0xFF;
    }

    if (*(short *)(work + 0xBE) != 0)
    {
        s19a_dword_800E0E18 = 1;
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D424C;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
    }
}

void s19a_800DBC28(char *work, int mode)
{
    SVECTOR vec;
    int     ang;

    if (mode == 0)
    {
        *(int *)(work + 0x7FC) = 0;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 0, 0, 4);
    }

    GV_SubVec3(&GM_PlayerPosition, (SVECTOR *)(work + 0x28), &vec);

    ang = -ratan2(vec.vz, vec.vx) - *(short *)(work + 0x32);
    ang &= 0xFFF;
    if (ang & 0x800)
    {
        ang -= 0x1000;
    }
    if (ang < -0x400)
    {
        ang = -0x400;
    }
    if (ang > 0x400)
    {
        ang = 0x400;
    }

    *(int *)(work + 0x7E4) = ang;

    if (!(*(int *)(work + 0x800) & 0x2000))
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D424C;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
        *(int *)(work + 0x7E4) = 0;
    }
}


void s19b_jeep_sne_800D4414(char *work, int flag)
{
    if (flag == 0)
    {
        *(int *)(work + 0x7FC) = 7;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 7, 0, 4);
    }
    if (!s19a_800DB950(work) && *(short *)(work + 0xBE) != 0)
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D4488;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
    }
}


extern void s19b_jeep_sne_800D4500(char *work, int flag);

void s19b_jeep_sne_800D4488(char *work, int flag)
{
    if (flag == 0)
    {
        *(int *)(work + 0x7FC) = 8;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 8, 0, 0);
    }
    if (!s19a_800DB950(work) && !(*(int *)(work + 0x800) & 0x20000))
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D4500;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
    }
}


void s19b_jeep_sne_800D4500(char *work, int flag)
{
    if (flag == 0)
    {
        *(int *)(work + 0x7FC) = 9;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 9, 0, 4);
    }
    if (!s19a_800DB950(work) && *(short *)(work + 0xBE) != 0)
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D424C;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
    }
}


extern void s19b_jeep_sne_800D45E8(char *work, int flag);

void s19b_jeep_sne_800D4574(char *work, int flag)
{
    if (flag == 0)
    {
        *(int *)(work + 0x7FC) = 1;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 1, 0, 4);
    }
    if (!s19a_800DB950(work) && *(short *)(work + 0xBE) != 0)
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D45E8;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
    }
}


extern void s19b_jeep_sne_800D4660(char *work, int flag);

void s19b_jeep_sne_800D45E8(char *work, int flag)
{
    if (flag == 0)
    {
        *(int *)(work + 0x7FC) = 2;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 2, 0, 0);
    }
    if (!s19a_800DB950(work) && !(*(int *)(work + 0x800) & 0x20000))
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D4660;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
    }
}


void s19b_jeep_sne_800D4660(char *work, int flag)
{
    if (flag == 0)
    {
        *(int *)(work + 0x7FC) = 3;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 3, 0, 4);
    }
    if (!s19a_800DB950(work) && *(short *)(work + 0xBE) != 0)
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D424C;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
    }
}


void s19b_jeep_sne_800D46D4(char *work, int flag)
{
    if (flag == 0)
    {
        *(int *)(work + 0x7FC) = 13;
        GM_ConfigObjectAction((OBJECT *)(work + 0xA4), 13, 0, 4);
        GM_SeSet((SVECTOR *)(work + 0x28), *(short *)(work + 0x818));
    }
    if (*(short *)(work + 0xBE) != 0)
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D424C;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
    }
}

typedef struct _JeepWork
{
    GV_ACT   actor;                                     /* 0x000 */
    CONTROL *root_ctrl;                                 /* 0x020 */
    MATRIX  *root_mat;                                  /* 0x024 */
    CONTROL  control;                                   /* 0x028 */
    OBJECT   body;                                      /* 0x0A4 */
    char     pad_188[0x750 - 0x0A4 - sizeof(OBJECT)];
    SVECTOR  field_750;                                 /* 0x750 */
    char     pad_758[0x7A0 - 0x758];
    MATRIX   field_7A0;                                 /* 0x7A0 */
    char     pad_7C0[0x7E0 - 0x7C0];
    int      field_7E0;                                 /* 0x7E0 */
    int      field_7E4;                                 /* 0x7E4 */
    TARGET  *target;                                    /* 0x7E8 */
    void   (*field_7EC)(struct _JeepWork *, int);       /* 0x7EC */
    char     pad_7F0[0x7F4 - 0x7F0];
    int      field_7F4;                                 /* 0x7F4 frame counter */
    char     pad_7F8[0x7FC - 0x7F8];
    int      field_7FC;                                 /* 0x7FC action id */
    int      field_800;                                 /* 0x800 flags */
} JeepWork;

void s19a_800DC028(JeepWork *work)
{
    void (*handler)(JeepWork *, int);
    int    frame;
    int    action;

    frame = work->field_7F4;
    handler = work->field_7EC;
    work->field_7F4 = frame + 1;

    if (handler == NULL)
    {
        handler = (void (*)(JeepWork *, int))s19a_800DBA54;
        action = 14;

        work->field_7EC = handler;
        /* retail stores the action before the call; the materialisation of
         * the constant in $a1 is what feeds $v0 here. */
        work->field_7FC = action;
        GM_ConfigObjectAction(&work->body, action, 0, 0);
    }

    handler(work, frame);
}

void s19a_800DC0A0(void *arg0)
{
    JeepWork *work = (JeepWork *)arg0;
    int mask;

    mask = s19a_dword_800E0E20;
    work->field_800 = mask;
    s19a_dword_800E0E20 = mask & 0xFFFF0000;

    s19a_800DC028(work);
}


