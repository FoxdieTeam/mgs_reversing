#include "mgstype.h"
#include "game.h"

#define __S19B_OVERLAY6_C__
#include "overlays/s19b/takabe/jeep_system.h"

const char s19b_dword_800DDD7C[] = {0x0, 0x8, 0x0, 0x0};
const char s19b_dword_800DDD80[] = {0x0, 0x8, 0x0, 0x0};
const char s19b_dword_800DDD84[] = {0x0, 0x8, 0x0, 0x0};
const char s19b_dword_800DDD88[] = {0x0, 0x0, 0x0, 0x0};
const char s19b_aJeepc_800DDD8C[] = "jeep.c";

int SECTION(".bss") s19b_dword_800DE648;
int SECTION(".bss") s19b_dword_800DE64C;
int SECTION(".bss") s19b_dword_800DE650;
int SECTION(".bss") s19b_dword_800DE654;

JEEP_SYSTEM SECTION(".bss") Takabe_JeepSystem;

int SECTION(".bss") s19b_dword_800DE7C4;
