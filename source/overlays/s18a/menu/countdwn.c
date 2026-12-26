#pragma INCLUDE_ASM_REMAP("asm/overlays/s19b/s19b_countdwn_", "asm/overlays/s18a/s18a_countdwn_", 0x2F4C)

#define s19b_countdwn_800C3C90 s18a_countdwn_800C6BDC

#include "overlays/s19b/menu/countdwn.c"

u_char s18a_dword_800C3314[] = {0x01, 0x32, 0x43, 0x01};
