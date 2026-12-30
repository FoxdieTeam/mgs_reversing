#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "takabe/cinema.h"
#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

typedef struct _Work {
    GV_ACT actor;
    char   pad1[0x20];
    void  *field_40;
    void  *field_44;
    char   pad2[0x4];
    int    field_4C;
} Work;

typedef struct _JlampState {
    SVECTOR field_0;
    int     field_8;
    int     field_C;
    int     field_10;
    int     field_14;
    int     field_18;
    SVECTOR field_1C;
} JlampState;

/*---------------------------------------------------------------------------*/

extern void *NewBlurSet();
extern void Voicesys_800CE2D0( void );
extern void *NewDemoCamera( DEMOCAMKEY * );
extern void s19b_jlamp_800D0FE4( int );
extern void s19b_jlamp_800D0C44( void );
extern void s19b_jeep_gls_800CEC24( int, SVECTOR * );
extern int s19b_jeep_mrl_800D39B4( SVECTOR * );

extern DEMOCAMKEY s19b_dword_800C3778;
extern DEMOCAMKEY s19b_dword_800C38D0;

extern char s19b_dword_800C3898[];
extern char s19b_dword_800C3950[];

extern JlampState s19b_dword_800DE5C8;
extern int s19b_dword_800DE5D0;
extern SVECTOR s19b_dword_800C3760;
extern SVECTOR s19b_dword_800C3768;
extern SVECTOR s19b_dword_800C3770;
extern void *s19b_dword_800DE5B8;

/*---------------------------------------------------------------------------*/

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
    s19b_dword_800DE5B8 = NewBlurSet(0, 0, 0);
    s19b_jlamp_800D0FE4(1);
}

void s19b_jlamp_800D087C(void)
{
    GV_DestroyActorQuick(s19b_dword_800DE5B8);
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

void s19b_jlamp_800D0A20( int arg0 )
{
    if ( GM_GameOverTimer == 0 && Takabe_JeepSystem.democam == NULL )
    {
        if ( arg0 == 0 )
        {
            Takabe_JeepSystem.democam = NewDemoCamera( &s19b_dword_800C3778 );
            Takabe_JeepSystem.democam->field_94 = &s19b_dword_800C3898;
            GV_DemoPadStatus[ 0 ] = 0;
            GM_GameStatus |= STATE_PADDEMO;
        }
        else if ( arg0 == 1 )
        {
            Takabe_JeepSystem.democam = NewDemoCamera( &s19b_dword_800C38D0 );
            Takabe_JeepSystem.democam->field_94 = &s19b_dword_800C3950;
            GV_DemoPadStatus[ 0 ] = 0;
            GM_GameStatus |= STATE_PADDEMO;
        }
    }
}

#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jlamp_800D0ABC.s")
void s19b_jlamp_800D0ABC(void);

void s19b_jlamp_800D0C44(void)
{
    GV_NearExp4V( &GM_Camera.position, &s19b_dword_800DE5C8.field_0, 3 );

    if ( s19b_dword_800DE5C8.field_18 == 0 )
    {
        GM_Camera.target = GM_SnakeCamera.target;
        GV_NearExp4V( &GM_Camera.target, &GM_SnakeCamera.position, 3 );
    }
    else
    {
        GV_NearExp4V( &GM_Camera.target, &s19b_dword_800DE5C8.field_1C, 3 );
    }

    GM_Camera.type = 0;
    s19b_jlamp_800D0ABC();
}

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

void s19b_jlamp_800D0D40(void)
{
    SVECTOR sp10;
    SVECTOR sp18;
    SVECTOR sp20;
    SVECTOR sp28;

    switch (s19b_dword_800DE5C8.field_8)
    {
    case 0:
        s19b_dword_800DE5C8.field_C = GV_NearExp4(s19b_dword_800DE5C8.field_C, 2000);
        break;
    case 1:
        s19b_dword_800DE5C8.field_C = GV_NearExp4(s19b_dword_800DE5C8.field_C, -2000);
        break;
    case 2:
        s19b_dword_800DE5C8.field_C = GV_NearExp4(s19b_dword_800DE5C8.field_C, 2000);
        break;
    }

    switch (s19b_dword_800DE5C8.field_8)
    {
    case 3:
        sp20 = (SVECTOR){ -540, 1214, -963 };
        sp28 = (SVECTOR){ 428, 597, 1718 };
        s19b_dword_800DE5C8.field_0 = sp20;
        s19b_dword_800DE5C8.field_1C = sp28;
        s19b_dword_800DE5C8.field_18 = 1;
        s19b_jlamp_800D0648(&s19b_dword_800DE5C8.field_0, &s19b_dword_800DE5C8.field_1C, &GM_SnakeCamera.rotate, &GM_SnakeCamera.track);
        break;
    case 4:
        sp20 = (SVECTOR){ -689, 990, -431 };
        sp28 = (SVECTOR){ 459, 879, 59 };
        s19b_dword_800DE5C8.field_0 = sp20;
        s19b_dword_800DE5C8.field_1C = sp28;
        s19b_dword_800DE5C8.field_18 = 1;
        s19b_jlamp_800D0648(&s19b_dword_800DE5C8.field_0, &s19b_dword_800DE5C8.field_1C, &GM_SnakeCamera.rotate, &GM_SnakeCamera.track);
        break;
    default:
        s19b_jeep_gls_800CEC24( Takabe_JeepSystem.control->mov.vz + s19b_dword_800DE5C8.field_C, &sp10);
        s19b_dword_800DE5C8.field_10 = GV_NearSpeed(s19b_dword_800DE5C8.field_10, 1500, 100);
        sp10.vy += s19b_dword_800DE5C8.field_10;
        sp10.vx += s19b_jeep_mrl_800D39B4(&sp18);
        s19b_dword_800DE5C8.field_18 = 0;
        s19b_dword_800DE5C8.field_0 = sp10;
        s19b_jlamp_800D0648(&s19b_dword_800DE5C8.field_0, &GM_SnakeCamera.position, &GM_SnakeCamera.rotate, &GM_SnakeCamera.track);
        break;
    }
}

void s19b_jlamp_800D0FE4(int arg0)
{
    s19b_dword_800DE5D0 = arg0;
}
