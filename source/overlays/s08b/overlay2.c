#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

typedef struct _NinjaRouteLink
{
    u_char      node;
    signed char next[3];
} NinjaRouteLink;

extern const char s08b_aNinja_800E3714[];

void s08b_bunsin2_800CD614();
void s08b_bunsin2_800CD690();
void s08b_bunsin2_800CD770();
void s08b_bunsin2_800CD808();
void s08b_bunsin2_800CD87C();
void s08b_bunsin2_800CD8D8();

MENU_BAR_CONF s08b_dword_800C3380 = {s08b_aNinja_800E3714, {0x10, 0x6F, 0x9F}, {0x1F, 0xDF, 0x7F}, 0};
int s08b_dword_800C338C = 255; /* life shown by the life bar */

SVECTOR s08b_dword_800C3390 = {300, 1500, 300, 0};  /* target size */
SVECTOR s08b_dword_800C3398 = {0, 0, -1000, 0};    /* power target offset */

/* motion indices */
short s08b_dword_800C33A0[40] = {
     0,  2, 18, 10, 40,  3,  4,  5,  1,  0, 11, 12, 19, 20, 21, 22, 34, 30, 23, 24,
    27, 28, 43, 13, 14, 15, 25, 26, 35, 36, 37, 38, 32, 33, 39, 25, 41, 42, 44, 45
};

SVECTOR s08b_dword_800C33F0 = {0, 0, 0, 0};
SVECTOR s08b_dword_800C33F8 = {0, 0, 100, 0};
SVECTOR s08b_dword_800C3400 = {-1024, 0, 0, 0};
SVECTOR s08b_dword_800C3408 = {0, 0, 100, 0};
SVECTOR s08b_dword_800C3410 = {-1024, 0, 0, 0};

void (*s08b_dword_800C3418[])() = {
    s08b_bunsin2_800CD614,
    s08b_bunsin2_800CD690,
    s08b_bunsin2_800CD770,
    s08b_bunsin2_800CD808,
    s08b_bunsin2_800CD87C,
    s08b_bunsin2_800CD8D8
};

SVECTOR s08b_dword_800C3430 = {5, -500, 80, 0};

int s08b_dword_800C3438 = 0;
int s08b_dword_800C343C = 0;
int s08b_dword_800C3440 = 0;
int s08b_dword_800C3444 = 0;
int s08b_dword_800C3448 = 0;
int s08b_dword_800C344C = 0;
int s08b_dword_800C3450 = 0;
int s08b_dword_800C3454 = 18;

SVECTOR s08b_dword_800C3458 = {2000, 1000, 0, 0};

SVECTOR s08b_dword_800C3460[6] = {
    {4000, 1000, 6000, 0}, {-8000, 1000, -4000, 0}, {6200, 1000, 0, 0},
    {2000, 1000, 0, 0}, {-2500, 1000, 0, 0}, {-11000, 1000, -2250, 0}
};

SVECTOR s08b_dword_800C3490[4] = {
    {-7000, 1000, 500, 0}, {3500, 1000, -500, 0}, {3500, 1000, 6000, 0}, {-7000, 1000, 6000, 0}
};

SVECTOR s08b_dword_800C34B0[4] = {
    {-1000, 1000, 2000, 0}, {4000, 1000, 6500, 0}, {-5500, 1000, -1500, 0}, {3000, 1000, -2500, 0}
};

SVECTOR s08b_dword_800C34D0[5] = {
    {-6000, 1000, -1500, 0}, {2000, 1000, -1500, 0}, {-1500, 1000, 3000, 0},
    {-7000, 1000, 5500, 0}, {4000, 1000, 4500, 0}
};

SVECTOR s08b_dword_800C34F8[3] = {
    {-4500, 1000, -2000, 0}, {0, 1000, 2000, 0}, {1000, 1000, -2000, 0}
};

short s08b_dword_800C3510[2][2] = {{10, 16}, {13, 45}};

/* route graph: node followed by up to three neighbours (-1: none) */
NinjaRouteLink s08b_dword_800C3518[20] = {
    { 0, {10, 23, 30}}, { 2, { 5, 34, -1}}, { 4, { 6, 14, -1}}, { 5, { 2, 34, -1}},
    { 6, { 4, 14, -1}}, { 8, {12, 33, 35}}, {10, { 0, 23, 30}}, {12, { 8, 33, 35}},
    {14, { 4,  6, -1}}, {16, {18, 28, -1}}, {18, {16, 28, -1}}, {23, { 0, 10, 30}},
    {28, {16, 18, -1}}, {29, {31, 32, -1}}, {30, { 0, 10, 23}}, {31, {29, 32, -1}},
    {32, {29, 31, -1}}, {33, { 8, 12, 35}}, {34, { 2,  5, -1}}, {35, { 8, 12, 33}}
};

SVECTOR s08b_dword_800C3568[4] = {
    {4000, 1000, 6000, 0}, {3000, 1000, -1000, 0}, {-7500, 1000, 6500, 0}, {-7500, 1000, -1500, 0}
};

int     s08b_dword_800C3588 = 0;
SVECTOR s08b_dword_800C358C = {-2000, 2000, -1250, 0};
int     s08b_dword_800C3594 = 74;

const char s08b_aNinja_800E3714[] = "NINJA";

CONTROL *SECTION(".bss") s08b_dword_800E4314; /* ninja control */
int     *SECTION(".bss") s08b_dword_800E4318;
void    *SECTION(".bss") s08b_dword_800E431C; /* ninja Work */
int SECTION(".bss") s08b_dword_800E4320;
int SECTION(".bss") s08b_dword_800E4324;
int SECTION(".bss") s08b_dword_800E4328;
int SECTION(".bss") s08b_dword_800E432C;
int SECTION(".bss") s08b_dword_800E4330;
int SECTION(".bss") s08b_dword_800E4334[3];
int SECTION(".bss") s08b_dword_800E4340;
