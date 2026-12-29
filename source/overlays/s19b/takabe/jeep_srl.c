#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"

#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

typedef struct _Work {
    GV_ACT work;
    char   pad1[0xC30];
    int    field_C50;
    int    field_C54;
    short *field_C58;
    char   pad2[0x14];
    int    field_C70;
    int    field_C74;
    char   pad3[0xC];
} Work;

/*---------------------------------------------------------------------------*/

extern void *NewJeepGate( int, SVECTOR *, int );
extern void *NewJeepGlass( int, SVECTOR *, int );
extern void *NewJeepLamp( SVECTOR *, int, int );
extern void *NewJeep2( int, int );

extern int s19b_dword_800C354C;

const char s19b_aLightoverjeepsrlc_800DDC94[] = "<<<<< light over !!!!!!!(jeep.srl.c) >>>>>\n";
const char s19b_aMaxlightd_800DDCC0[] = "max light:%d\n";
const char s19b_aJsnake_800DDCD0[] = "j_snake";

/*---------------------------------------------------------------------------*/

#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jeep_srl_800CD638.s")

void s19b_jeep_srl_800CD790(Work *work)
{
    short *p = (short *)&s19b_dword_800C354C;
    work->field_C58 = p;
    work->field_C50 = p[1];
    work->field_C54 = p[6];
}

#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jeep_srl_800CD7B4.s")

#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jeep_srl_800CDAA4.s")
void s19b_jeep_srl_800CDAA4(Work *work);

#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jeep_srl_800CDF48.s")
void s19b_jeep_srl_800CDF48(Work *work);

#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jeep_srl_800CE020.s")
int s19b_jeep_srl_800CE020(Work *work, int name, int where);

/*---------------------------------------------------------------------------*/

void *NewJeepScroll( int name, int where )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_PREV, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, s19b_jeep_srl_800CDAA4, s19b_jeep_srl_800CDF48, "jeep_srl.c" );
        if ( s19b_jeep_srl_800CE020( work, name, where ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}

/*---------------------------------------------------------------------------*/

#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jeep_gls_800CE400.s")
#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jeep_gls_800CE52C.s")

void s19b_jeep_gls_800CE5F8(DG_OBJS *objs)
{
    DG_DequeueObjs(objs);
    objs->objs[0].rgbs = NULL;
    DG_FreeObjs(objs);
}

#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jeep_gls_800CE628.s")

void s19b_jeep_gls_800CE83C(SVECTOR *src, SVECTOR *dst)
{
    dst[0].vx  = src->vx;
    dst[0].vz  = src->vy;
    dst[0].vy  = src->vz;
    dst[0].pad = src->pad;
    src++;
    dst[1].vx  = src->vx;
    dst[1].vz  = src->vy;
    dst[1].vy  = src->vz;
    dst[1].pad = src->pad;
    HZD_SetDynamicSegment((HZD_SEG *)dst, (HZD_SEG *)dst);
}

void s19b_jeep_gls_800CE8B8(SVECTOR *src, SVECTOR *dst)
{
    dst->vx = src->vx;
    dst->vy = src->vz;
    dst->vz = src->vy;
}

#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jeep_gls_800CE8DC.s")
#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jeep_gls_800CEB2C.s")
#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jeep_gls_800CEC24.s")
#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_jeep_gls_800CEDFC.s")

void s19b_jeep_gls_800CEE7C(Work *work, int arg1, SVECTOR *pos)
{
    GCL_ARGS args;
    SVECTOR  diff;
    int      state;
    int      proc_id;
    
    Takabe_JeepSystem.field_38 = *pos;
    state = Takabe_JeepSystem.field_40;

    GV_SubVec3(pos, &Takabe_JeepSystem.pos, &diff);

    if (state == 2)
    {
        Takabe_JeepSystem.field_7C = 0;

        NewJeepGate(1, &diff, 0);
        NewJeepGate(1, &diff, 1);
        NewJeepGlass(2, &diff, 0);
        NewJeepGlass(2, &diff, 1);

        proc_id = work->field_C70;
        if (proc_id)
        {
            args.argc = 0;
            args.argv = NULL;
            GCL_ExecProc(proc_id, &args);
        }
    }
    else if (state == 4)
    {
        Takabe_JeepSystem.field_7C = 0;

        NewJeepGate(1, &diff, 0);
        NewJeepGate(1, &diff, 1);
        NewJeepGlass(2, &diff, 0);
        NewJeepGlass(2, &diff, 1);

        proc_id = work->field_C74;
        if (proc_id)
        {
            args.argc = 0;
            args.argv = NULL;
            GCL_ExecProc(proc_id, &args);
        }
    }
    else if (state == 5)
    {
        NewJeep2(GV_StrCode("j_liquid"), GM_CurrentMap);
    }
}

void s19b_jeep_gls_800CEFE4(Work *work, int disable)
{
    SVECTOR diff;
    SVECTOR pos;

    GV_SubVec3(&Takabe_JeepSystem.field_38, &Takabe_JeepSystem.pos, &diff);

    if (disable == 0)
    {
        pos.vx = diff.vx + 1562;
        pos.vy = diff.vy + 1815;
        pos.vz = diff.vz - 500;
        NewJeepLamp(&pos, PCX_JEEP_BONBORI_ADD, 0);

        pos.vx = diff.vx - 1562;
        pos.vy = diff.vy + 1815;
        pos.vz = diff.vz - 500;
        NewJeepLamp(&pos, PCX_JEEP_BONBORI_ADD, 0);
    }
}

void s19b_jeep_gls_800CF088(void)
{
    GV_ZeroMemory(&Takabe_JeepSystem, sizeof(Takabe_JeepSystem));
}
