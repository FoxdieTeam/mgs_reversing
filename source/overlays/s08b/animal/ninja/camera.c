#include "ninja.h"

void s08b_ninja_800C7914(short *a, short *b, short *out)
{
    int i;

    for (i = 0; i < 3; i++, a++, b++, out++)
    {
        int d = *a - *b;
        if (d != (short)d)
        {
            d = (d < 0) ? 0x8000 : 0x7FFF;
        }
        *out = d;
    }
}

void s08b_ninja_800C796C(SVECTOR *a, SVECTOR *b)
{
    a->vx = GV_NearRange(a->vx, b->vx, 250);
    a->vy = GV_NearRange(a->vy, b->vy, 100);
    a->vz = GV_NearRange(a->vz, b->vz, 250);
}

void s08b_ninja_800C79D4(int a0)
{
    *s08b_dword_800E4318 = a0;
    s08b_dword_800E4320 = 0;
}

void s08b_ninja_800C79F0(void)
{
    GM_Camera.type = 0;
    GM_Camera.position.vx = -6843;
    GM_Camera.position.vy = 1193;
    GM_Camera.position.vz = -675;
    GM_Camera.target.vx = -7935;
    GM_Camera.target.vy = 1193;
    GM_Camera.target.vz = -2797;
    s08b_dword_800E4320++;
}

int s08b_ninja_800C7A3C(void)
{
    int ret = 1;

    if (s08b_dword_800E4320 < 31)
    {
        GM_Camera.rotate.vx = 0x280;
        GM_Camera.rotate.vy = 0x800;
        GM_Camera.rotate.vz = 0;
        GM_Camera.track = 8000;
        GM_Camera.target = s08b_dword_800E431C->target_pos;
        if (s08b_dword_800E431C->target_pos.vx >= -1999)
        {
            s08b_dword_800E4324 = 0;
        }
        else
        {
            s08b_dword_800E4324 = 1;
        }
    }
    else
    {
        GM_Camera.type = 0;
        if (s08b_dword_800E4324 == 0)
        {
            GM_Camera.position.vx = 2400;
            GM_Camera.position.vy = 607;
            GM_Camera.position.vz = -575;
            GM_Camera.target.vx = 4297;
            GM_Camera.target.vy = 2299;
            GM_Camera.target.vz = -8156;
        }
        else
        {
            GM_Camera.position.vx = -4315;
            GM_Camera.position.vy = 680;
            GM_Camera.position.vz = 77;
            GM_Camera.target.vx = -8415;
            GM_Camera.target.vy = 2384;
            GM_Camera.target.vz = -6574;
        }
        ret = 0;
    }
    s08b_dword_800E4320++;
    return ret;
}

void s08b_ninja_800C7B68(void)
{
    GM_Camera.track = 8000;
    GM_Camera.target = s08b_dword_800E431C->target_pos;
    GM_Camera.rotate.vx = 0x280;
    GM_Camera.rotate.vy = 0x800;
    GM_Camera.rotate.vz = 0;
    s08b_dword_800E4320++;
}

int s08b_ninja_800C7BC8(void)
{
    int ret = 1;

    if (s08b_dword_800E4320 < 31)
    {
        GM_Camera.rotate.vx = 0x280;
        GM_Camera.rotate.vy = 0x800;
        GM_Camera.rotate.vz = 0;
        GM_Camera.track = 8000;
        GM_Camera.target = s08b_dword_800E431C->target_pos;
        if (s08b_dword_800E431C->target_pos.vx >= -1999)
        {
            s08b_dword_800E4324 = 0;
        }
        else
        {
            s08b_dword_800E4324 = 1;
        }
    }
    else
    {
        GM_Camera.type = 0;
        if (s08b_dword_800E4324 == 0)
        {
            GM_Camera.position.vx = 1823;
            GM_Camera.position.vy = 832;
            GM_Camera.position.vz = -1083;
            GM_Camera.target.vx = 2495;
            GM_Camera.target.vy = 1015;
            GM_Camera.target.vz = -1924;
        }
        else
        {
            GM_Camera.position.vx = -4856;
            GM_Camera.position.vy = 559;
            GM_Camera.position.vz = 229;
            GM_Camera.target.vx = -6304;
            GM_Camera.target.vy = 2222;
            GM_Camera.target.vz = -4878;
        }
        ret = 0;
    }
    s08b_dword_800E4320++;
    return ret;
}

int s08b_ninja_800C7CF4(void)
{
    int ret = 1;

    if (s08b_dword_800E4320 < 61)
    {
        GM_Camera.rotate.vx = 0x280;
        GM_Camera.rotate.vy = 0x800;
        GM_Camera.rotate.vz = 0;
        GM_Camera.track = 8000;
        GM_Camera.target = s08b_dword_800E431C->target_pos;
    }
    if (s08b_dword_800E4320 >= 46)
    {
        GM_Camera.type = 0;
        if (s08b_dword_800E431C->target_pos.vx >= -1999)
        {
            GM_Camera.position.vx = 2284;
            GM_Camera.position.vy = 150;
            GM_Camera.position.vz = -976;
            GM_Camera.target.vx = 2336;
            GM_Camera.target.vy = 173;
            GM_Camera.target.vz = -1055;
        }
        else
        {
            GM_Camera.position.vx = -6231;
            GM_Camera.position.vy = 117;
            GM_Camera.position.vz = -131;
            GM_Camera.target.vx = 115;
            GM_Camera.target.vy = 2873;
            GM_Camera.target.vz = -8294;
        }
        ret = 0;
    }
    s08b_dword_800E4320++;
    return ret;
}

void s08b_ninja_800C7E14(void)
{
    SVECTOR vec;

    vec = GM_Camera.target;
    s08b_ninja_800C796C(&vec, &GM_PlayerPosition);
    GV_NearExp4V(&GM_Camera.target, &vec, 3);
    GM_Camera.rotate.vx = 0x280;
    GM_Camera.rotate.vy = GV_NearExp2(GM_Camera.rotate.vy, 0x800);
    GM_Camera.rotate.vz = 0;
    GM_Camera.track = GV_NearExp2(GM_Camera.track, 4000);
    if (s08b_dword_800E4320 >= 64)
    {
        s08b_ninja_800C79D4(2);
    }
    else
    {
        s08b_dword_800E4320++;
    }
}

void s08b_ninja_800C7ED8(void)
{
    SVECTOR vec;

    vec = GM_Camera.target;
    s08b_ninja_800C796C(&vec, &GM_PlayerPosition);
    GV_NearExp4V(&GM_Camera.target, &vec, 3);
    GM_Camera.track = 8000;
    GM_Camera.rotate.vx = 0x280;
    GM_Camera.rotate.vy = 0x800;
    GM_Camera.rotate.vz = 0;
    s08b_dword_800E4320++;
}

void s08b_ninja_800C7F74(void)
{
    GV_NearExp8V(&GM_Camera.target, &GM_PlayerPosition, 3);
    GM_Camera.rotate.vx = GV_NearExp4(GM_Camera.rotate.vx, 0x280);
    GM_Camera.rotate.vy = GV_NearExp4(GM_Camera.rotate.vy, 0x800);
    GM_Camera.rotate.vz = 0;
    GM_Camera.track = GV_NearExp2(GM_Camera.track, 8000);
    if (s08b_dword_800E4320 >= 32)
    {
        s08b_ninja_800C79D4(1);
    }
    else
    {
        s08b_dword_800E4320++;
    }
}
void s08b_ninja_800C800C(void)
{
    SVECTOR vec;
    int     state;
    int     result;

    state = *(int *)s08b_dword_800E4318;
    result = 1;

    switch (state)
    {
    case 0:
        s08b_ninja_800C79F0();
        result = 0;
        break;
    case 1:
        s08b_ninja_800C7ED8();
        break;
    case 3:
        s08b_ninja_800C7E14();
        break;
    case 5:
        result = s08b_ninja_800C7A3C();
        break;
    case 6:
        s08b_ninja_800C7B68();
        break;
    case 7:
        result = s08b_ninja_800C7BC8();
        break;
    case 8:
        result = s08b_ninja_800C7CF4();
        break;
    case 2:
        s08b_ninja_800C7F74();
        break;
    }

    if (result != 0)
    {
        GM_Camera.type = 0;
        GV_DirVec3(&GM_Camera.rotate, GM_Camera.track, &vec);
        s08b_ninja_800C7914((short *)&GM_Camera.target, (short *)&vec, (short *)&GM_Camera);
        GM_CameraBoundTrace(0);
        GM_CameraLimitTrace(0);
    }
}

