#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"
#include "vibrate.h"

#include "anime/animconv/anime.h"
#include "chara/snake/shadow.h"
#include "equip/equip.h"
#include "okajima/blood.h"
#include "okajima/d_blood.h"
#include "takabe/goggle.h"
#include "takabe/goggleir.h"

#define __SNAKE18_HACK__
#include "bullet/bullet.h"
#include "weapon/weapon.h"

#ifdef __SNAKE18_HACK__
// BUG: Called with too few arguments.
extern void *NewBakudan();
#endif

/*---------------------------------------------------------------------------*/

#define MOTION_DATA GV_StrCode( "sne_18vs" )
#define BODY_DATA   GV_StrCode( "sne_nude" )
#define BODY_DATA2  GV_StrCode( "ippanhei" )

#define TARGET_FLAG (TARGET_CAPTURE|TARGET_POWER|TARGET_PUSH|TARGET_SEEK\
                    |TARGET_TOUCH)
#define BODY_FLAG   (DG_FLAG_TEXT|DG_FLAG_TRANS|DG_FLAG_SHADE|DG_FLAG_GBOUND\
                    |DG_FLAG_AMBIENT|DG_FLAG_IRTEXTURE)


typedef struct {
    u_char stand;
    u_char setup;
    u_char squat;
    u_char crouch;
    u_char against_wall;
    u_char squat_against_wall;
    u_char tap_wall_r;
    u_char tap_wall_l;
} ACTSTILL;

typedef struct {
    u_char stand;
    u_char setup;
    u_char squat;
    u_char crouch;
    u_char crouch_backwards;
    u_char against_wall_r;
    u_char against_wall_l;
    u_char field_7;
    u_char field_8;
    u_char aim;
    u_char turn_l;
    u_char turn_r;
    u_char field_C;
} ACTMOVE;

typedef struct {
    u_char crouch;
    u_char squat;
    u_char stand;
} ACTTRANS;

typedef struct {
    unsigned char field_0;
    unsigned char field_1;
    unsigned char field_2;
    unsigned char field_3;
    unsigned char field_4;
    unsigned char field_5;
    unsigned char field_6;
    unsigned char field_7;
    unsigned char field_8;
    unsigned char field_9;
    unsigned char field_A;
    unsigned char field_B;
    unsigned char field_C;
    unsigned char field_D;
} ACTDAMAGE;

typedef struct {
    u_char aim;
    u_char reload;
    u_char punch;
    u_char setup;
    u_char shoot;
    u_char field_5;
    u_char field_6;
    u_char field_7;
    u_char field_8;
} ACTATTACK;

typedef struct {
    ACTSTILL  *still;
    ACTMOVE   *move;
    ACTTRANS  *trans;
    ACTDAMAGE *damage;
    ACTATTACK *attack;
    u_char    *special1;
    u_char    *special2;
} ACTPACK;

typedef struct {
    short type;
    short field_2;
    short field_4;
    short look_min;
    short look_max;
    short look_up;
    short look_down;
    short turn_r;
    short turn_l;
    short field_12;
} WATCH_SET;

typedef struct {
    u_short n_acts;
    u_short action[4];
    short   dir[4];
    short   end_dir;
    short   end_stance;
} ACT;

typedef struct {
    DG_TEX  *tex;
    DG_PRIM *prim;
    SVECTOR  vertices[4];
} LSIGHT;

struct _Work;

typedef void (*ACTION)(struct _Work *, int);
typedef void *(*EQUIP)(CONTROL *, OBJECT *, int);

typedef struct _Work {
    GV_ACT         actor;
    CONTROL        control;
    OBJECT         body;
    MOTION_CONTROL m_ctrl;
    MOTION_SEGMENT m_segs1[17];
    MOTION_SEGMENT m_segs2[17];
    SVECTOR        rots[16];
    SVECTOR        adjust[16];
    int            hzd_addr;
    MATRIX         light[2];
    void          *shadow;
    int           *enable_shadow;
    int            flag;
    TARGET        *target;
    TARGET         attack;
    TARGET        *victim;
    SVECTOR        field_838;
    int            field_840[2];
    SVECTOR        field_848;
    void          *subweapon;
    ACTION         weapon_action;
    int            weapon_time;
    u_long         trigger;
    short         *n_bullets;
    int            weapon;
    int            weapon_type;
    short          weapon_data;
    short          weapon_data2;
    LSIGHT         lsight;
    void          *subitem;
    int            item;
    int            item_type;
    GV_PAD        *pad;
    ACTPACK       *actpack;
    ACTION         action;
    int            time;
    ACTION         action2;
    int            time2;
    ACTION         operate;
    ACTION         operate2;
    WATCH_SET      watch_set;
    ACT            act;
    short          height;
    int            field_8F0;
    int            actend;
    short          field_8F8;
    short          life_prev;
    u_char         invuln_time;
    u_char         field_8FD;
    short          stance;
    short          r_sphere;
    short          field_902;
    SVECTOR        gravity;
    char           vibtime;
    char           vibtime2;
    char           field_90E;
    short          local_data;
    short          local_data2;
    SVECTOR        field_914;
    SVECTOR        field_91C;
    short          global_data;
    short          field_926;
    short          field_928;
    u_short        motion_name;
    u_short        field_92C;
    short          field_92E;
    int            side;
    int            field_934;
    SVECTOR        field_938;
} Work;

typedef struct {
    SVECTOR pos;
    SVECTOR size;
    SVECTOR force;
    int     life;
    int     faint;
} PUNCH;

typedef struct WeaponCreateEntry {
    void *(*mCreateActorFn)(CONTROL *, OBJECT *, int, u_long *, int);
    ACTION mStateFn;
} WeaponCreateEntry;

static inline void SetAction( Work *work, int action, int interp )
{
    if (work->body.action != action)
    {
        GM_ConfigObjectAction( &work->body, action, 0, interp );
    }
}

static inline void SetAction2( Work *work, int action, int interp, int mask )
{
    if ( work->body.action2 != action )
    {
        GM_ConfigObjectOverride( &work->body, action, 0, interp, mask );
    }
}

static inline void SetMode(Work *work, ACTION action)
{
    work->action = action;
    work->time = 0;
    work->local_data = work->local_data2 = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
}

/*---------------------------------------------------------------------------*/

extern int dword_8009F46C[];
extern SVECTOR svector_8009F478;

static void d18a_snake18_800CD64C(Work *work, int time);
static void d18a_snake18_800CD768(Work *work, int time);
static void d18a_snake18_800CD808(Work *work, int time);
static void d18a_snake18_800CD9A8(Work *work, int time);
static void d18a_snake18_800CDC3C(Work *work, int time);
static void d18a_snake18_800CDD4C(Work *work, int time);
static void d18a_snake18_800CDE8C(Work *work, int time);
static void d18a_snake18_800CDFC8(Work *work, int time);
static void d18a_snake18_800CE09C(Work *work, int time);
static void d18a_snake18_800CE210(Work *work, int time);
static void d18a_snake18_800CE38C(Work *work, int time);
static void d18a_snake18_800CE4E4(Work *work, int time);
static void d18a_snake18_800CE6B0(Work *work, int time);
static void OP_None(Work *work, int time);
static void d18a_snake18_800CE7C4(Work *work, int time);
static void d18a_snake18_800CE834(Work *work, int time);
static void d18a_snake18_800CE8E0(Work *work, int time);
static void d18a_snake18_800CE998(Work *work, int time);
static void UpdateWeapon(Work *work, int time);
static void UpdateBomb(Work *work, int time);
static void UpdateMelee(Work *work, int time);
static void d18a_snake18_800CED2C(Work *work, int time);
static void d18a_snake18_800CEDB0(Work *work, int time);
static void d18a_snake18_800CEEAC(Work *work, int time);
static void d18a_snake18_800CEF0C(Work *work, int time);
static void d18a_snake18_800CEF44(Work *work, int time);
static void d18a_snake18_800CF03C(Work *work, int time);
static void d18a_snake18_800CF198(Work *work, int time);
static void d18a_snake18_800CF39C(Work *work, int time);
static void d18a_snake18_800CF718(Work *work, int time);
static void d18a_snake18_800CF744(Work *work, int time);
static void d18a_snake18_800CF990(Work *work, int time);
static void d18a_snake18_800CFB04(Work *work, int time);
static void d18a_snake18_800CFD18(Work *work, int time);
static void d18a_snake18_800CFEE8(Work *work, int time);
static void d18a_snake18_800CFF5C(Work *work, int time);
static void d18a_snake18_800D00E0(Work *work, int time);
static void d18a_snake18_800D01D8(Work *work, int time);
static void d18a_snake18_800D09B4(Work *work, int time);
static void d18a_snake18_800D0A10(Work *work, int time);
static void d18a_snake18_800D0AF8(Work *work, int time);
static void d18a_snake18_800D0B4C(Work *work, int time);
static void d18a_snake18_800D0B84(Work *work, int time);
static void d18a_snake18_800D1424(Work *work, int time);
static void d18a_snake18_800D1598(Work *work, int time);
static void d18a_snake18_800D1750(Work *work, int time);
static void d18a_snake18_800D1814(Work *work, int time);
static void d18a_snake18_800D18EC(Work *work, int time);
static void d18a_snake18_800D198C(Work *work, int time);
static void d18a_snake18_800D1A6C(Work *work, int time);
static void d18a_snake18_800D1B3C(Work *work, int time);
static void UpdateRifle(Work *work, int time);
static void UpdateAAM(Work *work, int time);
static void d18a_snake18_800D200C(Work *work, int time);
static void d18a_snake18_800D20EC(Work *work, int time);
static void d18a_snake18_800D22C8(Work *work, int time);
static void UpdateMine(Work *work, int time);
static void d18a_snake18_800D24CC(Work *work, int time);
static void d18a_snake18_800D2660(Work *work, int time);
static void d18a_snake18_800D26E4(Work *work, int time);
static void d18a_snake18_800D28CC(Work *work, int time);
static void d18a_snake18_800D2A80(Work *work, int time);
static void OP_ShootRifle(Work *work, int time);
static void OP_ShootStinger(Work *work, int time);
static void UpdateGrenade(Work *work, int time);
static void d18a_snake18_800D3218(Work *work, int time);
static void d18a_snake18_800D3330(Work *work, int time);
static void d18a_snake18_800D3508(Work *work, int time);
static void d18a_snake18_800D3774(Work *work, int time);
static void d18a_snake18_800D37FC(Work *work, int time);
static void d18a_snake18_800D3A1C(Work *work, int time);
static void d18a_snake18_800D3D0C(Work *work, int time);
static void d18a_snake18_800D3ED0(Work *work, int time);
static void OP_Choke(Work *work, int time);

ACTSTILL snake18_none_still = {2, 6, 16, 22, 26, 32, 112, 113};
ACTSTILL snake18_socom_still = {0, 0, 15, 22, 25, 31, 55, 56};
ACTSTILL snake18_famas_still = {1, 5, 15, 22, 25, 31, 55, 56};
ACTSTILL snake18_grenade_still = {3, 3, 16, 22, 26, 32, 55, 56};
ACTSTILL snake18_c4_still = {114, 114, 16, 22, 58, 32, 55, 56};
ACTSTILL snake18_nikita_still = {91, 91, 93, 107, 25, 109, 55, 56};
ACTSTILL snake18_claymore_still = {119, 119, 123, 124, 26, 126, 112, 113};

ACTMOVE snake18_none_move = {12, 104, 19, 23, 24, 29, 30, 35, 36, 12, 0, 0, 0};
ACTMOVE snake18_socom_move = {10, 8, 17, 23, 24, 27, 28, 33, 34, 95, 132, 133, 0};
ACTMOVE snake18_famas_move = {11, 9, 18, 23, 24, 27, 28, 33, 34, 88, 136, 137, 0};
ACTMOVE snake18_nikita_move = {90, 92, 94, 23, 24, 27, 28, 33, 34, 90, 0, 0, 0};
ACTMOVE snake18_c4_move = {116, 115, 117, 23, 24, 29, 30, 110, 111, 116, 0, 0, 0};
ACTMOVE snake18_claymore_move = {121, 120, 122, 125, 24, 29, 30, 127, 128, 121, 0, 0, 0};
ACTMOVE snake18_grenade_move = {130, 129, 19, 23, 24, 29, 30, 35, 36, 130, 0, 0, 0};

ACTTRANS snake18_all_trans = {20, 21, 106};

ACTDAMAGE snake18_none_damage = {78, 80, 82, 83, 84, 85, 86, 87, 81, 153, 154, 155, 156, 157};
ACTDAMAGE snake18_socom_damage = {76, 79, 82, 83, 84, 85, 86, 87, 81, 153, 0, 0, 0, 0};
ACTDAMAGE snake18_famas_damage = {77, 105, 82, 83, 84, 85, 86, 87, 81, 153, 0, 0, 0, 0};

ACTATTACK snake18_none_attack = {158, 158, 48, 158, 49, 50, 51, 52, 0};
ACTATTACK snake18_socom_attack = {57, 66, 48, 60, 62, 0, 0, 0, 0};
ACTATTACK snake18_famas_attack = {5, 67, 47, 61, 63, 0, 0, 0, 0};
ACTATTACK snake18_stinger_attack = {89, 158, 158, 158, 131, 0, 0, 0, 0};
ACTATTACK snake18_nikita_attack = {89, 158, 47, 61, 96, 0, 0, 0, 0};
ACTATTACK snake18_c4_attack = {58, 158, 158, 158, 68, 70, 64, 69, 71};
ACTATTACK snake18_claymore_attack = {72, 158, 158, 158, 73, 74, 0, 0, 0};
ACTATTACK snake18_grenade_attack = {75, 158, 48, 158, 65, 0, 0, 0, 0};
ACTATTACK snake18_psg1_attack = {59, 158, 158, 158, 158, 0, 0, 0, 0};

u_char snake18_special1[8][4] = {
    {141, 0, 0, 0},
    {138, 0, 0, 0},
    {139, 0, 0, 0},
    {158, 0, 0, 0},
    {140, 0, 0, 0},
    {142, 0, 0, 0},
    {143, 0, 0, 0},
    {144, 0, 0, 0},
};

u_char snake18_special2[] = {7, 13, 4, 14, 37, 53, 54, 145};

ACTPACK snake18_actions_no_weapon = {&snake18_none_still, &snake18_none_move, &snake18_all_trans, &snake18_none_damage, &snake18_none_attack, snake18_special1[0], snake18_special2};

ACTPACK snake18_weapon_actions[10] = {
    {&snake18_socom_still, &snake18_socom_move, &snake18_all_trans, &snake18_socom_damage, &snake18_socom_attack, snake18_special1[1], snake18_special2},
    {&snake18_famas_still, &snake18_famas_move, &snake18_all_trans, &snake18_famas_damage, &snake18_famas_attack, snake18_special1[2], snake18_special2},
    {&snake18_grenade_still, &snake18_grenade_move, &snake18_all_trans, &snake18_none_damage, &snake18_grenade_attack, snake18_special1[7], snake18_special2},
    {&snake18_nikita_still, &snake18_nikita_move, &snake18_all_trans, &snake18_famas_damage, &snake18_nikita_attack, snake18_special1[4], snake18_special2},
    {&snake18_famas_still, &snake18_famas_move, &snake18_all_trans, &snake18_famas_damage, &snake18_stinger_attack, snake18_special1[3], snake18_special2},
    {&snake18_claymore_still, &snake18_claymore_move, &snake18_all_trans, &snake18_none_damage, &snake18_claymore_attack, snake18_special1[6], snake18_special2},
    {&snake18_c4_still, &snake18_c4_move, &snake18_all_trans, &snake18_none_damage, &snake18_c4_attack, snake18_special1[5], snake18_special2},
    {&snake18_grenade_still, &snake18_grenade_move, &snake18_all_trans, &snake18_none_damage, &snake18_grenade_attack, snake18_special1[7], snake18_special2},
    {&snake18_grenade_still, &snake18_grenade_move, &snake18_all_trans, &snake18_none_damage, &snake18_grenade_attack, snake18_special1[7], snake18_special2},
    {&snake18_none_still, NULL, &snake18_all_trans, &snake18_none_damage, &snake18_psg1_attack, snake18_special1[3], snake18_special2},
};

int d18a_dword_800C37E0 = 980;

ACTION d18a_dword_800C37E4[] = {d18a_snake18_800CD64C, d18a_snake18_800CD768, d18a_snake18_800CD808};
ACTION d18a_dword_800C37F0[] = {d18a_snake18_800CD9A8, d18a_snake18_800CDC3C};

short HzdHeights[] = {750, 250, 250};

char d18a_dword_800C3800[] = {127, 4, 0, 0};
char d18a_dword_800C3804[] = {225, 1, 255, 2, 0, 0};

char d18a_dword_800C380C[] = {127, 6, 0, 0};
char d18a_dword_800C3810[] = {225, 1, 255, 4, 225, 2, 75, 8, 0, 0};

char d18a_dword_800C381C[] = {0, 11, 127, 1, 0, 0};
char d18a_dword_800C3824[] = {85, 4, 45, 6, 165, 1, 0, 0};

char d18a_dword_800C382C[] = {0, 25, 127, 2, 0, 0};
char d18a_dword_800C3834[] = {120, 6, 0, 19, 120, 4, 0, 0};

WATCH_SET d18a_dword_800C383C = {0, 500, 0, 320, 400, 320, 400, 32, 32, 0};

SVECTOR d18a_dword_800C3850 = {0, 0, 100};
SVECTOR d18a_dword_800C3858 = {-1024, 0, 0};

char d18a_dword_800C3860[] = {1, 1, 0, 0};
char d18a_dword_800C3864[] = {255, 1, 0, 0};

SVECTOR d18a_dword_800C3868 = {2500, 10000, 500};

WeaponCreateEntry d18a_dword_800C3870[] = {
    {NULL, UpdateMelee},
    {NewSOCOM, UpdateWeapon},
    {NewFAMAS, UpdateWeapon},
    {NewGrenade, UpdateGrenade},
    {NewRCM, UpdateWeapon},
    {NewAAM, UpdateAAM},
    {NewMine, UpdateMine},
    {NewBomb, UpdateBomb},
    {NewStanGrenade, UpdateGrenade},
    {NewChaffGrenade, UpdateGrenade},
    {NewRifle, UpdateRifle},
};

void *d18a_dword_800C38C8[] = {
    NewTabako,
    NewScope,
    NewBox,
    NewBox,
    NewBox,
    NewBox,
    NewGoggle,
    NewGoggleIr,
    NewGasMask,
    NewBodyArmor,
    NewKetchap,
    NewKogaku2,
    NULL,
    NULL,
};

PUNCH d18a_dword_800C3900 = {{0, 0, 300}, {400, 600, 400}, {0, 0, 0}, 64, 0};

short d18a_dword_800C3920[] = {1104, 469, 139};

SVECTOR d18a_dword_800C3928[2] = {{1024, 0, 0}, {-1024, 0, 0}};
SVECTOR d18a_dword_800C3938 = {5, -500, 80};
SVECTOR d18a_dword_800C3940 = {0, 0, 300};
SVECTOR d18a_dword_800C3948 = {0, 100, -300};

PUNCH d18a_dword_800C3950[2] = {
    {{-400, 0, 600}, {400, 600, 400}, {0, 0, 0}, 36, 5},
    {{400, 0, 600}, {400, 600, 400}, {0, 0, 0}, 36, 5},
};

PUNCH d18a_dword_800C3990 = {{0, 0, 0}, {400, 600, 400}, {0, 0, 0}, 7, 0};

SVECTOR d18a_dword_800C39B0 = {0, 0, 0};

PUNCH d18a_dword_800C39B8[3] = {
    {{-200, 200, 500}, {300, 400, 400}, {5, 0, 50}, 0, 1},
    {{200, 200, 500}, {300, 400, 400}, {-5, 0, 50}, 0, 1},
    {{0, 200, 600}, {500, 400, 500}, {0, 0, 100}, 0, 3},
};

GV_PAD DummyPad = {0, 0, 0, 0, -1, 0, 0, 0, 0, 0};

SVECTOR d18a_dword_800C3A28 = {300, 750, 300, 0};

GV_MSG   SECTION(".bss") d18a_dword_800DAEA0[4];
int      SECTION(".bss") d18a_dword_800DAEF0;
int      SECTION(".bss") d18a_dword_800DAEF4;
SVECTOR *SECTION(".bss") d18a_dword_800DAEF8;
char    *SECTION(".bss") d18a_dword_800DAEFC;
HZD_FLR *SECTION(".bss") d18a_dword_800DAF00[2];
int      SECTION(".bss") d18a_dword_800DAF08;
int      SECTION(".bss") d18a_dword_800DAF0C;
void    *SECTION(".bss") d18a_dword_800DAF10;

/*---------------------------------------------------------------------------*/

static void d18a_snake18_800CABEC( Work *work )
{
    GV_PAD *pad;
    u_char *analog;
    int i;

    work->flag &= ~0x4000;

    pad = work->pad;
    if ( pad->analog != 0 && ( pad->status & PAD_UDLR ) != 0 )
    {
        analog = &pad->right_dx;
        for ( i = 0; i < 4; i++ )
        {
            if ( (u_char)( *analog - 80 ) > 96 )
            {
                work->flag |= 0x4000;
                return;
            }
            analog++;
        }
    }
}

static int d18a_snake18_800CAC68(int from, int to)
{
    int diff;

    if (to < 0) return 0;
    diff = (to - from) & 4095;

    if (diff < 0x800)
    {
        if (diff < 256)
        {
            return 1;
        }
        else if (diff > 1280)
        {
            return 3;
        }
        else
        {
            return 4;
        }
    }
    else
    {
        if (diff > 3840)
        {
            return 1;
        }
        else if (diff < 2816)
        {
            return 3;
        }
        else
        {
            return 2;
        }
    }
}

static void d18a_snake18_800CACD0(Work *work)
{
    int dir;
    int n_touches;
    int dir2;
    int diff;
    int diff2;

    d18a_dword_800DAEF8 = NULL;
    d18a_dword_800DAEF4 = -1;
    d18a_dword_800DAF0C = 0;
    d18a_dword_800DAF10 = NULL;

    d18a_dword_800DAEF0 = work->pad->dir;
    d18a_dword_800DAF08 = 0;
    d18a_dword_800DAF00[1] = NULL;
    d18a_dword_800DAF00[0] = NULL;

    dir = d18a_dword_800DAEF0;

    if (work->control.r_sphere != -2)
    {
        HZD_GetLevelHazard(d18a_dword_800DAF00);

        if (d18a_dword_800DAF00[0])
        {
            d18a_dword_800DAF08 = d18a_dword_800DAF00[0]->p4.h;
        }
    }

    n_touches = work->control.n_touches;
    if (n_touches <= 0) return;

    d18a_dword_800DAEF8 = work->control.vecs;
    d18a_dword_800DAEFC = work->control.atrs;
    d18a_dword_800DAEF4 = GV_VecDir2(&work->control.vecs[0]);
    d18a_dword_800DAF10 = work->control.segs[0];

    if (dir < 0)
    {
        return;
    }

    if (n_touches != 1)
    {
        dir2 = GV_VecDir2(&work->control.vecs[1]);
        diff2 = GV_DiffDirAbs(dir, d18a_dword_800DAEF4);
        if (GV_DiffDirAbs(dir, dir2) < diff2)
        {
            d18a_dword_800DAEF8 = &work->control.vecs[1];
            d18a_dword_800DAEF4 = dir2;
            d18a_dword_800DAF10 = work->control.segs[1];
            d18a_dword_800DAEFC++;
        }
    }

    if (*d18a_dword_800DAEFC & HZD_SEG_NO_BEHIND)
    {
        return;
    }

    diff = GV_DiffDirS(dir, d18a_dword_800DAEF4);
    if (diff >= -896 && diff <= 896)
    {
        d18a_dword_800DAF0C = 1;

        if (diff >= 0)
        {
            if (diff > 256)
            {
                d18a_dword_800DAF0C = 4;
            }
        }
        else if (diff < -256)
        {
            d18a_dword_800DAF0C = 2;
        }
    }
}

static int d18a_snake18_800CAEC0(Work *work, int dir)
{
    int diff;

    if (*d18a_dword_800DAEFC & HZD_SEG_NO_BEHIND) return dir;

    if (d18a_dword_800DAEF4 >= 0)
    {
        diff = (dir - d18a_dword_800DAEF4) & 4095;

        if (diff < 1024)
        {
            dir = d18a_dword_800DAEF4 + 1024;
        }

        if (diff > 3072)
        {
            dir = d18a_dword_800DAEF4 - 1024;
        }
    }

    return dir;
}

static int d18a_snake18_800CAF20(Work *work)
{
    int      levels[2];
    SVECTOR  sp18;
    CONTROL *control;
    int      temp;

    control = &work->control;
    if ((control->levels[1] - control->mov.vy) >= 0x5DC)
    {
        sp18.vy = 0;
        sp18.vx = 0;
        sp18.vz = 0xC8;

        DG_PutVector(&sp18, &sp18, 1);
        levels[0] = 0;
        temp = 0x7FFF;
        levels[1] = temp;
        HZD_LevelHazardCheck(control->map->hzd, &sp18, HZD_CHK_FLOOR);
        HZD_GetLevelHeight(levels);

        if ((levels[1] - sp18.vy) >= 0x5DC)
        {
            sp18.vy = 0;
            sp18.vx = 0;
            sp18.vz = -0x3E8;

            DG_PutVector(&sp18, &sp18, 1);
            levels[0] = 0;
            levels[1] = temp;
            HZD_LevelHazardCheck(control->map->hzd, &sp18, HZD_CHK_FLOOR);
            HZD_GetLevelHeight(levels);

            return (levels[1] - sp18.vy) < 0x5DC;
        }
    }

    return 1;
}

static void d18a_snake18_800CB030(Work *work)
{
    SVECTOR  vec;
    SVECTOR  sp18;
    short    temp_s1;
    int      temp_v0;
    int      var_v1;
    HZD_FLR *temp_a1;

    temp_s1 = work->stance;
    if (temp_s1 != 2)
    {
        work->field_902 = 0;
        return;
    }

    vec.vy = 0;
    vec.vx = 0;
    vec.vz = 0x2EE;
    DG_PutVector(&vec, &vec, 1);

    temp_a1 = d18a_dword_800DAF00[0];

    if ((temp_a1 == NULL) || (temp_a1->b1.h == temp_s1))
    {
        work->field_902 = 0;
        if (!(GM_PlayerStatus & PLAYER_WATCH))
        {
            work->control.turn.vx = 0;
        }
    }
    else
    {
        temp_v0 = HZD_SlopeFloorLevel(&vec, temp_a1) - work->control.levels[0];
        sp18.vx = temp_v0;
        sp18.vz = SquareRoot0(0x89544 - (temp_v0 * temp_v0));
        var_v1 = -GV_VecDir2(&sp18);

        if (var_v1 < -0x800)
        {
            var_v1 += 0x1000;
        }

        work->field_902 = var_v1;

        if (!(GM_PlayerStatus & PLAYER_WATCH))
        {
            work->control.turn.vx = var_v1;
        }
    }
}

static int d18a_snake18_800CB134(Work *work)
{
    int temp_s0;
    int temp_s0_2;
    int temp_s0_3;

    if (work->control.n_touches < 2)
    {
        return 0;
    }

    temp_s0 = GV_VecDir2(&work->control.vecs[0]);
    temp_s0_2 = GV_VecDir2(&work->control.vecs[1]);
    temp_s0_3 = GV_DiffDirAbs(d18a_dword_800DAEF0, temp_s0);

    if (((GV_DiffDirAbs(d18a_dword_800DAEF0, temp_s0_2) + 0x380) < 0x701U))
    {
        if (((temp_s0_3 + 0x380) < 0x701U))
        {
            return 1;
        }
    }

    return 0;
}

static int d18a_snake18_800CB1C8(Work *work)
{
    char    *p;
    HZD_FLR *floor;
    int      min;
    int      max;
    int      cur;

    p = d18a_dword_800DAEFC;
    if (*p & 0x90)
    {
        return 0;
    }

    floor = d18a_dword_800DAF10;
    min = floor->b1.y;
    max = min + floor->b1.h;
    cur = work->control.mov.vy;

    if (cur > min && cur < max)
    {
        return 1;
    }
    return 0;
}

static void d18a_snake18_800CB228(Work *work, int time)
{
    int var_v1;

    var_v1 = GV_DiffDirS(time, work->control.rot.vy);

    if (var_v1 >= 0x81)
    {
        var_v1 = 0x80;
    }
    else if (var_v1 < -0x80)
    {
        var_v1 = -0x80;
    }

    work->control.turn.vz = var_v1;
}

static int d18a_snake18_800CB280(Work *work, int stance)
{
    if (stance == STAND)
    {
        return work->actpack->still->stand;
    }
    else if (stance == CROUCH)
    {
        return work->actpack->still->squat;
    }
    else if (stance == GROUND)
    {
        return work->actpack->still->crouch;
    }

    return -1;
}

static void ResetWatchSet(Work *work)
{
    work->watch_set = d18a_dword_800C383C;
}

static void d18a_snake18_800CB34C( Work *work )
{
    GM_Camera.first_person = 1;
    work->field_926 = 0;
    work->field_8F8 = -4;
    GM_PlayerStatus |= ( PLAYER_WATCH | PLAYER_MENU_DISABLE );
}

static void d18a_snake18_800CB378(Work *work)
{
    GM_Camera.first_person = 0;
    work->field_8F8 = 4;
    work->field_926 = 0;
    GM_PlayerStatus &= ~PLAYER_WATCH;
    if (work->flag & 0x8000)
    {
        work->flag &= ~0x8000;
        work->control.mov = work->field_91C;
    }
}

static void d18a_snake18_800CB3E8(Work *work)
{
    work->flag |= 0x800;
    work->r_sphere = 450;
    GM_Camera.first_person = 1;
    work->field_8F8 = -4;
    work->watch_set.look_max = d18a_dword_800C37E0;
    work->watch_set.look_down = d18a_dword_800C37E0;
    work->watch_set.field_4 = 0x140;
}

static void d18a_snake18_800CB42C(Work *work)
{
    work->r_sphere = 450;
    work->flag &= ~0x800;
    GM_Camera.first_person = 0;
    work->field_8F8 = 4;
    ResetWatchSet(work);
}

static void d18a_snake18_800CB470(Work *work)
{
    if (work->field_8F8 == 0)
    {
        return;
    }
    if (work->field_8F8 > 0)
    {
        if (GM_Camera.first_person != 0)
        {
            return;
        }
        work->field_8F8 -= 1;
        if (work->field_8F8 != 0)
        {
            return;
        }
        GM_PlayerStatus &= ~PLAYER_MENU_DISABLE;
        work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
    }
    else
    {
        if (GM_Camera.first_person == 0)
        {
            return;
        }
        work->field_8F8 += 1;
        if (work->field_8F8 != 0)
        {
            return;
        }
        work->body.objs->flag |= DG_FLAG_INVISIBLE;
    }
}

static void d18a_snake18_800CB514(Work *work)
{
    MATRIX   sp10;
    MATRIX   sp30;
    SVECTOR  sp50;
    MATRIX  *mat;
    int      angle;

    mat = &work->body.objs->objs[6].world;

    ReadRotMatrix(&sp10);
    DG_TransposeMatrix(&sp10, &sp30);
    MulMatrix0(&sp30, mat, &sp30);
    DG_MatrixRotZYX(&sp30, &sp50);
    SetRotMatrix(&sp10);

    angle = sp50.vx;
    if (angle < 0)
        angle += 0xF;
    angle &= 0xFFF0;

    GM_SnakeCamera.subject_rotate.vx = angle;
}

static void d18a_snake18_800CB59C(Work *work)
{
    short temp_s0;

    if (d18a_dword_800DAEF0 >= 0)
    {
        temp_s0 = work->control.turn.vy;

        if (GV_DiffDirS(temp_s0, d18a_dword_800DAEF0) != 0)
        {
            work->control.turn.vy = GV_NearSpeed(GV_NearPhase(temp_s0, d18a_dword_800DAEF0), d18a_dword_800DAEF0, 0x40);
        }
    }
}

static void d18a_snake18_800CB60C( Work *work )
{
    int turn, diff, action;

    turn = work->control.turn.vy;
    diff = GV_DiffDirS( turn, d18a_dword_800DAEF0 );

    if ( diff == 0 )
    {
        GM_PlayerStatus &= ~PLAYER_MOVE;
        SetAction( work, work->actpack->still->setup, 4 );
        return;
    }
    else
    {
        if ( diff < 0 )
        {
            action = work->actpack->move->turn_l;
        }
        else
        {
            action = work->actpack->move->turn_r;
        }

        SetAction( work, action, 4 );
    }

    turn = GV_NearPhase( turn, d18a_dword_800DAEF0 );
    work->control.turn.vy = GV_NearSpeed( turn, d18a_dword_800DAEF0, 64 );
}

static int d18a_snake18_800CB710( Work *work, int a1 )
{
    MOTION_INFO *info;
    int action;

    info = ( a1 == 1 ) ? &work->m_ctrl.info1 : &work->m_ctrl.info2;
    action = ( a1 == 1 ) ? work->body.action : work->body.action2;

    if ( ( info->frames_left + info->frame ) == 1 )
    {
        return action;
    }

    return -1;
}

static void d18a_snake18_800CB760( Work *work, int mask )
{
    if ( mask != work->m_ctrl.info1.mask )
    {
        work->m_ctrl.info2.mask = ~mask;
        work->m_ctrl.info1.mask = mask;

        if ( ( mask == 0xFFFF ) && ( d18a_snake18_800CB710( work, 2 ) >= 0 ) )
        {
            work->m_ctrl.interp = 4;
            work->m_ctrl.info2.field_14 = 2;
        }
    }
}

static void d18a_snake18_800CB7BC(Work *work, ACTION func)
{
    work->weapon_action = func;
    work->weapon_time = 0;
    work->weapon_data2 = 0;
    work->weapon_data = 0;
}

static void d18a_snake18_800CB7D0(Work *work, int time)
{
    MATRIX *mat;
    MATRIX  sp10;

    mat = &work->body.objs->objs[time].world;

    DG_SetPos(mat);
    DG_MovePos(&d18a_dword_800C3850);
    DG_RotatePos(&d18a_dword_800C3858);
    ReadRotMatrix(&sp10);
    NewBlood(&sp10, 1);
}

static void d18a_snake18_800CB838(Work *work)
{
    if (!(work->weapon_type & 4) && (GM_PlayerStatus & PLAYER_ATTACK) && (work->weapon_data != 3))
    {
        work->trigger |= 9;
    }
}

static void d18a_snake18_800CB888(Work *work)
{
    if (work->vibtime != 0)
    {
        NewPadVibration(d18a_dword_800C3860, 1);
        work->vibtime--;
    }

    if (work->vibtime2 != 0)
    {
        NewPadVibration(d18a_dword_800C3864, 2);
        work->vibtime2--;
        return;
    }

    work->field_90E = 0;
}

static int d18a_snake18_800CB908( Work *work, PUNCH *punch )
{
    SVECTOR tmp;
    TARGET *trg;

    trg = &work->attack;
    GM_SetTarget( trg, TARGET_POWER, work->side, &punch->size );
    DG_RotVector( &punch->force, &tmp, 1 );

    if ( punch->faint == 1 )
    {
        GM_SetPowerTarget( trg, POWER_CONST, 3, punch->life, punch->faint, &tmp );
    }
    else
    {
        GM_SetPowerTarget( trg, POWER_CONST, 4, punch->life, punch->faint, &tmp );
    }

    DG_PutVector( &punch->pos, &tmp, 1 );
    GM_MoveTarget( trg, &tmp );

    return GM_PowerTarget( trg );
}

static int d18a_snake18_800CB9CC(Work *work, PUNCH *punch)
{
    SVECTOR sp18;
    TARGET *temp_s1;

    temp_s1 = &work->attack;
    GM_SetTarget(temp_s1, TARGET_CAPTURE, work->side, &punch->size);
    GM_SetCaptureTarget(temp_s1, punch->life, punch->faint, work->field_840, &work->field_848);
    DG_PutVector(&punch->pos, &sp18, 1);
    GM_MoveTarget(temp_s1, &sp18);
    work->victim = GM_CaptureTarget(temp_s1);
    return work->victim != NULL;
}

static int d18a_snake18_800CBA64(Work *work, PUNCH *punch)
{
    TARGET *target;
    SVECTOR vec;
    TARGET *t;

    target = &work->attack;
    GM_SetTarget(target, TARGET_C4, work->side, &punch->size);
    GM_SetCaptureTarget(target, punch->life, 0, work->field_840, &work->field_848);
    DG_PutVector(&punch->pos, &vec, 1);
    GM_MoveTarget(target, &vec);
    t = GM_C4Target(target);
    work->victim = t;
    if (t == NULL)
    {
        return 0;
    }
    if (t->class & TARGET_DOWN)
    {
        t->damaged &= ~TARGET_C4;
        work->victim = 0;
        return 0;
    }
    return 1;
}

static inline int CanWatch(Work *work, int flags)
{
    if (work->operate2 == OP_None || (GM_PlayerStatus & flags) || (work->flag & 4) || dword_8009F46C[0])
    {
        return 0;
    }
    return 1;
}

static void d18a_snake18_800CBB34(Work *work)
{
    if ((work->pad->press & PAD_TRIANGLE) &&
        CanWatch(work, PLAYER_WATCH | PLAYER_ACT_ONLY | PLAYER_ATTACK))
    {
        d18a_snake18_800CB34C(work);
    }
}

static int d18a_snake18_800CBBC8(Work *work)
{
    u_short press = work->pad->press;
    int            tbl = work->weapon_type;
    u_short input = press;

    if (!(tbl & 0x100))
    {
        input = work->pad->status;
    }

    if (press & PAD_CIRCLE)
    {
        if ((work->actpack->attack->punch ^ 0x9E) != 0)
        {
            SetMode(work, d18a_snake18_800D3774);
            work->flag |= 4;
        }
        return 1;
    }

    if (work->weapon >= 0 && *work->n_bullets == 0)
    {
        return 0;
    }

    if (input & PAD_SQUARE)
    {
        work->weapon_time = 0;

        if (tbl & 0x10)
        {
            SetMode(work, work->weapon_action);
            work->flag |= 4;
            return 1;
        }

        if (tbl & 8)
        {
            SetMode(work, (GM_PlayerStatus & PLAYER_MOVE) ? d18a_snake18_800D1B3C : d18a_snake18_800D1A6C);
        }
        else
        {
            SetMode(work, (input & PAD_CROSS) ? d18a_snake18_800D1B3C : d18a_snake18_800D1A6C);
        }

        GM_PlayerStatus |= PLAYER_ATTACK;
        return 1;
    }

    return 0;
}

static void d18a_snake18_800CBD34( work )
Work *work;
{
    if ( work->weapon != WP_C4 && work->pad->press & PAD_CIRCLE )
    {
        work->action2 = d18a_snake18_800CF990;
        work->time2 = 0;
        work->flag |= 0x100;
    }
}

static void d18a_snake18_800CBD80(Work *work)
{
    if (work->weapon != WP_C4)
    {
        return;
    }
    if (*work->n_bullets == 0)
    {
        return;
    }
    if (GM_N_C4Bombs >= GM_C4_MAX)
    {
        return;
    }
    if (!(GM_PlayerStatus & PLAYER_MOVE))
    {
        work->control.turn.vy = d18a_dword_800DAEF4;
    }
    if (!(work->pad->press & PAD_SQUARE))
    {
        return;
    }
    if (work->action2 == d18a_snake18_800D22C8)
    {
        return;
    }
    if (d18a_snake18_800CB1C8(work) <= 0)
    {
        return;
    }

    work->r_sphere = 450;
    work->action2 = d18a_snake18_800D22C8;
    work->time2 = 0;
    work->flag |= 0x100;
}

static void d18a_snake18_800CBE58(Work *work)
{
    int state = work->weapon;
    if (state == WP_Claymore || state == WP_C4 || state == WP_Grenade || state == WP_StunGrenade || state == WP_ChaffGrenade)
    {
        short *p = work->n_bullets;
        if (*p == 0)
        {
            *p = -1;
            GM_Weapon = -1;
            GM_WeaponChanged = 1;
        }
    }
}

static inline int d18a_snake18_CBEC0_check(Work *work)
{
    u_int i;

    if (!(GM_StatusEvent & 1))        return 0;
    if (GM_AlertMode != ALERT_OFF)            return 0;
    if (GM_PlayerStatus & (PLAYER_ATTACK | PLAYER_MOVE | PLAYER_ACT_ONLY))      return 0;
    if (GM_PlayerStatus & (PLAYER_CAUTION | PLAYER_CB_BOX | PLAYER_INTRUDE))    return 1;

    for (i = 0; i < 3; i++)
    {
        if (work->action == d18a_dword_800C37E4[i])
        {
            return 1;
        }
    }

    return 0;
}

static void d18a_snake18_800CBEC0(Work *work)
{
    if (d18a_snake18_CBEC0_check(work))
    {
        work->field_92C++;
        if ((u_short)work->field_92C >= 0x78)
        {
            work->field_92C = 0;
            SetMode(work, d18a_snake18_800CFB04);
        }
    }
}

static void d18a_snake18_800CBF98(Work *work)
{
    u_short counter;
    if (!(GM_StatusEvent & 2)) return;
    if (GM_PlayerStatus & PLAYER_ACT_ONLY) return;

    counter = work->field_92E + 1;
    work->field_92E = counter;
    if (counter < 300) return;

    work->field_92E = 0;
    work->action2 = d18a_snake18_800CFD18;
    work->time2 = 0;
    work->flag |= 0x100;
}

static void d18a_snake18_800CC008(Work *work)
{
    /* do nothing */
}

static inline int IsCrouching(Work *work)
{
    int action;

    if (work->flag & 0x200)
    {
        return 0;
    }

    action = work->body.action;
    if (action == work->actpack->move->crouch || action == work->actpack->move->crouch_backwards ||
        action == work->actpack->trans->crouch)
    {
        return 1;
    }

    return 0;
}

static void d18a_snake18_800CC010(Work *work)
{
    u_short *names;
    int i;
    int status;

    if (!IsCrouching(work))
    {
        return;
    }

    status = GM_PlayerStatus;
    status &= ~PLAYER_INTRUDE;
    names = work->control.evt.inside;
    for (i = work->control.evt.n_inside; i > 0; i--, names++)
    {
        if (*names == HASH_HIDDEN)
        {
            status |= PLAYER_INTRUDE;
        }
    }

    if (status == GM_PlayerStatus)
    {
        return;
    }

    if (GM_PlayerStatus & PLAYER_INTRUDE)
    {
        GM_PlayerStatus &= ~PLAYER_INTRUDE;
        return;
    }

    if ( work->body.action == work->actpack->trans->crouch )
    {
        SetAction( work, work->actpack->move->crouch, 4 );
    }

    GM_PlayerStatus |= PLAYER_INTRUDE;
    SetMode(work, d18a_snake18_800CE998);
}

static void d18a_snake18_800CC174(Work *work, GV_MSG *msg)
{
    ACT *queue;
    int           len;
    int           n;
    int           a;
    int           b;
    short        *p;

    if (GM_PlayerStatus & PLAYER_ACT_ONLY)
    {
        return;
    }

    if (work->motion_name == 0)
    {
        return;
    }

    len = msg->message_len;
    if (len < 2)
    {
        return;
    }

    queue = &work->act;
    n = queue->n_acts;
    if (n == 4)
    {
        return;
    }

    a = -1;
    b = -1;
    *(queue->action + n) = msg->message[1]; /* not action[n]: that changes the code */
    p = &queue->dir[n];
    if (len < 3)
    {
        *p = -1;
    }
    else
    {
        *p = msg->message[2];
    }

    if (len >= 4)
    {
        a = msg->message[3];
        if (len >= 5)
        {
            b = msg->message[4];
        }
        if (len >= 6 && msg->message[5] == 1)
        {
            GM_PlayerStatus &= ~PLAYER_INTRUDE;
            d18a_snake18_800CB42C(work);
        }
    }

    queue->n_acts = ++n;
    queue->end_dir = a;
    queue->end_stance = b;
}

static int d18a_snake18_800CC288(SVECTOR *pos, short *out)
{
    int vz = pos->vz;
    int vx = pos->vx;

    if (vz >= 0x128F)
    {
        printf("climb area  0 \n");
        *out = 0x800;
        return 0;
    }
    if (vz < -0x4E2)
    {
        printf("climb area  4 \n");
        *out = 0xFE8;
        return 4;
    }
    if (vx < -0x2EE)
    {
        printf("climb area  3 \n");
        *out = 0x400;
        return 3;
    }
    if (vx < 0x4E2)
    {
        printf("climb area  2 \n");
        *out = 0x6D2;
        return 2;
    }
    if (vx < 0x9C4)
    {
        printf("climb area  1 \n");
        *out = 0x480;
        return 1;
    }
    if (vx < 0xCB2)
    {
        printf("climb area  7 \n");
        *out = 0xB42;
        return 7;
    }
    else if (vx < 0x157C)
    {
        printf("climb area  6 \n");
        *out = 0x911;
        return 6;
    }
    else
    {
        printf("climb area  5 \n");
        *out = 0xBE8;
        return 5;
    }
}

static int d18a_snake18_800CC3C8(int area)
{
    switch (area)
    {
    case 2:
    case 5:
    case 6:
    case 7:
        return 0;

    case 0:
    case 1:
    case 3:
        return 1;

    case 4:
        return 2;
    }

    return 0;
}

static int d18a_snake18_800CC410(Work *work)
{
    SVECTOR near;

    if (work->control.vecs[0].pad == 1)
    {
        return 1;
    }

    if (HZD_OnlineHazardCheck(work->control.map->hzd, &work->control.mov,
                              &d18a_dword_800C3868, HZD_CHK_F_SEGMENT, 4) == 0)
    {
        return 0;
    }

    HZD_GetOnlineVector(&near);

    if (near.vx == 0)
    {
        if (near.vz == 0)
        {
            return 0;
        }
    }
    return 1;
}

static int d18a_snake18_800CC490(Work *work)
{
    SVECTOR  near[2];
    short    dir;
    GV_MSG  *msg;
    CONTROL *control;
    int      area;
    int      seg_flag;
    TARGET  *target;

    if (GM_PlayerStatus & PLAYER_ACT_ONLY)
    {
        return 0;
    }

    control = &work->control;
    msg = d18a_dword_800DAEA0;
    work->control.msg = msg;
    if (d18a_snake18_800CC410(work))
    {
        area = d18a_snake18_800CC288(&control->mov, &dir);
        work->field_8F0 = d18a_snake18_800CC3C8(area);

        seg_flag = (area & 1) ? HZD_SEG_NO_BULLET : HZD_SEG_NO_HARITSUKI;
        if (!HZD_NearHazardCheck(control->map->hzd, &control->mov, 5000, HZD_CHK_F_SEGMENT, seg_flag))
        {
            printf(" Err Err Err Liquid Near Err !! \n");
        }
        else
        {
            HZD_GetNearVector(near);
        }

        control->mov.vx += near[0].vx;
        control->mov.vy += near[0].vy;
        control->mov.vz += near[0].vz;
        work->field_938 = control->mov;

        control->step.vx = 0;
        control->step.vz = 0;
        printf("snake pos1 %d %d %d \n", control->mov.vx, control->mov.vy, control->mov.vz);
        printf("work->height %d levels%d \n", work->control.height, control->levels[0]);

        if (control->levels[0] < 5000)
        {
            control->mov.vx = 2500;
            control->mov.vy = 12000;
            control->mov.vz = -1500;
            control->levels[0] = 9600;
        }

        target = work->target;
        work->actend = 0;
        target->class &= ~TARGET_PUSH;

        msg->message_len = 5;
        msg->message[0] = HASH_MOTION;
        msg->message[1] = work->field_8F0 * 3 + 2;
        msg->message[2] = dir;
        msg->message[3] = dir;
        msg->message[4] = 0;
        msg++;

        msg->message_len = 5;
        msg->message[0] = HASH_MOTION;
        msg->message[1] = work->field_8F0 * 3 + 1;
        msg->message[2] = dir;
        msg->message[3] = dir;
        msg->message[4] = 0;
        msg++;

        msg->message_len = 5;
        msg->message[0] = HASH_MOTION;
        msg->message[1] = work->field_8F0 * 3;
        msg->message[2] = dir;
        msg->message[3] = dir;
        msg->message[4] = 0;

        return control->n_msg = 3;
    }

    return 0;
}

static void d18a_snake18_800CC6CC(Work *work)
{
    GV_MSG *msg;
    int     n;
    int     i;
    int     len;

    n = work->control.n_msg;
    if (!n)
    {
        n = d18a_snake18_800CC490(work);
        if (!n)
        {
            return;
        }
    }

    msg = (work->control.msg + n) - 1;
    for (i = n; i > 0; i--, msg--)
    {
        len = msg->message_len;
        switch (msg->message[0])
        {
        case 0xC77A:
            if (len >= 2 && (GM_PlayerStatus & PLAYER_INTRUDE))
            {
                d18a_dword_800C37E0 = msg->message[1];
                work->watch_set.look_max = d18a_dword_800C37E0;
                work->watch_set.look_down = d18a_dword_800C37E0;
            }
            break;
        case 0xA7DE /* destroy */:
            GV_DestroyActor(work);
            break;
        case HASH_MOTION:
            d18a_snake18_800CC174(work, msg);
            break;
        }
    }
}

static void d18a_snake18_800CC7F4(Work *work)
{
    if (GM_PlayerStatus & PLAYER_ACT_ONLY)
    {
        return;
    }
    if (work->motion_name == 0)
    {
        return;
    }
    if (work->act.n_acts == 0)
    {
        return;
    }

    GM_ConfigMotionControl(&work->body, &work->m_ctrl, work->motion_name,
                           work->m_segs1, work->m_segs2, &work->control, work->rots);

    SetMode(work, d18a_snake18_800D01D8);
    work->height = work->control.height;
    GM_PlayerStatus |= PLAYER_ACT_ONLY;
    d18a_snake18_800CB378(work);
}

static void d18a_snake18_800CC8B0(Work *work, char time)
{
    int     mask = PLAYER_INVINCIBLE;
    TARGET *target = work->target;
    GM_PlayerStatus |= mask;
    work->invuln_time = time;
    target->class &= ~TARGET_FLAG;
}

static void d18a_snake18_800CC8E0(Work *arg0)
{
    TARGET *target = arg0->target;
    short   class = target->class;
    GM_PlayerStatus &= ~PLAYER_INVINCIBLE;
    target->class = class | TARGET_FLAG;
}

static inline int d18a_snake18_CanBlink(Work *work)
{
    if ((work->flag & 1) || (GM_PlayerStatus & (PLAYER_WATCH | PLAYER_INTRUDE)))
    {
        return 0;
    }

    return 1;
}

static inline int d18a_snake18_NoShake(Work *work)
{
    if ((work->flag & 2) || (GM_PlayerStatus & (PLAYER_CB_BOX | PLAYER_INTRUDE)) || (work->weapon_type & 0x200) ||
        (work->item == IT_Scope))
    {
        return 0;
    }

    return 1;
}

static void d18a_snake18_800CC90C(Work *work)
{
    int iframes;

    iframes = work->invuln_time;
    if (iframes != 0)
    {
        if (--iframes > 0)
        {
            if (d18a_snake18_CanBlink(work))
            {
                if (iframes & 3)
                {
                    DG_VisibleObjs(work->body.objs);
                }
                else
                {
                    DG_InvisibleObjs(work->body.objs);
                }
            }

            if (GM_Camera.first_person != 0 && !d18a_snake18_NoShake(work))
            {
                GM_SnakeCamera.position.vy += GV_RandU(16) * iframes;
            }
        }
        else if (!(work->flag & 0x10000))
        {
            d18a_snake18_800CC8E0(work);
            work->flag &= ~1;
        }

        work->invuln_time = iframes;
    }
    else if (GM_Camera.first_person != 0)
    {
        DG_InvisibleObjs(work->body.objs);
    }
    else
    {
        DG_VisibleObjs(work->body.objs);
    }

    iframes = work->field_8FD;
    if (iframes != 0)
    {
        if (--iframes == 0)
        {
            d18a_snake18_800CC8E0(work);
            work->flag &= ~0x10000;
        }

        work->field_8FD = iframes;
    }
}

static void d18a_snake18_800CCB0C(TARGET *target)
{
    target->damaged &= ~(TARGET_CAPTURE | TARGET_POWER | TARGET_TOUCH);
    target->damage = 0;
    target->faint = 0;
    target->force = DG_ZeroVector;
}

static void d18a_snake18_800CCB50(Work *work)
{
    TARGET *target;
    int     damaged;
    int     a_mode;

    if (GM_PlayerStatus & PLAYER_INVINCIBLE)
    {
        d18a_snake18_800CC90C(work);
        return;
    }

    target = work->target;
    damaged = target->damaged;

    if (damaged & (TARGET_POWER | TARGET_CAPTURE))
    {
        a_mode = target->a_mode;

        if (d18a_snake18_NoShake(work))
        {
            GM_PlayerStatus |= PLAYER_DAMAGED;

            if (work->victim)
            {
                work->victim->damaged &= ~TARGET_CAPTURE;
                work->victim = 0;
                work->global_data = 0;
            }

            d18a_snake18_800CB838(work);
            DG_InvisiblePrim(work->lsight.prim);
            GM_ConfigMotionAdjust(&work->body, NULL);
            GM_ExitBehindCamera();

            if (GM_PlayerStatus & PLAYER_ACT_ONLY)
            {
                SetMode(work, d18a_snake18_800D00E0);
            }
            else if (damaged & TARGET_CAPTURE)
            {
                SetMode(work, d18a_snake18_800CEF44);
            }
            else if (a_mode == 1 || a_mode == 3)
            {
                SetMode(work, d18a_snake18_800CF03C);
                GM_SeSet(&work->control.mov, SE_ENEMY_DAMAGE);

                if (!(GM_GameStatus & STATE_STUN))
                {
                    NewPadVibration(d18a_dword_800C3800, 1);
                    NewPadVibration(d18a_dword_800C3804, 2);
                }

                work->flag &= ~4;
            }
            else
            {
                work->gravity = target->force;
                SetMode(work, d18a_snake18_800CF198);
                d18a_snake18_800CB378(work);
                work->flag |= 4;
                GM_SeSet(&work->control.mov, SE_PLAYER_DAMAGE2);

                if (!(GM_GameStatus & STATE_STUN))
                {
                    NewPadVibration(d18a_dword_800C380C, 1);
                    NewPadVibration(d18a_dword_800C3810, 2);
                }
            }

            work->r_sphere = 450;
            GM_PlayerStatus &= ~(PLAYER_MOVE | PLAYER_SQUAT | PLAYER_ATTACK | PLAYER_MENU_DISABLE |
                                 PLAYER_CAUTION | PLAYER_CHECK_WALL);

            SetAction2( work, 0, 4, 0 );
        }
        else
        {
            d18a_snake18_800CC8B0(work, 0x20);
            d18a_snake18_800CB7D0(work, 6);
            GM_SeSet(&work->control.mov, SE_ENEMY_DAMAGE);

            if (!(GM_GameStatus & STATE_STUN))
            {
                if (a_mode == 1 || a_mode == 3)
                {
                    NewPadVibration(d18a_dword_800C3800, 1);
                    NewPadVibration(d18a_dword_800C3804, 2);
                }
                else
                {
                    NewPadVibration(d18a_dword_800C380C, 1);
                    NewPadVibration(d18a_dword_800C3810, 2);
                }
            }

            if (work->target->vital <= 0)
            {
                SetMode(work, d18a_snake18_800CF39C);
            }
        }

        work->field_90E = 0xFF;
        work->vibtime2 = 8;
        d18a_snake18_800CCB0C(target);
    }
    else if (damaged & TARGET_TOUCH)
    {
        d18a_snake18_800CC8B0(work, 0x20);
        d18a_snake18_800CCB0C(target);
        work->field_90E = 0xFF;
        work->vibtime2 = 8;
    }
}

static void d18a_snake18_800CCF30(Work *work)
{
    WeaponCreateEntry *e;
    void *(*fn)(CONTROL *, OBJECT *, int, u_long *, int);
    int wid;
    void *actor = work->subweapon;

    if (actor)
    {
        GV_DestroyActor(actor);
    }

    actor = NULL;
    work->weapon = GM_Weapon;
    wid = GM_Weapon;
    work->weapon_type = GM_WeaponTypes[wid + 1];

    e = &d18a_dword_800C3870[wid + 1];
    if (GM_Weapon >= 0)
    {
        work->n_bullets = &GM_Weapons[ GM_Weapon ];
    }

    d18a_snake18_800CB7BC(work, e->mStateFn);
    fn = e->mCreateActorFn;
    if (fn)
    {
        actor = fn(&work->control, &work->body, 4, &work->trigger, work->side);
    }
    work->subweapon = actor;

    work->actpack = &snake18_weapon_actions[GM_Weapon];
}

static inline int CanSwitchWeapon(Work *work)
{
    int status = GM_PlayerStatus;

    if (status & (PLAYER_CB_BOX | PLAYER_DAMAGED | PLAYER_ACT_ONLY))
    {
        return 0;
    }

    if (work->flag & 0x10)
    {
        return 0;
    }

    if (!(work->weapon_type & 0x200) && (status & PLAYER_WATCH))
    {
        return 0;
    }

    if (dword_8009F46C[0])
    {
        return 0;
    }

    if (GM_Weapon == WP_Stinger && (status & (PLAYER_INTRUDE | PLAYER_GROUND)))
    {
        return 0;
    }

    if ((GM_Weapon == WP_Stinger || GM_Weapon == WP_Rifle) && work->item == IT_Scope)
    {
        return 0;
    }

    if (GM_PlayerStatus & PLAYER_CAUTION)
    {
        if (GM_Weapon == WP_Rifle)
        {
            return 0;
        }
    }

    return 1;
}

static void d18a_snake18_800CD040(Work *work)
{
    int flags;

    if (!GM_WeaponChanged)
    {
        return;
    }

    if (!CanSwitchWeapon(work))
    {
        return;
    }

    GM_WeaponChanged = 0;
    d18a_snake18_800CCF30(work);

    flags = work->weapon_type;
    if (flags & 0x200)
    {
        d18a_snake18_800CB34C(work);
    }
    else if (!(GM_PlayerStatus & PLAYER_INTRUDE))
    {
        d18a_snake18_800CB378(work);
    }

    if (flags & 0x20)
    {
        SetMode(work, work->weapon_action);
    }
    else if (GM_PlayerStatus & PLAYER_INTRUDE)
    {
        SetMode(work, d18a_snake18_800CEEAC);
    }
    else if (GM_PlayerStatus & PLAYER_CAUTION)
    {
        SetMode(work, d18a_dword_800C37F0[work->stance]);
    }
    else
    {
        SetMode(work, d18a_dword_800C37E4[work->stance]);
    }

    GM_PlayerStatus &= ~(PLAYER_CHECK_WALL | PLAYER_ATTACK | PLAYER_MOVE);
    SetAction2(work, 0, 4, 0);
    DG_InvisiblePrim(work->lsight.prim);
    work->flag &= ~4;
    work->flag &= ~2;

    if (work->victim)
    {
        work->victim->damaged &= ~TARGET_CAPTURE;
        work->victim = NULL;
        work->global_data = 0;
    }

    if (!(GM_PlayerStatus & PLAYER_CAUTION))
    {
        GM_ExitBehindCamera();
    }
}

static void d18a_snake18_800CD2C4(Work *work, int item)
{
    GV_ACT        *actor;
    int            type;
    EQUIP equip;
    EQUIP *pfn;

    actor = work->subitem;
    if (actor)
    {
        GV_DestroyActorQuick(actor);
    }

    work->item = item;
    pfn = (EQUIP *)&d18a_dword_800C38C8[item];
    type = work->item_type = GM_ItemTypes[item + 1];
    GM_PlayerStatus &= ~PLAYER_CB_BOX;
    actor = NULL;

    if ((type & 0x8000) && *pfn)
    {
        equip = *pfn;
        if (item == IT_Box1 || item == IT_Box2 || item == IT_Box3)
        {
            GM_PlayerStatus |= PLAYER_CB_BOX;
            actor = equip(&work->control, &work->body, 0);
        }
        else
        {
            actor = equip(&work->control, &work->body, 6);
        }
    }

    work->subitem = actor;

    if (type & 1)
    {
        if (item == IT_Scope)
        {
            SetMode(work, d18a_snake18_800CFEE8);
        }
        else
        {
            SetMode(work, d18a_snake18_800CFF5C);
        }
    }
    else if (!(work->weapon_type & 0x200))
    {
        if (GM_PlayerStatus & PLAYER_INTRUDE)
        {
            SetMode(work, d18a_snake18_800CEEAC);
        }
        else if (GM_PlayerStatus & PLAYER_CAUTION)
        {
            SetMode(work, d18a_dword_800C37F0[work->stance]);
        }
        else
        {
            SetMode(work, d18a_dword_800C37E4[work->stance]);
        }
    }

    if (type & 2)
    {
        d18a_snake18_800CB34C(work);
    }
    else if (!(work->weapon_type & 0x200) && !(GM_PlayerStatus & PLAYER_INTRUDE))
    {
        d18a_snake18_800CB378(work);
    }
}

static inline int d18a_snake18_CanSwitchItem(Work *work)
{
    if ((GM_PlayerStatus & (PLAYER_DAMAGED | PLAYER_ACT_ONLY)) || (work->flag & 0x20))
    {
        return 0;
    }

    if ((GM_Item == IT_Box1 || GM_Item == IT_Box2 || GM_Item == IT_Box3) && (GM_PlayerStatus & (PLAYER_INTRUDE | PLAYER_GROUND)))
    {
        return 0;
    }

    if ((GM_Item == IT_Scope || GM_Item == IT_Box1 || GM_Item == IT_Box2 || GM_Item == IT_Box3) && ((work->weapon_type & 0x200) || dword_8009F46C[0]))
    {
        return 0;
    }

    return 1;
}

static void d18a_snake18_800CD4C0(Work *work)
{
    if (!d18a_snake18_CanSwitchItem(work))
    {
        return;
    }

    if (GM_Item == work->item)
    {
        return;
    }

    d18a_snake18_800CD2C4(work, GM_Item);
    GM_PlayerStatus &= ~(PLAYER_MOVE | PLAYER_ATTACK | PLAYER_CHECK_WALL);

    SetAction2( work, 0, 4, 0 );

    if (work->victim)
    {
        work->victim->damaged &= ~TARGET_CAPTURE;
        work->victim = 0;
        work->global_data = 0;
    }

    work->flag &= ~4;
    work->flag &= ~2;
    DG_InvisiblePrim(work->lsight.prim);

    if (!(GM_PlayerStatus & PLAYER_CAUTION))
    {
        GM_ExitBehindCamera();
    }
}

static void d18a_snake18_800CD64C(Work *work, int time)
{
    if (time == 0)
    {
        work->operate = d18a_snake18_800CDD4C;
        work->stance = STAND;
        work->operate2 = d18a_snake18_800D1424;

        if (GM_AlertMode == ALERT_ACTIVE || GM_AlertMode == 4)
        {
            SetAction( work, work->actpack->still->setup, 4 );
        }
        else
        {
            SetAction( work, work->actpack->still->stand, 4 );
        }
    }

    if (work->body.action == work->actpack->still->stand)
    {
        if (GM_AlertMode == ALERT_ACTIVE || GM_AlertMode == 4)
        {
            SetAction( work, work->actpack->still->setup, 4 );
        }
    }

    if (work->control.mov.vy < 0x1770)
    {
        work->control.mov.vx = 0x7D0;
        work->control.mov.vy = 0x2F44;
        work->control.mov.vz = 0x1F4;
    }
}

static void d18a_snake18_800CD768( Work *work, int time )
{
    if ( time == 0 )
    {
        if ( work->stance == STAND )
        {
            GM_SeSet( &work->control.mov, SE_CHANGE_STANCE );
        }

        work->stance = CROUCH;
        work->operate = d18a_snake18_800CDE8C;
        work->operate2 = d18a_snake18_800D1424;
        GM_PlayerStatus |= PLAYER_SQUAT;
        SetAction( work, work->actpack->still->squat, 4 );
        work->gravity.vy = -128;
    }
}

static void d18a_snake18_800CD808( Work *work, int time )
{
    if ( time == 0 )
    {
        work->stance = GROUND;
        work->r_sphere = 450;
        work->operate = d18a_snake18_800CDFC8;
        work->operate2 = d18a_snake18_800D1424;
        GM_PlayerStatus |= PLAYER_GROUND;
        SetAction( work, work->actpack->still->crouch, 4 );
    }
}

static void d18a_snake18_800CD888( Work *work, int time )
{
    if ( time == 0 )
    {
        work->operate = d18a_snake18_800CE09C;
        work->operate2 = d18a_snake18_800D1424;
        GM_PlayerStatus |= PLAYER_MOVE;

        if ( GM_AlertMode == ALERT_ACTIVE )
        {
            SetAction( work, work->actpack->move->aim, 4 );
        }
        else
        {
            SetAction( work, work->actpack->move->stand, 4 );
        }
    }
}

static void d18a_snake18_800CD930( Work *work, int time )
{
    if ( time == 0 )
    {
        work->r_sphere = 450;
        work->operate = d18a_snake18_800CE210;
        work->operate2 = d18a_snake18_800D1424;
        GM_PlayerStatus |= PLAYER_MOVE;
        SetAction( work, work->actpack->move->crouch, 4 );
    }
}

static void d18a_snake18_800CD9A8( Work *work, int time )
{
    if ( time == 0 )
    {
        work->operate = d18a_snake18_800CE38C;
        work->operate2 = d18a_snake18_800D1598;
        GM_PlayerStatus |= PLAYER_CAUTION;
        work->stance = STAND;
        SetAction( work, work->actpack->still->against_wall, 4 );
        work->r_sphere = 300;
        work->control.turn.vy = d18a_dword_800DAEF4 - 2048;
    }

    if ( !(GM_GameStatus & STATE_BEHIND_CAMERA)
         && ( d18a_dword_800DAEF4 - 2048 ) != work->control.rot.vy )
    {
        work->local_data2 = 0;
        work->control.turn.vy = d18a_dword_800DAEF4 - 2048;
    }

    GM_CheckBehindCamera( work->control.map->hzd, &work->control );

    if ( work->local_data2 < 8 && d18a_dword_800DAEF8 != NULL )
    {
        work->control.step.vx += d18a_dword_800DAEF8->vx / 8;
        work->control.step.vz += d18a_dword_800DAEF8->vz / 8;
        work->local_data2++;
    }
}

static void d18a_snake18_800CDB04(Work *work, int time)
{
    int action;

    if (time == 0)
    {
        work->operate = d18a_snake18_800CE4E4;
        GM_PlayerStatus |= PLAYER_MOVE | PLAYER_CAUTION;
        work->operate2 = d18a_snake18_800D1598;

        if ( work->global_data == 2 )
        {
            action = work->actpack->move->against_wall_r;
            work->global_data = 0;
            SetAction( work, action, 4 );
        }
        else
        {
            action = work->actpack->move->against_wall_l;
            work->global_data = 0;
            SetAction( work, action, 4 );
        }

        work->control.turn.vy = d18a_dword_800DAEF4 - 2048;
    }

    if (time < 8 && d18a_dword_800DAEF8 != NULL)
    {
        work->control.step.vx += d18a_dword_800DAEF8->vx / 8;
        work->control.step.vz += d18a_dword_800DAEF8->vz / 8;
    }
}

static void d18a_snake18_800CDC3C(Work *work, int time)
{
    if (time == 0)
    {
        work->stance = CROUCH;
        work->operate = d18a_snake18_800CE6B0;
        work->operate2 = d18a_snake18_800D1598;
        GM_PlayerStatus |= PLAYER_SQUAT | PLAYER_CAUTION;
        SetAction( work, work->actpack->still->squat_against_wall, 4 );
        work->r_sphere = 300;
    }

    GM_CheckBehindCamera(work->control.map->hzd, &work->control);

    if (time < 8 && d18a_dword_800DAEF8 != NULL)
    {
        work->control.step.vx += d18a_dword_800DAEF8->vx / 8;
        work->control.step.vz += d18a_dword_800DAEF8->vz / 8;
    }
}

static void d18a_snake18_800CDD4C(Work *work, int time)
{
    if (d18a_snake18_800CBBC8(work))
    {
        return;
    }

    if (work->pad->press & PAD_CROSS)
    {
        SetMode(work, d18a_snake18_800CD768);
        return;
    }

    if (work->local_data > 0)
    {
        work->local_data--;
    }

    if (work->local_data != 0 || d18a_dword_800DAEF0 < 0)
    {
        return;
    }

    if (d18a_dword_800DAF0C == 1)
    {
        SetMode(work, d18a_snake18_800CD9A8);
        return;
    }

    if (GM_AlertMode == ALERT_ACTIVE)
    {
        SetAction( work, work->actpack->still->setup, 4 );
    }
    else
    {
        SetAction( work, work->actpack->still->stand, 4 );
    }

    work->control.turn.vy = d18a_dword_800DAEF0;
    SetMode(work, d18a_snake18_800CE7C4);
}

static void d18a_snake18_800CDE8C(Work *work, int time)
{
    int dir;
    int diff;

    if (work->pad->press & PAD_CROSS)
    {
        GM_SeSet(&work->control.mov, SE_CHANGE_STANCE);
        SetMode(work, d18a_snake18_800CD64C);
        GM_PlayerStatus &= ~PLAYER_SQUAT;
        return;
    }

    dir = d18a_dword_800DAEF0;
    if (dir < 0)
    {
        return;
    }

    if (d18a_dword_800DAF0C == 1)
    {
        SetMode(work, d18a_snake18_800CDC3C);
        return;
    }

    if (dir != work->control.turn.vy)
    {
        diff = (dir - work->control.turn.vy) & 0xFFF;
        if (diff > 0x800)
        {
            diff -= 0x1000;
        }
        work->local_data = ((diff >= 0) ? diff : -diff) / 512 + 1;
        work->control.turn.vy = d18a_dword_800DAEF0;
        return;
    }

    if (work->local_data > 0)
    {
        work->local_data--;
    }

    if (work->local_data == 0)
    {
        SetMode(work, d18a_snake18_800CE834);
        GM_PlayerStatus &= ~PLAYER_SQUAT;
    }
}

static void d18a_snake18_800CDFC8(Work *work, int time)
{
    if ((work->pad->press & PAD_CROSS) && !d18a_snake18_800CAF20(work))
    {
        work->r_sphere = 450;
        SetMode(work, d18a_snake18_800CE8E0);
        GM_PlayerStatus &= ~PLAYER_GROUND;
        return;
    }

    if (d18a_dword_800DAEF0 < 0)
    {
        return;
    }

    if (d18a_dword_800DAF0C == 1)
    {
        SetMode(work, d18a_snake18_800CDC3C);
        GM_PlayerStatus &= ~PLAYER_GROUND;
        return;
    }

    SetMode(work, d18a_snake18_800CD930);
}

static void d18a_snake18_800CE09C(Work *work, int time)
{
    int dir;

    if (d18a_snake18_800CBBC8(work))
    {
        return;
    }

    if (work->pad->press & PAD_CROSS)
    {
        SetMode(work, d18a_snake18_800CD768);
        GM_PlayerStatus &= ~PLAYER_MOVE;
        return;
    }

    if (d18a_dword_800DAEF0 < 0)
    {
        if (++work->local_data2 >= 5)
        {
            SetMode(work, d18a_snake18_800CD64C);
            GM_PlayerStatus &= ~PLAYER_MOVE;
            return;
        }
    }
    else
    {
        work->local_data2 = 0;
    }

    if (d18a_dword_800DAF0C == 1)
    {
        SetMode(work, d18a_snake18_800CD9A8);
        GM_PlayerStatus &= ~PLAYER_MOVE;
        return;
    }

    work->local_data = 0;

    if (GM_AlertMode == ALERT_ACTIVE)
    {
        SetAction( work, work->actpack->move->aim, 4 );
    }
    else
    {
        SetAction( work, work->actpack->move->stand, 4 );
    }

    if (d18a_dword_800DAEF0 < 0)
    {
        dir = work->control.turn.vy;
    }
    else
    {
        dir = d18a_snake18_800CAEC0(work, d18a_dword_800DAEF0);
    }

    work->control.turn.vy = dir;
    d18a_snake18_800CB228(work, dir);
}

static void d18a_snake18_800CE210(Work *work, int time)
{
    int dir;
    int backwards;
    int forwards;
    int action;

    if ((work->pad->press & PAD_CROSS) && !d18a_snake18_800CAF20(work))
    {
        work->r_sphere = 450;
        SetMode(work, d18a_snake18_800CE8E0);
        GM_PlayerStatus &= ~(PLAYER_MOVE | PLAYER_GROUND);
        return;
    }

    if (d18a_dword_800DAEF0 < 0)
    {
        SetMode(work, d18a_snake18_800CD808);
        GM_PlayerStatus &= ~PLAYER_MOVE;
        return;
    }

    if (d18a_dword_800DAF0C == 1 && !d18a_snake18_800CAF20(work))
    {
        SetMode(work, d18a_snake18_800CDC3C);
        GM_PlayerStatus &= ~(PLAYER_MOVE | PLAYER_GROUND);
        return;
    }

    backwards = work->actpack->move->crouch_backwards;
    forwards = work->actpack->move->crouch;

    if (work->body.action == backwards)
    {
        dir = d18a_dword_800DAEF0 + 0x800;
    }
    else
    {
        dir = d18a_dword_800DAEF0;
    }

    if (d18a_snake18_800CAC68(work->control.turn.vy, dir) == 3)
    {
        dir += 2048;

        if (work->body.action == forwards)
        {
            action = backwards;
        }
        else
        {
            action = forwards;
        }

        SetAction( work, action, 4 );
    }

    work->control.turn.vy = d18a_snake18_800CAEC0(work, dir);
}

static void d18a_snake18_800CE38C(Work *work, int time)
{
    if (work->local_data != 0)
    {
        work->local_data--;
    }

    if (d18a_dword_800DAF0C == 0 && work->local_data == 0)
    {
        work->r_sphere = 450;
        GM_PlayerStatus &= ~PLAYER_CAUTION;
        SetMode(work, d18a_snake18_800CD64C);
        GM_ExitBehindCamera();
        return;
    }

    if (work->pad->press & PAD_CROSS)
    {
        SetMode(work, d18a_snake18_800CDC3C);
        return;
    }

    if ((d18a_dword_800DAF0C == 2 || d18a_dword_800DAF0C == 4) && !d18a_snake18_800CB134(work) &&
        !(GM_GameStatus & STATE_BEHIND_CAMERA))
    {
        SetMode(work, d18a_snake18_800CDB04);
        work->global_data = d18a_dword_800DAF0C;
    }

    d18a_snake18_800CBD34(work);
    d18a_snake18_800CBD80(work);
}

static void d18a_snake18_800CE4E4(Work *work, int time)
{
    if (work->local_data != 0)
    {
        work->local_data--;
    }

    if (d18a_dword_800DAF0C == 0 && work->local_data == 0)
    {
        work->r_sphere = 450;
        GM_PlayerStatus &= ~(PLAYER_MOVE | PLAYER_CAUTION);
        SetMode(work, d18a_snake18_800CD64C);
        GM_ExitBehindCamera();
        return;
    }

    GM_CheckBehindCamera(work->control.map->hzd, &work->control);

    if (work->pad->press & PAD_CROSS)
    {
        SetMode(work, d18a_snake18_800CDC3C);
        GM_PlayerStatus &= ~PLAYER_MOVE;
        return;
    }

    if (d18a_dword_800DAF0C == 1 || d18a_snake18_800CB134(work) || (GM_GameStatus & STATE_BEHIND_CAMERA))
    {
        SetMode(work, d18a_snake18_800CD9A8);
        GM_PlayerStatus &= ~PLAYER_MOVE;
        return;
    }

    work->control.turn.vy = d18a_dword_800DAEF4 - 2048;
    d18a_snake18_800CBD34(work);
    d18a_snake18_800CBD80(work);

    if (d18a_dword_800DAF0C == 2)
    {
        SetAction( work, work->actpack->move->against_wall_r, 4 );
    }
    else
    {
        SetAction( work, work->actpack->move->against_wall_l, 4 );
    }
}

static void d18a_snake18_800CE6B0( Work *work, int time )
{
    if ( work->local_data != 0 )
    {
        work->local_data--;
    }

    if ( d18a_dword_800DAF0C == 0 && work->local_data == 0 )
    {
        work->r_sphere = 450;
        GM_PlayerStatus &= ~PLAYER_CAUTION;
        SetMode( work, d18a_snake18_800CD768 );
        GM_ExitBehindCamera();
        return;
    }

    if ( work->pad->press & PAD_CROSS )
    {
        GM_PlayerStatus &= ~PLAYER_SQUAT;
        SetMode( work, d18a_snake18_800CD9A8 );
    }

    work->control.turn.vy = d18a_dword_800DAEF4 - 2048;

    /* BUG: retail passes time as a second argument, but other uses of this function don't */
    d18a_snake18_800CBD34( work, time );
    d18a_snake18_800CBD80( work );
}

static void OP_None( Work *work, int time )
{
    /* do nothing */
}

static void d18a_snake18_800CE7C4(Work *work, int time)
{
    if (time == 0)
    {
        work->operate = d18a_snake18_800CED2C;
        work->operate2 = d18a_snake18_800D1424;
        GM_PlayerStatus |= PLAYER_MOVE;
        SetAction( work, work->actpack->move->setup, 4 );
    }
}

static void d18a_snake18_800CE834(Work *work, int time)
{
    if (time == 0)
    {
        GM_SeSet(&work->control.mov, SE_CHANGE_STANCE);
        work->operate = OP_None;
        work->operate2 = OP_None;
        GM_PlayerStatus |= PLAYER_GROUND;
        SetAction( work, work->actpack->trans->crouch, 4 );
        work->stance = GROUND;
    }

    if (work->body.is_end != 0)
    {
        SetMode(work, d18a_snake18_800CD808);
    }
}

static void d18a_snake18_800CE8E0(Work *work, int time)
{
    if (time == 0)
    {
        GM_SeSet(&work->control.mov, SE_CHANGE_STANCE);
        work->stance = STAND;
        work->operate = OP_None;
        work->operate2 = OP_None;
        SetAction( work, work->actpack->trans->stand, 4 );
    }

    if (time == 2)
    {
        work->control.turn.vx = 0;
    }

    if (work->body.is_end != 0)
    {
        SetMode(work, d18a_snake18_800CD64C);
    }
}

static void d18a_snake18_800CE998(Work *work, int time)
{
    if (time == 0)
    {
        work->operate = d18a_snake18_800CEDB0;
        work->operate2 = OP_None;
        d18a_snake18_800CC8B0(work, 0);
        work->flag |= 0x232;
        if (GM_PlayerStatus & PLAYER_INTRUDE)
        {
            d18a_snake18_800CB3E8(work);
        }
        else
        {
            d18a_snake18_800CB42C(work);
        }
    }

    if (time != 0x18)
    {
        return;
    }

    printf(" kore5 \n ");
    d18a_snake18_800CC8E0(work);
    work->flag &= ~0x232;

    if (GM_PlayerStatus & PLAYER_INTRUDE)
    {
        SetMode(work, d18a_snake18_800CEF0C);
    }
    else
    {
        SetMode(work, d18a_snake18_800CD930);
    }
}

static void d18a_snake18_800CEA84(Work *work, int time)
{
    if (time == 0)
    {
        work->operate = OP_None;
        work->operate2 = OP_None;
        SetAction( work, work->actpack->attack->setup, 2 );
        work->m_ctrl.info2.mask = -1;
        work->flag |= 6;
        work->m_ctrl.info1.mask = 0;
        GM_PlayerStatus &= ~PLAYER_ATTACK;
        work->control.turn.vy = work->global_data;
        work->global_data = 0;
    }

    if (work->body.is_end != 0)
    {
        work->weapon_time = 0;
        GM_PlayerStatus |= PLAYER_ATTACK;
        work->flag &= ~6;
        GM_SeSet(&work->control.mov, SE_RELOAD);
        SetMode(work, d18a_snake18_800D1A6C);
    }
}

static void UpdateWeapon( Work *work, int time )
{
    int mask, action;

    if ( time == 0 )
    {
        mask = ( GM_PlayerStatus & PLAYER_MOVE ) ? 0x3FE : 0xFFFF;
        action = work->actpack->attack->aim;
        SetAction2( work, action, 4, mask );
        work->local_data = 0;
    }

    if ( work->pad->release & PAD_SQUARE )
    {
        work->local_data = 1;
    }

    if ( work->pad->status & PAD_SQUARE )
    {
        work->weapon_data2++;
    }
    else
    {
        work->weapon_data2 = 0;
    }

    if ( time == 4 )
    {
        d18a_snake18_800CB7BC( work, d18a_snake18_800D2A80 );
    }
}

static void UpdateBomb( Work *work, int time )
{
    GM_PlayerStatus &= ~PLAYER_NORMAL;

    work->operate = OP_None;
    work->operate2 = OP_None;

    if (d18a_snake18_800CBA64( work, &d18a_dword_800C3900 ) )
    {
        SetMode( work, d18a_snake18_800D20EC );
    }
    else
    {
        SetMode( work, d18a_snake18_800D200C );
    }
}

static void UpdateMelee( Work *work, int time )
{
    work->operate = OP_None;
    work->operate2 = OP_None;

    if ( d18a_dword_800DAEF0 >= 0 )
    {
        SetMode( work, d18a_snake18_800D3508 );
    }
    else
    {
        SetMode( work, d18a_snake18_800D37FC );
    }
}

static void d18a_snake18_800CED2C(Work *work, int time)
{
    if (time == 2 && d18a_dword_800DAEF0 >= 0)
    {
        SetMode(work, d18a_snake18_800CD888);
        return;
    }

    if (work->body.is_end == 0)
    {
        return;
    }

    SetMode(work, d18a_snake18_800CD64C);
    GM_PlayerStatus &= ~PLAYER_MOVE;
}

static void d18a_snake18_800CEDB0(Work *work, int time)
{
    if (GM_PlayerStatus & PLAYER_INTRUDE)
    {
        return;
    }
    if (!(work->pad->press & PAD_CROSS))
    {
        return;
    }
    if (d18a_snake18_800CAF20(work) != 0)
    {
        return;
    }
    work->r_sphere = 450;
    d18a_snake18_800CC8E0(work);
    SetMode(work, d18a_snake18_800CE8E0);
    GM_PlayerStatus &= ~(PLAYER_GROUND | PLAYER_MOVE);
    work->flag &= ~0x212;
}

static void d18a_snake18_800CEE60(Work *work)
{
    int arg;
    if (((u_char *)&work->flag)[1] & 1)
    {
        arg = work->time2;
        work->time2 = arg + 1;
        work->action2(work, arg);
    }
}

static void d18a_snake18_800CEEAC(Work *work, int time)
{
    if (time == 0)
    {
        work->operate = d18a_snake18_800D09B4;
        work->operate2 = d18a_snake18_800D1750;
        SetAction( work, work->actpack->still->crouch, 4 );
    }
}

static void d18a_snake18_800CEF0C(Work *work, int time)
{
    int status;

    if (time == 0)
    {
        work->operate = d18a_snake18_800D0A10;
        status = GM_PlayerStatus;
        work->operate2 = d18a_snake18_800D1750;
        GM_PlayerStatus = status | PLAYER_MOVE;
    }
}

static void d18a_snake18_800CEF44(Work *work, int time)
{
    if (time == 0)
    {
        work->operate = OP_None;
        work->operate2 = OP_None;
        d18a_snake18_800CC8B0(work, 0);
        SetAction( work, work->actpack->damage->field_9, 4 );
    }

    if (time == 20)
    {
        GM_SeSet(&work->control.mov, SE_ENEMY_DAMAGE);
    }

    if (time == 45)
    {
        GM_SeSet(&work->control.mov, SE_HIT_FLOOR);
    }

    if (work->body.is_end != 0)
    {
        d18a_snake18_800CC8B0(work, 0x20);
        work->global_data = 2;
        SetMode(work, d18a_snake18_800CF744);
        GM_PlayerStatus &= ~PLAYER_DAMAGED;
    }
}

static void d18a_snake18_800CF03C(Work *work, int time)
{
    int action;

    if (time == 0)
    {
        work->operate = OP_None;
        work->operate2 = d18a_snake18_800D1814;

        if (work->target->vital <= 0)
        {
            SetMode(work, d18a_snake18_800CF39C);
            return;
        }

        if (work->stance == GROUND)
        {
            action = work->actpack->damage->field_8;
        }
        else if (GV_Time & 1)
        {
            action = work->actpack->damage->field_0;
            work->stance = STAND;
        }
        else
        {
            action = work->actpack->damage->field_1;
            work->stance = STAND;
        }

        work->body.action = -1;
        SetAction( work, action, 4 );
        d18a_snake18_800CB7D0(work, 6);
    }

    if (work->body.is_end)
    {
        d18a_snake18_800CC8B0(work, 0x20);
        GM_PlayerStatus &= ~PLAYER_DAMAGED;

        if (work->stance == GROUND)
        {
            SetMode(work, d18a_snake18_800CD808);
        }
        else
        {
            SetMode(work, d18a_snake18_800CD64C);
        }
    }
}

static void d18a_snake18_800CF198(Work *work, int time)
{
    int action;

    if (time == 0)
    {
        if (work->target->vital <= 0 && GM_GameOverTimer == 0)
        {
            GM_SeSet(&work->control.mov, SE_PLAYEROUT);
            GM_GameOver();
            GM_GameOverTimer = -3;
        }

        if (work->stance == GROUND)
        {
            d18a_snake18_800CB7D0(work, 6);
            GM_PlayerStatus &= ~PLAYER_DAMAGED;
            d18a_snake18_800CC8B0(work, 0x20);
            SetMode(work, d18a_snake18_800CF744);
            return;
        }

        work->operate = OP_None;
        work->operate2 = d18a_snake18_800D1814;
        d18a_snake18_800CC8B0(work, 0);

        if (GV_Time & 1)
        {
            action = work->actpack->damage->field_2;
            work->global_data = 1;
        }
        else
        {
            action = work->actpack->damage->field_3;
            work->global_data = 2;
        }

        SetAction( work, action, 4 );
        d18a_snake18_800CB7D0(work, 6);
    }

    if (work->body.is_end)
    {
        GM_PlayerStatus &= ~PLAYER_DAMAGED;
        d18a_snake18_800CC8B0(work, 0x20);
        SetMode(work, d18a_snake18_800CF744);
        return;
    }

    if (time < 12 && work->global_data == 1)
    {
        work->control.turn.vy += 170;
    }

    if (time > 16)
    {
        GV_NearExp8V(&work->gravity.vx, &DG_ZeroVector.vx, 3);
    }

    if (time == 24 && work->stance == STAND)
    {
        GM_SeSetMode(&work->control.mov, 0x33, GM_SEMODE_BOMB);
    }

    work->control.step.vx = work->gravity.vx;
    work->control.step.vz = work->gravity.vz;
}

static void d18a_snake18_800CF39C(Work *work, int time)
{
    int action;

    if (time == 0)
    {
        GM_SeSet(&work->control.mov, SE_PLAYEROUT);
        GM_GameStatus |= STATE_PADRELEASE;
        work->flag |= 0x12;

        if (work->global_data != 1 && work->global_data != 2)
        {
            work->global_data = 1;
        }

        if (work->stance == GROUND)
        {
            if (work->global_data == 1)
            {
                action = work->actpack->damage->field_A;
            }
            else
            {
                action = work->actpack->damage->field_C;
            }
        }
        else
        {
            work->global_data = 1;
            action = work->actpack->damage->field_D;
        }

        SetAction( work, action, 4 );
        d18a_snake18_800CC8B0(work, 0);

        if (GM_GameOverTimer == 0)
        {
            GM_GameOver();
            GM_GameOverTimer = -3;
        }
    }

    if (work->body.is_end)
    {
        printf(" work->global_data = %d \n ", work->global_data);

        if (work->global_data == 1)
        {
            SetAction( work, work->actpack->damage->field_4, 4 );
        }
        else
        {
            SetAction( work, work->actpack->damage->field_5, 4 );
        }

        SetMode(work, d18a_snake18_800CF718);

        if (GM_GameOverTimer == -3)
        {
            GM_GameOverTimer = 1;
        }
    }
}

static void d18a_snake18_800CF574(Work *work, int time)
{
    if (time == 0)
    {
        d18a_snake18_800CC8B0(work, 0);
        GM_GameStatus |= STATE_PADRELEASE;
        work->flag |= 0x12;

        if (work->global_data != 1 && work->global_data != 2)
        {
            work->global_data = 1;
        }

        if (work->global_data == 1)
        {
            SetAction( work, work->actpack->damage->field_B, 4 );
        }
        else
        {
            SetAction( work, work->actpack->damage->field_C, 4 );
        }

        if (GM_GameOverTimer == 0)
        {
            GM_GameOver();
            GM_GameOverTimer = -3;
        }
    }

    if (time == 45 && GM_GameOverTimer == -3)
    {
        GM_GameOverTimer = 1;
    }

    if (work->body.is_end)
    {
        if (work->global_data == 1)
        {
            SetAction( work, work->actpack->damage->field_4, 4 );
        }
        else
        {
            SetAction( work, work->actpack->damage->field_5, 4 );
        }

        SetMode(work, d18a_snake18_800CF718);
    }
}

static void d18a_snake18_800CF718(Work *work, int time)
{
    if (time == 600)
    {
        GM_GameOverTimer = 0;
        GM_GameOver();
    }
}

static void d18a_snake18_800CF744(Work *work, int time)
{
    if (time == 0)
    {
        work->stance = GROUND;
        work->flag |= 0x12;
        GM_PlayerStatus |= PLAYER_GROUND | PLAYER_DOWNED;

        if (work->global_data != 1 && work->global_data != 2)
        {
            work->global_data = 1;
        }

        if (work->global_data == 1)
        {
            SetAction( work, work->actpack->damage->field_4, 4 );
        }
        else
        {
            SetAction( work, work->actpack->damage->field_5, 4 );
        }

        if (work->target->vital <= 0)
        {
            SetMode(work, d18a_snake18_800CF574);
            return;
        }

        work->operate = d18a_snake18_800D0AF8;
        work->operate2 = d18a_snake18_800D1814;
    }
}

static void d18a_snake18_800CF850(Work *work, int time)
{
    if (time == 0)
    {
        work->operate = OP_None;
        work->operate2 = d18a_snake18_800D1814;
        GM_PlayerStatus &= ~PLAYER_GROUND;
        d18a_snake18_800CC8B0(work, 0);

        if (work->global_data == 1)
        {
            SetAction( work, work->actpack->damage->field_6, 4 );
        }
        else
        {
            SetAction( work, work->actpack->damage->field_7, 4 );
        }

        work->global_data = 0;
    }

    if (time == 2)
    {
        work->control.turn.vx = 0;
        work->stance = STAND;
    }

    if (work->body.is_end)
    {
        work->flag &= ~0x16;
        d18a_snake18_800CC8B0(work, 0x18);
        SetMode(work, d18a_snake18_800CD64C);
        work->flag |= 1;
        GM_PlayerStatus &= ~PLAYER_DOWNED;
    }
}

static void d18a_snake18_800CF990(Work *work, int time)
{
    int action;

    if (time == 0)
    {
        GM_PlayerStatus |= PLAYER_CHECK_WALL;

        if (d18a_dword_800DAF0C == 4)
        {
            action = work->actpack->still->tap_wall_l;
        }
        else
        {
            action = work->actpack->still->tap_wall_r;
        }

        GM_ConfigObjectOverride(&work->body, action, 0, 4, 0x3FE);
        GM_SeSet(&work->control.mov, SE_WALLKNOCK);
        GM_SetNoise(100, 16, &work->control.mov);
    }

    if (work->body.time2 != 0 || work->body.action2 == 0)
    {
        SetAction2( work, 0, 4, 0 );
        GM_PlayerStatus &= ~PLAYER_CHECK_WALL;
        work->action2 = 0;
        work->flag &= ~0x100;
    }
}

static void d18a_snake18_800CFB04(Work *work, int time)
{
    int action;

    if (time == 0)
    {
        work->operate = OP_None;
        work->operate2 = d18a_snake18_800D198C;

        if (GM_PlayerStatus & PLAYER_CB_BOX)
        {
            action = work->actpack->special2[7];
        }
        else
        {
            action = work->actpack->special1[0];
        }

        if (action == 0x9E || work->stance == GROUND)
        {
            work->local_data = 32;
        }
        else
        {
            SetAction( work, action, 4 );
        }

        GM_SeSet(&work->control.mov, SE_WALLKNOCK);
        GM_SetNoise(100, 16, &work->control.mov);
    }

    if (work->local_data != 0)
    {
        if (--work->local_data == 0)
        {
            if (GM_PlayerStatus & PLAYER_INTRUDE)
            {
                SetMode(work, d18a_snake18_800CEEAC);
            }
            else
            {
                SetMode(work, d18a_dword_800C37E4[work->stance]);
            }
        }
        else
        {
            GM_SnakeCamera.position.vy += GV_RandU(16) * work->local_data;
        }
    }
    else if (work->body.is_end)
    {
        if (GM_PlayerStatus & PLAYER_CB_BOX)
        {
            SetMode(work, d18a_snake18_800CFF5C);
        }
        else
        {
            SetMode(work, d18a_dword_800C37E4[work->stance]);
        }
    }
}

static void d18a_snake18_800CFD18(Work *work, int time)
{
    int action;
    int ground;

    if (time == 0)
    {
        ground = work->stance == GROUND;

        if (GM_PlayerStatus & PLAYER_CB_BOX)
        {
            action = work->actpack->special2[7];
        }
        else
        {
            action = work->actpack->special1[0];
        }

        if (action == 0x9E || ground == 1)
        {
            GM_SeSet(&work->control.mov, SE_WALLKNOCK);
            GM_SetNoise(100, 16, &work->control.mov);
            work->action2 = 0;
            work->flag &= ~0x100;
            return;
        }

        GM_ConfigObjectOverride(&work->body, action, 0, 4, 0x3FE);
        GM_SeSet(&work->control.mov, SE_WALLKNOCK);
        GM_SetNoise(100, 16, &work->control.mov);
    }

    if (work->body.time2 != 0)
    {
        SetAction2( work, 0, 4, 0 );
        work->action2 = 0;
        work->flag &= ~0x100;
    }
}

static void d18a_snake18_800CFEE8( Work *work, int time )
{
    if ( time == 0 )
    {
        work->operate = OP_None;
        work->operate2 = OP_None;
        SetAction( work, d18a_snake18_800CB280( work, work->stance ), 4 );
        GM_PlayerStatus &= ~PLAYER_MENU_DISABLE;
    }
}

static void d18a_snake18_800CFF5C( Work *work, int time )
{
    if ( time == 0 )
    {
        work->operate = d18a_snake18_800D0B4C;
        work->operate2 = d18a_snake18_800D18EC;
        work->stance = STAND;
        GM_PlayerStatus &= ~(PLAYER_GROUND | PLAYER_SQUAT);
        SetAction( work, work->actpack->special2[ 2 ], 4 );
    }
}

static void d18a_snake18_800CFFD4( Work *work, int time )
{
    if ( time == 0 )
    {
        work->operate = d18a_snake18_800D0B84;
        work->operate2 = d18a_snake18_800D18EC;
        GM_PlayerStatus |= PLAYER_MOVE;
        SetAction( work, work->actpack->special2[ 3 ], 4 );
        GM_ConfigControlInterp( &work->control, 4 );
    }
}

static void d18a_snake18_800D0054(Work *work, int time)
{
    if (time == 0)
    {
        work->operate = OP_None;
        work->operate2 = OP_None;
        SetAction( work, work->actpack->special2[ 4 ], 4 );
    }

    if (work->body.is_end != 0)
    {
        SetMode(work, d18a_snake18_800CFF5C);
    }
}

static void d18a_snake18_800D00E0(Work *work, int time)
{
    if (time == 0)
    {
        GM_SeSet(&work->control.mov, SE_ENEMY_DAMAGE);
        GM_ConfigControlHazard(&work->control, 0, -2, -2);
        work->r_sphere = -2;
        work->operate = OP_None;
        work->operate2 = d18a_snake18_800D1814;
        d18a_snake18_800CC8B0(work, 0);
        work->body.action = -1;
        SetAction( work, work->field_8F0 + 9, 4 );
        d18a_snake18_800CB7D0(work, 4);
    }

    if (work->body.is_end != 0)
    {
        SetMode(work, d18a_snake18_800D01D8);
        work->actend = 1;
        GM_PlayerStatus &= ~PLAYER_DAMAGED;
    }
}

static void d18a_snake18_800D01D8(Work *work, int time)
{
    int      action;
    int      motion;
    int      flag;
    int      act;
    int      dir;
    int      mode;
    int      press;
    short    height;
    CONTROL *control;
    TARGET  *target;
    DG_PRIM *prim;

    if (GM_GameLevel == 3)
    {
        if (time == 0 && GM_GameOverTimer == 0)
        {
            GM_SeSet(&work->control.mov, SE_PLAYEROUT);
            GM_GameOver();
            GM_GameOverTimer = -3;
        }
        if (time == 15 && GM_GameOverTimer == -3)
        {
            GM_GameOverTimer = 1;
        }
        if (time < 60)
        {
            work->control.levels[0] -= time * 16;
        }
    }

    if (time == 0)
    {
        work->body.action = -1;
        if (work->actend != 0)
        {
            act = work->act.action[ 1 ];
            SetAction( work, act, 4 );
            work->time = 120;
            work->local_data = 1;
            work->act.n_acts = 2;
        }
        else
        {
            act = work->act.action[ 0 ];
            SetAction( work, act, 4 );
        }

        dir = work->act.dir[0];
        if (dir >= 0)
        {
            work->control.turn.vy = dir;
            work->control.rot.vy = dir;
        }

        printf("force act dir=%d action=%d n_acts=%d\n", dir, work->body.action, work->act.n_acts);
        work->operate = OP_None;
        work->operate2 = OP_None;
        GM_PlayerStatus &= ~(PLAYER_SQUAT | PLAYER_GROUND);
        GM_ConfigControlHazard(&work->control, 0, -2, -2);
        work->r_sphere = -2;
        d18a_snake18_800CC8B0(work, 0);
        work->flag |= 0x234;

        target = work->victim;
        if (target != NULL)
        {
            target->damaged &= ~TARGET_CAPTURE;
            work->victim = NULL;
            work->global_data = 0;
        }

        work->action2 = NULL;
        work->flag &= ~0x100;
        SetAction2( work, 0, 4, 0 );

        *work->enable_shadow = 0;
        printf("snake pos2 %d %d %d \n", work->control.mov.vx, work->control.mov.vy, work->control.mov.vz);
        printf(" snake set action = %d \n", work->body.action);
    }

    action = work->body.action;
    motion = work->field_8F0;
    act = 2;

    switch (action % 3)
    {
    case 1:
        break;

    case 0:
        if (work->m_ctrl.info1.frame == 1 && GM_GameLevel != GM_LEVEL_EXTREME)
        {
            GM_SeSet(&work->control.mov, 0xB2);
        }
        if (work->m_ctrl.info1.frame == 15 && GM_GameLevel != GM_LEVEL_EXTREME)
        {
            GM_SeSet(&work->control.mov, SE_PLAYER_DAMAGE1);
        }
        if (work->m_ctrl.info1.frame == 2 && !(GM_GameStatus & STATE_STUN))
        {
            NewPadVibration(d18a_dword_800C381C, 1);
            NewPadVibration(d18a_dword_800C3824, 2);
        }
        break;

    case 2:
        if (work->m_ctrl.info1.frame == 1 && !(GM_GameStatus & STATE_STUN))
        {
            NewPadVibration(d18a_dword_800C382C, 1);
            NewPadVibration(d18a_dword_800C3834, 2);
        }
        if (work->m_ctrl.info1.frame == 12)
        {
            GM_SeSet(&work->control.mov, 0xB3);
        }
        break;
    }

    flag = 0;
    if (action == motion * 3 + 1)
    {
        press = work->pad->press;
        if ((press & PAD_U) && time >= 31 && time < 119)
        {
            work->time = 120;
        }
        if (press & PAD_ABXY)
        {
            work->time++;
        }
        if (GM_GameLevel != GM_LEVEL_EXTREME && time >= 126)
        {
            flag = 1;
        }
    }
    else if (work->body.is_end != 0)
    {
        flag = 1;
    }

    if (flag == 0)
    {
        return;
    }

    if (--work->act.n_acts != 0)
    {
        work->local_data++;
        dir = work->act.dir[work->local_data];
        if (dir >= 0)
        {
            work->control.rot.vy = dir;
            work->control.turn.vy = dir;
        }

        SetAction( work, work->act.action[work->local_data], 4 );

        if (work->act.action[work->local_data] == motion * 3 + 1)
        {
            d18a_snake18_800CC8E0(work);
            work->target->class &= ~TARGET_PUSH;
        }
        else
        {
            d18a_snake18_800CC8B0(work, 0);
        }

        printf("next motion=%d  local_data=%d\n", work->act.action[work->local_data], work->local_data);
        return;
    }

    control = &work->control;
    GM_ConfigControlHazard(control, HzdHeights[work->stance], 450, 450);
    work->r_sphere = 450;
    d18a_snake18_800CC8E0(work);
    prim = work->lsight.prim;
    work->flag &= ~0x206;
    work->flag &= ~0x30;
    GM_PlayerStatus &= ~(PLAYER_MOVE | PLAYER_ATTACK | PLAYER_CAUTION);
    prim->type |= DG_PRIM_INVISIBLE;
    GM_ExitBehindCamera();
    GM_ConfigMotionControl(&work->body, &work->m_ctrl, MOTION_DATA, work->m_segs1, work->m_segs2, control, work->rots);

    dir = work->act.end_dir;
    if (dir >= 0)
    {
        work->control.rot.vy = dir;
        work->control.turn.vy = dir;
    }

    mode = work->act.end_stance;
    work->body.action = -1;
    if (mode < 0)
    {
        mode = 3;
        if (!(GM_PlayerStatus & PLAYER_INTRUDE))
        {
            mode = work->stance;
        }
    }

    if (mode < 3)
    {
        if (GM_PlayerStatus & PLAYER_INTRUDE)
        {
            GM_PlayerStatus &= ~PLAYER_INTRUDE;
            d18a_snake18_800CB42C(work);
        }
        work->stance = mode;        
        SetAction( work, d18a_snake18_800CB280( work, mode ), 4 );
        SetMode(work, d18a_dword_800C37E4[mode]);
    }
    else
    {
        if (!(GM_PlayerStatus & PLAYER_INTRUDE))
        {
            work->stance = GROUND;
            GM_PlayerStatus |= PLAYER_INTRUDE | PLAYER_GROUND;
            d18a_snake18_800CB3E8(work);
        }

        SetAction( work, d18a_snake18_800CB280( work, 2 ), 4 );
        SetMode(work, d18a_snake18_800CEEAC);
    }

    *work->enable_shadow = 1;
    height = d18a_dword_800C3920[work->stance];
    GM_PlayerStatus &= ~PLAYER_ACT_ONLY;
    work->body.height = height;
    work->control.height = height;
    d18a_snake18_800CC8B0(work, 0x18);
    work->flag |= 1;
}

static void d18a_snake18_800D0974( Work *work )
{
    u_short status;

    status = work->pad->status;
    if ( status & ( PAD_LEFT | PAD_RIGHT ) )
    {
        int turn;

        turn = work->control.turn.vy;
        if ( status & PAD_LEFT )
        {
            turn += 32;
        }
        else
        {
            turn -= 32;
        }

        work->control.turn.vy = turn;
    }
}

static void d18a_snake18_800D09B4(Work *work, int time)
{
    u_short status;

    status = work->pad->status;
    if ( status & ( PAD_UP | PAD_DOWN ) )
    {
        SetMode(work, d18a_snake18_800CEF0C);
    }
    else
    {
        d18a_snake18_800D0974( work );
    }
}

static void d18a_snake18_800D0A10(Work *work, int time)
{
    if (!(GM_PlayerStatus & PLAYER_INTRUDE))
    {
        SetMode(work, d18a_snake18_800CE998);
        return;
    }

    if (!(work->pad->status & (PAD_U | PAD_D)))
    {
        GM_PlayerStatus &= ~PLAYER_MOVE;
        SetMode(work, d18a_snake18_800CEEAC);
        return;
    }

    if (work->pad->status & PAD_U)
    {
        SetAction( work, work->actpack->move->crouch, 4 );
    }
    else
    {
        SetAction( work, work->actpack->move->crouch_backwards, 4 );
    }

    d18a_snake18_800D0974(work);
}

static void d18a_snake18_800D0AF8(Work *work, int time)
{
    if ( work->pad->press & ~PAD_TRIANGLE )
    {
        SetMode(work, d18a_snake18_800CF850);
        GM_PlayerStatus &= ~PLAYER_GROUND;
    }
}

static void d18a_snake18_800D0B4C(Work *work, int time)
{
    if (d18a_dword_800DAEF0 < 0)
    {
        return;
    }

    SetMode(work, d18a_snake18_800CFFD4);
}

static void d18a_snake18_800D0B84(Work *work, int time)
{
    int state = d18a_dword_800DAEF0;
    if (state < 0)
    {
        SetMode(work, d18a_snake18_800D0054);
        GM_PlayerStatus &= ~PLAYER_MOVE;
    }
    else
    {
        work->control.turn.vy = d18a_snake18_800CAEC0(work, state);
    }
}

int d18a_snake18_800D0BF4(Work *work)
{
    SVECTOR vec;
    SVECTOR pos;
    int     press;
    int     status;

    press = work->pad->press;
    status = work->pad->status;

    if (press & (PAD_L1 | PAD_R1))
    {
        if (press & PAD_L1)
        {
            vec = d18a_dword_800C3928[0];
        }
        else
        {
            vec = d18a_dword_800C3928[1];
        }

        work->local_data = (press & PAD_L1) ? PAD_L1 : PAD_R1;
        DG_RotVector(&vec, &vec, 1);

        if (work->field_926 == 0)
        {
            GV_AddVec3(&work->control.mov, &vec, &work->field_914);
            work->field_91C = work->control.mov;
            work->flag |= 0x8000;
        }
        else
        {
            GV_AddVec3(&work->field_91C, &vec, &work->field_914);
        }

        work->field_926 = 4;
        work->field_928 = work->control.mov.vy;
    }

    if (status & work->local_data)
    {
        if (work->field_926 == 4)
        {
            pos = work->control.mov;
            GV_NearExp4V(&pos.vx, &work->field_914.vx, 3);
            GV_SubVec3(&pos, &work->control.mov, &work->control.step);

            work->control.mov.vy = work->field_928;
            DG_SetPos2(&work->control.mov, &work->control.rot);
            ReadRotMatrix(&work->body.objs->world);
            work->gravity.vy = 0;
            return 1;
        }
    }
    else if (work->field_926 > 0)
    {
        GV_NearTimeV(&work->control.mov.vx, &work->field_91C.vx, work->field_926, 3);

        if (--work->field_926 == 0)
        {
            work->control.mov = work->field_91C;
            work->flag &= ~0x8000;
        }

        work->control.mov.vy = work->field_928;
        DG_SetPos2(&work->control.mov, &work->control.rot);
        ReadRotMatrix(&work->body.objs->world);
        work->gravity.vy = 0;
        return 1;
    }

    work->local_data = 0;
    return 0;
}

static void d18a_snake18_800D0E3C(Work *work)
{
    WATCH_SET   *init = &work->watch_set;
    int            min;
    int            max;
    u_short status;
    int            angle;
    int            n;
    int            d;

    min = -init->look_min;
    max = init->look_max;
    status = work->pad->status;

    if (work->watch_set.type == 0)
    {
        if (work->stance == GROUND)
        {
            angle = work->field_902;
        }
        else
        {
            angle = 0;
        }
    }
    else
    {
        angle = work->control.turn.vx;
    }

    if (work->stance == GROUND)
    {
        min += angle;
        max += angle;

        if (min < -1023)
        {
            min = -1023;
        }

        if (max > 1023)
        {
            max = 1023;
        }
    }

    if (!(GM_Configuration & GM_CONFIG_SHUKAN_REVERSE))
    {
        if (status & PAD_UP)
        {
            n = (work->flag & 0x4000) ? 0x50 - work->pad->left_dy : 1;
            d = (work->flag & 0x4000) ? 0x50 : 1;
            angle -= init->look_up * (n & 0xFF) / d;
        }
        else if (status & PAD_DOWN)
        {
            n = (work->flag & 0x4000) ? work->pad->left_dy + 0x50 : 1;
            d = (work->flag & 0x4000) ? 0x4F : 1;
            angle += init->look_down * (n & 0xFF) / d;
        }
    }
    else
    {
        /* inverted vertical controls */
        if (status & PAD_DOWN)
        {
            n = (work->flag & 0x4000) ? 0x50 - work->pad->left_dy : 1;
            d = (work->flag & 0x4000) ? 0x50 : 1;
            angle -= init->look_up * (n & 0xFF) / d;
        }
        else if (status & PAD_UP)
        {
            n = (work->flag & 0x4000) ? work->pad->left_dy + 0x50 : 1;
            d = (work->flag & 0x4000) ? 0x4F : 1;
            angle += init->look_down * (n & 0xFF) / d;
        }
    }

    if (angle < min)
    {
        angle = min;
    }

    if (max < angle)
    {
        angle = max;
    }

    work->control.turn.vx = angle;
}

static void d18a_snake18_800D1064(Work *work)
{
    u_short  status = work->pad->status;
    int             turn;
    int             n;
    int             d;
    WATCH_SET    *init = &work->watch_set;

    if (!(status & (PAD_LEFT | PAD_RIGHT)))
    {
        return;
    }

    turn = work->control.turn.vy;

    if (status & 0x8000)
    {
        if (work->flag & 0x4000)
            n = 0x50 - work->pad->left_dx;
        else
            n = 1;

        if (work->flag & 0x4000)
            d = 0x50;
        else
            d = 1;

        turn += init->turn_l * (n & 0xFF) / d;
    }
    else
    {
        if (work->flag & 0x4000)
            n = work->pad->left_dx + 0x50;
        else
            n = 1;

        if (work->flag & 0x4000)
            d = 0x4F;
        else
            d = 1;

        turn -= init->turn_r * (n & 0xFF) / d;
    }

    work->control.turn.vy = turn;
}

static void d18a_snake18_800D11A8(Work *work)
{
    GV_PAD        *pad;
    u_short status;
    int            min;
    int            max;
    int            angle;
    int            n;
    int            d;

    min = work->field_902 - 120;
    max = work->field_902 + 120;
    angle = work->control.turn.vx;
    pad = work->pad;
    status = pad->status;

    if (min < -1023)
    {
        min = -1023;
    }

    if (max > 1023)
    {
        max = 1023;
    }

    if (status & PAD_UP)
    {
        if (work->flag & 0x4000)
            n = 0x50 - pad->left_dy;
        else
            n = 1;

        if (work->flag & 0x4000)
            d = 0x50;
        else
            d = 1;

        angle -= ((n & 0xFF) << 1) / d;
    }
    else if (status & PAD_DOWN)
    {
        if (work->flag & 0x4000)
            n = pad->left_dy + 0x50;
        else
            n = 1;

        if (work->flag & 0x4000)
            d = 0x4F;
        else
            d = 1;

        angle += ((n & 0xFF) << 1) / d;
    }

    if (angle < min)
    {
        angle = min;
    }

    if (max < angle)
    {
        angle = max;
    }

    work->control.turn.vx = angle;
}

static void d18a_snake18_800D1300(Work *work)
{
    GV_PAD         *pad = work->pad;
    u_short  status = pad->status;
    int             turn;

    if (!(status & (PAD_LEFT | PAD_RIGHT)))
    {
        return;
    }

    turn = work->control.turn.vy;

    if (status & 0x8000)
    {
        int n;
        int d;

        if (work->flag & 0x4000)
            n = 0x50 - pad->left_dx;
        else
            n = 1;

        if (work->flag & 0x4000)
            d = 0x50;
        else
            d = 1;

        turn += ((n & 0xFF) << 1) / d;
    }
    else
    {
        int n;
        int d;

        if (work->flag & 0x4000)
            n = pad->left_dx + 0x50;
        else
            n = 1;

        if (work->flag & 0x4000)
            d = 0x4F;
        else
            d = 1;

        turn -= ((n & 0xFF) << 1) / d;
    }

    work->control.turn.vy = turn;
}

static void d18a_snake18_800D1424(Work *work, int time)
{
    u_short status;
    u_short press;
    int            height;

    status = work->pad->status;
    press = work->pad->press;

    GM_PlayerStatus &= ~PLAYER_MOVE;
    SetAction(work, d18a_snake18_800CB280(work, work->stance), 4);

    height = (work->stance == GROUND) ? 320 : 0;
    work->watch_set.field_4 = height;
    GM_SnakeCamera.position.vy += height;

    if (!(status & PAD_TRIANGLE))
    {
        d18a_snake18_800CB378(work);
        SetMode(work, d18a_dword_800C37E4[work->stance]);
        return;
    }

    d18a_snake18_800D0E3C(work);
    d18a_snake18_800D1064(work);

    if (press & PAD_CROSS)
    {
        if (work->stance == STAND)
        {
            SetMode(work, d18a_snake18_800CD768);
        }
        else
        {
            SetMode(work, d18a_snake18_800CD64C);
            GM_PlayerStatus &= ~(PLAYER_SQUAT | PLAYER_GROUND);
        }
    }
}

static void d18a_snake18_800D1598(Work *work, int time)
{
    u_short press;
    int            action;

    press = work->pad->press;

    if (!(work->pad->status & PAD_TRIANGLE))
    {
        d18a_snake18_800CB378(work);
        work->local_data = 2;
        return;
    }

    if (GM_PlayerStatus & PLAYER_MOVE)
    {
        GM_PlayerStatus &= ~PLAYER_MOVE;

        if (work->stance == STAND)
        {
            action = work->actpack->still->against_wall;
        }
        else
        {
            action = work->actpack->still->squat_against_wall;
        }

        SetAction(work, action, 4);
    }

    if ((work->pad->press & PAD_UDLR) || !(work->pad->status & PAD_UDLR))
    {
        GM_PlayerStatus &= ~PLAYER_CAUTION;
        SetMode(work, d18a_dword_800C37E4[work->stance]);
        GM_ExitBehindCamera();
        return;
    }

    if (press & PAD_CROSS)
    {
        if (work->stance == STAND)
        {
            SetMode(work, d18a_snake18_800CDC3C);
        }
        else
        {
            SetMode(work, d18a_snake18_800CD9A8);
            GM_PlayerStatus &= ~PLAYER_SQUAT;
        }
    }
}

static void d18a_snake18_800D1750(Work *work, int time)
{
    GM_PlayerStatus &= ~PLAYER_MOVE;
    SetAction( work, work->actpack->still->crouch, 4 );

    if (!(work->pad->status & PAD_TRIANGLE))
    {
        work->field_926 = 0;
        SetMode(work, d18a_snake18_800CEEAC);
        GM_PlayerStatus &= ~(PLAYER_WATCH|PLAYER_MENU_DISABLE);
    }

    d18a_snake18_800D0E3C(work);
    d18a_snake18_800D1064(work);
}

static void d18a_snake18_800D1814(Work *work, int time)
{
    if (!(work->pad->status & PAD_TRIANGLE))
    {
        d18a_snake18_800CB378(work);
    }

    if (work->action == d18a_snake18_800CF744)
    {
        if (work->pad->press & ~PAD_TRIANGLE)
        {
            SetMode(work, d18a_snake18_800CF850);
            GM_PlayerStatus &= ~PLAYER_GROUND;
        }
    }

    GM_SnakeCamera.position.vy += 0x140;

    if (work->action != d18a_snake18_800CF03C)
    {
        d18a_snake18_800CB514(work);
    }
}

static void d18a_snake18_800D18EC( Work *work, int time )
{
    GM_PlayerStatus &= ~PLAYER_MOVE;
    SetAction( work, work->actpack->special2[ 2 ], 4 );

    if ( !(work->pad->status & PAD_TRIANGLE) )
    {        
        d18a_snake18_800CB378( work );
        SetMode( work, d18a_snake18_800CFF5C );
    }
}

static void d18a_snake18_800D198C(Work *work, int time)
{
    int scale;

    if (!(work->pad->status & PAD_TRIANGLE))
    {
        d18a_snake18_800CB378(work);
    }

    if (time <= 32)
    {
        scale = 32 - time;
    }
    else
    {
        scale = 0;
    }

    GM_SnakeCamera.position.vy += GV_RandU(16) * scale;
}

static void d18a_snake18_800D1A08(Work *work)
{
    int arg;
    void (*func)(Work *, int);

    if ((work->weapon_type & 0x40) && (GM_PlayerStatus & PLAYER_ATTACK))
    {
        func = work->weapon_action;
        if (func != NULL)
        {
            arg = work->weapon_time;
            work->weapon_time = arg + 1;
            func(work, arg);
        }
    }
}

static void d18a_snake18_800D1A6C( Work *work, int time )
{
    if ( time == 0 )
    {
        work->operate = d18a_snake18_800D24CC;
        work->operate2 = OP_None;
        SetAction( work, work->actpack->still->setup, 4 );
    }
}

static void d18a_snake18_800D1ACC( Work *work, int time )
{
    if ( time == 0 )
    {
        work->operate = d18a_snake18_800D2660;
        work->operate2 = OP_None;
        GM_PlayerStatus |= PLAYER_MOVE;
        SetAction( work, work->actpack->move->setup, 4 );
    }
}

static void d18a_snake18_800D1B3C( Work *work, int time )
{
    if ( time == 0 )
    {
        work->operate = d18a_snake18_800D26E4;
        work->operate2 = OP_None;
        GM_PlayerStatus |= PLAYER_MOVE;
        SetAction( work, work->actpack->move->stand, 4 );
    }
}

static void d18a_snake18_800D1BAC(Work *work, int time)
{
    SVECTOR diff;

    if (time == 0)
    {
        work->operate = OP_None;
        work->operate2 = OP_None;
        SetAction(work, work->actpack->attack->shoot, 4);
        SetAction2( work, 0, 4, 0 );
    }

    if (work->body.is_end)
    {
        SetAction(work, work->actpack->attack->aim, 4);
    }

    if (time >= 8)
    {
        if (dword_8009F46C[0] == 0)
        {
            SetMode(work, d18a_snake18_800CD64C);
            work->flag &= ~4;
        }
        else
        {
            GV_SubVec3(&svector_8009F478, &work->control.mov, &diff);
            work->control.turn.vy = GV_VecDir2(&diff);
        }
    }
}

static void UpdateRifle( Work *work, int time )
{
    MATRIX mat;

    if (time == 0)
    {
        work->operate = OP_ShootRifle;
        work->operate2 = OP_ShootRifle;
        GM_Camera.first_person = 0;
        work->field_8F8 = 0;
        GM_PlayerStatus = (GM_PlayerStatus & ~PLAYER_MOVE) | PLAYER_MENU_DISABLE;

        switch (work->stance)
        {
        case 0:
            SetAction(work, work->actpack->still->squat, 4);
            work->gravity.vy = -128;
            work->local_data2 = 0;
            break;

        case 1:
            work->local_data2 = 1;
            break;

        case 2:
            work->local_data2 = 3;
            break;
        }
    }

    switch (work->local_data2)
    {
    case 0:
        if (time == 4)
        {
            work->local_data2 = 1;
        }
        break;

    case 1:
        work->stance = CROUCH;
        GM_PlayerStatus |= PLAYER_SQUAT;
        SetAction(work, work->actpack->trans->crouch, 4);
        work->local_data2 = 2;
        break;

    case 2:
        if (work->body.is_end)
        {
            work->local_data2 = 3;
        }
        break;

    case 3:
        GM_Camera.first_person = 1;
        work->field_8F8 = -4;
        GM_PlayerStatus |= PLAYER_GROUND;
        d18a_snake18_800CB34C(work);
        work->stance = GROUND;
        work->control.turn.vx = work->field_902;
        GM_PlayerStatus &= ~(PLAYER_SQUAT | PLAYER_MENU_DISABLE);
        SetAction(work, work->actpack->attack->aim, 4);
        work->local_data2 = 4;
        break;

    default:
        DG_SetPos(&work->body.objs->objs[4].world);
        DG_MovePos(&d18a_dword_800C3938);
        ReadRotMatrix(&mat);

        GM_SnakeCamera.position.vx = mat.t[0];
        GM_SnakeCamera.position.vy = mat.t[1];
        GM_SnakeCamera.position.vz = mat.t[2];

        if ((GM_PlayerStatus & PLAYER_INVINCIBLE) && GM_Camera.first_person != 0)
        {
            GM_SnakeCamera.position.vy += GV_RandU(16) * work->invuln_time;
        }
        break;
    }
}

static void UpdateAAM( Work *work, int time )
{
    if ( time == 0 )
    {
        work->operate = OP_ShootStinger;
        work->operate2 = OP_ShootStinger;
        SetAction( work, work->actpack->attack->aim, 4 );
        work->stance = STAND;
        GM_PlayerStatus &= ~(PLAYER_SQUAT | PLAYER_GROUND | PLAYER_MENU_DISABLE);
    }
}

static void d18a_snake18_800D200C(Work *work, int time)
{
    if (time == 0)
    {
        if (GM_N_C4Bombs >= GM_C4_MAX || (d18a_dword_800DAF08 & 1))
        {
            SetMode(work, d18a_snake18_800CD64C);
            return;
        }

        work->operate = d18a_snake18_800D3218;
        work->operate2 = OP_None;
        work->stance = CROUCH;
        work->flag |= 4;
        GM_PlayerStatus |= PLAYER_SQUAT;
        SetAction(work, work->actpack->attack->field_5, 4);
        GM_PlayerStatus &= ~PLAYER_MOVE;
    }
}

static void d18a_snake18_800D20EC(Work *work, int time)
{
    SVECTOR *vec;
    TARGET  *target;

    vec = &work->field_838;

    if (time == 0)
    {
        if (GM_N_C4Bombs >= GM_C4_MAX)
        {
            SetMode(work, d18a_snake18_800CD64C);
            return;
        }

        work->operate = OP_None;
        work->operate2 = OP_None;
        work->flag |= 4;
        SetAction(work, work->actpack->attack->field_6, 4);

        target = work->victim;
        DG_PutVector(&d18a_dword_800C3940, vec, 1);
        GV_SubVec3(&target->center, vec, vec);

        vec->vx /= 4;
        vec->vy /= 4;
        vec->vz /= 4;
    }

    if (time < 4)
    {
        GV_AddVec3(&work->control.step, vec, &work->control.step);
    }

    if (time == 6)
    {
        GM_SeSet(&work->control.mov, SE_C4_PUT);
        NewBakudan(work->victim->body, &d18a_dword_800C3948, 1, work->side);
        work->trigger = 5;
        work->victim->damaged &= ~TARGET_C4;
        work->victim = 0;
    }

    if (work->body.is_end)
    {
        SetMode(work, d18a_snake18_800CD64C);
        work->flag &= ~4;
    }
}

static void d18a_snake18_800D22C8(Work *work, int time)
{
    int stance;

    stance = work->stance;
    work->control.turn.vy = d18a_dword_800DAEF4;

    if ( time == 0 )
    {
        if ( stance == STAND )
        {
            SetAction2( work, work->actpack->attack->field_6, 4, 0xFFFF );
        }
        else
        {
            SetAction2( work, work->actpack->attack->field_7, 4, 0xFFFF );
        }
    }

    if ( ( stance == STAND && time == 6 ) || ( stance == CROUCH && time == 14 ) )
    {
        work->trigger = 3;
    }

    if ( work->body.time2 != 0 || work->body.action2 == 0 )
    {
        SetAction2( work, 0, 4, 0 );
        work->action2 = 0;
        work->flag &= ~0x100;
    }
}

static void UpdateMine(Work *work, int time)
{
    if ( time == 0 )
    {
        if ( GM_N_Claymores == GM_CLAYMORE_MAX || ( d18a_dword_800DAF08 & 0x1 ) )
        {
            SetMode( work, d18a_snake18_800CD64C );
            return;
        }
        else
        {
            work->operate = d18a_snake18_800D3330;
            work->operate2 = OP_None;
            work->stance = CROUCH;
            work->flag |= 0x4;
            GM_PlayerStatus |= PLAYER_SQUAT;
            SetAction( work, work->actpack->attack->aim, 4 );
            GM_PlayerStatus &= ~PLAYER_MOVE;
        }
    }
}

/*---------------------------------------------------------------------------*/

static inline int CanTurnShoot(Work *work)
{
    if (work->actpack->attack->setup == 0x9E || work->weapon_action == d18a_snake18_800D28CC)
    {
        return 0;
    }

    return 1;
}

static void d18a_snake18_800D24CC( Work *work, int time )
{
    GM_PlayerStatus &= ~PLAYER_MOVE;

    if (!(GM_PlayerStatus & PLAYER_ATTACK))
    {
        SetAction2( work, 0, 4, 0 );
        SetMode(work, d18a_snake18_800CD64C);
        return;
    }

    if (d18a_dword_800DAEF0 < 0)
    {
        SetAction(work, work->actpack->still->setup, 4);
        return;
    }

    GM_PlayerStatus |= PLAYER_MOVE;

    if ((work->pad->status & PAD_CROSS) || (work->weapon_type & 8))
    {
        SetMode(work, d18a_snake18_800D1ACC);
        return;
    }

    if (d18a_snake18_800CAC68(work->control.turn.vy, d18a_dword_800DAEF0) == 3 && CanTurnShoot(work))
    {
        work->global_data = d18a_dword_800DAEF0;
        SetMode(work, d18a_snake18_800CEA84);
        return;
    }

    d18a_snake18_800CB60C(work);
}

static void d18a_snake18_800D2660(Work *work, int time)
{
    if (time == 2 && d18a_dword_800DAEF0 >= 0)
    {
        SetMode(work, d18a_snake18_800D1B3C);
        return;
    }

    if (work->body.is_end == 0)
    {
        return;
    }

    SetMode(work, d18a_snake18_800D1A6C);
    GM_PlayerStatus &= ~PLAYER_MOVE;
}

static void d18a_snake18_800D26E4(Work *work, int time)
{
    int dir;

    if (!(GM_PlayerStatus & PLAYER_ATTACK))
    {
        SetAction2( work, 0, 4, 0 );
        SetMode(work, d18a_snake18_800CD888);
        return;
    }

    if (d18a_dword_800DAEF0 < 0 || (!(work->weapon_type & 8) && !(work->pad->status & PAD_CROSS)))
    {
        if (++work->local_data2 >= 5)
        {
            GM_PlayerStatus &= ~PLAYER_MOVE;
            SetMode(work, d18a_snake18_800D1A6C);
            return;
        }
    }
    else
    {
        work->local_data2 = 0;
    }

    if (d18a_dword_800DAEF0 < 0)
    {
        dir = work->control.turn.vy;
    }
    else
    {
        dir = d18a_snake18_800CAEC0(work, d18a_dword_800DAEF0);
    }

    work->control.turn.vy = dir;
    d18a_snake18_800CB228(work, dir);
}

static void d18a_snake18_800D281C(Work *work)
{
    int yaw;
    int pitch;
    int diff;

    GM_GetHomingTarget(&work->body.objs->objs[6].world, work->control.rot.vy,
                       &yaw, &pitch, work->control.map->index);

    diff = work->adjust[2].vx - pitch;
    if (diff >= 0x41)
        pitch = work->adjust[2].vx - 0x40;
    else if (diff < -0x40)
        pitch = work->adjust[2].vx + 0x40;

    work->adjust[2].vx = pitch;
    work->adjust[6].vx = pitch;
    work->adjust[7].vx = pitch * 3 / 2;

    if (yaw >= 0)
    {
        work->control.turn.vy = yaw;
    }
}

static void d18a_snake18_800D28CC(Work *work, int time)
{
    int mask;
    int ammo;
    int mag_size;

    if (GM_PlayerStatus & PLAYER_MOVE)
    {
        mask = 0x3FE;
    }
    else
    {
        mask = 0xFFFF;
    }

    if (time == 0)
    {
        GM_ConfigMotionAdjust(&work->body, NULL);
        NewAnime_8005DDE0(&work->body.objs->objs[4].world);
        SetAction2(work, work->actpack->attack->reload, 4, mask);
    }

    d18a_snake18_800CB760(work, mask);

    if (time == 16)
    {
        ammo = GM_MagazineMax;
        mag_size = GM_Weapons[work->weapon];

        if (ammo > 0 && ammo < mag_size)
        {
            mag_size = ammo;
        }

        GM_MagazineMax = ammo;
        GM_Magazine = mag_size;
        GM_SeSet(&work->control.mov, SE_RELOAD);
    }

    if (work->body.time2 != 0)
    {
        d18a_snake18_800CB7BC(work, d18a_snake18_800D2A80);

        if (!(work->pad->status & PAD_SQUARE))
        {
            GM_PlayerStatus &= ~PLAYER_ATTACK;

            SetAction2( work, 0, 4, 0 );

            d18a_snake18_800CB7BC(work, UpdateWeapon);
            SetMode(work, d18a_dword_800C37E4[work->stance]);
        }
    }
}

static void d18a_snake18_800D2A80(Work *work, int time)
{
    int            mask;
    int            tbl;
    int            fire;
    u_short status;
    u_short release;
    int            trg;

    mask = (GM_PlayerStatus & PLAYER_MOVE) ? 0x3FE : 0xFFFF;
    tbl = work->weapon_type;
    fire = 0;

    if (time == 0)
    {
        SetAction2(work, work->actpack->attack->aim, 4, mask);
        fire = work->local_data;
        work->weapon_data = 0;

        if (tbl & 2)
        {
            GM_ConfigMotionAdjust(&work->body, work->adjust);
        }
    }

    d18a_snake18_800CB760(work, mask);

    if (GM_Magazine == 0 && GM_MagazineMax != 0 && GM_Weapons[work->weapon] > 0)
    {
        d18a_snake18_800CB7BC(work, d18a_snake18_800D28CC);
        return;
    }

    if (d18a_dword_800DAEF0 < 0 && (tbl & 2))
    {
        d18a_snake18_800D281C(work);
    }

    status = work->pad->status;
    release = work->pad->release;
    trg = 1;

    if (((tbl & 1) && (status & PAD_SQUARE)) || (release & PAD_SQUARE))
    {
        fire = 1;
    }

    if (fire)
    {
        trg |= 2;
    }

    work->trigger = trg;

    switch (work->weapon_data)
    {
    case 0:
        if (trg & 2)
        {
            work->weapon_data = 1;
            SetAction2(work, work->actpack->attack->shoot, 2, mask);

            if (tbl & 0x80)
            {
                SetMode(work, d18a_snake18_800D1BAC);
                GM_PlayerStatus &= ~(PLAYER_MOVE | PLAYER_ATTACK);
                work->flag |= 4;
                return;
            }
        }
        break;

    case 1:
        if (work->body.time2 != 0 && !(tbl & 1))
        {
            work->weapon_data = 0;
            SetAction2(work, work->actpack->attack->aim, 2, mask);
        }
        break;
    }

    if (!(status & PAD_SQUARE) || *work->n_bullets == 0)
    {
        if (++work->weapon_data2 >= 5 || (tbl & 1))
        {
            d18a_snake18_800CB7BC(work, UpdateWeapon);
            GM_ConfigMotionAdjust(&work->body, NULL);
            GM_PlayerStatus &= ~PLAYER_ATTACK;
        }
    }
    else
    {
        work->weapon_data2 = 0;
    }
}

static void OP_ShootRifle( Work *work, int time )
{
    int     ammo;
    int     max;
    SVECTOR *rots;
    int     rx;
    int     ry;

    if (work->local_data2 < 3)
    {
        return;
    }

    if (GM_Magazine == 0 && (ammo = GM_Weapons[WP_Rifle]) > 0)
    {
        max = GM_MagazineMax;
        if (max > 0 && max < ammo)
        {
            ammo = max;
        }

        GM_MagazineMax = max;
        GM_Magazine = ammo;
    }

    work->trigger = (work->pad->release & PAD_SQUARE) ? 3 : 1;

    if (work->pad->status & PAD_UDLR)
    {
        d18a_snake18_800D11A8(work);
        d18a_snake18_800D1300(work);
    }

    rots = work->body.objs->rots;
    rx = rots->vx;
    ry = rots->vy;

    if (work->body.action == 0x98)
    {
        work->control.turn.vy += ry - work->weapon_data;
        work->control.turn.vx += rx - work->weapon_data2;
    }

    work->weapon_data = ry;
    work->weapon_data2 = rx;

    if (GM_TranquilizerTimer > 0)
    {
        GM_TranquilizerTimer--;
    }

    if (work->body.action == work->actpack->attack->aim)
    {
        if (++work->local_data == 90)
        {
            work->local_data = 0;

            if (GM_TranquilizerTimer <= 0)
            {
                GM_StatusEvent &= ~EV_Tranquilizer;
                SetAction(work, 0x98, 4);
            }
        }
    }
    else if (work->body.is_end || (GM_StatusEvent & EV_Tranquilizer))
    {
        SetAction(work, work->actpack->attack->aim, 4);
    }
}

static void OP_ShootStinger( Work *work, int time )
{
    int          trg;
    WATCH_SET *init;

    trg = 1;
    if ((work->pad->release & PAD_SQUARE) && *work->n_bullets > 0)
    {
        trg = 3;
    }

    work->trigger = trg;

    if (work->pad->status & PAD_UDLR)
    {
        init = &work->watch_set;
        init->type = 1;
        init->look_min = 0x200;
        init->look_max = 0x200;
        init->look_up = 32;
        init->look_down = 32;
        init->turn_r = 32;
        init->turn_l = 32;
        d18a_snake18_800D0E3C(work);
        d18a_snake18_800D1064(work);
        ResetWatchSet(work);
    }
}

static void UpdateGrenade( Work *work, int time )
{
    int mask, trig, frame;

    mask = ( GM_PlayerStatus & PLAYER_MOVE ) ? 0x3FE : 0xFFFF;

    if ( time == 0 )
    {
        SetAction2( work, work->actpack->attack->aim, 4, mask );
        work->weapon_data = 0;
        GM_SeSet( &work->control.mov, SE_PINNUKI );
    }

    d18a_snake18_800CB760( work, mask );

    trig = 1;
    frame = work->m_ctrl.info2.frame;

    switch ( work->weapon_data )
    {
    case 0:
        if ( work->body.time2 != 0 )
        {
            SetAction2( work, work->actpack->still->stand, 1, mask );
            work->weapon_data = 1;
        }
        break;
    case 1:
        if ( !(work->pad->status & PAD_SQUARE) )
        {
            SetAction2( work, work->actpack->attack->shoot, 1, mask );
            work->weapon_data = 2;
        }
        break;
    case 2:
        if ( frame == 6 )
        {
            trig = 3;
            work->weapon_data = 3;
        }
        break;
    case 3:
        trig = 0;
        if ( work->body.time2 != 0 )
        {
            SetAction2( work, 0, 4, 0 );
            GM_PlayerStatus &= ~PLAYER_ATTACK;
        }
        break;
    }

    work->trigger = trig;
}

static void d18a_snake18_800D3218(Work *work, int time)
{
    int done;

    work->trigger = 1;

    if (time < 6)
    {
        return;
    }

    done = work->local_data;
    if (done == 0)
    {
        d18a_snake18_800CB59C(work);
    }

    if (!(work->pad->status & PAD_SQUARE) && done == 0)
    {
        SetAction(work, work->actpack->attack->field_8, 1);
        done = 1;
        work->local_data = done;
        work->trigger |= 2;
    }

    if (done != 0 && work->body.is_end)
    {
        SetMode(work, d18a_snake18_800CD64C);
        GM_PlayerStatus &= ~PLAYER_SQUAT;
        work->flag &= ~4;
    }

    work->gravity.vy = -100;
}

static void d18a_snake18_800D3330(Work *work, int time)
{
    int       done;
    int       x;
    int       y;
    int       w;
    POLY_GT4 *poly;
    int       i;

    work->trigger = 1;

    if (time < 6)
    {
        return;
    }

    done = work->local_data;
    if (done == 0)
    {
        d18a_snake18_800CB59C(work);

        DG_GroupPrim(work->lsight.prim, DG_CurrentGroupID);
        DG_VisiblePrim(work->lsight.prim);
        DG_PutPrim(work->lsight.prim);

        if (!(work->pad->status & PAD_SQUARE))
        {
            SetAction(work, work->actpack->attack->shoot, 1);
            done = 1;
            work->local_data = done;
            work->trigger |= 2;
        }
    }

    y = GV_Time & 63;
    if (y > 32)
    {
        y = 64 - y;
    }

    x = work->lsight.tex->off_x;
    w = x + 63;
    y += work->lsight.tex->off_y;

    poly = work->lsight.prim->packs[GV_Time & 1];
    for (i = 0; i < 2; i++)
    {
        setUV4(poly, x, y, w, y, x, y, w, y);
        poly++;
    }

    if (done != 0 && work->body.is_end)
    {
        work->flag &= ~4;
        GM_PlayerStatus &= ~PLAYER_SQUAT;
        DG_InvisiblePrim(work->lsight.prim);
        SetMode(work, d18a_snake18_800CD64C);
    }

    work->gravity.vy = -100;
}

static void d18a_snake18_800D3508(Work *work, int time)
{
    PUNCH   *punch;
    SVECTOR *vec;
    int      action;
    TARGET *target;

    if (time == 0)
    {
        punch = d18a_dword_800C3950;
        work->operate = OP_None;
        work->operate2 = OP_None;
        GM_PlayerStatus &= ~PLAYER_MOVE;
        action = work->actpack->attack->shoot;

        if (!d18a_snake18_800CB9CC(work, punch))
        {
            punch++;
            action = work->actpack->attack->field_5;

            if (!d18a_snake18_800CB9CC(work, punch))
            {
                SetMode(work, d18a_dword_800C37E4[work->stance]);
                work->flag &= ~4;
                return;
            }
        }

        if (work->victim->class & TARGET_DOWN)
        {
            if (work->victim)
            {
                work->victim->damaged &= ~TARGET_CAPTURE;
                work->victim = 0;
                work->global_data = 0;
            }

            SetMode(work, d18a_dword_800C37E4[work->stance]);
            work->flag &= ~4;
            return;
        }

        work->flag |= 4;
        SetAction(work, action, 4);

        work->field_848 = work->control.rot;
        work->field_848.vy += 0x800;

        vec = &work->field_838;
        target = work->victim;
        DG_PutVector(&punch->pos, vec, 1);
        GV_SubVec3(&target->center, vec, vec);

        vec->vx /= 4;
        vec->vy /= 4;
        vec->vz /= 4;
    }

    if (time < 4)
    {
        GV_AddVec3(&work->control.step, &work->field_838, &work->control.step);
    }

    if (work->body.is_end)
    {
        work->flag &= ~4;

        if (work->victim)
        {
            work->victim->damaged &= ~TARGET_CAPTURE;
            work->victim = 0;
            work->global_data = 0;
        }

        SetMode(work, d18a_snake18_800CD64C);
    }
}

static void d18a_snake18_800D3774(Work *work, int time)
{
    if (time == 0)
    {
        work->operate = d18a_snake18_800D3D0C;
        work->operate2 = OP_None;
        GM_PlayerStatus &= ~PLAYER_MOVE;
        SetAction(work, work->actpack->attack->punch, 1);
        work->local_data = 0;
        work->flag |= 4;
    }
}

static void d18a_snake18_800D37FC(Work *work, int time)
{
    SVECTOR *rot;
    SVECTOR *vec;

    if (time == 0)
    {
        work->operate = OP_None;
        work->operate2 = OP_None;
        GM_PlayerStatus &= ~PLAYER_MOVE;
        work->global_data = 0;

        if (!d18a_snake18_800CB9CC(work, &d18a_dword_800C3990) || (work->victim->class & 0x20) ||
            (GM_PlayerStatus & PLAYER_INVINCIBLE))
        {
            if (work->victim)
            {
                work->victim->damaged &= ~TARGET_CAPTURE;
                work->victim = 0;
                work->global_data = 0;
            }

            SetMode(work, d18a_snake18_800CD64C);
            work->flag &= ~4;
            return;
        }

        vec = &work->field_838;
        rot = &work->control.rot;
        DG_SetPos2(&work->victim->center, rot);

        DG_PutVector(&d18a_dword_800C39B0, vec, 1);
        DG_SetPos2(&work->control.mov, rot);
        GV_SubVec3(vec, &work->control.mov, vec);

        vec->vx /= 4;
        vec->vy /= 4;
        vec->vz /= 4;

        SetAction(work, work->actpack->special2[0], 4);
        work->flag |= 4;
    }

    if (time < 4)
    {
        GV_AddVec3(&work->control.step, &work->field_838, &work->control.step);
    }
    else
    {
        SetMode(work, d18a_snake18_800D3A1C);
    }
}

static void d18a_snake18_800D3A1C(Work *work, int time)
{
    int action;

    if (time == 0)
    {
        work->operate = d18a_snake18_800D3ED0;
        work->operate2 = OP_None;
        action = work->actpack->special2[0];
        SetAction(work, action, 4);
        work->victim->a_mode = action;
    }
}

static void d18a_snake18_800D3A9C(Work *work, int time)
{
    int action;

    if (time == 0)
    {
        work->operate = OP_Choke;
        work->operate2 = OP_None;
        action = work->actpack->attack->field_6;
        SetAction(work, action, 4);
        work->victim->a_mode = action;
    }
}

static void d18a_snake18_800D3B1C(Work *work, int time)
{
    int     action;
    TARGET *target;

    if (time == 0)
    {
        action = work->actpack->attack->field_7;
        work->operate = OP_None;
        work->operate2 = OP_None;
        target = work->victim;
        SetAction(work, action, 4);
        target->a_mode = action;
        target->damage = 5;
        target->faint--;
        work->global_data = 0;
    }

    if (work->body.is_end)
    {
        if (work->victim)
        {
            work->victim->damaged &= ~TARGET_CAPTURE;
            work->victim = 0;
            work->global_data = 0;
        }

        SetMode(work, d18a_snake18_800CD64C);
        work->flag &= ~4;
    }
}

static void d18a_snake18_800D3C14( Work *work, int time )
{
    int action;

    if ( time == 0 )
    {
        work->operate = OP_None;
        work->operate2 = OP_None;
        action = work->actpack->special2[ 1 ];
        GM_PlayerStatus |= PLAYER_MOVE;
        SetAction( work, action, 4 );
        work->victim->a_mode = action;
    }

    if ( d18a_dword_800DAEF0 < 0 || !(work->pad->status & PAD_SQUARE) || work->victim->vital <= 0 )
    {
        SetMode( work, d18a_snake18_800D3A1C );
        return;
    }

    work->control.turn.vy = d18a_dword_800DAEF0 + 2048;
}

static void d18a_snake18_800D3D0C( Work *work, int time )
{
    int yaw, pitch;

    GM_GetHomingTarget2( &work->body.objs->objs[ 6 ].world, work->control.rot.vy, &yaw, &pitch, work->control.map->index, 2000, 512 );

    if ( yaw >= 0 )
    {
        work->control.turn.vy = yaw;
    }

    if ( time == 4 )
    {
        GM_SeSet( &work->control.mov, d18a_snake18_800CB908( work, &d18a_dword_800C39B8[ 0 ] ) ? SE_PUNCH_HIT : SE_PUNCH_SWING );
    }

    if ( time == 8 )
    {
        if ( !(work->local_data & PAD_CIRCLE) )
        {
            SetMode( work, d18a_snake18_800CD64C );
            GM_PlayerStatus &= ~PLAYER_ATTACK;
            work->flag &= ~4;
            return;
        }

        work->local_data &= ~PAD_CIRCLE;
    }

    if ( time == 11 )
    {
        GM_SeSet( &work->control.mov, d18a_snake18_800CB908( work, &d18a_dword_800C39B8[ 1 ] ) ? SE_PUNCH_HIT : SE_PUNCH_SWING );
    }

    if ( time == 13 )
    {
        if ( !(work->local_data & PAD_CIRCLE) )
        {
            SetMode( work, d18a_snake18_800CD64C );
            GM_PlayerStatus &= ~PLAYER_ATTACK;
            work->flag &= ~0x4;
            return;
        }

        work->local_data = 0;
    }

    if ( time == 22 )
    {
        GM_SeSet( &work->control.mov, d18a_snake18_800CB908( work, &d18a_dword_800C39B8[ 2 ] ) ? SE_KICK_HIT : SE_KICK_SWING );
    }

    if ( work->body.is_end )
    {
        SetMode( work, d18a_snake18_800CD64C );
        GM_PlayerStatus &= ~PLAYER_ATTACK;
        work->flag &= ~0x4;
    }
    else
    {
        work->local_data |= work->pad->press;
        GM_PlayerStatus |= PLAYER_ATTACK;
    }
}

static inline void ReleaseCapture( Work *work )
{
    if ( work->victim != NULL )
    {
        work->victim->damaged &= ~TARGET_CAPTURE;
        work->victim = NULL;
        work->global_data = 0;
    }

    SetMode( work, d18a_snake18_800CD64C );
    work->flag &= ~0x4;
}

static void d18a_snake18_800D3ED0( Work *work, int time )
{
    u_short press, status;

    if ( work->victim->vital <= 0 )
    {
        ReleaseCapture( work );
        return;
    }

    if ( !(work->victim->class & TARGET_CAPTURE) )
    {
        ReleaseCapture( work );
        return;
    }

    press = work->pad->press;
    status = work->pad->status;

    if ( press & PAD_SQUARE )
    {
        SetMode( work, d18a_snake18_800D3A9C );
        work->flag &= ~0x4;
    }
    else if ( !(status & PAD_SQUARE) )
    {
        work->local_data++;

        if ( work->local_data > 8 )
        {
            ReleaseCapture( work );
        }
    }
    else
    {
        work->local_data = 0;

        if ( d18a_dword_800DAEF0 >= 0 )
        {
            SetMode( work, d18a_snake18_800D3C14 );
        }
    }
}

static void OP_Choke( Work *work, int time )
{
    if ( time == 0 || ( work->pad->press & PAD_SQUARE ) )
    {
        work->victim->faint--;
        work->global_data++;

        if ( work->global_data > 10 )
        {
            SetMode( work, d18a_snake18_800D3B1C );
            return;
        }
    }

    if ( work->body.is_end )
    {
        SetMode( work, d18a_snake18_800D3A1C );
    }
}

static void d18a_snake18_800D4084( Work *work )
{
    if ( ( GM_PlayerStatus & (PLAYER_ACT_ONLY|PLAYER_MOVE|PLAYER_GROUND|PLAYER_CAUTION) ) != PLAYER_MOVE )
    {
        return;
    }

    if ( GM_PlayerFrame == 8 )
    {
        GM_SeSet( &GM_PlayerPosition, 169 );
    }
    else if ( GM_PlayerFrame == 16 )
    {
        GM_SeSet( &GM_PlayerPosition, 168 );
    }
}

static void d18a_snake18_800D40F0( Work *work )
{
    int height, time;
    ACTION op;

    height = work->body.height;
    work->control.height = height;
    if ( height < 500 ) height = 500;
    work->target->size.vy = height;

    if ( work->gravity.vy < 0 && work->control.grounded )
    {
        work->gravity.vy = 0;
    }

    work->gravity.vy -= 32;

    if ( GM_PlayerStatus & PLAYER_NOT_PLAYABLE ) return;

    if ( GM_PlayerStatus & PLAYER_PAD_OFF )
    {
        work->pad = &DummyPad;
    }

    work->trigger = 0;
    d18a_snake18_800CB030( work );

    work->control.turn.vz = 0;
    d18a_snake18_800CACD0( work );

    d18a_snake18_800CC6CC( work );
    d18a_snake18_800CBEC0( work );
    d18a_snake18_800CBF98( work );
    d18a_snake18_800CC008( work );
    d18a_snake18_800CC010( work );
    d18a_snake18_800CCB50( work );
    d18a_snake18_800CB888( work );
    d18a_snake18_800CD040( work );
    d18a_snake18_800CD4C0( work );
    d18a_snake18_800CBE58( work );
    d18a_snake18_800CB470( work );
    d18a_snake18_800CC7F4( work );

    if ( GV_PadData[ 1 ].status & PAD_CIRCLE )
    {
        MENU_Locate( 32, 16, 0);
        MENU_Printf( "pos %d %d %d\n", work->control.mov.vx, work->control.mov.vy, work->control.mov.vz );
        MENU_Printf( "ceil floor %d %d\n", work->control.levels[ 1 ], work->control.levels[ 0 ] );
        MENU_Printf( "status %4x\n", GM_PlayerStatus );
        MENU_Printf( "weapon %d\n", work->weapon );
        MENU_Printf( "item %d\n", work->item );
        MENU_Printf( "flag %4x\n", work->flag );
        MENU_Printf( "stance %d\n", work->stance );

        if ( GM_StatusEvent & EV_CommonCold )
        {
            MENU_Printf( "kaze \n" );
        }
    }

    time = work->time++;
    work->action( work, time );

    op = ( GM_PlayerStatus & PLAYER_WATCH ) ? work->operate2 : work->operate;
    op( work, time );

    d18a_snake18_800D1A08( work );
    d18a_snake18_800CEE60( work );

    work->control.r_sphere = GV_NearExp4( work->control.r_sphere, work->r_sphere );
    work->control.step.vy = work->gravity.vy;

    GM_PlayerAction = work->body.action;
    GM_PlayerFrame = work->m_ctrl.info1.frame;

    d18a_snake18_800D4084( work );
    d18a_snake18_800CBB34( work );

    if ( work->target->vital <= 0 )
    {
        work->control.seg_flag = HZD_SEG_NO_PLAYER;
    }
}

static inline void UpdateLife( Work *work )
{
    TARGET *trg;
    int vital;

    trg = work->target;
    vital = trg->vital;
    vital += GM_Vitality - work->life_prev;
    if ( vital > GM_VitalityMax ) vital = GM_VitalityMax;
    trg->vital = vital;
    work->life_prev = vital;
    GM_Vitality = vital;
    if ( GM_Vitality < 0 ) GM_Vitality = 0;
}

static void Act( Work *work )
{
    SVECTOR pos;
    TARGET *trg, *trg2;
    long *trans;

    if ( (work->pad->status & PAD_CROSS) && (work->pad->press & PAD_CIRCLE) )
    {
        if ( GM_PlayerStatus & PLAYER_SECOND_CONTROLLER )
        {
            printf( "first\n" );
            GM_PlayerStatus &= ~PLAYER_SECOND_CONTROLLER;
        }
        else
        {
            printf( "second\n" );
            GM_PlayerStatus |= PLAYER_SECOND_CONTROLLER;
        }
    }

    work->pad = &GV_PadData[ 0 ];
    d18a_snake18_800CABEC( work );

    trg = work->target;
    if ( trg->damaged & TARGET_PUSH )
    {
        GV_AddVec3( &trg->offset, &work->control.step, &work->control.step );
        trg->damaged &= ~TARGET_PUSH;
        trg->offset = DG_ZeroVector;
    }

    work->control.hzd_height = HzdHeights[ work->stance ] + work->control.levels[ 0 ];

    GM_ActMotion( &work->body );
    GM_ActControl( &work->control );

    if ( GM_PlayerStatus & PLAYER_ACT_ONLY )
    {
        work->control.mov.vy = work->body.height + work->control.levels[ 0 ];
        DG_SetPos2( &work->control.mov, &work->control.rot );
    }

    GM_ActObject( &work->body );
    DG_GetLightMatrix2( &work->control.mov, work->light );
    GM_MoveTarget( work->target, &work->control.mov );

    if ( work->flag & 0x800 )
    {
        GM_SnakeCamera.position = work->control.mov;
    }
    else
    {
        trans = work->body.objs->objs[ 6 ].world.t;
        DG_COPY_VEC( &GM_SnakeCamera.position, (VECTOR *)trans );
    }

    GM_SnakeCamera.subject_rotate = work->control.rot;
    GM_SnakeCamera.subject_rotate.vy &= 4095;

    GM_PlayerPosition = work->control.mov;

    pos = work->control.mov;
    pos.vy = work->control.levels[ 0 ];

    GM_PlayerAddress = work->hzd_addr = HZD_GetAddress( work->control.map->hzd, &pos, work->hzd_addr );

    UpdateLife( work );
    d18a_snake18_800D40F0( work );

    trg2 = work->target;
    trg2->force = work->control.step;
    GM_PushTarget( trg2 );
}

static void Die( Work *work )
{
    GV_DestroyOtherActor (work->shadow );
    GM_FreeControl( &work->control );
    GM_FreeObject( &work->body );
    GM_FreeTarget( work->target );

    GM_FreePrim( work->lsight.prim );

    GM_PlayerStance = work->stance;

    if ( GM_PlayerControl == &work->control )
    {
        GM_PlayerControl = 0;
    }

    if ( GM_PlayerBody == &work->body )
    {
        GM_PlayerBody = 0;
    }
}

static int InitLaserSight( Work *work )
{
    SVECTOR  *verts;
    SVECTOR  *verts2;
    DG_PRIM  *prim;
    DG_TEX   *tex;
    POLY_GT4 *poly;
    int       i, j;

    verts = work->lsight.vertices;
    prim = GM_MakePrim(DG_PRIM_LINE_GT2, 2, verts, NULL);
    if (!prim)
    {
        return -1;
    }

    tex = DG_GetTexture(GV_StrCode("lsight"));
    work->lsight.tex = tex;
    if (!tex)
    {
        return -1;
    }

    prim->raise = 500;

    for (i = 0; i < 2; i++)
    {
        poly = prim->packs[i];

        for (j = 0; j < 2; j++)
        {
            LSTORE(COLOR_BLACK, &poly->r0);
            LSTORE(COLOR_GRAY, &poly->r1);
            LSTORE(COLOR_BLACK, &poly->r2);
            LSTORE(COLOR_GRAY, &poly->r3);
            setPolyGT4(poly);
            setSemiTrans(poly, 1);
            poly->tpage = tex->tpage;
            poly->clut = tex->clut;
            poly++;
        }
    }

    verts2 = verts + 2;

    verts[2].vx = -100;
    verts[0].vx = -100;
    verts[3].vy = -300;
    verts2[0].vy = -300;
    verts[1].vy = -300;
    verts[0].vy = -300;
    verts2[0].vz = 300;
    verts[0].vz = 300;
    verts[1].vx = -800;
    verts[1].vz = 2000;
    verts[3].vx = 800;
    verts[3].vz = 2000;

    DG_InvisiblePrim(prim);
    work->lsight.prim = prim;
    return 0;
}

static void InitStance( Work *work )
{
    short stance;

    stance = work->stance = GM_PlayerStance;

    if ( work->item == IT_Box1 || work->item == IT_Box2 || work->item == IT_Box3 )
    {
        SetMode( work, d18a_snake18_800CFF5C );
        return;
    }

    if ( GM_PlayerStatus & PLAYER_INTRUDE )
    {
        d18a_snake18_800CB3E8( work );
        SetMode( work, d18a_snake18_800CEEAC );
        return;
    }

    switch ( stance )
    {
    case CROUCH:
        SetMode( work, d18a_snake18_800CD768 );
        break;
    case GROUND:
        SetMode( work, d18a_snake18_800CD808 );
        break;
    case INTRUDE:
        work->stance = GROUND;
        GM_PlayerStatus |= (PLAYER_INTRUDE|PLAYER_GROUND);
        d18a_snake18_800CB3E8( work );
        SetMode( work, d18a_snake18_800CEEAC );
        break;
    default:
        SetMode( work, d18a_snake18_800CD64C );
        break;
    }
}

static int InitState( Work *work )
{
    char *opt;

    work->hzd_addr = -1;
    work->flag = 0;
    work->subweapon = NULL;
    work->weapon_action = NULL;
    work->trigger = 0;
    work->weapon = WP_None;
    work->weapon_type = 0;
    GM_WeaponChanged = 1;
    d18a_snake18_800CD040( work );

    work->subitem = NULL;
    work->item = IT_None;
    work->item_type = 0;
    d18a_snake18_800CD4C0( work );

    if ( InitLaserSight( work ) < 0 ) return -1;

    work->actpack = &snake18_weapon_actions[ GM_Weapon ];
    work->time = 0;
    work->time2 = 0;
    work->action2 = NULL;
    work->operate = NULL;
    work->operate2 = NULL;
    work->field_8F8 = 0;
    work->invuln_time = 0;
    work->field_8FD = 0;
    work->r_sphere = 450;
    work->local_data2 = 0;
    work->local_data = 0;
    work->global_data = 0;
    work->field_914 = DG_ZeroVector;
    work->field_91C = work->control.mov;
    work->field_934 = 0;
    work->field_92C = 0;
    work->field_92E = 0;
    work->vibtime = 0;
    work->vibtime2 = 0;
    work->field_90E = 0;

    opt = GCL_GetOption( 'o' );
    if ( opt != NULL )
    {
        work->motion_name = GCL_StrToInt( opt );
    }
    else
    {
        work->motion_name = 0;
    }

    InitStance( work );
    GM_ConfigObjectAction( &work->body, d18a_snake18_800CB280( work, work->stance ), 0, 0 );
    return 0;
}

static int InitWatchSet( Work *work )
{
    ResetWatchSet( work );
    return 0;
}

static int InitTarget(Work *work)
{
    TARGET *trg;

    work->target = trg = GM_AllocTarget();
    if ( trg == NULL ) return -1;

    GM_SetTarget( trg, (TARGET_AVAIL|TARGET_FLAG), work->side, &d18a_dword_800C3A28 );
    GM_SetPowerTarget( trg, POWER_DECREASE, -1, GM_Vitality, 0, &DG_ZeroVector );
    GM_SetCaptureTarget( trg, 0, 0, work->field_840, &work->field_848 );
    return 0;
}

static int GetResources( Work *work, int name, int where )
{
    SVECTOR shadow;
    CONTROL *ctrl;
    OBJECT *body;
    char *opt;
    int seg_flag;

    if ( name == GV_StrCode( "スネーク" ) )
    {
        work->side = PLAYER_SIDE;
        work->pad = &GV_PadData[ 0 ];
    }
    else
    {
        work->side = ENEMY_SIDE;
        work->pad = &GV_PadData[ 1 ];
    }

    ctrl = &work->control;
    if ( GM_InitControl( ctrl, name, where ) < 0 ) return -1;

    seg_flag = HZD_SEG_NO_COLLIDE;
    GM_ConfigControlString( ctrl, GCL_GetOption( 'p' ), GCL_GetOption( 'd' ) );
    GM_ConfigControlHazard( ctrl, HzdHeights[0], 450, 450 );
    ctrl->seg_flag = seg_flag;
    GM_ConfigControlAttribute( ctrl, RADAR_VISIBLE );
    GM_ConfigControlTrapCheck( ctrl );

    body = &work->body;

    if ( work->side == PLAYER_SIDE )
    {
        opt = GCL_GetOption( 'm' );

        if ( opt != NULL )
        {
            GM_InitObject( body, GCL_StrToInt( opt ), BODY_FLAG, MOTION_DATA );
        }
        else
        {
            GM_InitObject( body, BODY_DATA, BODY_FLAG, MOTION_DATA );
        }
    }
    else
    {
        GM_InitObject( body, BODY_DATA2, BODY_FLAG, MOTION_DATA );
    }

    GM_ConfigObjectJoint( body );
    GM_ConfigMotionControl( body, &work->m_ctrl, MOTION_DATA, work->m_segs1, work->m_segs2, &work->control, work->rots );
    GM_ConfigObjectLight( body, work->light );

    if ( InitWatchSet( work ) < 0 )
    {
        return -1;
    }

    if ( InitState( work ) < 0 )
    {
        return -1;
    }

    if ( InitTarget( work ) < 0 )
    {
        return -1;
    }

    GM_PlayerControl = ctrl;
    GM_PlayerBody = body;

    shadow.vx = 0;
    shadow.vy = 6;
    shadow.vz = 12;
    shadow.pad = 15;
    work->shadow = NewHumanShadow2( ctrl, body, shadow, &work->enable_shadow );
    if ( work->shadow == NULL ) return -1;

    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewSnake18( int name, int where )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_PREV, sizeof(Work) );
    if ( work == NULL ) return NULL;

    GV_SetNamedActor( work, Act, Die, "snake18.c" );

    if ( GetResources( work, name, where ) < 0 )
    {
        GV_DestroyActor( work );
        return NULL;
    }

    return (void *)work;
}
