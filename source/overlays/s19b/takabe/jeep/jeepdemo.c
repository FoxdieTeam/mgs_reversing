#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "takabe/cinema.h"
#include "overlays/s19b/takabe/jeep.h"

typedef struct _Work
{
    GV_ACT actor;
    char   pad1[0x20];
    void  *field_40;
    void  *field_44;
    char   pad2[0x4C - 0x44 - sizeof(void *)];
    int    field_4C;
} Work;

typedef struct _JlampState
{
    SVECTOR field_0;
    int     field_8;
    int     field_C;
    int     field_10;
    int     field_14;
    int     field_18;
} JlampState;

extern JlampState s19b_dword_800DE5C8;
extern int s19b_dword_800DE5D0;
void s19b_jlamp_800D0C44(void);
extern SVECTOR s19b_dword_800C3760;
extern SVECTOR s19b_dword_800C3768;
extern SVECTOR s19b_dword_800C3770;
extern int s19b_dword_800DE5B8;
void *NewBlurSet();
void s19b_jlamp_800D0FE4(int arg0);

void s19b_jlamp_800D0648(SVECTOR *from, SVECTOR *to, SVECTOR *ang, int *len)
{
    SVECTOR diff;

    GV_SubVec3(to, from, &diff);
    *len = GV_VecLen3(&diff);

    ang->vz = 0;
    ang->vy = GV_VecDir2(&diff);
    ang->vx = ratan2(-diff.vy, SquareRoot0(diff.vx * diff.vx + diff.vz * diff.vz));
}

void s19b_jlamp_800D06E0(Work *work)
{
    NewCinemaScreen(300, 0);
    work->field_44 = &Takabe_JeepSystem.field_128;
    Takabe_JeepSystem.field_54 |= 0x10000000;
}

extern void Voicesys_800CE2D0(void);

void s19b_jlamp_800D072C(Work *work)
{
    Takabe_JeepSystem.field_4C |= 0x10000;
    work->field_40 = &Takabe_JeepSystem.field_140;
    Takabe_JeepSystem.field_150 = *Takabe_JeepSystem.field_6C;
    Takabe_JeepSystem.field_154 = s19b_dword_800C3760;
    work->field_44 = &Takabe_JeepSystem.field_148;
    Takabe_JeepSystem.field_15C = *Takabe_JeepSystem.field_70;
    Takabe_JeepSystem.field_160 = s19b_dword_800C3768;
    GM_SeSet(NULL, 0xC4);
}
void s19b_jlamp_800D07EC(Work *work)
{
    Voicesys_800CE2D0();
    work->field_44 = &Takabe_JeepSystem.field_138;
    work->field_40 = &Takabe_JeepSystem.field_140;
    Takabe_JeepSystem.field_150 = *Takabe_JeepSystem.field_70;
    Takabe_JeepSystem.field_154 = s19b_dword_800C3770;
    s19b_dword_800DE5B8 = (int)NewBlurSet(0, 0, 0);
    s19b_jlamp_800D0FE4(1);
}

void s19b_jlamp_800D087C(void)
{
    GV_DestroyActorQuick((GV_ACT *)s19b_dword_800DE5B8);
    Takabe_JeepSystem.field_4C = (Takabe_JeepSystem.field_4C & ~0x10000) | 0x20000;
}
void s19b_jlamp_800D08C8(Work *work)
{
    work->field_44 = &Takabe_JeepSystem.field_128;
    Voicesys_800CE2D0();
}
void s19b_jlamp_800D08F0(void)
{
    GM_GameStatus &= ~0x40000000;
    Takabe_JeepSystem.field_54 &= ~0x10000000;
}
void s19b_jlamp_800D0928(Work *work)
{
    work->field_44 = &Takabe_JeepSystem.field_130;
    Takabe_JeepSystem.field_4C |= 0x40000;
}
void s19b_jlamp_800D094C(void)
{
    NewCinemaScreen(270, 0);
}

void s19b_jlamp_800D0970(void)
{
    Voicesys_800CE2D0();
}
void s19b_jlamp_800D0990(Work *work)
{
    work->field_44 = &Takabe_JeepSystem.field_138;
    Voicesys_800CE2D0();
}
void s19b_jlamp_800D09B8(Work *work)
{
    work->field_44 = NULL;
    Takabe_JeepSystem.field_4C &= ~0x40000;
}
void s19b_jlamp_800D09DC(void)
{
    GM_SeSet(NULL, 0xB5);
    GM_SetSound(SNG_FOUTS_S, 0);
    GM_SetSound(SE_JOUCHUU_OFF, 0);
}
#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jlamp_800D0A20.s")
#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jlamp_800D0ABC.s")
#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jlamp_800D0C44.s")
void s19b_jlamp_800D0CE0(void)
{
    JlampState *state;

    state = &s19b_dword_800DE5C8;
    state->field_0.vx = 0;
    state->field_0.vy = 1500;
    state->field_0.vz = 2000;
    state->field_C = 2000;
    state->field_8 = 0;
    state->field_10 = 1500;
    state->field_14 = 0;
    state->field_18 = 0;
    GM_SetCameraCallbackFunc(1, s19b_jlamp_800D0C44);
}

#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jlamp_800D0D40.s")

void s19b_jlamp_800D0FE4(int arg0)
{
    s19b_dword_800DE5D0 = arg0;
}
