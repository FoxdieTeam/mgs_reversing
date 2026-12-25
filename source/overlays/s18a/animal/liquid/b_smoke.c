#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

const char s18a_aBsmokec_800E3340[] = "b_smoke.c";

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_b_smoke_800D0F24.s")
void s18a_b_smoke_800D0F24();

void s18a_b_smoke_800D0FC4(void)
{
}

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_b_smoke_800D0FCC.s")
void s18a_b_smoke_800D0FCC();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_b_smoke_800D102C.s")
void s18a_b_smoke_800D102C();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_b_smoke_800D10E4.s")
void s18a_b_smoke_800D10E4();
