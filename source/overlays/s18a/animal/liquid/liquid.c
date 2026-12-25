#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

int s18a_dword_800C3290 = 0x800E2C48;
int s18a_dword_800C3294 = 0x1F9F6F10;
int s18a_dword_800C3298 = 0x00007FDF;
int s18a_dword_800C329C = 0x000000FF;
int s18a_dword_800C32A0 = 0x05DC00C8;
int s18a_dword_800C32A4 = 0x000000C8;
int s18a_dword_800C32A8 = 0x00000000;
int s18a_dword_800C32AC = 0x0000FC18;

int SECTION(".bss") s18a_dword_800E3ECC;
int SECTION(".bss") s18a_dword_800E3ED0;
int SECTION(".bss") s18a_dword_800E3ED4;
int SECTION(".bss") s18a_dword_800E3ED8;
int SECTION(".bss") s18a_dword_800E3EDC;

const char s18a_aLIQUID_800E2C48[] = "LIQUID";
const int s18a_dword_800E2C50 = 0x800C5D14;
const int s18a_dword_800E2C54 = 0x800C5D24;
const int s18a_dword_800E2C58 = 0x800C5D3C;
const int s18a_dword_800E2C5C = 0x800C5D4C;
const int s18a_dword_800E2C60 = 0x800C5D5C;
const int s18a_dword_800E2C64 = 0x800C5D7C;
const int s18a_dword_800E2C68 = 0x800C5D98;
const char s18a_dword_800E2C6C[] = {0x0, 0x0, 0x0, 0x0};
const int s18a_dword_800E2C70 = 0x800C5E60;
const int s18a_dword_800E2C74 = 0x800C5E70;
const int s18a_dword_800E2C78 = 0x800C5E80;
const int s18a_dword_800E2C7C = 0x800C5E90;
const int s18a_dword_800E2C80 = 0x800C5EA0;
const int s18a_dword_800E2C84 = 0x800C5EB0;
const int s18a_dword_800E2C88 = 0x800C5EC0;
const int s18a_dword_800E2C8C = 0x800C5ED0;
const int s18a_dword_800E2C90 = 0x800C5EE0;
const int s18a_dword_800E2C94 = 0x800C5EF0;
const int s18a_dword_800E2C98 = 0x800C5F00;
const char s18a_aNumd_800E2C9C[] = "@@@@ num=%d \n";
const char s18a_aErrErrErrSoundBuffOver_800E2CAC[] = "Err Err Err Sound Buff Over !!\n";
const char s18a_aPunchdamaged_800E2CCC[] = " punch damage=%d \n";
const char s18a_aKickdamaged_800E2CE0[] = " kick damage=%d \n";
const char s18a_aThroughdamaged_800E2CF4[] = " through damage=%d \n";
const char s18a_aOkiagaridamaged_800E2D0C[] = " okiagari damage=%d \n";
const char s18a_aFumitukedamaged_800E2D24[] = " fumituke damage=%d \n";
const char s18a_aTackledamaged_800E2D3C[] = " tackle damage=%d \n";
const char s18a_aLiquid_800E2D50[] = "liquid";
const char s18a_aLqd18a_800E2D58[] = "lqd_18a";
const char s18a_aBswitch_800E2D60[] = "b_switch";
const char s18a_aLiquidc_800E2D6C[] = "liquid.c";

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C5108.s")
void s18a_liquid_800C5108();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C5170.s")
void s18a_liquid_800C5170();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C51F0.s")
void s18a_liquid_800C51F0();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C5200.s")
void s18a_liquid_800C5200();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C521C.s")
void s18a_liquid_800C521C();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C526C.s")
void s18a_liquid_800C526C();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C5350.s")
void s18a_liquid_800C5350();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C54F4.s")
void s18a_liquid_800C54F4();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C5698.s")
void s18a_liquid_800C5698();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C5700.s")
void s18a_liquid_800C5700();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C5880.s")
void s18a_liquid_800C5880();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C59B0.s")
void s18a_liquid_800C59B0();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C5A34.s")
void s18a_liquid_800C5A34();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C5AEC.s")
void s18a_liquid_800C5AEC();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C5BCC.s")
void s18a_liquid_800C5BCC();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C5C4C.s")
void s18a_liquid_800C5C4C();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C5E20.s")
void s18a_liquid_800C5E20();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C5F18.s")
void s18a_liquid_800C5F18();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C6204.s")
void s18a_liquid_800C6204();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C62A4.s")
void s18a_liquid_800C62A4();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C6348.s")
void s18a_liquid_800C6348();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C63A0.s")
void s18a_liquid_800C63A0();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C6414.s")
void s18a_liquid_800C6414();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C646C.s")
void s18a_liquid_800C646C();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C65DC.s")
void s18a_liquid_800C65DC();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C67A0.s")
void s18a_liquid_800C67A0();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C6808.s")
void s18a_liquid_800C6808();

#pragma INCLUDE_ASM("asm/overlays/s18a/s18a_liquid_800C6948.s")
void s18a_liquid_800C6948();
