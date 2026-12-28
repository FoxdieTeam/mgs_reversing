#ifndef _INC_DEMO_
#define _INC_DEMO_

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

/******************************************************************************
 * included
 */

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "libgv.h"
#include "libdg.h"
#include "game.h"

#include "define.h"

/******************************************************************************
 * definitions and typedefs and structures
 */

#define IDMODEL_CACHEEFFECT     GV_CacheID2("null", 'k')
#define IDMODEL_EFFECT          GV_StrCode("null")

#define IDMODEL_M1E1DEMO        GV_StrCode("m1e1demo")
#define IDMODEL_MI24HINDDEMO    GV_StrCode("hinddemo")

/* no shade model */
#define IDMODEL_16O4A   GV_StrCode("16d_o4a")
#define IDMODEL_16O5A   GV_StrCode("16d_o5a")
#define IDMODEL_16O6A   GV_StrCode("16d_o6a")
#define IDMODEL_16O7A   GV_StrCode("16d_o7a")
#define IDMODEL_16O8A   GV_StrCode("16d_o8a")
#define IDMODEL_16O9A   GV_StrCode("16d_o9a")
#define IDMODEL_16O10A  GV_StrCode("16d_o10a")
#define IDMODEL_16O4B   GV_StrCode("16d_o4b")
#define IDMODEL_16O5B   GV_StrCode("16d_o5b")
#define IDMODEL_16O6B   GV_StrCode("16d_o6b")
#define IDMODEL_16O7B   GV_StrCode("16d_o7b")
#define IDMODEL_16O8B   GV_StrCode("16d_o8b")
#define IDMODEL_16O9B   GV_StrCode("16d_o9b")
#define IDMODEL_16O10B  GV_StrCode("16d_o10b")
#define IDMODEL_16O4C   GV_StrCode("16d_o4c")
#define IDMODEL_16O5C   GV_StrCode("16d_o5c")
#define IDMODEL_16O6C   GV_StrCode("16d_o6c")
#define IDMODEL_16O7C   GV_StrCode("16d_o7c")
#define IDMODEL_16O8C   GV_StrCode("16d_o8c")
#define IDMODEL_16O9C   GV_StrCode("16d_o9c")
#define IDMODEL_16O10C  GV_StrCode("16d_o10c")
#define IDMODEL_02A_R8  GV_StrCode("02a_r8")

#define EFFECT_EXPLOSION             1
#define EFFECT_SMOKE                 2
#define EFFECT_FADEIN                3
#define EFFECT_FADEOUT               4
#define EFFECT_TEXT                  5
#define EFFECT_SURPRISEDMARK         6
#define EFFECT_QUESTIONMARK          7
#define EFFECT_SLEEPMARK             8
#define EFFECT_BLOOD                 9
#define EFFECT_BULLET               10
#define EFFECT_MISSILESMOKE         11
#define EFFECT_BLOODCIRCLE          12
#define EFFECT_BREATH               13
#define EFFECT_SHADOW               14
#define EFFECT_FOOTPRINTS           15
#define EFFECT_MESSAGE              16
#define EFFECT_NINJAEYE             17
#define EFFECT_BUBBLE               18
#define EFFECT_SCOPE                19
#define EFFECT_DARKVISIBLEGOGGLE    20
#define EFFECT_IRRAYSGOGGLE         21
#define EFFECT_GUNSMOKE             22
#define EFFECT_OPTICSCAMOUFLAGE     23
#define EFFECT_ENVIRONMENTMAPPING   24
#define EFFECT_PLASMA               25
#define EFFECT_WINDCIRCLE           26
#define EFFECT_SEPIA                27
#define EFFECT_METALGEARLASER       28
#define EFFECT_UNSHAPEVIEW          29
#define EFFECT_GUSMASK              30
#define EFFECT_STOP                 31
#define EFFECT_URINATIONCIRCLE      32
#define EFFECT_PLASMA2              33
#define EFFECT_BLUR                 34
#define EFFECT_STEAMSMOKE           35
#define EFFECT_MONOTONE             36
#define EFFECT_RIFLESIGHT           37
#define EFFECT_MI24HIND             38
#define EFFECT_BLACKSMOKE           39
#define EFFECT_URINATIONCIRCLE2     40
#define EFFECT_SIGHT                41
#define EFFECT_NINJASWORD           42
#define EFFECT_SUBMARINEROOM        43
#define EFFECT_BLACKSMOKE2          44
#define EFFECT_BLASTLINE            45
#define EFFECT_SMOKELINE            46
#define EFFECT_SHELLSMOKE           47
#define EFFECT_CATERPILLERSMOKE     48
#define EFFECT_CROWEYE              49
#define EFFECT_OCEROTTEBULLETFIRE   50
#define EFFECT_OCEROTTEBULLETSMOKE  51
#define EFFECT_ENVIRONMENTLIGHT     52
#define EFFECT_CRASHSMOKE           53
#define EFFECT_PADVIBRATION         54
#define EFFECT_CELOFAN              55
#define EFFECT_INVERSLIGHT          56
#define EFFECT_SPACK                57
#define EFFECT_STEAMEXPLOSION       58
#define EFFECT_INVERSLIGHT2         59
#define EFFECT_CELOFAN2             60
#define EFFECT_NINJALASER           61
#define EFFECT_GUSEFFECT            62
#define EFFECT_SUBMARINEWATER       63
#define EFFECT_PADVIBRATION2        64
#define EFFECT_GHOST                65
#define EFFECT_LIGHT                66
#define EFFECT_FAMASLIGHT           67
#define EFFECT_HUMANSHADOW          68
#define EFFECT_BLOODHAZARD          69
#define EFFECT_BLOODDRIP            70
#define EFFECT_NINJAGROUND          71
#define EFFECT_BOMBLIGHT            72
#define EFFECT_MGCROOMDISPLAY       73
#define EFFECT_TEXT2                74

typedef struct tagMGSDEMOSTAGE  /* stage */
{
    int nCacheID;   /**/
    int nStrCode;   /**/
} MGSDEMOSTAGE, *PMGSDEMOSTAGE, *LPMGSDEMOSTAGE;

#define MGS_SCENETOSTAGE 0x00000001

typedef struct tagMGSDEMOSCENE  /* scene */
{
    int   nID;      /**/
    DWORD dwStyle;  /**/
    int   nCacheID; /**/
    int   nStrCode; /**/
    int   nName;    /**/
} MGSDEMOSCENE, *PMGSDEMOSCENE, *LPMGSDEMOSCENE;

typedef struct tagMGSDEMO   /* demo header */
{
    u_int          nSize;           /**/
    int            nTime;           /**/
    int            nFrameCount;     /**/
    int            nStageCount;     /**/
    int            nSceneCount;     /**/
    LPMGSDEMOSTAGE lpStage;         /**/
    LPMGSDEMOSCENE lpScene;         /**/
} MGSDEMO, *PMGSDEMO, *LPMGSDEMO;

typedef struct tagMGSDEMOEFFECT
{
    int       nID;          /**/
    int       nEffectID;    /**/
    SVECTOREX svectRotate;  /**/
    SVECTOREX svectMove;    /**/
    BYTE      byBuffer[32]; /**/
} MGSDEMOEFFECT, *PMGSDEMOEFFECT, *LPMGSDEMOEFFECT;

typedef struct tagMGSDEMOEFFECTACT
{
    void*         lpPrevious;   /**/
    void*         lpNext;       /**/
    BOOL          bCheck;       /**/
    void*         lpActor;      /**/
    void*         lpActor2;     /**/
    MGSDEMOEFFECT effect;       /**/
    int           nParam1;      /**/
    int           nParam2;      /**/
    SVECTOR       svect1;       /**/
    MATRIX        matrix;       /**/
} MGSDEMOEFFECTACT, *PMGSDEMOEFFECTACT, *LPMGSDEMOEFFECTACT;

typedef struct tagMGSDEMOSCENEMOTION
{
    int        nSceneID;        /**/
    short      bPreview;        /**/
    SVECTOREX  svectRotate;     /**/
    SVECTOREX  svectMove;       /**/
    short      nRotateCount;    /**/
    SVECTOREX* lpsvectRotate;   /**/
} MGSDEMOSCENEMOTION, *PMGSDEMOSCENEMOTION, *LPMGSDEMOSCENEMOTION;

typedef struct tagMGSDEMOFRAME
{
    u_int                nSize;             /**/
    int                  nTime;             /**/
    SVECTOREX            svectCamera;       /**/
    SVECTOREX            svectTarget;       /**/
    short                nZRotate;          /**/
    short                nScreen;           /**/
    short                nEffectCount;      /**/
    LPMGSDEMOEFFECT      lpEffect;          /**/
    short                nSMotionCount;     /**/
    LPMGSDEMOSCENEMOTION lpSMotion;         /**/
} MGSDEMOFRAME, *PMGSDEMOFRAME, *LPMGSDEMOFRAME;

typedef struct tagMGSDEMOMODEL
{
    CONTROL    control;     /**/
    OBJECT     object;      /**/
    MATRIX     light[2];    /**/
    void*      lpData;      /**/
} MGSDEMOMODEL, *PMGSDEMOMODEL, *LPMGSDEMOMODEL;

typedef struct tagMGSDEMOACT
{
    GV_ACT              actor;              /**/
    DWORD               dwStyle;            /**/
    int                 nVSync;             /**/
    int                 nMap;               /**/
    int                 nTime;              /**/
    LPMGSDEMO           lpDemo;             /**/
    LPMGSDEMOMODEL      lpModel;            /**/
    void*               lpEffectPrevious;   /**/
    void*               lpEffectNext;       /**/
    char                szPath[128];        /**/
    LPMGSDEMO           lpExtMemory;        /**/
    MGSDEMOMODEL        modelEffect;        /**/
    BOOL                bEffectStop;        /**/
    BOOL                bEffectBubbleStop;  /**/
    DG_CHANLFUNC        lpfnDGScreenChanl;  /**/
    int                 nGameStatus;        /**/
    GM_CameraSystemWork GMCameraSave;       /**/
    int                 nItemSave;          /**/
    int                 nWeaponSave;        /**/
} MGSDEMOACT, *PMGSDEMOACT, *LPMGSDEMOACT;

/******************************************************************************
 */

typedef struct tagMODELM1E1
{
    OBJECT  object[2][3];
    int     nIndex[2];
    int     field_560;
    SVECTOR field_564[2];
} MODELM1E1, *PMODELM1E1, *LPMODELM1E1;

typedef struct tagMODELMI24HIND
{
    int field_0;
    int field_4;
    int field_8;
    int field_C;
} MODELMI24HIND, *PMODELMI24HIND, *LPMODELMI24HIND;

typedef struct tagEFFECTFADEINOUT
{
    int   nShade;
    short bWhiteFade;
} EFFECTFADEINOUT, *PEFFECTFADEINOUT, *LPEFFECTFADEINOUT;

typedef struct tagEFFECTTEXT
{
    int   nReload;
    short nX;
    short nY;
    int   nTexture;
} EFFECTTEXT, *PEFFECTTEXT, *LPEFFECTTEXT;

typedef struct tagEFFECTSURPRISEDMARK
{
    short field_14;
} EFFECTSURPRISEDMARK, *PEFFECTSURPRISEDMARK, *LPEFFECTSURPRISEDMARK;

typedef struct tagEFFECTQUESTIONMARK
{
    short field_14;
} EFFECTQUESTIONMARK, *PEFFECTQUESTIONMARK, *LPEFFECTQUESTIONMARK;

typedef struct tagEFFECTBLOOD
{
    short nCount;
} EFFECTBLOOD, *PEFFECTBLOOD, *LPEFFECTBLOOD;

typedef struct tagEFFECTBULLET
{
    int   flag;
    short nSide;
    short nColor;
    short nType;
    short nSize;
    short nDamage;
    short nLength;
    short nSpeed;
} EFFECTBULLET, *PEFFECTBULLET, *LPEFFECTBULLET;

typedef struct tagEFFECTBLOODCIRCLE
{
    short nType;
    short field_16;
    int   nSize;
    int   nSpeed;
} EFFECTBLOODCIRCLE, *PEFFECTBLOODCIRCLE, *LPEFFECTBLOODCIRCLE;

typedef struct tagEFFECTSHADOW
{
    int     nSceneID;
    SVECTOR svect1;
    short   field_20;
    short   nColorR;
    short   nColorG;
    short   nColorB;
} EFFECTSHADOW, *PEFFECTSHADOW, *LPEFFECTSHADOW;

typedef struct tagEFFECTFOOTPRINTS
{
    short nWhich;
} EFFECTFOOTPRINTS, *PEFFECTFOOTPRINTS, *LPEFFECTFOOTPRINTS;

typedef struct tagEFFECTMESSAGE
{
    int address;
    int message[7];
} EFFECTMESSAGE, *PEFFECTMESSAGE, *LPEFFECTMESSAGE;

typedef struct tagEFFECTBUBBLE
{
    short     field_14;
    SVECTOREX svect1;
    int       field_1C;
    int       nHeight;
    short     nRipple;
    short     field_26;
    short     field_28;
    short     field_2A;
} EFFECTBUBBLE, *PEFFECTBUBBLE, *LPEFFECTBUBBLE;

typedef struct tagEFFECTSCOPE
{
    short field_14;
} EFFECTSCOPE, *PEFFECTSCOPE, *LPEFFECTSCOPE;

typedef struct tagEFFECTDARKVISIBLEGOGGLE
{
    short field_14;
    short field_16;
} EFFECTDARKVISIBLEGOGGLE, *PEFFECTDARKVISIBLEGOGGLE, *LPEFFECTDARKVISIBLEGOGGLE;

typedef struct tagEFFECTIRRAYSGOGGLE
{
    short field_14;
    short field_16;
} EFFECTIRRAYSGOGGLE, *PEFFECTIRRAYSGOGGLE, *LPEFFECTIRRAYSGOGGLE;

typedef struct tagEFFECTOPTICSCAMOUFLAGE
{
    short field_14;
    short field_16;
    int   field_18;
    short field_1C;
} EFFECTOPTICSCAMOUFLAGE, *PEFFECTOPTICSCAMOUFLAGE, *LPEFFECTOPTICSCAMOUFLAGE;

typedef struct tagEFFECTENVIRONMENTMAPPING
{
    short field_14;
    short field_16;
    int   field_18;
    int   nTexture;
} EFFECTENVIRONMENTMAPPING, *PEFFECTENVIRONMENTMAPPING, *LPEFFECTENVIRONMENTMAPPING;

typedef struct tagEFFECTPLASMA
{
    int   field_14;
    short field_18;
    short field_1A;
    int   field_1C;
    short field_20;
} EFFECTPLASMA, *PEFFECTPLASMA, *LPEFFECTPLASMA;

typedef struct tagEFFECTWINDCIRCLE
{
    int field_14;
} EFFECTWINDCIRCLE, *PEFFECTWINDCIRCLE, *LPEFFECTWINDCIRCLE;

typedef struct tagEFFECTSEPIA
{
    short field_14;
    short nColorR;
    short nColorG;
    short nColorB;
} EFFECTSEPIA, *PEFFECTSEPIA, *LPEFFECTSEPIA;

typedef struct tagEFFECTMETALGEARLASER
{
    SVECTOREX svectMove;
    SVECTOREX svectRotate;
} EFFECTMETALGEARLASER, *PEFFECTMETALGEARLASER, *LPEFFECTMETALGEARLASER;

typedef struct tagEFFECTUNSHAPEVIEW
{
    short field_14;
    short field_16;
    int   nName;
    int   nMap;
} EFFECTUNSHAPEVIEW, *PEFFECTUNSHAPEVIEW, *LPEFFECTUNSHAPEVIEW;

typedef struct tagEFFECTGUSMASK
{
    short field_14;
} EFFECTGUSMASK, *PEFFECTGUSMASK, *LPEFFECTGUSMASK;

typedef struct tagEFFECTURINATIONCIRCLE
{
    short nType;
    short field_16;
    int   nSize;
    int   nSpeed;
    short field_20;
} EFFECTURINATIONCIRCLE, *PEFFECTURINATIONCIRCLE, *LPEFFECTURINATIONCIRCLE;

typedef struct tagEFFECTPLASMA2
{
    SVECTOREX svect1;
    short     field_1A;
    int       field_1C;
} EFFECTPLASMA2, *PEFFECTPLASMA2, *LPEFFECTPLASMA2;

typedef struct tagEFFECTBLUR
{
    short field_14;
    short field_16;
    short field_18;
    short field_1A;
} EFFECTBLUR, *PEFFECTBLUR, *LPEFFECTBLUR;

typedef struct tagEFFECTSTEAMSMOKE
{
    SVECTOREX svect1;
    short     field_1A;
    short     field_1C;
    short     field_1E;
    int       field_20;
} EFFECTSTEAMSMOKE, *PEFFECTSTEAMSMOKE, *LPEFFECTSTEAMSMOKE;

typedef struct tagEFFECTMONOTONE
{
    short field_14;
} EFFECTMONOTONE, *PEFFECTMONOTONE, *LPEFFECTMONOTONE;

typedef struct tagEFFECTRIFLESIGHT
{
    short field_14;
} EFFECTRIFLESIGHT, *PEFFECTRIFLESIGHT, *LPEFFECTRIFLESIGHT;

typedef struct tagEFFECTMI24HIND
{
    DG_OBJS* lpObjs;
    int      nFlags;
} EFFECTMI24HIND, *PEFFECTMI24HIND, *LPEFFECTMI24HIND;

typedef struct tagEFFECTURINATIONCIRCLE2
{
    short nType;
    short field_16;
    int   nSize;
    int   nSpeed;
} EFFECTURINATIONCIRCLE2, *PEFFECTURINATIONCIRCLE2, *LPEFFECTURINATIONCIRCLE2;

typedef struct tagEFFECTSIGHT
{
    short field_14;
    short field_16;
    short field_18;
    short field_1A;
    int   field_1C;
} EFFECTSIGHT, *PEFFECTSIGHT, *LPEFFECTSIGHT;

typedef struct tagEFFECTNINJASWORD
{
    int   field_14;
    short field_18;
} EFFECTNINJASWORD, *PEFFECTNINJASWORD, *LPEFFECTNINJASWORD;

typedef struct tagEFFECTSUBMARINEROOM
{
    short field_14;
} EFFECTSUBMARINEROOM, *PEFFECTSUBMARINEROOM, *LPEFFECTSUBMARINEROOM;

typedef struct tagEFFECTBLACKSMOKE2
{
    SVECTOREX svect1;
    short     nIndex;
    short     nScript;
} EFFECTBLACKSMOKE2, *PEFFECTBLACKSMOKE2, *LPEFFECTBLACKSMOKE2;

typedef struct tagEFFECTBLASTLINE
{
    SVECTOREX svect1;
    short     field_1A;
    int       field_1C;
    short     field_20;
    short     field_22;
} EFFECTBLASTLINE, *PEFFECTBLASTLINE, *LPEFFECTBLASTLINE;

typedef struct tagEFFECTSMOKELINE
{
    SVECTOREX svect1;
    SVECTOREX svect2;
    int       field_20;
    short     field_24;
    short     field_26;
    short     nColorR;
    short     nColorG;
    short     nColorB;
} EFFECTSMOKELINE, *PEFFECTSMOKELINE, *LPEFFECTSMOKELINE;

typedef struct tagEFFECTSHELLSMOKE
{
    short nType;
} EFFECTSHELLSMOKE, *PEFFECTSHELLSMOKE, *LPEFFECTSHELLSMOKE;

typedef struct tagEFFECTENVIRONMENTLIGHT
{
    int       nName;
    int       nFadeTime;
    short     abr;
    short     field_1E;
    int       nTime;
    SVECTOREX svect1;
    SVECTOREX svect2;
    short     field_30;
} EFFECTENVIRONMENTLIGHT, *PEFFECTENVIRONMENTLIGHT, *LPEFFECTENVIRONMENTLIGHT;

typedef struct tagEFFECTCRASHSMOKE
{
    short field_14;
    short field_16;
    int   nSpeed;
    short nNum;
    short nType;
    short nMode;
    short nColorR;
    short nColorG;
    short nColorB;
} EFFECTCRASHSMOKE, *PEFFECTCRASHSMOKE, *LPEFFECTCRASHSMOKE;

typedef struct tagEFFECTPADVIBRATION
{
    short field_14;
    short field_16;
    int   field_18;
} EFFECTPADVIBRATION, *PEFFECTPADVIBRATION, *LPEFFECTPADVIBRATION;

typedef struct tagEFFECTCELOFAN
{
    short field_14;
    short field_16;
    int   field_18;
    short field_1C;
    short field_1E;
    short field_20;
    short field_22;
    short field_24;
    short field_26;
    short field_28;
    short field_2A;
    short field_2C;
    short field_2E;
    short field_30;
    short field_32;
} EFFECTCELOFAN, *PEFFECTCELOFAN, *LPEFFECTCELOFAN;

typedef struct tagEFFECTSPACK
{
    short field_14;
} EFFECTSPACK, *PEFFECTSPACK, *LPEFFECTSPACK;

typedef struct tagEFFECTSTEAMEXPLOSION
{
    short field_14;
    short field_16;
    short field_18;
} EFFECTSTEAMEXPLOSION, *PEFFECTSTEAMEXPLOSION, *LPEFFECTSTEAMEXPLOSION;

typedef struct tagEFFECTINVERSLIGHT2
{
    int   field_14;
    int   field_18;
    int   field_1C;
    short nColorR;
    short nColorG;
    short nColorB;
    short field_26;
    short field_28;
} EFFECTINVERSLIGHT2, *PEFFECTINVERSLIGHT2, *LPEFFECTINVERSLIGHT2;

typedef struct tagEFFECTCELOFAN2
{
    short field_14;
    short field_16;
    int   field_18;
    short field_1C;
    short field_1E;
    short field_20;
    short field_22;
    short field_24;
    short field_26;
    short field_28;
    short field_2A;
    short field_2C;
    short field_2E;
    short field_30;
    short field_32;
    short field_34;
} EFFECTCELOFAN2, *PEFFECTCELOFAN2, *LPEFFECTCELOFAN2;

typedef struct tagEFFECTNINJALASER
{
    short nSize;
    short nTime;
    int   field_18;
} EFFECTNINJALASER, *PEFFECTNINJALASER, *LPEFFECTNINJALASER;

typedef struct tagEFFECTGUSEFFECT
{
    short     field_14;
    SVECTOREX svect1;
    short     field_1C;
    short     field_1E;
    short     field_20;
    short     field_22;
} EFFECTGUSEFFECT, *PEFFECTGUSEFFECT, *LPEFFECTGUSEFFECT;

typedef struct tagEFFECTSUBMARINEWATER
{
    short field_14;
    short field_16;
    int   field_18;
} EFFECTSUBMARINEWATER, *PEFFECTSUBMARINEWATER, *LPEFFECTSUBMARINEWATER;

typedef struct tagEFFECTGHOST
{
    short field_14;
} EFFECTGHOST, *PEFFECTGHOST, *LPEFFECTGHOST;

typedef struct tagEFFECTLIGHT
{
    short nBrightness;
    short nRadius;
} EFFECTLIGHT, *PEFFECTLIGHT, *LPEFFECTLIGHT;

typedef struct tagEFFECTFAMASLIGHT
{
    int   field_14;
    short field_18;
} EFFECTFAMASLIGHT, *PEFFECTFAMASLIGHT, *LPEFFECTFAMASLIGHT;

typedef struct tagEFFECTHUMANSHADOW
{
    short field_14;
    short field_16;
    int   field_18;
    short field_1C;
    short field_1E;
    short field_20;
    short field_22;
} EFFECTHUMANSHADOW, *PEFFECTHUMANSHADOW, *LPEFFECTHUMANSHADOW;

typedef struct tagEFFECTBLOODHAZARD
{
    short nWidth;
    short nHeight;
    short nSize;
    short nLength;
} EFFECTBLOODHAZARD, *PEFFECTBLOODHAZARD, *LPEFFECTBLOODHAZARD;

typedef struct tagEFFECTBLOODDRIP
{
    short nSize;
    short nSpeed;
} EFFECTBLOODDRIP, *PEFFECTBLOODDRIP, *LPEFFECTBLOODDRIP;

typedef struct tagEFFECTMGCROOMDISPLAY
{
    short field_14;
} EFFECTMGCROOMDISPLAY, *PEFFECTMGCROOMDISPLAY, *LPEFFECTMGCROOMDISPLAY;

typedef struct tagEFFECTTEXT2
{
    int   nReload;
    short nX;
    short nY;
    int   nTexture1;
    int   nTexture2;
} EFFECTTEXT2, *PEFFECTTEXT2, *LPEFFECTTEXT2;

/******************************************************************************
 * prototypes
 */

/* demoexec.c */
extern BOOL CreateDemo(LPMGSDEMOACT lpAct, LPMGSDEMO lpDemo);
extern BOOL DestroyDemo(LPMGSDEMOACT lpAct);
extern BOOL FrameRunDemo(LPMGSDEMOACT lpAct, LPMGSDEMOFRAME lpDFrame);

typedef void* (*CHARAEXPLOSION)(MATRIX* lpmatWorld, void* lpBlastData);
typedef void* (*CHARASMOKE)(SVECTOR* lpsvectPos);
typedef void* (*CHARAFADEINOUT)(int nMode, int nShade);
typedef void* (*CHARATEXT)(int nX, int nY, int nTimer, int nReload, int nTexture);
typedef void* (*CHARASURPRISEDMARK)();
typedef void* (*CHARAQUESTIONMARK)();
typedef void* (*CHARASLEEPMARK)();
typedef void* (*CHARABLOOD)(MATRIX* lpmatWorld, int nCount);
typedef void* (*CHARABLOOD2)(MATRIX* lpmatWorld, int nShade);
typedef void* (*CHARABULLET)(int flag, MATRIX* lpmatWorld, int nSide, int nColor, int nType, int nSize, int nDamage, int nLength, int nSpeed);
typedef void* (*CHARAMISSILESMOKE)(MATRIX* lpmatWorld);
typedef void* (*CHARABLOODCIRCLE)(SVECTOR* lpsvectMove, int nType, int nSize, int nSpeed);
typedef void* (*CHARABREATH)(MATRIX* lpmatWorld);
typedef void* (*CHARASHADOW)(OBJECT*, SVECTOR, int*, int*, char nColorR, char nColorG, char nColorB /*, int unused*/);
typedef void* (*CHARAFOOTPRINTS)(MATRIX* lpmatWorld, int nWhich, int nHeight);
typedef void (*CHARANINJAEYE)(MATRIX *lpmatWorld);
typedef void* (*CHARABUBBLE)(SVECTOR* lpsvectMove, int nHeight, int nRipple, BOOL* bStop, int, int, int);
typedef void* (*CHARABUBBLE2)(SVECTOR* lpsvectMove, SVECTOR* lpsvect3, int, BOOL* bStop, int, int, int);
typedef void* (*CHARASCOPE)(CONTROL* lpControl, OBJECT* lpObject, int);
typedef void* (*CHARADARKVISIBLEGOGGLE)(CONTROL* lpControl, OBJECT* lpObject, int);
typedef void* (*CHARADARKVISIBLEGOGGLE2)(int nType);
typedef void* (*CHARAIRRAYSGOGGLE)(CONTROL* lpControl, OBJECT* lpObject, int);
typedef void* (*CHARAIRRAYSGOGGLE2)(int nType);
typedef void* (*CHARAGUNSMOKE)();
typedef void* (*CHARAOPTICSCAMOUFLAGE)(CONTROL* lpControl, OBJECT* lpObject, int);
typedef void* (*CHARAOPTICSCAMOUFLAGE2)(CONTROL* lpControl, OBJECT* lpObject, int);
typedef void* (*CHARAENVIRONMENTMAPPING)(OBJECT* lpObject, int nTexture);
typedef void* (*CHARAPLASMA)(OBJECT* lpObject, int, int, int, int);
typedef void* (*CHARAWINDCIRCLE)(MATRIX* lpmatWorld, int);
typedef void* (*CHARASEPIA)(int nColorR, int nColorG, int nColorB);
typedef void* (*CHARAMETALGEARLASER)(MATRIX* lpmatWorld);
typedef void* (*CHARAUNSHAPEVIEW)(int nName, int nMap);
typedef void* (*CHARAGUSMASK)();
typedef void* (*CHARAURINATIONCIRCLE)(SVECTOR* lpsvectMove, int nType, int nSize, int nSpeed);
typedef void* (*CHARAPLASMA2)();
typedef void* (*CHARABLUR)(int, int, int);
typedef void (*CHARASTEAMSMOKE)();
typedef void (*CHARASTEAMSMOKE2)();
typedef void* (*CHARAMONOTONE)(void);
typedef void* (*CHARARIFLESIGHT)();
typedef void* (*CHARABLACKSMOKE)();
typedef void* (*CHARAURINATIONCIRCLE2)(SVECTOR* lpsvectMove, int nType, int nSize, int nSpeed);
typedef void* (*CHARASIGHT)();
typedef void* (*CHARANINJASWORD)(MATRIX* lpmatWorld);
typedef void* (*CHARASUBMARINEROOM)(void);
typedef void* (*CHARABLACKSMOKE2)(SVECTOR* lpsvectMove, SVECTOR* lpsvectSpeed, int nIndex, int nScript);
typedef void* (*CHARABLASTLINE)(int, int, int, SVECTOR* lpsvectMove, SVECTOR*);
typedef void* (*CHARASMOKELINE)(int, int, int, SVECTOR* lpsvectMove, SVECTOR*, SVECTOR*, char nColorR, char nColorG, char nColorB);
typedef void* (*CHARASHELLSMOKE)(int nType, SVECTOR* lpsvectMove, SVECTOR* lpsvectRotate);
typedef void* (*CHARACATERPILLERSMOKE)(SVECTOR* svectRotate, SVECTOR* svectMove);
typedef void* (*CHARACROWEYE)();
typedef void* (*CHARAOCEROTTEBULLETFIRE)(MATRIX* lpmatWorld);
typedef void* (*CHARAOCEROTTEBULLETSMOKE)(SVECTOR* lpsvectMove);
typedef void* (*CHARAENVIRONMENTLIGHT)(int nName, int nFadeTime, SVECTOR* lpsvectFrom, SVECTOR* lpsvectTo, int abr, int nTime);
typedef void (*CHARAENVIRONMENTLIGHT2)(void);
typedef void* (*CHARACRASHSMOKE)(SVECTOR* lpsvectMove, SVECTOR* lpsvectRotate, int nSpeed, int nNum, int nType, int nMode, u_char nColorR, u_char nColorG, u_char nColorB);
typedef void* (*CHARACELOFAN)();
typedef void (*CHARAINVERSLIGHT)(SVECTOR *lpsvectMove);
typedef void (*CHARASPACK)(MATRIX* lpmatWorld);
typedef void* (*CHARASPACK2)(MATRIX* lpmatWorld, int);
typedef void* (*CHARASTEAMEXPLOSION)();
typedef void* (*CHARAINVERSLIGHT2)(SVECTOR* svectMove, int, int, int, int nColorR, int nColorG, int nColorB, int, int);
typedef void* (*CHARACELOFAN2)();
typedef void* (*CHARANINJALASER)(void*, int nSize, int nTime);
typedef void* (*CHARAGUSEFFECT)(SVECTOR*, int, int);
typedef void* (*CHARASUBMARINEWATER)(OBJECT* lpObject, SVECTOR* lpsvectRotate);
typedef void* (*CHARAGHOST)(void);
typedef void* (*CHARAFAMASLIGHT)(MATRIX* lpmatWorld);
typedef void* (*CHARAHUMANSHADOW)();
typedef void* (*CHARABLOODHAZARD)(MATRIX* lpWorld, int nWidth, int nHeight, int nSize, int nLength);
typedef void* (*CHARABLOODDRIP)(SVECTOR* lpsvectPos, int nSize, int nSpeed);
typedef void* (*CHARANINJAGROUND)();
typedef void (*CHARABOMBLIGHT)(SVECTOR* lpsvectPos);
typedef void* (*CHARAMGCROOMDISPLAY)(void);
typedef void* (*CHARATEXT2)(int nX, int nY, int nTimer, int nReload, int nTex1, int nTex2);

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif  /* _INC_DEMO_ */
