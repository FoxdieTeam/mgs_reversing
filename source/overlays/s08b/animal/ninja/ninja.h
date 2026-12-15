#ifndef _NINJA_H_
#define _NINJA_H_

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "mts.h"        // for fprintf
#include "game.h"
#include "game/jimctrl.h"

#include "anime/animconv/anime.h"
#include "bullet/blast.h"
#include "chara/snake/sna_init.h"
#include "equip/equip.h"
#include "okajima/blood.h"
#include "okajima/bullet.h"
#include "okajima/plasma.h"
#include "okajima/spark.h"
#include "takabe/cinema.h"
#include "takabe/windcrcl.h"

#define NINJA_FLAG_CLOAK  0x02  /* cloaked; checked with STATE_THERMG */
#define NINJA_FLAG_CLONES 0x04  /* clone phase; drives the visibility flicker */

#define TARGET_FLAG (TARGET_AVAIL | TARGET_CAPTURE | TARGET_POWER | TARGET_PUSH | TARGET_SEEK)

struct _Work;
typedef void (*NinjaFunc)(struct _Work *);

typedef void (*NinjaAction)(struct _Work *, int);

/* copy of a HZD route; pad of each point holds the point's command */
typedef struct _NinjaRoute
{
    int     n_points;
    SVECTOR points[32];
} NinjaRoute;

/* route graph link: node followed by up to three neighbours (-1: none) */
typedef struct _NinjaRouteLink
{
    u_char      node;
    signed char next[3];
} NinjaRouteLink;

typedef struct _Work
{
    GV_ACT         actor;                /* 0x000 */
    CONTROL        control;              /* 0x020 */
    OBJECT         body;                 /* 0x09C */
    MOTION_CONTROL m_ctrl;               /* 0x180 */
    MOTION_SEGMENT m_segs1[17];          /* 0x1D0 */
    MOTION_SEGMENT m_segs2[17];          /* 0x434 */
    SVECTOR        rots[16];             /* 0x698 */
    SVECTOR        adjust[16];           /* 0x718 */
    MATRIX         light[2];             /* 0x798 */
    int            field_7D8;            /* 0x7D8 */
    OBJECT         weapon;               /* 0x7DC */
    int            field_8C0;            /* 0x8C0 */
    TARGET        *target;               /* 0x8C4 */
    TARGET         field_8C8;            /* 0x8C8 */
    HOMING        *hom;                  /* 0x910 */
    int            step_vy;              /* 0x914 */
    SVECTOR        origin;               /* 0x918 */
    NinjaRoute     routes[16];           /* 0x920 */
    short          n_routes;             /* 0x1960 */
    char           pad_1962[2];
    short          route;                /* 0x1964 */
    short          route_point;          /* 0x1966 */
    SVECTOR        target_pos;           /* 0x1968 */
    int            target_addr;          /* 0x1970 */
    int            field_1974;           /* 0x1974 */
    int            field_1978;           /* 0x1978 */
    int            field_197C;           /* 0x197C */
    SVECTOR        field_1980;           /* 0x1980 */
    int            saved_addr;           /* 0x1988 */
    SVECTOR        saved_pos;            /* 0x198C */
    NinjaAction    action;               /* 0x1994 */
    NinjaAction    action2;              /* 0x1998 */
    int            time;                 /* 0x199C */
    int            time2;                /* 0x19A0 */
    int            motion;               /* 0x19A4 */
    int            actend;               /* 0x19A8 */
    int            player_visible;       /* 0x19AC */
    int            command;              /* 0x19B0 */
    int            dir;                  /* 0x19B4 */
    int            field_19B8;           /* 0x19B8 */
    GV_ACT        *kogaku;               /* 0x19BC */
    int            flags;                /* 0x19C0: reset by the think every frame */
    int            think1;               /* 0x19C4 */
    int            think2;               /* 0x19C8 */
    int            think3;               /* 0x19CC */
    int            count3;               /* 0x19D0 */
    int            think_time;           /* 0x19D4: frames since the last think2/think3 change */
    int            field_19D8;           /* 0x19D8 */
    int            field_19DC;           /* 0x19DC */
    int            field_19E0;           /* 0x19E0 */
    int            life;                 /* 0x19E4 */
    char           pad_19E8[4];
    int            field_19EC;           /* 0x19EC */
    int            field_19F0;           /* 0x19F0 */
    int            tenmetu_force;        /* 0x19F4 */
    int            katana_state;         /* 0x19F8 */
    int            bunsin_state;         /* 0x19FC */
    int            field_1A00;           /* 0x1A00 */
    int            sphere_state;         /* 0x1A04 */
    int            field_1A08;           /* 0x1A08 */
    int            field_1A0C;           /* 0x1A0C */
    int            sphere_mode;          /* 0x1A10: 1 = in the special zone (r_sphere -1), 2 = above y 3800 (r_sphere -2), else eases to 450 */
    int            field_1A14;           /* 0x1A14 */
    GV_ACT        *clone1;               /* 0x1A18 */
    GV_ACT        *clone2;               /* 0x1A1C */
    void          *bunsin1;              /* 0x1A20 */
    void          *bunsin2;              /* 0x1A24 */
    int            player_dir;           /* 0x1A28 */
    int            player_dist;          /* 0x1A2C */
    char           pad_1A30[4];
    int            damage_mode;          /* 0x1A34 */
    int            last_damage_mode;     /* 0x1A38 */
    int            combo;                /* 0x1A3C */
    NinjaFunc      funcs[8];             /* 0x1A40 */
    SVECTOR        shadow_verts[4];      /* 0x1A60 */
    DG_PRIM       *shadow_prim;          /* 0x1A80 */
    SVECTOR        field_1A84;           /* 0x1A84 */
    int            param_e;              /* 0x1A8C */
    int            proc_w;               /* 0x1A90 */
    int            proc_b;               /* 0x1A94 */
    int            vox[0x23];            /* 0x1A98 */
    short          knock_timer;          /* 0x1B24 */
    short          field_1B26;           /* 0x1B26 */
    short          field_1B28;           /* 0x1B28 */
    char           pad_1B2A[2];
    u_char         damage[6];            /* 0x1B2C */
    char           pad_1B32[2];
} Work;

/* forward declarations for helpers called by the migrated functions */
extern int   s08b_bunsin2_800C9978(OBJECT *body);
extern void  s08b_bunsin2_800CDE74(Work *work);
extern void  s08b_bunsin2_800CE0A4(Work *work);
extern void  s08b_bunsin2_800CE180(Work *work);
extern int   s08b_bunsin2_800CE584(Work *work);
extern void  s08b_bunsin2_800CE800(Work *work, int arg);
extern int   s08b_bunsin2_800CE8A0(Work *work);
extern void  s08b_bunsin2_800CEFF4(Work *work);
extern void  s08b_bunsin2_800CEB40(Work *work);
extern int   s08b_bunsin2_800CF150(Work *work);
extern int   s08b_bunsin2_800CF354(Work *work);
extern void  s08b_bunsin2_800CF660(Work *work);
extern int   s08b_bunsin2_800CFB98(Work *work);
extern int   s08b_bunsin2_800D0078(Work *work);
extern int   s08b_bunsin2_800D0550(Work *work);
extern void  s08b_bunsin2_800D0B4C(Work *work);
extern void  s08b_bunsin2_800D1F9C(Work *work);
extern void  s08b_bunsin2_800D2BFC(Work *work);
extern void  s08b_bunsin2_800D401C(Work *work);
extern void  s08b_bunsin2_800D452C(Work *work);
extern void  s08b_bunsin2_800D4FBC(MATRIX *world, int type);
extern void  s08b_bunsin2_800D53E8(int a0, int a1);
extern void  s08b_bunsin2_800D5434(void);
extern void *s08b_p_sphere_800D9834(DG_OBJS **parent, int *state);
extern int   okajima_CHAF_LIFE;
extern int     s08b_dword_800C3440;
extern int     s08b_dword_800C3444;
extern int     s08b_dword_800C3448;
extern int     s08b_dword_800C344C;
extern int     s08b_dword_800C3450;
extern SVECTOR s08b_dword_800C3460[];
extern SVECTOR s08b_dword_800C3568[];
extern SVECTOR s08b_dword_800C3490[];
extern SVECTOR s08b_dword_800C34B0[];
extern SVECTOR s08b_dword_800C34D0[];
extern SVECTOR s08b_dword_800C34F8[];
extern int     s08b_dword_800C3588;

extern void AN_NinjaEye(MATRIX *pos);
extern SVECTOR s08b_dword_800C33F0;
extern SVECTOR s08b_dword_800C33F8;
extern SVECTOR s08b_dword_800C3400;
extern SVECTOR s08b_dword_800C3408;
extern SVECTOR s08b_dword_800C3410;
extern SVECTOR s08b_dword_800C3430;
extern int     s08b_dword_800C3438;
extern short   s08b_dword_800C33A0[];
extern MENU_BAR_CONF s08b_dword_800C3380;
extern int     s08b_dword_800C338C;
extern SVECTOR s08b_dword_800C3390;
extern SVECTOR s08b_dword_800C3398;
extern NinjaFunc s08b_dword_800C3418[];
extern int     s08b_dword_800C343C;
extern int     s08b_dword_800C3454;
extern SVECTOR s08b_dword_800C3458;
extern short   s08b_dword_800C3510[][2];
extern NinjaRouteLink s08b_dword_800C3518[20];
extern SVECTOR s08b_dword_800C358C;
extern int     s08b_dword_800C3594;

extern BLAST_DATA blast_data_8009F4B8[8]; // in bullet/blast.c
extern CONTROL *s08b_dword_800E4314;
extern int     *s08b_dword_800E4318;
extern Work    *s08b_dword_800E431C;
extern int   s08b_dword_800E4320;
extern int   s08b_dword_800E4324;
extern int   s08b_dword_800E4334[3];
extern int   s08b_dword_800E4340;

extern const char s08b_aDcountd_800E39B8[];

int  s08b_bunsin2_800C9120(Work *work);
int  s08b_bunsin2_800C9548(Work *work);
int  s08b_bunsin2_800C9588(Work *work, int arg);
void s08b_bunsin2_800C9B38(Work *work, int first);
void s08b_bunsin2_800C9C74(Work *work, int first);
void s08b_bunsin2_800C9F74(Work *work, int time);
void s08b_bunsin2_800CA11C(Work *work, int time);
void s08b_bunsin2_800CA298(Work *work, int time);
void s08b_bunsin2_800CA414(Work *work, int time);
void s08b_bunsin2_800CA5D8(Work *work, int time);
void s08b_bunsin2_800CA858(Work *work, int time);
void s08b_bunsin2_800CAA78(Work *work, int first);
void s08b_bunsin2_800CAB50(Work *work, int first);
void s08b_bunsin2_800CAC3C(Work *work, int first);
void s08b_bunsin2_800CAD28(Work *work, int time);
void s08b_bunsin2_800CAE14(Work *work, int time);
void s08b_bunsin2_800CAF6C(Work *work, int time);
void s08b_bunsin2_800CAFF8(Work *work, int time);
void s08b_bunsin2_800CB0A8(Work *work, int time);
void s08b_bunsin2_800CB158(Work *work, int time);
void s08b_bunsin2_800CB210(Work *work, int time);
void s08b_bunsin2_800CB2AC(Work *work, int time);
void s08b_bunsin2_800CB38C(Work *work, int time);
void s08b_bunsin2_800CB444(Work *work, int time);
void s08b_bunsin2_800CB52C(Work *work, int time);
void s08b_bunsin2_800CB7A0(Work *work, int time);
void s08b_bunsin2_800CB914(Work *work, int time);
void s08b_bunsin2_800CBAA4(Work *work, int time);
void s08b_bunsin2_800CBCEC(Work *work, int time);
void s08b_bunsin2_800CBE30(Work *work, int time);
void s08b_bunsin2_800CC080(Work *work, int time);
void s08b_bunsin2_800CC2F8(Work *work, int time);
void s08b_bunsin2_800CC434(Work *work, int time);
void s08b_bunsin2_800CCA4C(Work *work, int time);
void s08b_bunsin2_800CC578(Work *work, int time);
void s08b_bunsin2_800CC71C(Work *work, int time);
void s08b_bunsin2_800CC7EC(Work *work, int time);
void s08b_bunsin2_800CC90C(Work *work, int time);
void s08b_bunsin2_800CCAF0(Work *work, int time);
void s08b_bunsin2_800CD544(Work *work, int index);
GV_ACT *Bunsin2_800C8F04(int name, int map, CONTROL *control, int type);
int  s08b_bunsin2_800CD914(Work *work, int index);
void s08b_bunsin2_800CD2E8(Work *work);
int  s08b_bunsin2_800CD298(int a, int b, int c);
int  s08b_bunsin2_800CD2C0(int a, int b, int c);
int  s08b_bunsin2_800CD95C(Work *work, void *func);
void *NewBunsin2(OBJECT *root_obj, int arg1, int *arg2);
void *NewTenmetu(MATRIX *world, int *force);
void *NewKatana(MATRIX *world, SVECTOR *svec1, SVECTOR *svec2, int *enable);
void s08b_bunsin2_800CDB10(Work *work);
void s08b_bunsin2_800D4ED0(Work *work);

void s08b_ninja_800C800C(void);

void s08b_ninja_800C7914(short *a, short *b, short *out);
void s08b_ninja_800C796C(SVECTOR *a, SVECTOR *b);
void s08b_ninja_800C79D4(int a0);
void s08b_ninja_800C79F0(void);
int s08b_ninja_800C7A3C(void);
void s08b_ninja_800C7B68(void);
int s08b_ninja_800C7BC8(void);
int s08b_ninja_800C7CF4(void);
void s08b_ninja_800C7E14(void);
void s08b_ninja_800C7ED8(void);
void s08b_ninja_800C7F74(void);
void s08b_ninja_800C811C(Work *work);
int s08b_ninja_800C8170(void);
void s08b_ninja_800C81C8(Work *work);
void s08b_ninja_800C8354(Work *work);
int s08b_ninja_800C83CC(Work *work, int name, int where);
int s08b_ninja_800C8558(Work *work);
int s08b_ninja_800C8624(Work *work);
void s08b_ninja_800C8848(Work *work);
int s08b_ninja_800C8930(char *opt, int *out);
int s08b_ninja_800C8988(Work *work);
int s08b_ninja_800C89E8(char *opt, char *out);
int s08b_ninja_800C8A40(Work *work);
void s08b_bunsin2_800C8F0C(Work *work);
void s08b_bunsin2_800C8FF8(Work *work);
void s08b_bunsin2_800C908C(Work *work);
int s08b_bunsin2_800C9120(Work *work);
int s08b_bunsin2_800C933C(Work *work);
int s08b_bunsin2_800C9514(Work *work);
int s08b_bunsin2_800C9548(Work *work);
int s08b_bunsin2_800C9588(Work *work, int mode);
int s08b_bunsin2_800C9978(OBJECT *body);
int s08b_bunsin2_800C9A58(OBJECT *parent);
void s08b_bunsin2_800C9B38(Work *work, int first);
int s08b_bunsin2_800C9BF8(SVECTOR *pos);
void s08b_bunsin2_800CA11C(Work *work, int time);
void s08b_bunsin2_800CA298(Work *work, int time);
void s08b_bunsin2_800CA5D8(Work *work, int time);
void s08b_bunsin2_800CA858(Work *work, int time);
void s08b_bunsin2_800CAA78(Work *work, int first);
void s08b_bunsin2_800CAB50(Work *work, int first);
void s08b_bunsin2_800CAC3C(Work *work, int first);
void s08b_bunsin2_800CAD28(Work *work, int time);
void s08b_bunsin2_800CAE14(Work *work, int time);
void s08b_bunsin2_800CAF6C(Work *work, int time);
void s08b_bunsin2_800CAFF8(Work *work, int time);
void s08b_bunsin2_800CB0A8(Work *work, int time);
void s08b_bunsin2_800CB158(Work *work, int time);
void s08b_bunsin2_800CB210(Work *work, int time);
void s08b_bunsin2_800CB2AC(Work *work, int time);
void s08b_bunsin2_800CB38C(Work *work, int time);
void s08b_bunsin2_800CB444(Work *work, int time);
void s08b_bunsin2_800CB52C(Work *work, int time);
void s08b_bunsin2_800CB7A0(Work *work, int time);
void s08b_bunsin2_800CB914(Work *work, int time);
void s08b_bunsin2_800CBAA4(Work *work, int time);
void s08b_bunsin2_800CBCEC(Work *work, int time);
void s08b_bunsin2_800CBE30(Work *work, int time);
void s08b_bunsin2_800CC080(Work *work, int time);
void s08b_bunsin2_800CC2F8(Work *work, int time);
void s08b_bunsin2_800CC434(Work *work, int time);
void s08b_bunsin2_800CC578(Work *work, int time);
void s08b_bunsin2_800CC71C(Work *work, int time);
void s08b_bunsin2_800CC7EC(Work *work, int time);
void s08b_bunsin2_800CC90C(Work *work, int time);
void s08b_bunsin2_800CCA4C(Work *work, int time);
void s08b_bunsin2_800CCAF0(Work *work, int time);
void s08b_bunsin2_800CCD18(Work *work);
void s08b_bunsin2_800CCD40(Work *work);
void s08b_bunsin2_800CCD74(Work *work);
void s08b_bunsin2_800CCDBC(Work *work);
void s08b_bunsin2_800CCE34(Work *work);
void s08b_bunsin2_800CCF8C(Work *work);
void s08b_bunsin2_800CD000(Work *work);
int s08b_bunsin2_800CD298(int a, int b, int c);
int s08b_bunsin2_800CD2C0(int a, int b, int c);
void s08b_bunsin2_800CD2E8(Work *work);
void s08b_bunsin2_800CD544(Work *work, int index);
void s08b_bunsin2_800CD5AC(Work *work, int index);
void s08b_bunsin2_800CD614(Work *work);
void s08b_bunsin2_800CD690(Work *work);
void s08b_bunsin2_800CD770(Work *work);
void s08b_bunsin2_800CD808(Work *work);
void s08b_bunsin2_800CD87C(Work *work);
void s08b_bunsin2_800CD8D8(Work *work);
int s08b_bunsin2_800CD914(Work *work, int index);
int s08b_bunsin2_800CD95C(Work *work, void *func);
void s08b_bunsin2_800CD990(Work *work);
void s08b_bunsin2_800CD9F0(Work *work);
void s08b_bunsin2_800CDA40(Work *work);
void s08b_bunsin2_800CDB10(Work *work);
void s08b_bunsin2_800CDB54(int vox_code);
void s08b_bunsin2_800CDBAC(Work *work);
void s08b_bunsin2_800CDDD8(Work *work);
void s08b_bunsin2_800CDE74(Work *work);
void s08b_bunsin2_800CDF68(Work *work);
void s08b_bunsin2_800CDFA0(Work *work);
void s08b_bunsin2_800CDFF8(Work *work);
void s08b_bunsin2_800CE024(Work *work);
void s08b_bunsin2_800CE064(Work *work);
void s08b_bunsin2_800CE0A4(Work *work);
void s08b_bunsin2_800CE180(Work *work);
void s08b_bunsin2_800CE21C(Work *work);
void s08b_bunsin2_800CE2E8(Work *work);
void s08b_bunsin2_800CE398(Work *work);
int s08b_bunsin2_800CE584(Work *work);
void s08b_bunsin2_800CE800(Work *work, int direction);
int s08b_bunsin2_800CE8A0(Work *work);
void s08b_bunsin2_800CE9BC(Work *work);
int s08b_bunsin2_800CEA34(Work *work, int address);
void s08b_bunsin2_800CEB40(Work *work);
int s08b_bunsin2_800CECB4(Work *work);
int s08b_bunsin2_800CEE18(Work *work);
int s08b_bunsin2_800CEE68(Work *work);
int s08b_bunsin2_800CEEB8(Work *work, int arg1);
int s08b_bunsin2_800CEF34(int a, int b);
int s08b_bunsin2_800CEF94(NinjaRoute *p, int n, int initial);
void s08b_bunsin2_800CEFC0(NinjaRoute *routes, int val, short *out_count, short *out_rem);
void s08b_bunsin2_800CEFF4(Work *work);
int s08b_bunsin2_800CF150(Work *work);
int s08b_bunsin2_800CF254(Work *work);

#endif /* _NINJA_H_ */
