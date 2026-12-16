#include <stdio.h>
#include "liquid.h"
#include "linkvar.h"
#include "mts.h"
#include "libdg.h"
#include "libhzd.h"
#include "libgcl.h"
#include "game/strctrl.h"
#include "takabe/cineutil.h"

extern LiquidThinkFunc s18a_dword_800C3388[];

extern int   GetCountdownTime(void);
extern void  SetCountdownTime(int time);
extern void *NewCountdown(int time, int proc);

SVECTOR s18a_svec_800C339C[4][2] = {
    {{3125, 12000, 750, 0}, {-125, 12000, 500, 0}},
    {{3125, 12000, -750, 0}, {-125, 12000, -500, 0}},
    {{1875, 12000, 750, 0}, {5125, 12000, 500, 0}},
    {{1875, 12000, -750, 0}, {5125, 12000, -500, 0}},
};
SVECTOR s18a_svec_800C33DC[4][2] = {
    {{5125, 12000, 250, 0}, {3125, 12000, -1000, 0}},
    {{5125, 12000, -250, 0}, {3125, 12000, 1000, 0}},
    {{-125, 12000, 250, 0}, {1875, 12000, -1000, 0}},
    {{-125, 12000, -250, 0}, {1875, 12000, 1000, 0}},
};
SVECTOR s18a_svec_800C341C[4][2] = {
    {{3750, 12000, 1250, 0}, {5250, 12000, 1000, 0}},
    {{3750, 12000, -750, 0}, {5250, 12000, -1000, 0}},
    {{1000, 12000, 1250, 0}, {-500, 12000, 1000, 0}},
    {{1000, 12000, -750, 0}, {-500, 12000, -1000, 0}},
};
int s18a_dword_800C345C = 0;
int s18a_dword_800C3460 = 0;
int s18a_dword_800C3464 = 0;
int s18a_dword_800C3468[4] = {14, 15, 6, 5};
int s18a_dword_800C3478[2] = {6, 2};
int s18a_dword_800C3480 = 0;
int s18a_dword_800C3484 = 0;
int s18a_dword_800C3488 = 0;
int s18a_dword_800C348C = 0;
int s18a_dword_800C3490 = 0;
int s18a_dword_800C3494 = 0;
int s18a_dword_800C3498 = 0;
int s18a_dword_800C349C = 0;

static void s18a_l_think_800CC6DC(Work *work);
static void s18a_l_think_800CC73C(Work *work);
static void s18a_l_think_800CC76C(Work *work);
static void s18a_l_think_800CC800(Work *work);
static void s18a_l_think_800CC830(Work *work);
static void s18a_l_think_800CC8B0(Work *work, int a, int b);
static int s18a_l_think_800CC8F0(Work *work, int dist);
static int s18a_l_think_800CC96C(SVECTOR *pos);
static int s18a_l_think_800CC9E4(SVECTOR *pos);
static int s18a_l_think_800CCA20(int area, int dir);
static int s18a_l_think_800CCA88(int area, int dir);
static int s18a_l_think_800CCAE0(int area, int dir);
static int s18a_l_think_800CCB38(int area, int dir);
static int s18a_l_think_800CCB90(int area, int dir);
static int s18a_l_think_800CCBE8(int area, int dir);
static int s18a_l_think_800CCC0C(Work *work);
static SVECTOR * s18a_l_think_800CCCE0(int index, SVECTOR *pos);
static int s18a_l_think_800CCD5C(SVECTOR *pos);
static void s18a_l_think_800CCDA8(void);
static void s18a_l_think_800CCDEC(int code);
static void s18a_l_think_800CCE24(Work *work, int type);
static void s18a_l_think_800CCF48(Work *work);
static void s18a_l_think_800CD2D8(Work *work);
static int s18a_l_think_800CD4AC(Work *work);
static int s18a_l_think_800CD504(Work *work);
static int s18a_l_think_800CD544(Work *work);
static void s18a_l_think_800CD59C(Work *work);
static void s18a_l_think_800CD62C(Work *work);
static void s18a_l_think_800CD6D0(Work *work);
static void s18a_l_think_800CD758(Work *work);
static void s18a_l_think_800CD7F4(Work *work);
static void s18a_l_think_800CD8B4(Work *work);
static void s18a_l_think_800CD98C(Work *work);
static void s18a_l_think_800CDA40(Work *work);
static void s18a_l_think_800CDAF8(Work *work);
static void s18a_l_think_800CDBB8(Work *work);
static void s18a_l_think_800CDC40(Work *work);
static void s18a_l_think_800CDCD4(Work *work);
static void s18a_l_think_800CDD28(Work *work);
static void s18a_l_think_800CDD68(Work *work);
static void s18a_l_think_800CDDE0(Work *work);
static void s18a_l_think_800CDEFC(Work *work);
static void s18a_l_think_800CDFCC(Work *work);
static void s18a_l_think_800CE0F8(Work *work);
static void s18a_l_think_800CE170(Work *work);
static void s18a_l_think_800CE314(Work *work);
static void s18a_l_think_800CE3F8(Work *work);
static void s18a_l_think_800CE4CC(Work *work);
static void s18a_l_think_800CE530(Work *work);
static void s18a_l_think_800CE584(Work *work);
static void s18a_l_think_800CE634(Work *work);
static void s18a_l_think_800CE674(Work *work);
static void s18a_l_think_800CE6B4(Work *work);
static void s18a_l_think_800CE710(Work *work);
static void s18a_l_think_800CE770(Work *work);
static void s18a_l_think_800CE858(Work *work);
static void s18a_l_think_800CE93C(Work *work);
static void s18a_l_think_800CE97C(Work *work);
static void s18a_l_think_800CEA0C(Work *work);
static void s18a_l_think_800CEAEC(Work *work);
static void s18a_l_think_800CEB78(Work *work);
static void s18a_l_think_800CEBC4(Work *work);
static void s18a_l_think_800CED40(Work *work);
static void s18a_l_think_800CED80(Work *work);
static void s18a_l_think_800CEDCC(Work *work);
static void s18a_l_think_800CEE0C(Work *work);
static void s18a_l_think_800CEE58(Work *work);
static void s18a_l_think_800CEEBC(Work *work);
static void s18a_l_think_800CEF30(Work *work);
static void s18a_l_think_800CEF70(Work *work);
static void s18a_l_think_800CEFE4(Work *work);
static void s18a_l_think_800CF090(Work *work);
static void s18a_l_think_800CF0EC(Work *work);
static void s18a_l_think_800CF138(Work *work);
static void s18a_l_think_800CF184(Work *work);
static void s18a_l_think_800CF1CC(Work *work);
static void s18a_l_think_800CF214(Work *work);
static void s18a_l_think_800CF338(Work *work);
static void s18a_l_think_800CF3B0(Work *work);
static void s18a_l_think_800CF470(Work *work);
static void s18a_l_think_800CF4BC(Work *work);
static void s18a_l_think_800CF508(Work *work);
static void s18a_l_think_800CF554(Work *work);
static void s18a_l_think_800CF5DC(Work *work);
static void s18a_l_think_800CF628(Work *work);
static void s18a_l_think_800CF684(Work *work);
static void s18a_l_think_800CF6E0(Work *work);
static void s18a_l_think_800CF72C(Work *work);
static void s18a_l_think_800CF778(Work *work);
static void s18a_l_think_800CF7E4(Work *work);
static void s18a_l_think_800CF838(Work *work);
static void s18a_l_think_800CF884(Work *work);
static void s18a_l_think_800CF8F0(Work *work);
static void s18a_l_think_800CF94C(Work *work);
static void s18a_l_think_800CF998(Work *work);
static void s18a_l_think_800CF9E4(Work *work);
static void s18a_l_think_800CFA50(Work *work);
static void s18a_l_think_800CFA90(Work *work);
static void s18a_l_think_800CFAEC(Work *work);
static void s18a_l_think_800CFB48(Work *work);
static void s18a_l_think_800CFB94(Work *work);
static void s18a_l_think_800CFBE0(Work *work);
static void s18a_l_think_800CFC24(Work *work);
static void s18a_l_think_800CFC70(Work *work);
static void s18a_l_think_800CFCB4(Work *work);
static void s18a_l_think_800CFD54(Work *work);
static void s18a_l_think_800CFDDC(Work *work);
static void s18a_l_think_800CFE9C(Work *work);
static void s18a_l_think_800CFF18(Work *work);
static void s18a_l_think_800CFF48(Work *work);
static void s18a_l_think_800CFFB8(Work *work);
static void s18a_l_think_800D0028(Work *work);
static void s18a_l_think_800D00C4(Work *work);
static void s18a_l_think_800D0114(Work *work);
static void s18a_l_think_800D0164(Work *work);
static void s18a_l_think_800D01B4(Work *work);
static void s18a_l_think_800D01E4(Work *work);
static void s18a_l_think_800D0254(Work *work);
static void s18a_l_think_800D02DC(Work *work);
static void s18a_l_think_800D034C(Work *work);
static void s18a_l_think_800D03C0(Work *work);
static void s18a_l_think_800D0434(Work *work);
static void s18a_l_think_800D04E8(Work *work);
static void s18a_l_think_800D059C(Work *work);
static void s18a_l_think_800D060C(Work *work);
static void s18a_l_think_800D063C(Work *work);
static void s18a_l_think_800D066C(Work *work);
static void s18a_l_think_800D069C(Work *work);
static void s18a_l_think_800D06EC(Work *work);
static void s18a_l_think_800D07F0(Work *work);
static void s18a_l_think_800D08F4(Work *work);
static void s18a_l_think_800D09F8(Work *work);
static void s18a_l_think_800D0A8C(Work *work);
static void s18a_l_think_800D0B1C(Work *work);
static void s18a_l_think_800D0BD0(Work *work);
static void s18a_l_think_800D0C74(Work *work);
static void s18a_l_think_800D0D28(Work *work);

int s18a_l_think_800CC660(Work *work, int index)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->field_9C0[i] == NULL)
        {
            work->field_9C0[i] = s18a_dword_800C3388[index];
            return 1;
        }
    }

    return 0;
}

int s18a_l_think_800CC6A8(Work *work, LiquidThinkFunc func)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->field_9C0[i] == func)
        {
            work->field_9C0[i] = NULL;
            return 1;
        }
    }

    return 0;
}

static void s18a_l_think_800CC6DC(Work *work)
{
    int             i;
    LiquidThinkFunc f;

    for (i = 0; i < 8; i++)
    {
        f = work->field_9C0[i];
        if (f != NULL)
        {
            f(work);
        }
    }
}

static void s18a_l_think_800CC73C(Work *work)
{
    TARGET        *target = work->target;
    unsigned short flag   = target->damaged;

    work->field_9B8 = 0;
    if (flag & (TARGET_POWER | TARGET_CAPTURE))
    {
        work->field_9B8 = target->a_mode;
    }
}

static void s18a_l_think_800CC76C(Work *work)
{
    SVECTOR delta;

    GV_SubVec3(&GM_PlayerPosition, &work->control.mov, &delta);
    delta.vy = 0;
    work->field_9AC = GV_VecDir2(&delta);
    work->field_9B0 = GV_VecLen3(&delta);
}

void s18a_l_think_800CC7BC(Work *work)
{
    s18a_l_think_800CC76C(work);
    s18a_l_think_800CC73C(work);
    s18a_l_think_800D0D28(work);
    s18a_l_action_800CC2A0(work);
    s18a_l_think_800CC6DC(work);
}

static void s18a_l_think_800CC800(Work *work)
{
    work->field_970 = GM_PlayerPosition;
}

static inline SVECTOR *LiquidGetTargetPoint(Work *work)
{
    return &work->field_990[work->field_994];
}

static void s18a_l_think_800CC830(Work *work)
{
    work->field_970.vx = LiquidGetTargetPoint(work)->vx;
    work->field_970.vy = LiquidGetTargetPoint(work)->vy;
    work->field_970.vz = LiquidGetTargetPoint(work)->vz;
    printf(",x:%d y:%d z:%d \n", work->field_970.vx, work->field_970.vy, work->field_970.vz);
}

static void s18a_l_think_800CC8B0(Work *work, int a, int b)
{
    work->field_970 = s18a_svec_800C341C[a][b];
}

static int s18a_l_think_800CC8F0(Work *work, int dist)
{
    SVECTOR vec;
    int     dx, dz;

    dx = work->field_970.vx - work->control.mov.vx;
    vec.vx = dx;
    dz = work->field_970.vz - work->control.mov.vz;
    vec.vz = dz;

    if (dx > -dist && dx < dist && dz > -dist && dz < dist)
    {
        return 1;
    }
    work->field_954 = GV_VecDir2(&vec);
    return 0;
}

static int s18a_l_think_800CC96C(SVECTOR *pos)
{
    int ret;

    if (pos->vx >= 0x178 && pos->vx < 0x1117 && pos->vz > 1000 && pos->vz < -1000)
    {
        return -1;
    }

    if (pos->vx >= 0x8CB)
    {
        ret = pos->vz <= 0;
    }
    else if (pos->vz > 0)
    {
        ret = 2;
    }
    else
    {
        ret = 3;
    }
    return ret;
}

static int s18a_l_think_800CC9E4(SVECTOR *pos)
{
    int ret;

    ret = 4;
    if (pos->vz < 0x8CB)
    {
        if (pos->vx >= 0x8CB)
        {
            ret = pos->vz <= 0;
        }
        else if (pos->vz > 0)
        {
            ret = 2;
        }
        else
        {
            ret = 3;
        }
    }
    return ret;
}

static int s18a_l_think_800CCA20(int area, int dir)
{
    int ret;

    ret = 0;
    switch (area)
    {
    case 0:
        if (dir > 0x200 && dir < 0xA00)
        {
            ret = 1;
        }
        else
        {
            ret = 0;
        }
        break;
    case 1:
        if (dir > 0x600 && dir < 0xE00)
        {
            ret = 1;
        }
        else
        {
            ret = 0;
        }
        break;
    case 2:
        if (dir > 0x600 && dir < 0xE00)
        {
            ret = 0;
        }
        else
        {
            ret = 1;
        }
        break;
    case 3:
        if (dir > 0x200 && dir < 0xA00)
        {
            ret = 0;
        }
        else
        {
            ret = 1;
        }
        break;
    case 4:
        ret = dir < 0x800;
        break;
    }
    return ret;
}

static int s18a_l_think_800CCA88(int area, int dir)
{
    int ret;

    ret = 2;
    switch (area)
    {
    case 0:
        if (!(dir > 0x200 && dir < 0xA00))
        {
            ret = 1;
            break;
        }
    case 1:
        ret = 2;
        break;
    case 3:
        ret = 0;
        break;
    case 2:
    case 4:
        ret = 1;
        break;
    }
    return ret;
}

static int s18a_l_think_800CCAE0(int area, int dir)
{
    int ret;

    ret = 3;
    switch (area)
    {
    case 0:
        ret = 3;
        break;
    case 1:
        if (dir > 0x600 && dir < 0xE00)
        {
            ret = 0;
            break;
        }
        ret = 3;
        break;
    case 3:
        ret = 0;
        break;
    case 2:
    case 4:
        ret = 1;
        break;
    }
    return ret;
}

static int s18a_l_think_800CCB38(int area, int dir)
{
    int ret;

    ret = 3;
    switch (area)
    {
    case 1:
        ret = 2;
        break;
    case 2:
        if (dir > 0x600 && dir < 0xE00)
        {
            ret = 0;
            break;
        }
        ret = 3;
        break;
    case 3:
        ret = 0;
        break;
    case 0:
    case 4:
        ret = 3;
        break;
    }
    return ret;
}

static int s18a_l_think_800CCB90(int area, int dir)
{
    int ret;

    ret = 3;
    switch (area)
    {
    case 2:
        ret = 1;
        break;
    case 3:
        if (dir > 0x200 && dir < 0xA00)
        {
            ret = 2;
            break;
        }
        ret = 1;
        break;
    case 1:
        ret = 2;
        break;
    case 0:
    case 4:
        ret = 3;
        break;
    }
    return ret;
}

static int s18a_l_think_800CCBE8(int area, int dir)
{
    int ret;

    ret = 3;
    if (GV_Time & 1)
    {
        ret = 1;
    }
    return ret;
}

static int s18a_l_think_800CCC0C(Work *work)
{
    int mine;
    int area;
    int ret;

    mine = s18a_l_think_800CC9E4(&work->control.mov);
    area = s18a_l_think_800CC9E4(&GM_PlayerPosition);
    ret = area;

    switch (mine)
    {
    case 0:
        ret = s18a_l_think_800CCA88(area, work->field_9AC);
        break;
    case 1:
        ret = s18a_l_think_800CCAE0(area, work->field_9AC);
        break;
    case 2:
        ret = s18a_l_think_800CCB38(area, work->field_9AC);
        break;
    case 3:
        ret = s18a_l_think_800CCB90(area, work->field_9AC);
        break;
    case 4:
        ret = s18a_l_think_800CCBE8(area, work->field_9AC);
        break;
    }
    return ret;
}

static SVECTOR *s18a_l_think_800CCCE0(int index, SVECTOR *pos)
{
    int d1, d2;

    d1 = GV_DiffVec3(s18a_svec_800C339C[index], pos);
    d2 = GV_DiffVec3(s18a_svec_800C33DC[index], pos);
    if (d1 < d2)
    {
        return s18a_svec_800C339C[index];
    }
    return s18a_svec_800C33DC[index];
}

static int s18a_l_think_800CCD5C(SVECTOR *pos)
{
    int max;

    if (pos->vx < -500)
    {
        return 1;
    }
    max = 5000;
    if (pos->vx > max)
    {
        return 1;
    }
    if (pos->vz < -750)
    {
        return 1;
    }
    max = 1250;
    return pos->vz > max;
}

static void s18a_l_think_800CCDA8(void)
{
    s18a_dword_800C345C = 0;
    s18a_dword_800C3460 = 0;
    s18a_dword_800C3464 = 0;
    s18a_dword_800C3480 = 0;
    s18a_dword_800C3484 = 0;
    s18a_dword_800C3488 = 0;
    s18a_dword_800C348C = 0;
    s18a_dword_800C3490 = 0;
}

static void s18a_l_think_800CCDEC(int code)
{
    if (GM_StreamStatus() == -1)
    {
        GM_VoxStream(code, 0);
    }
}

static void s18a_l_think_800CCE24(Work *work, int type)
{
    switch (type)
    {
    case 0:
        printf(" vox chouhatu =%d \n", s18a_dword_800C345C);
        if (work->field_9BC == 0)
        {
            s18a_l_think_800CCDEC(work->sound[s18a_dword_800C3468[s18a_dword_800C345C]]);
        }
        s18a_dword_800C345C++;
        if (s18a_dword_800C345C >= 4)
        {
            s18a_dword_800C345C = 0;
        }
        break;
    case 1:
        printf(" vox saisku  =%d \n", s18a_dword_800C3460);
        if (work->field_9BC == 0)
        {
            s18a_l_think_800CCDEC(work->sound[s18a_dword_800C3478[s18a_dword_800C3460]]);
        }
        s18a_dword_800C3460++;
        if (s18a_dword_800C3460 >= 2)
        {
            s18a_dword_800C3460 = 0;
        }
        break;
    case 2:
        break;
    }
}

static void s18a_l_think_800CCF48(Work *work)
{
    short r;
    int   n;

    if (s18a_dword_800C3480 == 0)
    {
        s18a_dword_800C3484 = 0;
        s18a_dword_800C3488 = 0;
        s18a_dword_800C348C = 0;
        s18a_dword_800C3490 = 0;
    }

    if (s18a_dword_800C3484 == 0 && s18a_dword_800C3480 > 30 && GM_StreamStatus() == -1)
    {
        if (work->field_9BC == 0)
        {
            GM_VoxStream(work->sound[13], 0);
        }
        s18a_dword_800C3484++;
    }

    switch (s18a_dword_800C3488)
    {
    case 0:
        if (GM_PlayerStatus & PLAYER_ACT_ONLY)
        {
            s18a_dword_800C3488 = 1;
        }
        break;
    case 1:
        if (GM_StreamStatus() == -1)
        {
            r = work->control.mov.vy % 2;
            if (r == 0 && work->field_9BC == 0)
            {
                GM_VoxStream(work->sound[1], 0);
            }
            s18a_dword_800C3488 = 2;
        }
        else
        {
            s18a_dword_800C3488 = 2;
        }
        break;
    case 2:
        if (!(GM_PlayerStatus & PLAYER_ACT_ONLY))
        {
            s18a_dword_800C3488 = 0;
        }
        break;
    }

    switch (s18a_dword_800C348C)
    {
    case 0:
        if (GM_PlayerStatus & (PLAYER_DAMAGED | PLAYER_DOWNED))
        {
            s18a_dword_800C348C = 1;
        }
        break;
    case 1:
        if (GM_StreamStatus() == -1)
        {
            n = (short)(work->control.mov.vy % 4);
            if (work->field_9BC == 0)
            {
                switch (n)
                {
                case 0:
                    GM_VoxStream(work->sound[6], 0);
                    break;
                case 1:
                    GM_VoxStream(work->sound[2], 0);
                    break;
                }
            }
            s18a_dword_800C348C = 2;
        }
        else
        {
            s18a_dword_800C348C = 2;
        }
        break;
    case 2:
        if (!(GM_PlayerStatus & (PLAYER_DAMAGED | PLAYER_DOWNED)))
        {
            s18a_dword_800C348C = 0;
        }
        break;
    }

    if (GM_StreamStatus() == -1)
    {
        n = s18a_dword_800C3490 % 12;
        if (work->field_9BC == 0)
        {
            switch (n)
            {
            case 1:
                GM_VoxStream(work->sound[5], 0);
                s18a_dword_800C3490++;
                break;
            case 4:
                GM_VoxStream(work->sound[15], 0);
                s18a_dword_800C3490++;
                break;
            case 7:
                GM_VoxStream(work->sound[14], 0);
                s18a_dword_800C3490++;
                break;
            case 10:
                GM_VoxStream(work->sound[2], 0);
                s18a_dword_800C3490++;
                break;
            }
        }
    }

    s18a_dword_800C3480++;
}

static void s18a_l_think_800CD2D8(Work *work)
{
    int mod;

    if (s18a_dword_800C3480 == 0)
    {
        s18a_dword_800C3484 = 0;
        s18a_dword_800C3488 = 0;
        s18a_dword_800C348C = 0;
        s18a_dword_800C3490 = 0;
    }

    if (s18a_dword_800C3484 == 0 && s18a_dword_800C3480 >= 31 && GM_StreamStatus() == -1)
    {
        if (work->field_9BC == 0)
        {
            GM_VoxStream(work->sound[13], 0);
        }
        s18a_dword_800C3484++;
    }

    switch (s18a_dword_800C3488)
    {
    case 0:
        if (GM_PlayerStatus & (PLAYER_ACT_ONLY | PLAYER_DOWNED))
        {
            s18a_dword_800C3488 = 1;
        }
        break;
    case 1:
        if (GM_StreamStatus() == -1)
        {
            mod = work->control.mov.vy % 2;
            if (work->field_9BC == 0)
            {
                switch (mod)
                {
                case 0:
                    GM_VoxStream(work->sound[4], 0);
                    break;
                case 1:
                    GM_VoxStream(work->sound[7], 0);
                    break;
                }
            }
            s18a_dword_800C3488 = 2;
        }
        else
        {
            s18a_dword_800C3488 = 2;
        }
        break;
    case 2:
        if (!(GM_PlayerStatus & (PLAYER_ACT_ONLY | PLAYER_DOWNED)))
        {
            s18a_dword_800C3488 = 0;
        }
        break;
    }

    s18a_dword_800C3480++;
}

static int s18a_l_think_800CD4AC(Work *work)
{
    int mode;

    mode = work->field_9B8;
    if (mode == 3 || mode == 4 || mode == 0x24)
    {
        if (mode == 4)
        {
            work->field_99C = 0;
        }
        else
        {
            work->field_99C = 1;
        }
        work->field_960 = 4;
        work->field_964 = 0x1D;
        return 1;
    }
    return 0;
}

static int s18a_l_think_800CD504(Work *work)
{
    int mode;

    mode = work->field_9B8;
    if (mode == 3 || mode == 4 || mode == 0x24)
    {
        work->field_960 = 4;
        work->field_964 = 0x1D;
        return 1;
    }
    return 0;
}

static int s18a_l_think_800CD544(Work *work)
{
    int mode;

    mode = work->field_9B8;
    if (mode == 3 || mode == 4 || mode == 0x24)
    {
        if (mode == 4)
        {
            work->field_99C = 0;
        }
        else
        {
            work->field_99C = 1;
        }
        work->field_960 = 4;
        work->field_964 = 0x1D;
        return 1;
    }
    return 0;
}

static void s18a_l_think_800CD59C(Work *work)
{
    s18a_l_think_800CCDA8();
    if (work->field_9BE != 0)
    {
        NewCountdown(0x1518, -1);
        GM_AlertModeSet(4);
        s18a_liquid_800C5200(4);
        work->field_964 = 0x12;
        if (work->field_9E8 >= 0)
        {
            GCL_ExecProc(work->field_9E8, NULL);
        }
        DG_InvisibleObjs(work->weapon.objs);
    }
    else
    {
        work->field_964 = 1;
    }

    work->field_97C = 0;
    work->field_968 = 0;
}

static void s18a_l_think_800CD62C(Work *work)
{
    work->field_950 = 6;
    GM_GameStatus |= STATE_PADRELEASE;
    work->field_954 = work->field_9AC;
    if (work->field_968 == 0)
    {
        OpenCinemaScreen(1, 60000);
        GM_VoxStream(work->sound[16], 0x40000000);
        NewCountdown(0x1518, -1);
    }
    SetCountdownTime(0x1518);
    if (work->field_968 >= 31)
    {
        work->field_964 = 2;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

static void s18a_l_think_800CD6D0(Work *work)
{
    if (work->field_968 == 0)
    {
        work->field_950 = 1;
    }
    if (work->field_968 < 54)
    {
        SetCountdownTime(0x1518);
    }
    if (work->field_968 >= 71)
    {
        work->field_950 = 6;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

static void s18a_l_think_800CD758(Work *work)
{
    work->field_950 = 6;
    work->field_954 = work->field_9AC;
    if (work->field_968 > 0 && GM_StreamStatus() == 1)
    {
        GM_StreamPlayStart();
    }
    if (work->field_968 >= 101 && GM_StreamStatus() == -1)
    {
        work->field_964 = 4;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_968++;
}

static void s18a_l_think_800CD7F4(Work *work)
{
    work->field_950 = 6;
    work->field_954 = work->field_9AC;
    if (work->field_968 == 0)
    {
        if (GM_StreamStatus() == -1)
        {
            GM_VoxStream(work->sound[17], 0x40000000);
        }
        s18a_liquid_800C5200(1);
    }
    if (work->field_968 == 60)
    {
        GM_StreamPlayStart();
    }
    if (work->field_968 >= 201 && GM_StreamStatus() == -1)
    {
        work->field_964 = 5;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_968++;
}

static void s18a_l_think_800CD8B4(Work *work)
{
    work->field_954 = work->field_9AC;
    if (work->field_968 == 0)
    {
        if (GM_StreamStatus() == -1)
        {
            GM_VoxStream(work->sound[18], 0x40000000);
        }
        s18a_liquid_800C5200(2);
    }
    if (work->field_968 == 30)
    {
        GM_StreamPlayStart();
    }
    if (work->field_968 < 30)
    {
        work->field_950 = 6;
    }
    else
    {
        work->field_950 = 2;
    }
    if (work->field_968 >= 301 && GM_StreamStatus() == -1)
    {
        work->field_964 = 6;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_968++;
}

static void s18a_l_think_800CD98C(Work *work)
{
    int status;

    work->field_950 = 6;
    work->field_954 = work->field_9AC;
    if (work->field_968 == 0)
    {
        s18a_liquid_800C5200(3);
        GM_VoxStream(work->sound[0], 0x40000000);
    }
    if (work->field_968 >= 161)
    {
        status = GM_StreamStatus();
        if (status == 1)
        {
            DG_InvisibleObjs(work->weapon.objs);
            work->field_960 = status;
            work->field_964 = status;
            work->field_97C = 0;
            work->field_968 = 0;
            return;
        }
    }
    work->field_968++;
}

static void s18a_l_think_800CDA40(Work *work)
{
    int status;

    work->field_950 = 3;
    GM_GameStatus |= STATE_PADRELEASE;
    work->field_954 = work->field_9AC;
    if (work->field_968 == 0)
    {
        GM_VoxStream(work->sound[0], 0x40000000);
    }
    if (work->field_968 >= 61)
    {
        status = GM_StreamStatus();
        if (status == 1)
        {
            GM_StreamPlayStart();
            work->field_960 = status;
            work->field_964 = 2;
            work->field_97C = 0;
            work->field_968 = 0;
        }
    }
    work->field_968++;
}

static void s18a_l_think_800CDAF8(Work *work)
{
    work->field_950 = 3;
    work->field_954 = work->field_9AC;
    if (work->field_968 == 0)
    {
        GM_StreamPlayStart();
        if (work->field_9E8 >= 0)
        {
            GCL_ExecProc(work->field_9E8, NULL);
        }
    }
    if (work->field_968 == 30)
    {
        GM_AlertModeSet(4);
    }
    if (work->field_968 >= 31 && GM_StreamStatus() == -1)
    {
        CloseCinemaScreen();
        work->field_964 = 2;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    work->field_968++;
}

static void s18a_l_think_800CDBB8(Work *work)
{
    GM_GameStatus |= STATE_PADRELEASE;
    if (work->field_968 >= 16)
    {
        GM_GameStatus &= ~STATE_PADRELEASE;
        s18a_liquid_800C5200(6);
        work->field_95C = 3;
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
        work->field_978 = 0x1518;
        return;
    }
    work->field_968++;
}

static void s18a_l_think_800CDC40(Work *work)
{
    int distance;

    work->field_950 = 5;
    work->field_954 = work->field_9AC;
    distance = work->field_9B0;

    if (distance > 8000)
    {
        work->field_960 = 3;
        work->field_964 = 13;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    if (distance > 3000)
    {
        work->field_960 = 2;
        work->field_964 = 8;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    if (distance < 1500)
    {
        work->field_960 = 2;
        work->field_964 = 9;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    if (work->field_968 > 5)
    {
        work->field_960 = 2;
        work->field_964 = 10;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_968++;
}

static void s18a_l_think_800CDCD4(Work *work)
{
    work->field_950 = 5;
    work->field_954 = work->field_9AC;

    if (!(GM_PlayerStatus & PLAYER_DOWNED))
    {
        work->field_960 = 2;
        work->field_964 = 8;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_968++;
}

static void s18a_l_think_800CDD28(Work *work)
{
    work->field_950 = 5;
    work->field_954 = work->field_9AC;

    if (work->field_968 > 180)
    {
        work->field_964 = 3;
        work->field_980 = 0;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_968++;
}

static void s18a_l_think_800CDD68(Work *work)
{
    work->field_950 = 5;
    work->field_954 = work->field_9AC;

    if (GM_PlayerStatus & PLAYER_ACT_ONLY)
    {
        work->field_968 = 0;
    }

    if (work->field_968 > 180 || work->field_9B0 < 3000)
    {
        work->field_960 = 2;
        work->field_964 = 8;
        work->field_980 = 0;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_968++;
}

static void s18a_l_think_800CDDE0(Work *work)
{
    work->field_950 = 3;
    work->field_954 = work->field_9AC;

    if (work->field_9B0 < 2000)
    {
        if (work->field_99C != 0)
        {
            work->field_964 = 7;
            work->field_968 = 0;
            work->field_96C = 0;
            work->field_980++;
            return;
        }
        work->field_96C++;
    }
    else
    {
        work->field_96C = 0;
    }

    if (work->field_96C >= 16 || work->field_9B0 < 500)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_968 = 0;
        work->field_96C = 0;
        work->field_980++;
        return;
    }

    if (work->field_968 > 300)
    {
        work->field_960 = 2;
        work->field_964 = 8;
        work->field_968 = 0;
        work->field_96C = 0;
        work->field_980++;
        return;
    }

    if (work->field_968 > 150)
    {
        if (work->field_968 == 160)
        {
            s18a_l_think_800CCE24(work, 1);
        }
        work->field_950 = 4;
    }
    work->field_968++;
}

static void s18a_l_think_800CDEFC(Work *work)
{
    work->field_950 = 8;
    work->field_954 = work->field_9AC;

    if (work->field_9B0 < 1000)
    {
        work->field_960 = 2;
        if (s18a_l_think_800CCA20(work->field_9A0, work->field_9AC))
        {
            work->field_964 = 11;
        }
        else
        {
            work->field_964 = 10;
        }
        work->field_968 = 0;
        return;
    }

    if (GM_PlayerStatus & PLAYER_ATTACK)
    {
        work->field_960 = 2;
        work->field_964 = 33;
        work->field_968 = 0;
        work->field_97C = 0;
        work->field_958 = 0;
        return;
    }

    if (work->field_968 > 90)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_968++;
}

static void s18a_l_think_800CDFCC(Work *work)
{
    int limit;

    limit = 15;

    if ((GM_PlayerStatus & PLAYER_ACT_ONLY) && GM_Vitality > 40)
    {
        work->field_960 = 3;
        work->field_964 = 17;
        work->field_97C = 0;
        work->field_968 = 0;
        work->field_958 = 0;
        return;
    }

    work->field_950 = 5;
    printf(" a_count = %d \n", work->field_980);

    if (work->field_97C > limit)
    {
        if (work->field_980 & 1)
        {
            work->field_960 = 2;
            work->field_964 = 8;
        }
        else
        {
            work->field_960 = 5;
            work->field_964 = 20;
        }
        work->field_97C = 0;
        work->field_968 = 0;
        work->field_958 = 0;
        work->field_980++;
        return;
    }

    if (work->field_9B0 < 500)
    {
        work->field_960 = 5;
        work->field_964 = 22;
        work->field_97C = 0;
        work->field_968 = 0;
        work->field_958 = 0;
        work->field_980++;
        return;
    }
    work->field_968++;
}

static void s18a_l_think_800CE0F8(Work *work)
{
    work->field_950 = 3;
    work->field_954 = work->field_9AC;

    if (GM_PlayerAction == 2 || GM_PlayerAction == 5 || GM_PlayerAction == 8 || !(GM_PlayerStatus & PLAYER_ACT_ONLY))
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_968++;
}

static void s18a_l_think_800CE170(Work *work)
{
    int limit;
    int distance;

    work->field_950 = 5;
    work->field_954 = work->field_9AC;

    if (GM_GameLevel == 1)
    {
        limit = 8;
    }
    else if (GM_GameLevel <= 0)
    {
        limit = 10;
    }
    else if (GM_GameLevel < 4)
    {
        limit = 2;
    }
    else
    {
        limit = 10;
    }

    if (work->field_968 == limit)
    {
        if (GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND))
        {
            s18a_dword_800C3494 = 1;
        }
        else
        {
            s18a_dword_800C3494 = 0;
        }
    }

    if (GM_GameLevel == 1)
    {
        limit = 12;
    }
    else if (GM_GameLevel <= 0)
    {
        limit = 15;
    }
    else if (GM_GameLevel < 4)
    {
        limit = 5;
    }
    else
    {
        limit = 15;
    }

    if (work->field_968 > limit)
    {
        distance = work->field_9B0;
        if (distance < 2000)
        {
            if (GM_PlayerStatus & PLAYER_GROUND)
            {
                work->field_964 = 27;
            }
            else if (s18a_dword_800C3494 != 0)
            {
                work->field_964 = 26;
            }
            else if (distance > 1000 || (work->control.mov.vy & 1))
            {
                work->field_964 = 25;
            }
            else
            {
                work->field_964 = 28;
            }
        }
        else if (!(GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND)))
        {
            work->field_964 = 20;
        }
        else
        {
            work->field_960 = 2;
            work->field_964 = 8;
        }
        work->field_97C = 0;
        work->field_968 = 0;
        work->field_980 = 0;
        return;
    }

    if (work->field_980 >= 2 && (GM_PlayerStatus & PLAYER_ATTACK))
    {
        work->field_964 = 16;
        work->field_968 = 0;
        work->field_97C = 0;
        work->field_958 = 0;
        return;
    }
    work->field_968++;
}

static void s18a_l_think_800CE314(Work *work)
{
    work->field_950 = 5;
    work->field_954 = work->field_9AC;

    if (work->field_968 == 10)
    {
        if (GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND))
        {
            s18a_dword_800C3498 = 1;
        }
        else
        {
            s18a_dword_800C3498 = 0;
        }
    }

    if (work->field_968 >= 16)
    {
        if (GM_PlayerStatus & PLAYER_GROUND)
        {
            work->field_964 = 27;
        }
        else if (s18a_dword_800C3498 != 0)
        {
            work->field_964 = 26;
        }
        else if (work->field_9B0 > 1000)
        {
            work->field_964 = 25;
        }
        else
        {
            work->field_964 = 28;
        }
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }

    if (GM_PlayerStatus & PLAYER_ATTACK)
    {
        work->field_964 = 16;
        work->field_968 = 0;
        work->field_97C = 0;
        work->field_958 = 0;
        return;
    }
    work->field_968++;
}

static void s18a_l_think_800CE3F8(Work *work)
{
    work->field_950 = 5;
    work->field_954 = work->field_9AC;

    if (work->field_968 == 3)
    {
        if (GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND))
        {
            s18a_dword_800C349C = 1;
        }
        else
        {
            s18a_dword_800C349C = 0;
        }
    }

    if (work->field_968 >= 9)
    {
        if (work->field_9B0 < 2000)
        {
            if (GM_PlayerStatus & PLAYER_GROUND)
            {
                work->field_964 = 27;
            }
            else if (s18a_dword_800C349C != 0)
            {
                work->field_964 = 26;
            }
            else
            {
                work->field_964 = 22;
            }
        }
        else if (!(GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND)))
        {
            work->field_964 = 20;
        }
        work->field_97C = 0;
        work->field_968 = 0;
        work->field_980 = 0;
        return;
    }
    work->field_968++;
}

static void s18a_l_think_800CE4CC(Work *work)
{
    work->field_950 = 8;

    if (!(GM_PlayerStatus & PLAYER_ATTACK))
    {
        work->field_968++;
    }

    if (work->field_968 >= 5)
    {
        if (work->field_9B0 <= 1000)
        {
            work->field_964 = 28;
        }
        else
        {
            work->field_964 = 25;
        }
        work->field_968 = 0;
    }
}

static void s18a_l_think_800CE530(Work *work)
{
    work->field_950 = 8;

    if (!(GM_PlayerStatus & PLAYER_ATTACK))
    {
        work->field_968++;
    }

    if (work->field_968 >= 5)
    {
        work->field_960 = 5;
        work->field_964 = 18;
        work->field_968 = 0;
    }
}

static void s18a_l_think_800CE584(Work *work)
{
    if (work->field_968 == 0)
    {
        work->control.rot.vy = work->field_9AC;
        work->field_950 = 25;
        work->field_968++;
        return;
    }

    if (work->field_940 && work->field_968 > 10)
    {
        if ((GM_PlayerStatus & PLAYER_ACT_ONLY) && GM_Vitality > 40)
        {
            work->field_960 = 3;
            work->field_964 = 17;
        }
        else
        {
            work->field_960 = 3;
            work->field_964 = 14;
        }
        work->field_97C = 0;
        work->field_968 = 0;
        work->field_958 = 0;
        return;
    }

    work->field_950 = 25;
    work->field_968++;
}

static void s18a_l_think_800CE634(Work *work)
{
    if (work->field_940)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }

    work->field_950 = 28;
    work->field_968++;
}

static void s18a_l_think_800CE674(Work *work)
{
    if (work->field_940)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }

    work->field_950 = 28;
    work->field_968++;
}

static void s18a_l_think_800CE6B4(Work *work)
{
    if (work->field_968 == 0 && work->field_9E0 >= 0)
    {
        GCL_ExecProc(work->field_9E0, NULL);
    }

    work->field_950 = 29;
    work->field_968++;
}

static void s18a_l_think_800CE710(Work *work)
{
    s18a_l_think_800CC800(work);

    if (s18a_l_think_800CC8F0(work, 2000))
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }

    work->field_968++;
}

static void s18a_l_think_800CE770(Work *work)
{
    SVECTOR *pos;
    int      area;

    pos = &work->control.mov;

    if (work->field_968 == 0)
    {
        area = s18a_l_think_800CC96C(pos);
        if (area < 0)
        {
            work->field_960 = 1;
            work->field_964 = 3;
            work->field_97C = 0;
            work->field_968 = 0;
            return;
        }

        if (GM_PlayerPosition.vx & 1)
        {
            work->field_990 = s18a_svec_800C339C[area];
        }
        else
        {
            work->field_990 = s18a_svec_800C33DC[area];
        }

        work->field_994 = 0;
        s18a_l_think_800CC830(work);
    }

    if (s18a_l_think_800CC8F0(work, 300))
    {
        if (work->field_994 == 0)
        {
            work->field_994 = 1;
            s18a_l_think_800CC830(work);
        }
        else
        {
            work->field_960 = 1;
            work->field_964 = 3;
            work->field_97C = 0;
            work->field_968 = 0;
            return;
        }
    }

    work->field_968++;
}

static void s18a_l_think_800CE858(Work *work)
{
    int area;

    if (work->field_968 == 0)
    {
        area = s18a_l_think_800CCC0C(work);

        if (work->field_980 % 3 != 0)
        {
            work->field_99C = 0;
        }
        else
        {
            work->field_99C = 1;
        }

        s18a_l_think_800CC8B0(work, area, work->field_99C);
        work->field_9A0 = area;
    }

    if (work->control.mov.vz > 2250)
    {
        work->field_954 = 0x800;
    }
    else if (s18a_l_think_800CC8F0(work, 300))
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_968 = 0;
        return;
    }

    work->field_968++;
}

static void s18a_l_think_800CE93C(Work *work)
{
    work->field_954 = work->field_9AC;

    if (work->field_9B0 < 1000)
    {
        work->field_960 = 5;
        work->field_964 = 27;
        work->field_968 = 0;
        return;
    }

    work->field_968++;
}

static void s18a_l_think_800CE97C(Work *work)
{
    if (GM_PlayerAction == 2 || GM_PlayerAction == 5 || GM_PlayerAction == 8 || !(GM_PlayerStatus & PLAYER_ACT_ONLY))
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }

    work->field_954 = work->field_9AC;

    if (work->field_9B0 < 1300)
    {
        work->field_960 = 5;
        work->field_964 = 27;
        work->field_968 = 0;
        return;
    }

    work->field_968++;
}

static void s18a_l_think_800CEA0C(Work *work)
{
    SVECTOR *pos;
    int      area;

    pos = &work->control.mov;

    if (work->field_968 == 0)
    {
        area = s18a_l_think_800CC96C(pos);
        printf(" area = %d\n", area);

        if (area < 0)
        {
            work->field_960 = 2;
            work->field_964 = 9;
            work->field_968 = 0;
            return;
        }

        work->field_990 = s18a_l_think_800CCCE0(area, pos);
        work->field_994 = 0;
        s18a_l_think_800CC830(work);
    }

    if (s18a_l_think_800CC8F0(work, 300))
    {
        if (work->field_994 == 0)
        {
            work->field_994 = 1;
            s18a_l_think_800CC830(work);
        }
        else
        {
            work->field_960 = 2;
            work->field_964 = 9;
            work->field_968 = 0;
            return;
        }
    }

    work->field_968++;
}

static void s18a_l_think_800CEAEC(Work *work)
{
    if (work->field_968 >= 7 || !(GM_PlayerStatus & PLAYER_ATTACK))
    {
        work->field_960 = 2;

        if (s18a_l_think_800CCA20(work->field_9A0, work->field_9AC))
        {
            work->field_964 = 11;
        }
        else
        {
            work->field_964 = 10;
        }

        work->field_968 = 0;
        return;
    }

    work->field_950 = 9;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CEB78(Work *work)
{
    work->field_950 = 14;
    work->field_954 = work->field_9AC;

    if (work->field_940)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }

    work->field_968++;
}

static void s18a_l_think_800CEBC4(Work *work)
{
    int count;

    if (GM_GameLevel < 4)
    {
        if (GM_GameLevel < 2)
        {
            work->field_950 = 5;
        }
        else
        {
            work->field_950 = 7;
        }
    }
    else
    {
        work->field_950 = 5;
    }

    work->field_954 = work->field_9AC;

    if (GM_PlayerStatus & PLAYER_ACT_ONLY)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }

    if (work->field_968 == 0)
    {
        if (GM_GameLevel < 4)
        {
            if (GM_GameLevel > 0)
            {
                count = work->field_980 + 2;
            }
            else
            {
                count = work->field_980 + 1;
            }
        }
        else
        {
            count = work->field_980 + 1;
        }

        if (work->control.mov.vy % count > 0 || count > 2)
        {
            work->field_960 = 5;
            work->field_964 = 18;
            work->field_97C = 0;
            work->field_968 = 0;
            return;
        }
    }

    if (GM_GameLevel == 1)
    {
        count = 3;
    }
    else if (GM_GameLevel <= 0)
    {
        count = 5;
    }
    else if (GM_GameLevel < 4)
    {
        count = 1;
    }
    else
    {
        count = 5;
    }

    if (work->field_968 > count)
    {
        if (GM_PlayerPosition.vy & 1)
        {
            work->field_964 = 10;
        }
        else
        {
            work->field_964 = 11;
        }
        work->field_968 = 0;
        work->field_980++;
        return;
    }

    work->field_968++;
}

static void s18a_l_think_800CED40(Work *work)
{
    if (work->field_940)
    {
        work->field_964 = 12;
        work->field_968 = 0;
        return;
    }

    work->field_950 = 14;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CED80(Work *work)
{
    if (work->field_968 > 10)
    {
        work->field_960 = 5;
        work->field_964 = 25;
        work->field_968 = 0;
        return;
    }

    work->field_950 = 10;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CEDCC(Work *work)
{
    if (work->field_940)
    {
        work->field_964 = 12;
        work->field_968 = 0;
        return;
    }

    work->field_950 = 15;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CEE0C(Work *work)
{
    if (work->field_968 > 10)
    {
        work->field_960 = 5;
        work->field_964 = 25;
        work->field_968 = 0;
        return;
    }

    work->field_950 = 11;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CEE58(Work *work)
{
    work->field_950 = 12;
    work->field_954 = work->field_9AC;

    if (work->field_9B0 < 3000)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }

    if (work->field_9B0 > 8000)
    {
        work->field_960 = 3;
        work->field_964 = 13;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }

    work->field_968++;
}

static void s18a_l_think_800CEEBC(Work *work)
{
    work->field_950 = 12;
    work->field_954 = work->field_9AC;
    if (work->field_9B0 < 2000)
    {
        printf("go tekken 1");
        work->field_960 = 5;
        work->field_964 = 19;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

static void s18a_l_think_800CEF30(Work *work)
{
    work->field_950 = 12;
    work->field_954 = work->field_9AC;
    if (work->field_9B0 < 2000)
    {
        work->field_964 = 12;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

static void s18a_l_think_800CEF70(Work *work)
{
    work->field_950 = 12;
    work->field_954 = work->field_9AC;
    if (work->field_9B0 < 1500)
    {
        if (GV_Time & 1)
        {
            work->field_960 = 3;
            work->field_964 = 14;
        }
        else
        {
            work->field_960 = 5;
            work->field_964 = 18;
        }
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

static void s18a_l_think_800CEFE4(Work *work)
{
    work->field_954 = work->field_9AC;
    if (work->field_9B0 < 6000)
    {
        work->field_950 = 12;
    }

    if (GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND))
    {
        if (work->field_9B0 < 1500)
        {
            work->field_960 = 5;
            work->field_964 = 27;
            work->field_97C = 0;
            work->field_968 = 0;
            return;
        }
    }
    else if (work->field_9B0 < 1500)
    {
        work->field_960 = 5;
        work->field_964 = 21;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }

    if (work->field_968 > 600)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_968++;
}

static void s18a_l_think_800CF090(Work *work)
{
    work->field_950 = 13;
    work->field_954 = work->field_9AC;
    if (work->field_940 != 0 && work->field_9B0 > 3000)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

static void s18a_l_think_800CF0EC(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 5;
        work->field_964 = 20;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 13;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

static void s18a_l_think_800CF138(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 13;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

static void s18a_l_think_800CF184(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 13;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

static void s18a_l_think_800CF1CC(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 13;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

static void s18a_l_think_800CF214(Work *work)
{
    int flag;

    if (work->field_940 != 0 || work->field_968 > 60)
    {
        printf("phase2 life = %d \n", work->field_988);
        if (work->field_988 < 64)
        {
            work->field_95C = 4;
            work->field_960 = 1;
            work->field_964 = 3;
        }
        else
        {
            flag = 0;
            if (GM_GameLevel < 4)
            {
                flag = GM_GameLevel >= 2;
            }
            if (work->field_99C == 1 || flag)
            {
                work->field_960 = 5;
                work->field_964 = 28;
            }
            else if (s18a_l_think_800CCD5C(&work->control.mov))
            {
                work->field_960 = 3;
                work->field_964 = 14;
            }
            else
            {
                work->field_960 = 2;
                work->field_964 = 9;
            }
        }
        work->field_99C = 0;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        if (work->field_9B8 == 4)
        {
            work->field_99C = 0;
        }
        work->field_968++;
    }
}

static void s18a_l_think_800CF338(Work *work)
{
    if (work->field_940 != 0 || work->field_968 > 60)
    {
        s18a_dword_800C3490++;
        if (work->field_988 < 180)
        {
            s18a_dword_800C3480 = 0;
            work->field_95C = 2;
        }
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_968++;
    }
}

static void s18a_l_think_800CF3B0(Work *work)
{
    if (work->field_940 != 0 || work->field_968 > 60)
    {
        if (work->field_99C == 1)
        {
            work->field_960 = 5;
            work->field_964 = 22;
        }
        else if (s18a_l_think_800CCD5C(&work->control.mov))
        {
            work->field_960 = 3;
            work->field_964 = 14;
        }
        else
        {
            work->field_960 = 2;
            work->field_964 = 9;
        }
        work->field_99C = 0;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        if (work->field_9B8 == 4)
        {
            work->field_99C = 0;
        }
        work->field_968++;
    }
}

static void s18a_l_think_800CF470(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 13;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 22;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

static void s18a_l_think_800CF4BC(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 23;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

static void s18a_l_think_800CF508(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 23;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

static void s18a_l_think_800CF554(Work *work)
{
    if (work->field_940 != 0)
    {
        if ((GM_PlayerStatus & PLAYER_ACT_ONLY) && GM_Vitality > 40)
        {
            work->field_960 = 3;
            work->field_964 = 17;
        }
        else
        {
            work->field_960 = 3;
            work->field_964 = 14;
        }
        work->field_97C = 0;
        work->field_968 = 0;
        work->field_958 = 0;
    }
    else
    {
        work->field_950 = 23;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

static void s18a_l_think_800CF5DC(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 23;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

static void s18a_l_think_800CF628(Work *work)
{
    if (work->field_968 > 0 && work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 26;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

static void s18a_l_think_800CF684(Work *work)
{
    if (work->field_968 > 0 && work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 26;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

static void s18a_l_think_800CF6E0(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 26;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

static void s18a_l_think_800CF72C(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 15;
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 24;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

static void s18a_l_think_800CF778(Work *work)
{
    if (work->field_940 != 0)
    {
        if (work->field_9B0 < 1000)
        {
            work->field_960 = 2;
            work->field_964 = 9;
        }
        else
        {
            work->field_960 = 3;
            work->field_964 = 15;
        }
        work->field_97C = 0;
        work->field_968 = 0;
    }
    else
    {
        work->field_950 = 20;
        work->field_954 = work->field_9AC;
        work->field_968++;
    }
}

static void s18a_l_think_800CF7E4(Work *work)
{
    if (work->field_968 > 0 && work->field_940 != 0)
    {
        work->field_964 = 29;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_950 = 20;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CF838(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_950 = 20;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CF884(Work *work)
{
    if (work->field_940 != 0)
    {
        if (work->field_9B0 < 1000)
        {
            work->field_960 = 2;
            work->field_964 = 9;
        }
        else
        {
            work->field_960 = 3;
            work->field_964 = 15;
        }
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_950 = 19;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CF8F0(Work *work)
{
    if (work->field_968 > 0 && work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_950 = 19;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CF94C(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 1;
        work->field_964 = 3;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_950 = 19;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CF998(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_950 = 18;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CF9E4(Work *work)
{
    if (work->field_940 != 0)
    {
        if (work->field_9B0 < 1000)
        {
            work->field_960 = 2;
            work->field_964 = 9;
        }
        else
        {
            work->field_960 = 3;
            work->field_964 = 15;
        }
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_950 = 18;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CFA50(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_950 = 20;
    work->field_968++;
}

static void s18a_l_think_800CFA90(Work *work)
{
    if (work->field_968 > 0 && work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_950 = 27;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CFAEC(Work *work)
{
    if (work->field_968 > 0 && work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_950 = 27;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CFB48(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_950 = 27;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CFB94(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_950 = 21;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CFBE0(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_964 = 29;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_950 = 21;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CFC24(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_960 = 1;
        work->field_964 = 2;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_950 = 21;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CFC70(Work *work)
{
    if (work->field_940 != 0)
    {
        work->field_95C = 3;
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_950 = 30;
    work->field_968++;
}

static void s18a_l_think_800CFCB4(Work *work)
{
    int n;

    work->field_950 = 5;
    work->field_954 = work->field_9AC;

    switch (GM_GameLevel)
    {
    case 1:
        n = 10;
        break;
    case 2:
        n = 5;
        break;
    case 3:
        work->field_950 = 7;
        n = 2;
        break;
    default:
        n = 15;
        break;
    }

    if (work->field_968 > n)
    {
        work->field_960 = 2;
        work->field_964 = 8;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_968++;
}

static void s18a_l_think_800CFD54(Work *work)
{
    if (work->field_968 >= 4)
    {
        if (GM_PlayerStatus & (PLAYER_ACT_ONLY | PLAYER_DAMAGED))
        {
            s18a_l_think_800CCE24(work, 0);
        }
        work->field_960 = 3;
        work->field_964 = 14;
        work->field_97C = 0;
        work->field_968 = 0;
        return;
    }
    work->field_950 = 3;
    work->field_954 = work->field_9AC;
    work->field_968++;
}

static void s18a_l_think_800CFDDC(Work *work)
{
    switch (work->field_964)
    {
    case 0:
        s18a_l_think_800CD59C(work);
        break;
    case 1:
        s18a_l_think_800CD62C(work);
        break;
    case 2:
        s18a_l_think_800CD6D0(work);
        break;
    case 3:
        s18a_l_think_800CD758(work);
        break;
    case 4:
        s18a_l_think_800CD7F4(work);
        break;
    case 5:
        s18a_l_think_800CD8B4(work);
        break;
    case 6:
        s18a_l_think_800CD98C(work);
        break;
    case 18:
        s18a_l_think_800CDA40(work);
        break;
    }
}

static void s18a_l_think_800CFE9C(Work *work)
{
    switch (work->field_964)
    {
    case 1:
        s18a_l_think_800CDAF8(work);
        break;
    case 2:
        s18a_l_think_800CDBB8(work);
        break;
    case 3:
        s18a_l_think_800CDC40(work);
        break;
    }
}

static void s18a_l_think_800CFF18(Work *work)
{
    if (work->field_964 == 3)
    {
        s18a_l_think_800CDCD4(work);
    }
}

static void s18a_l_think_800CFF48(Work *work)
{
    switch (work->field_964)
    {
    case 2:
        s18a_l_think_800CDD28(work);
        break;
    case 3:
        s18a_l_think_800CDD68(work);
        break;
    }
    if (s18a_l_think_800CD4AC(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

static void s18a_l_think_800CFFB8(Work *work)
{
    switch (work->field_964)
    {
    case 3:
        s18a_l_think_800CDDE0(work);
        break;
    case 7:
        s18a_l_think_800CDEFC(work);
        break;
    }
    if (s18a_l_think_800CD504(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

static void s18a_l_think_800D0028(Work *work)
{
    switch (work->field_964)
    {
    case 3:
        s18a_l_think_800CDFCC(work);
        break;
    case 2:
        s18a_l_think_800CE0F8(work);
        break;
    case 16:
        s18a_l_think_800CE530(work);
        break;
    }
    if (s18a_l_think_800CD544(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

static void s18a_l_think_800D00C4(Work *work)
{
    switch (work->field_964)
    {
    case 30:
        s18a_l_think_800CE634(work);
        break;
    case 31:
        s18a_l_think_800CE6B4(work);
        break;
    }
}

static void s18a_l_think_800D0114(Work *work)
{
    switch (work->field_964)
    {
    case 0x1E:
        s18a_l_think_800CE674(work);
        break;
    case 0x1F:
        s18a_l_think_800CE6B4(work);
        break;
    }
}

static void s18a_l_think_800D0164(Work *work)
{
    switch (work->field_964)
    {
    case 0x1E:
        s18a_l_think_800CE674(work);
        break;
    case 0x1F:
        s18a_l_think_800CE6B4(work);
        break;
    }
}

static void s18a_l_think_800D01B4(Work *work)
{
    if (work->field_964 == 0xD)
    {
        s18a_l_think_800CE710(work);
    }
}

static void s18a_l_think_800D01E4(Work *work)
{
    switch (work->field_964)
    {
    case 0xE:
        s18a_l_think_800CE770(work);
        break;
    case 0xF:
        s18a_l_think_800CFCB4(work);
        break;
    }

    if (s18a_l_think_800CD4AC(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

static void s18a_l_think_800D0254(Work *work)
{
    switch (work->field_964)
    {
    case 0xE:
        s18a_l_think_800CE858(work);
        break;
    case 0x11:
        s18a_l_think_800CE93C(work);
        break;
    }

    if (work->field_9B8 == 3 || work->field_9B8 == 0x24)
    {
        work->field_960 = 4;
        work->field_964 = 0x1D;
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

static void s18a_l_think_800D02DC(Work *work)
{
    switch (work->field_964)
    {
    case 0xE:
        s18a_l_think_800CEA0C(work);
        break;
    case 0x11:
        s18a_l_think_800CE97C(work);
        break;
    }

    if (s18a_l_think_800CD544(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

static void s18a_l_think_800D034C(Work *work)
{
    switch (work->field_964)
    {
    case 0xA:
        s18a_l_think_800CEB78(work);
        break;
    case 8:
        s18a_l_think_800CEE58(work);
        break;
    case 9:
        s18a_l_think_800CF090(work);
        break;
    }
}

static void s18a_l_think_800D03C0(Work *work)
{
    switch (work->field_964)
    {
    case 0xA:
        s18a_l_think_800CEB78(work);
        break;
    case 8:
        s18a_l_think_800CEEBC(work);
        break;
    case 9:
        s18a_l_think_800CF0EC(work);
        break;
    }
}

static void s18a_l_think_800D0434(Work *work)
{
    switch (work->field_964)
    {
    case 0xC:
        s18a_l_think_800CEBC4(work);
        break;
    case 0xA:
        s18a_l_think_800CED40(work);
        break;
    case 0xB:
        s18a_l_think_800CEDCC(work);
        break;
    case 8:
        s18a_l_think_800CEF30(work);
        break;
    case 9:
        s18a_l_think_800CF138(work);
        break;
    }

    if (s18a_l_think_800CD4AC(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

static void s18a_l_think_800D04E8(Work *work)
{
    switch (work->field_964)
    {
    case 0x21:
        s18a_l_think_800CEAEC(work);
        break;
    case 9:
        s18a_l_think_800CF184(work);
        break;
    case 8:
        s18a_l_think_800CEF70(work);
        break;
    case 0xA:
        s18a_l_think_800CED80(work);
        break;
    case 0xB:
        s18a_l_think_800CEE0C(work);
        break;
    }

    if (s18a_l_think_800CD504(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

static void s18a_l_think_800D059C(Work *work)
{
    switch (work->field_964)
    {
    case 8:
        s18a_l_think_800CEFE4(work);
        break;
    case 9:
        s18a_l_think_800CF1CC(work);
        break;
    }

    if (s18a_l_think_800CD544(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

static void s18a_l_think_800D060C(Work *work)
{
    if (work->field_964 == 0x1D)
    {
        s18a_l_think_800CF214(work);
    }
}

static void s18a_l_think_800D063C(Work *work)
{
    if (work->field_964 == 0x1D)
    {
        s18a_l_think_800CF338(work);
    }
}

static void s18a_l_think_800D066C(Work *work)
{
    if (work->field_964 == 0x1D)
    {
        s18a_l_think_800CF3B0(work);
    }
}

static void s18a_l_think_800D069C(Work *work)
{
    switch (work->field_964)
    {
    case 0x13:
        s18a_l_think_800CF470(work);
        break;
    case 0x14:
        s18a_l_think_800CF4BC(work);
        break;
    }
}

static void s18a_l_think_800D06EC(Work *work)
{
    switch (work->field_964)
    {
    case 0x12:
        s18a_l_think_800CE170(work);
        break;
    case 0x10:
        s18a_l_think_800CE4CC(work);
        break;
    case 0x15:
        s18a_l_think_800CF72C(work);
        break;
    case 0x17:
        s18a_l_think_800CF628(work);
        break;
    case 0x18:
        s18a_l_think_800CFA90(work);
        break;
    case 0x19:
        s18a_l_think_800CF778(work);
        break;
    case 0x1A:
        s18a_l_think_800CF884(work);
        break;
    case 0x1C:
        s18a_l_think_800CF9E4(work);
        break;
    case 0x1B:
        s18a_l_think_800CFB94(work);
        break;
    case 0x14:
        s18a_l_think_800CF5DC(work);
        break;
    }

    if (s18a_l_think_800CD4AC(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

static void s18a_l_think_800D07F0(Work *work)
{
    switch (work->field_964)
    {
    case 0x12:
        s18a_l_think_800CE314(work);
        break;
    case 0x10:
        s18a_l_think_800CE4CC(work);
        break;
    case 0x19:
        s18a_l_think_800CF7E4(work);
        break;
    case 0x1A:
        s18a_l_think_800CF8F0(work);
        break;
    case 0x17:
        s18a_l_think_800CF684(work);
        break;
    case 0x18:
        s18a_l_think_800CFAEC(work);
        break;
    case 0x1C:
        s18a_l_think_800CF998(work);
        break;
    case 0x1B:
        s18a_l_think_800CFBE0(work);
        break;
    case 0x14:
        s18a_l_think_800CF508(work);
        break;
    case 0x1D:
        s18a_l_think_800CFD54(work);
        break;
    }

    if (s18a_l_think_800CD504(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

static void s18a_l_think_800D08F4(Work *work)
{
    switch (work->field_964)
    {
    case 0x12:
        s18a_l_think_800CE3F8(work);
        break;
    case 0x15:
        s18a_l_think_800CFA50(work);
        break;
    case 0x16:
        s18a_l_think_800CE584(work);
        break;
    case 0x19:
        s18a_l_think_800CF838(work);
        break;
    case 0x1A:
        s18a_l_think_800CF94C(work);
        break;
    case 0x17:
        s18a_l_think_800CF6E0(work);
        break;
    case 0x18:
        s18a_l_think_800CFB48(work);
        break;
    case 0x1B:
        s18a_l_think_800CFC24(work);
        break;
    case 0x20:
        s18a_l_think_800CFC70(work);
        break;
    case 0x14:
        s18a_l_think_800CF554(work);
        break;
    }

    if (s18a_l_think_800CD544(work))
    {
        work->field_97C = 0;
        work->field_968 = 0;
    }
}

static void s18a_l_think_800D09F8(Work *work)
{
    switch (work->field_960)
    {
    case 0:
        s18a_l_think_800CFDDC(work);
        break;
    case 1:
        s18a_l_think_800CFE9C(work);
        break;
    case 2:
        s18a_l_think_800D034C(work);
        break;
    case 3:
        s18a_l_think_800D01B4(work);
        break;
    }
}

static void s18a_l_think_800D0A8C(Work *work)
{
    switch (work->field_960)
    {
    case 0:
        s18a_l_think_800CFDDC(work);
        break;
    case 1:
        s18a_l_think_800CFF18(work);
        break;
    case 2:
        s18a_l_think_800D03C0(work);
        break;
    case 3:
        s18a_l_think_800D01B4(work);
        break;
    case 5:
        s18a_l_think_800D069C(work);
        break;
    }
}

static void s18a_l_think_800D0B1C(Work *work)
{
    switch (work->field_960)
    {
    case 1:
        s18a_l_think_800CFF48(work);
        break;
    case 3:
        s18a_l_think_800D01E4(work);
        break;
    case 2:
        s18a_l_think_800D0434(work);
        break;
    case 5:
        s18a_l_think_800D06EC(work);
        break;
    case 4:
        s18a_l_think_800D060C(work);
        break;
    case 6:
        s18a_l_think_800D00C4(work);
        break;
    }

    s18a_l_think_800CCF48(work);
}

static void s18a_l_think_800D0BD0(Work *work)
{
    switch (work->field_960)
    {
    case 1:
        s18a_l_think_800CFFB8(work);
        break;
    case 2:
        s18a_l_think_800D04E8(work);
        break;
    case 3:
        s18a_l_think_800D0254(work);
        break;
    case 5:
        s18a_l_think_800D07F0(work);
        break;
    case 4:
        s18a_l_think_800D063C(work);
        break;
    case 6:
        s18a_l_think_800D0114(work);
        break;
    }
}

static void s18a_l_think_800D0C74(Work *work)
{
    switch (work->field_960)
    {
    case 1:
        s18a_l_think_800D0028(work);
        break;
    case 2:
        s18a_l_think_800D059C(work);
        break;
    case 3:
        s18a_l_think_800D02DC(work);
        break;
    case 5:
        s18a_l_think_800D08F4(work);
        break;
    case 4:
        s18a_l_think_800D066C(work);
        break;
    case 6:
        s18a_l_think_800D0164(work);
        break;
    }

    s18a_l_think_800CD2D8(work);
}

static void s18a_l_think_800D0D28(Work *work)
{
    work->field_954 = -1;
    work->field_950 = -1;

    if (work->field_9A8)
    {
        if (work->field_964 != 30 && work->field_964 != 31)
        {
            work->field_968 = 0;
        }

        work->field_960 = 6;

        if (work->field_988 >= 3)
        {
            work->field_964 = 30;
        }
        else
        {
            work->field_964 = 31;
        }

        work->field_97C = 0;
    }

    if (!(GM_GameStatus & STATE_STUN))
    {
        switch (work->field_95C)
        {
        case 0:
            s18a_l_think_800D09F8(work);
            break;
        case 1:
            s18a_l_think_800D0A8C(work);
            break;
        case 2:
            s18a_l_think_800D0B1C(work);
            break;
        case 3:
            s18a_l_think_800D0BD0(work);
            break;
        case 4:
            s18a_l_think_800D0C74(work);
            break;
        }
    }

    work->field_97C++;
}
