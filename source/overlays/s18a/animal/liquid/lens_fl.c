#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

const char s18a_aRefrection6_800E38E0[] = "refrection6";
const char s18a_aLensflc_800E38EC[] = "lens_fl.c";

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_lens_fl_800D1CCC.s")
void s18a_lens_fl_800D1CCC();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_lens_fl_800D1D3C.s")
void s18a_lens_fl_800D1D3C();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_lens_fl_800D1DB8.s")
void s18a_lens_fl_800D1DB8();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_lens_fl_800D1F30.s")
void s18a_lens_fl_800D1F30();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_lens_fl_800D1FA4.s")
void s18a_lens_fl_800D1FA4();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_lens_fl_800D1FC4.s")
void s18a_lens_fl_800D1FC4();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_lens_fl_800D2250.s")
void s18a_lens_fl_800D2250();
