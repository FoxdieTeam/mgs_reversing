#ifndef _INC_MGREX
#define _INC_MGREX

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

/******************************************************************************
 * included
 */

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "menu/menuman.h"

#include "common.h"

/******************************************************************************
 * definitions and typedefs and structures
 */

typedef struct tagMGREXACT
{
    GV_ACT  actor;
    CONTROL control;
    OBJECT  objWaist;
    OBJECT  objLeftLeg;
    OBJECT  objRightLeg;
    MATRIX  light[2];
    int     nName;
    int     nMap;
    int     unused1;
    char    pad394[4];
    int     nSizeZ;
    TARGET  targetLeftLeg;
    TARGET  targetRightLeg;
    CONTROL radarControl;
    TARGET* targetRadar;
    CONTROL cockpit2Control;
    TARGET* targetCockpit2;
    CONTROL unusedControl;
    TARGET* targetUnused;

    int            field_05AC;
    int            field_05B0;
    int            field_05B4;
    int            field_05B8;
    int            field_05BC;
    int            field_05C0;
    int            field_05C4;
    int            field_05C8;
    int            field_05CC;
    int            field_05D0;
    int            field_05D4;
    int            nDecayBulletLength;
    int            nDecayLaserLength;
    int            nDecayATMLength;
    int            field_05E4;
    int            field_05E8;
    int            field_05EC;
    int            field_05F0;
    int            field_05F4;
    int            field_05F8;
    int            field_05FC;
    int            field_0600;
    int            field_0604;
    int            field_0608;
    int            field_060C;
    int            field_0610;
    int            field_0614;
    int            field_0618;
    int            nBulletLength;
    int            field_0620;
    int            field_0624;
    int            field_0628;
    int            field_062C;
    int            field_0630;
    int            field_0634;
    int            field_0638;
    int            field_063C;
    int            field_0640;
    int            field_0644;
    int            nLaserLength;
    int            field_064C;
    int            field_0650;
    int            field_0654;
    int            field_0658;
    int            field_065C;
    int            field_0660;
    int            field_0664;
    int            field_0668;
    int            field_066C;
    int            field_0670;
    int            field_0674;
    int            field_0678;
    int            nATMLength;
    int            field_0680;
    SVECTOR*       field_0684;
    SVECTOR        field_0688;
    SVECTOR        field_0690;
    SVECTOR        field_0698;
    SVECTOR        field_06A0;
    SVECTOR        field_06A8;
    SVECTOR        field_06B0;
    SVECTOR        field_06B8;
    SVECTOR        field_06C0;
    int            field_06C8;
    int            field_06CC;
    int            field_06D0;
    int            field_06D4;
    SVECTOR        field_06D8;
    int            field_06E0;
    int            field_06E4;
    int            field_06E8;
    SVECTOR        field_06EC;
    SVECTOR        field_06F4;
    int            field_06FC;
    int            field_0700;
    int            pad_0704[2];
    int            nCurrentAction;
    int            field_0710;
    char           pad_0714[0xC];
    int            field_0720;
    int            field_0724;
    char           pad_0728[0x30];
    int            field_0758;
    int            field_075C;
    int            field_0760;
    int            field_0764;
    int            field_0768;
    int            field_076C;
    int            field_0770;
    int            field_0774;
    int            field_0778;
    int            field_077C;
    char           pad_0780[0x14];
    SVECTOR        field_0794;
    char           pad_079C[0x10];
    int            nWeaponMinLength;
    int            nWeaponMaxLength;
    int            nWeaponMeanLength;
    int            nWeaponDecayMinLength;
    int            nWeaponDecayMaxLength;
    int            nWeaponDecayMeanLength;
    int            field_07C4;

    MOTION_CONTROL waistMCtrl;
    MOTION_SEGMENT waistMSegs1[11];
    MOTION_SEGMENT waistMSegs2[11];
    CONTROL        waistControl;
    SVECTOR        waistRots[10];
    SVECTOR        waistAdjust[10];
    MOTION_CONTROL lLegMCtrl;
    MOTION_SEGMENT lLegMSegs1[14];
    MOTION_SEGMENT lLegMSegs2[14];
    CONTROL        lLegControl;
    SVECTOR        lLegRots[13];
    SVECTOR        lLegAdjust[13];
    MOTION_CONTROL rLegMCtrl;
    MOTION_SEGMENT rLegMSegs1[14];
    MOTION_SEGMENT rLegMSegs2[14];
    CONTROL        rLegControl;
    SVECTOR        rLegRots[13];
    SVECTOR        rLegAdjust[13];
    int            field_1764;
    int            field_1768;
    int            nBodyTurn;
    OBJECT_NO_ROTS objCockpit;
    OBJECT         objCockpit2;
    OBJECT_NO_ROTS objCockpit3;
    OBJECT_NO_ROTS objRadar;
    OBJECT_NO_ROTS objLeftHatch;
    OBJECT_NO_ROTS objRightHatch;
    MATRIX         liqLight[2];
    TARGET*        field_1948;
    TARGET*        field_194C;
    int            field_1950;
    int            nMode;
    int            nAction;
    int            field_195C;
    BOOL           field_1960;
    int            nTime;
    int            field_1968;
    int            nBehaveMode;
    int            field_1970;
    int            field_1974;
    int            field_1978;
    int            field_197C;
    int            field_1980;
    int            field_1984;
    int            field_1988;
    SVECTOR        field_198C;
    SVECTOR        field_1994;
    SVECTOR        field_199C;
    SVECTOR        svectRailGunJointAngle;
    CONTROL        control2;
    DG_OBJ*        field_1A28;
    SVECTOR        field_1A2C;
    int            field_1A34;
    int            field_1A38;
    int            field_1A3C;
    int            field_1A40;
    SVECTOR        svectSearchAngle;
    int            field_1A4C;
    int            field_1A50;
    int            field_1A54;
    int            field_1A58;
    int            field_1A5C;
    int            field_1A60;
    int            field_1A64;
    SVECTOR        field_1A68;
    int            field_1A70;
    int            field_1A74;
    void*          lpLaser;
    char           pad_1A7C[32];
    int            field_1A9C;
    HZD_SEG*       lpBodySegments;
    HZD_SEG*       lpFootSegments;
    int            field_1AA8;
    int            pad_1AAC;
    MENU_BAR_CONF  life_conf;
    int            life_total;
    int            nLifeOld;
    int            nLifeNow;
    int            nLifeTime;
    int            field_1ACC;
    int            bInRange;
    char           pad_1AD4[36];
} MGREXACT, *PMGREXACT, *LPMGREXACT;

/******************************************************************************
 * prototypes
 */

/* mgrexact.c */
extern void MGRexAct(LPMGREXACT lpAct);
extern void MGRexDie(LPMGREXACT lpAct);

/* mgrexatk.c */
extern void s17a_800DD910(LPMGREXACT lpAct);
extern int s17a_800DE900( SVECTOR *base, VECTOR *vec, SVECTOR *out, int len );
extern int MGRexSetMode(LPMGREXACT lpAct, int nMode, int nAction);
extern int s17a_800DE8CC(LPMGREXACT lpAct, SVECTOR *mov, int rot);
extern int s17a_800DECE4(LPMGREXACT lpAct);
extern int s17a_800DF3E8(LPMGREXACT lpAct);
extern int s17a_800DF720(LPMGREXACT lpAct);
extern int s17a_800DFAE8(LPMGREXACT lpAct);
extern int s17a_800DFF74(LPMGREXACT lpAct);
extern int s17a_800E0328(LPMGREXACT lpAct);

/* mgrexhzd.c */
extern int MGRexOnlineHazardCheck(HZD_HDL *hzd, SVECTOR *from, SVECTOR *to, int chk_flag, int seg_flag);
extern int MGRexOnlineHazardCheck2(HZD_HDL *hzd, SVECTOR *from, SVECTOR *to, int chk_flag, int seg_flag);
extern void MGRexCheckMissile(LPMGREXACT lpAct);
extern void MGRexPutBodySegments(LPMGREXACT lpAct, HZD_SEG *seg);
extern void MGRexPutFootSegments(LPMGREXACT lpAct, HZD_SEG *seg);

/* mgrexai.c */
extern void s17a_800E3BA8(LPMGREXACT lpAct, int action);
extern void s17a_800E3C7C( LPMGREXACT lpAct );
extern void s17a_800E44C0( LPMGREXACT lpAct );

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif  /* _INC_MGREX */
