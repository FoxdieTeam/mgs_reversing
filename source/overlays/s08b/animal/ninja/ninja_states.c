#include "ninja.h"

int s08b_bunsin2_800CF354(Work *work)
{
    int state = work->damage_mode;

    if (state != 0)
    {
        switch (state)
        {
        case 2:
            s08b_bunsin2_800CDE74(work);
            work->think2 = 7;
            work->think3 = 5;
            work->last_damage_mode = 2;
            break;

        case 1:
            work->think2 = 7;
            work->think3 = 23;
            work->last_damage_mode = 1;
            break;

        case 3:
        case 4:
            work->think2 = 7;
            work->think3 = 23;
            work->last_damage_mode = 3;
            break;

        case 6:
            work->think2 = 7;
            work->think3 = 34;
            work->last_damage_mode = 6;
            break;
        }

        return 1;
    }

    if ((unsigned int)(work->think3 - 3) >= 2 && (GM_GameStatus & STATE_CHAFF))
    {
        work->think2 = 9;
        work->think3 = 29;
        return 1;
    }

    return 0;
}

int s08b_bunsin2_800CF464(Work *work)
{
    int state = work->damage_mode;

    if (state != 0)
    {
        switch (state)
        {
        case 2:
            work->think2 = 4;
            work->think3 = 10;
            work->last_damage_mode = 2;
            break;

        case 1:
            work->think2 = 7;
            work->think3 = 23;
            work->last_damage_mode = 1;
            break;

        case 3:
        case 4:
            work->think2 = 7;
            work->think3 = 23;
            work->last_damage_mode = 3;
            break;

        case 6:
            work->think2 = 7;
            work->think3 = 34;
            work->last_damage_mode = 6;
            break;
        }

        return 1;
    }

    if ((unsigned int)(work->think3 - 3) >= 2 && (GM_GameStatus & STATE_CHAFF))
    {
        work->think2 = 9;
        work->think3 = 29;
        return 1;
    }

    return 0;
}

int s08b_bunsin2_800CF54C(Work *work)
{
    int state = work->damage_mode;

    if (state != 0)
    {
        switch (state)
        {
        case 2:
            s08b_dword_800C3448 = 0;
            s08b_bunsin2_800CE2E8(work);
            work->think2 = 7;
            work->think3 = 5;
            break;

        case 1:
            s08b_dword_800C3448 = 0;
            work->think2 = 7;
            work->think3 = 23;
            break;

        case 3:
        case 4:
            work->think2 = 7;
            work->think3 = 23;
            s08b_dword_800C3448++;
            break;

        case 6:
            work->think2 = 7;
            work->think3 = 34;
            break;
        }

        return 1;
    }

    if ((unsigned int)(work->think3 - 3) >= 2 && (GM_GameStatus & STATE_CHAFF))
    {
        work->think2 = 9;
        work->think3 = 29;
        return 1;
    }

    return 0;
}

void s08b_bunsin2_800CF660(Work *work)
{
    switch (work->damage_mode)
    {
    case 2:
        s08b_dword_800C3448 = 0;
        s08b_bunsin2_800CE2E8(work);
        work->think2 = 7;
        work->think3 = 23;
        break;

    case 1:
        s08b_dword_800C3448 = 0;
        work->think2 = 7;
        work->think3 = 23;
        break;

    case 3:
    case 4:
        work->think2 = 7;
        work->think3 = 23;
        s08b_dword_800C3448++;
        break;
    }
}

void s08b_bunsin2_800CF704(Work *work)
{
    int s = work->count3;
    int r;

    if (s == 0)
    {
        s08b_dword_800C3440 = 0;
        s08b_dword_800C3444 = 0;
        s08b_dword_800C3448 = 0;
        s08b_dword_800C344C = 0;
        s08b_dword_800C3450 = 0;
        GM_AlertModeSet(4);
        s08b_bunsin2_800D53E8(1, 60000);
        GM_GameStatus |= STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_PADRELEASE | 0x40;
        GM_VoxStream(work->vox[0], 0);
        s08b_ninja_800C79D4(0);
        work->dir = work->player_dir;
    }
    if (s >= 11)
    {
        r = GM_StreamStatus();
        if (r == -1)
        {
            s08b_ninja_800C79D4(2);
            s08b_bunsin2_800D5434();
            work->route = 0;
            work->route_point = r;
            work->think_time = 0;
            GM_GameStatus &= ~(STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_PADRELEASE | 0x40);
            s08b_bunsin2_800CEB40(work);
            work->think1 = 3;
            work->think2 = 0;
            work->think3 = 24;
            work->think_time = 0;
            work->count3 = 0;
            return;
        }
    }
    if (s < 80)
    {
        work->command = 9;
        work->dir = work->player_dir;
    }
    else if (s == 80)
    {
        work->command = 21;
    }
    else if (s >= 207)
    {
        work->command = 9;
    }
    work->count3 = work->count3 + 1;
}
void s08b_bunsin2_800CF704(Work *work);

void s08b_bunsin2_800CF880(Work *work)
{
    int s;

    if (work->count3 == 0)
    {
        GM_VoxStream(work->vox[1], 0);
        work->dir = work->player_dir;
    }
    if (work->count3 >= 11)
    {
        s = GM_StreamStatus();
        if (s == -1)
        {
            work->route = 0;
            work->route_point = s;
            work->think_time = 0;
            GM_GameStatus &= ~(STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_PADRELEASE | 0x40);
            s08b_bunsin2_800CEB40(work);
            work->think1 = 1;
            work->think2 = 0;
            work->think3 = 23;
            work->think_time = 0;
            work->count3 = 0;
            return;
        }
    }
    work->command = 7;
    work->count3 = work->count3 + 1;
}
void s08b_bunsin2_800CF880(Work *work);

int s08b_bunsin2_800CF950(void)
{
    return 1;
}

int s08b_bunsin2_800CF958(void)
{
    return 1;
}

int s08b_bunsin2_800CF960(Work *work)
{
    CONTROL *control = &work->control;

    if (work->count3 == 5)
    {
        work->clone2 = Bunsin2_800C8F04(control->name, GM_CurrentMap, control, 2);
    }
    else if (work->count3 == 4)
    {
        work->clone1 = Bunsin2_800C8F04(control->name, GM_CurrentMap, control, 1);
    }

    if (work->count3 >= 6)
    {
        work->flags |= NINJA_FLAG_CLONES;
    }
    else
    {
        work->dir = work->player_dir;
    }

    if (work->count3 >= 21)
    {
        return 1;
    }

    work->command = 7;
    work->count3++;
    return 0;
}

int s08b_bunsin2_800CFA30(Work *work)
{
    int v = ++work->count3;
    if (v == 1)
    {
        work->command = 25;
        return 0;
    }
    if (v >= 71)
    {
        work->command = 28;
    }
    return work->count3 >= 161;
}

int s08b_bunsin2_800CFA80(Work *work)
{
    int n = work->count3 + 1;
    work->count3 = n;

    if (n == 1)
    {
        work->field_1A14 = 1;
        work->command = 25;
        if (work->proc_b >= 0)
        {
            GCL_ExecProc(work->proc_b, 0);
        }
        return 0;
    }
    if (n == 60)
    {
        if (GM_StreamStatus() == -1 &&
            GM_GameOverTimer == 0 &&
            GM_Vitality > 0)
        {
            GM_VoxStream(work->vox[18], 0);
        }
    }
    if (work->count3 == 70)
    {
        work->sphere_state = 1;
        s08b_p_sphere_800D9834(&work->body.objs, &work->sphere_state);
    }
    if (work->count3 >= 71)
    {
        work->command = 28;
    }
    if (work->count3 >= 161 && GM_StreamStatus() == -1)
    {
        work->sphere_state = 3;
        return 1;
    }
    return 0;
}
int s08b_bunsin2_800CFA80(Work *work);

int s08b_bunsin2_800CFB98(Work *work)
{
    CONTROL *control = &work->control;
    SVECTOR  vec;
    int      dir;

    if (work->count3 < 10)
    {
        if (work->field_7D8 == 1)
        {
            dir = control->rot.vy + 0x400;
        }
        else
        {
            dir = control->rot.vy - 0x400;
        }

        GV_DirVec2(dir & 0xFFF, 100, &vec);
        control->mov.vx += vec.vx;
        control->mov.vz += vec.vz;
    }

    if (s08b_dword_800E4340 == 1)
    {
        return 1;
    }

    work->command = 7;
    work->count3++;
    return 0;
}

int s08b_bunsin2_800CFC64(Work *work)
{
    work->count3++;
    return s08b_bunsin2_800CEEB8(work, 500);
}

int s08b_bunsin2_800CFC90(Work *work)
{
    s08b_bunsin2_800CEEB8(work, 100);
    if (work->count3 == 0)
    {
        work->command = 1;
        work->count3++;
        return 0;
    }
    if (++work->count3 >= 301)
    {
        return 1;
    }
    return work->actend;
}

int s08b_bunsin2_800CFCF8(Work *work)
{
    if (work->count3 == 0)
    {
        work->field_1B28 = -1;
        s08b_bunsin2_800CE800(work, s08b_bunsin2_800CE584(work));
        work->count3 = work->count3 + 1;
        return 0;
    }
    if (work->count3 == 1)
    {
        work->dir = work->field_1B28;
    }
    work->count3 = work->count3 + 1;
    if (work->count3 >= 301)
    {
        return 1;
    }
    return work->actend;
}
int s08b_bunsin2_800CFD88(Work *work)
{
    if (work->count3 == 0)
    {
        work->command = 5;
    }
    if (work->count3 >= 61 && work->body.is_end != 0)
    {
        return 1;
    }
    work->count3++;
    return 0;
}
int s08b_bunsin2_800CFDE0(Work *work)
{
    if (work->count3 == 0)
    {
        work->command = 6;
    }
    if (work->count3 >= 61)
    {
        printf(" korekorekor\n");
        return 1;
    }
    if (work->body.is_end != 0)
    {
        return 1;
    }
    work->count3++;
    return 0;
}

void s08b_bunsin2_800CFE54(Work *work)
{
    CONTROL *control;
    int limit;

    if (work->count3 < 12)
    {
        work->command = 7;
    }

    if (work->count3 >= 7 && work->count3 < 16)
    {
        work->flags |= NINJA_FLAG_CLOAK;
    }

    if (work->count3 == 10)
    {
        s08b_bunsin2_800CE398(work);
        work->control.mov = work->target_pos;
    }
    else if (work->count3 == 11)
    {
        control = &work->control;
        control->rot.vy = work->player_dir;
        control->turn.vy = work->player_dir;
    }

    switch (GM_GameLevel)
    {
    case GM_LEVEL_NORMAL:
        limit = 15;
        break;
    case GM_LEVEL_HARD:
    case GM_LEVEL_EXTREME:
        limit = 15;
        break;
    default:
        limit = 20;
        break;
    }

    if (limit < work->count3)
    {
        if (work->field_19DC != 0)
        {
            work->think3 = 0x20;
            work->field_19DC = 0;
            work->count3 = 0;
            return;
        }

        if (GM_PlayerStatus & (PLAYER_CB_BOX | PLAYER_GROUND | PLAYER_SQUAT))
        {
            work->think3 = 0x13;
        }
        else
        {
            work->think3 = 0x14;
        }

        if (GM_GameLevel > GM_LEVEL_EASY)
        {
            if (work->life < 41)
            {
                work->field_19DC = GV_Time % 2;
                printf((char *)s08b_aDcountd_800E39B8, work->field_19DC);
            }
        }
        else
        {
            work->field_19DC = 0;
        }
        work->count3 = 0;
    }

    work->count3++;
}

int s08b_bunsin2_800D0004(Work *work)
{
    if (work->count3 == 0)
    {
        s08b_bunsin2_800CE398(work);
        work->command = 6;
    }
    if (work->count3 >= 31 && work->body.is_end != 0)
    {
        return 1;
    }
    work->count3++;
    return 0;
}

int s08b_bunsin2_800D0078(Work *work)
{
    if (work->count3 == 0)
    {
        work->command = 5;
    }

    if (work->count3 == 30)
    {
        if (GM_ItemTypes[GM_Item + 1] & 2)
        {
            GM_Item = -1;
        }

        if (GM_WeaponTypes[GM_Weapon + 1] & 0x200)
        {
            GM_Weapon = -1;
        }

        if (GM_GameOverTimer == 0 && GM_Vitality > 0)
        {
            GM_GameStatus |= STATE_PADRELEASE | STATE_MENU_DISABLE | STATE_LIFE_OFF | STATE_RADIO_OFF | STATE_CUT_IN;
            s08b_ninja_800C79D4(5);
        }

        s08b_bunsin2_800D53E8(0, 60000);
    }

    if (work->body.is_end != 0)
    {
        return 1;
    }

    work->count3++;
    return 0;
}

int s08b_bunsin2_800D018C(Work *work)
{
    if (work->count3 == 0)
    {
        s08b_bunsin2_800CE21C(work);
        work->command = 5;
    }
    if (work->count3 >= 61 && work->body.is_end != 0)
    {
        return 1;
    }
    work->count3++;
    return 0;
}

int s08b_bunsin2_800D0200(Work *work)
{
    int v;

    if (work->count3 == 0)
    {
        s08b_bunsin2_800CDE74(work);
    }
    s08b_bunsin2_800CEEB8(work, 100);

    v = work->count3;
    if (v == 0)
    {
        work->command = 1;
        work->count3 = work->count3 + 1;
        return 0;
    }
    {
        int ret = work->body.is_end;
        work->count3 = v + 1;
        return ret;
    }
}
int s08b_bunsin2_800D0278(Work *work)
{
    if (work->count3 >= 121)
    {
        return 1;
    }
    return work->actend;
}

int s08b_bunsin2_800D02A0(Work *work)
{
    int v = ++work->count3;
    if (v == 1)
    {
        work->command = 25;
        return 0;
    }
    if (v >= 301)
    {
        return 1;
    }
    return work->actend;
}

int s08b_bunsin2_800D02E8(Work *work)
{
    int v = ++work->count3;
    if (v == 1)
    {
        work->command = 25;
        return 0;
    }
    if (v >= 301)
    {
        return 1;
    }
    return work->actend;
}

int s08b_bunsin2_800D0330(Work *work)
{
    if (work->damage_mode != 0)
    {
        GM_StreamPlayStop();
        work->think3 = 23;
        return 1;
    }
    if (okajima_CHAF_LIFE < 90)
    {
        GM_StreamPlayStop();
        work->think3 = 28;
        return 1;
    }
    if (work->count3 == 0 &&
        GM_StreamStatus() == -1 &&
        GM_GameOverTimer == 0 &&
        GM_Vitality > 0)
    {
        GM_VoxStream(work->vox[17], 0);
    }
    work->command = 26;
    work->count3 = work->count3 + 1;
    return 0;
}
int s08b_bunsin2_800D0410(Work *work)
{
    if (!(GM_GameStatus & STATE_CHAFF))
    {
        return 1;
    }
    work->command = 27;
    work->count3++;
    return 0;
}

int s08b_bunsin2_800D044C(Work *work)
{
    int time;

    time = work->count3 + 1;
    work->count3 = time;

    if (time == 1)
    {
        work->command = 25;
        return 0;
    }

    if (time == 50)
    {
        NewBlast(&work->body.objs->objs[4].world, blast_data_8009F4B8);
    }

    if (time == 60)
    {
        NewBlast(&work->body.objs->objs[7].world, blast_data_8009F4B8);
    }

    if (time == 65)
    {
        NewBlast(&work->body.objs->objs[12].world, blast_data_8009F4B8);
    }

    if (time == 69)
    {
        NewBlast(&work->body.objs->objs[1].world, blast_data_8009F4B8);
    }

    if (work->count3 >= 301)
    {
        return 1;
    }

    return work->actend;
}

int s08b_bunsin2_800D0530(Work *work)
{
    int v;

    v = work->count3;
    work->command = 22;
    v++;
    work->count3 = v;
    return v >= 31;
}

const char s08b_aDcountd_800E39B8[] = " d_count = %d \n";

int s08b_bunsin2_800D0550(Work *work)
{
    int slot = 7;

    if (work->count3 == 0)
    {
        if (GM_StreamStatus() == -1)
        {
            switch (s08b_dword_800C344C)
            {
            case 2:
                slot = 9;
                break;

            case 3:
                slot = 4;
                break;

            case 4:
                slot = 12;
                break;

            case 0:
            case 5:
                slot = 7;
                break;

            case 1:
            case 6:
                slot = 8;
                break;
            }

            if (GM_GameOverTimer == 0 && GM_Vitality > 0)
            {
                GM_VoxStream(work->vox[slot], 0);
            }

            s08b_dword_800C344C++;
            if (s08b_dword_800C344C >= 6)
            {
                s08b_dword_800C344C = 4;
            }

            work->count3++;
            return 0;
        }
    }

    if (work->count3 >= 61 && GM_StreamStatus() == -1)
    {
        return 1;
    }

    work->count3++;
    return 0;
}

int s08b_bunsin2_800D0688(Work *work)
{
    return work->count3++;
}

int s08b_bunsin2_800D06A0(Work *work)
{
    int count = work->count3;
    int n;

    if (count == 0)
    {
        GM_StreamPlayStop();
        work->count3++;
        return 0;
    }
    n = count + 1;
    work->count3 = n;
    if (n >= 301)
    {
        return 1;
    }
    if (n >= 121 && work->motion == 0)
    {
        return 1;
    }
    return work->actend;
}
int s08b_bunsin2_800D0720(Work *work)
{
    int val;

    val = work->target_pos.pad;
    return val & 0x1F;
}

int s08b_bunsin2_800D072C(Work *work)
{
    int r1;
    int a0, a1;

    s08b_bunsin2_800CDF68(work);
    r1 = s08b_bunsin2_800CEE18(work);
    a0 = work->field_1978 & 0xFF;
    a1 = work->field_197C & 0xFF;
    work->count3++;
    if (s08b_bunsin2_800CEF34(a0, a1))
    {
        return 2;
    }
    return r1;
}

int s08b_bunsin2_800D0784(Work *work)
{
    int address;

    s08b_bunsin2_800CDF68(work);

    if (work->count3 & 0x10)
    {
        address = HZD_GetAddress(work->control.map->hzd, &work->control.mov, -1);
        work->field_1978 = address;
        if (HZD_ReachTo(work->control.map->hzd, address, work->target_addr) >= 2)
        {
            return 1;
        }
    }

    work->dir = work->player_dir;
    work->count3++;
    return 0;
}

int s08b_bunsin2_800D0814(Work *work)
{
    int r1 = s08b_bunsin2_800CEE68(work);
    int a0 = work->field_1978 & 0xFF;
    int a1 = work->field_197C & 0xFF;
    int r2;

    work->count3++;
    r2 = s08b_bunsin2_800CEF34(a0, a1);
    if (r2 != 0)
    {
        return 2;
    }
    return r1;
}

int s08b_bunsin2_800D0864(Work *work)
{
    SVECTOR vec;

    GV_SubVec3(&work->target_pos, &work->control.mov, &vec);
    vec.vy = 0;
    work->dir = GV_VecDir2(&vec);
    if (GV_VecLen3(&vec) < 0x12C)
    {
        return 1;
    }
    work->count3++;
    return 0;
}

int s08b_bunsin2_800D08C8(work)
Work *work;
{
    int r1;
    int a0, a1;

    r1 = s08b_bunsin2_800CEE68(work);
    a0 = work->field_1978 & 0xFF;
    a1 = work->field_197C & 0xFF;
    work->count3++;

    if (s08b_bunsin2_800CEF34(a0, a1))
    {
        return 2;
    }

    if (r1 != 0)
    {
        if ((unsigned int)s08b_bunsin2_800CEA34(work, GM_PlayerAddress) >= 3)
        {
            return 1;
        }
    }

    return 0;
}
int s08b_bunsin2_800D093C(Work *work)
{
    if (work->count3 == 0)
    {
        s08b_bunsin2_800CE0A4(work);
        work->command = 5;
    }
    if (work->count3 >= 11)
    {
        work->flags |= NINJA_FLAG_CLOAK;
    }
    if (work->count3 >= 61)
    {
        return 1;
    }
    work->count3 = work->count3 + 1;
    return 0;
}
int s08b_bunsin2_800D09C4(Work *work)
{
    int g;
    int threshold;

    if (work->count3 == 0)
    {
        work->dir = work->player_dir;
        s08b_dword_800C3450 = s08b_dword_800C3450 + 1;
    }
    work->flags |= NINJA_FLAG_CLOAK;

    g = GM_GameLevel;
    if (g == 1)
    {
        threshold = 150;
    }
    else if (g <= 0)
    {
        threshold = 450;
    }
    else if (g < 4)
    {
        threshold = 90;
    }
    else
    {
        threshold = 450;
    }

    if (threshold < work->count3)
    {
        return 1;
    }
    work->count3 = work->count3 + 1;
    return 0;
}
int s08b_bunsin2_800D0A54(work)
Work *work;
{
    work->command = 8;
    work->dir = work->player_dir;
    if (work->player_dist < 2000)
    {
        return 1;
    }
    work->count3++;
    return 0;
}

void s08b_bunsin2_800D0A90(Work *work)
{
    int g;
    int threshold;

    work->command = 8;
    work->dir = work->player_dir;
    if (work->count3 == 0)
    {
        work->field_19DC = work->field_19DC + 1;
    }

    g = GM_GameLevel;
    if (g == 1)
    {
        threshold = 15;
    }
    else if (g <= 0)
    {
        threshold = 60;
    }
    else if (g < 4)
    {
        threshold = 1;
    }
    else
    {
        threshold = 60;
    }

    if (threshold < work->count3)
    {
        work->think2 = 3;
        work->think3 = 8;
        work->count3 = 0;
    }
    else
    {
        work->count3 = work->count3 + 1;
    }
}
void s08b_bunsin2_800D0B1C(Work *work)
{
    work->command = 7;
    if (work->count3 >= 11)
    {
        work->think3 = 5;
        work->count3 = 0;
    }
    else
    {
        work->count3++;
    }
}

void s08b_bunsin2_800D0B4C(Work *work)
{
    int distance;
    int threshold;

    work->dir = work->player_dir;
    distance = work->player_dist;

    if (work->count3 == 0)
    {
        work->field_19E0 = 0;
        work->field_1A0C = 0;
    }

    if (GM_Weapon != WP_None)
    {
        work->think3 = 0x20;
        work->count3 = 0;
        work->field_1A0C = 1;
        return;
    }

    if (s08b_bunsin2_800CF354(work) != 0)
    {
        work->count3 = 0;
        work->think_time = 0;
        work->field_19B8 = 1;
        return;
    }

    if (distance >= 0xFA1)
    {
        work->think2 = 2;
        work->think3 = 8;
        work->count3 = 0;
        return;
    }

    if (distance < 0x3E8 && (!(GM_PlayerStatus & (PLAYER_CB_BOX | PLAYER_GROUND | PLAYER_SQUAT)) || !(GV_Time & 3)))
    {
        work->field_19E0++;
    }

    if (distance < 0x1F4 || work->field_19E0 >= 0x10)
    {
        work->think2 = 6;
        work->think3 = 0xF;
        work->count3 = 0;
        return;
    }

    switch (GM_GameLevel)
    {
    case GM_LEVEL_NORMAL:
        threshold = 15;
        break;
    case GM_LEVEL_HARD:
    case GM_LEVEL_EXTREME:
        threshold = 2;
        break;
    default:
        threshold = 30;
        break;
    }

    if (threshold < work->count3)
    {
        work->think2 = 6;
        work->think3 = distance < 0x3E8 ? 0xF : 0x10;
        work->count3 = 0;
        return;
    }

    work->command = 9;
    work->count3++;
}
void s08b_bunsin2_800D0CD8(Work *work)
{
    work->dir = work->player_dir;
    if (s08b_bunsin2_800CF354(work))
    {
        work->count3 = 0;
        work->think_time = 0;
        work->field_19B8 = 1;
        return;
    }
    if (work->count3 == 0)
    {
        s08b_bunsin2_800D4FBC(&work->body.objs->objs[6].world, 0);
    }
    if (work->count3 >= 31)
    {
        s08b_bunsin2_800CDE74(work);
        work->think2 = 1;
        work->think3 = 26;
        work->count3 = 0;
    }
    else
    {
        work->command = 9;
        work->count3 = work->count3 + 1;
    }
}
void s08b_bunsin2_800D0D80(Work *work)
{
    int dist;

    work->dir = work->player_dir;
    dist = work->player_dist;

    if (work->count3 == 0)
    {
        work->field_19E0 = 0;
    }

    if (s08b_bunsin2_800CF54C(work) != 0)
    {
        work->count3 = 0;
        work->think_time = 0;
        work->field_19B8 = 1;
        return;
    }

    if (dist >= 3001)
    {
        work->think2 = 3;
        work->think3 = 8;
        work->count3 = 0;
        return;
    }

    if (dist < 1000)
    {
        if (!(GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND | PLAYER_CB_BOX)) || (GV_Time & 3) == 0)
        {
            work->field_19E0++;
        }
    }

    if (dist < 500 || work->field_19E0 >= 16)
    {
        work->think2 = 6;
        work->think3 = 15;
        work->count3 = 0;
        return;
    }

    if (work->count3 >= 31)
    {
        work->think2 = 6;
        if (dist < 1000)
        {
            work->think3 = 15;
        }
        else
        {
            work->think3 = 16;
        }

        work->count3 = 0;
        return;
    }

    work->command = 9;
    work->count3++;
}
void s08b_bunsin2_800D0EB8(Work *work)
{
    int limit;

    work->command = 8;
    work->dir = work->player_dir;

    if (GM_GameLevel == GM_LEVEL_NORMAL)
    {
        limit = 15;
    }
    else
    {
        limit = 30;
        if (GM_GameLevel > GM_LEVEL_EASY)
        {
            if (GM_GameLevel < GM_LEVEL_EXTREME + 1)
            {
                limit = 5;
            }
        }
    }

    if (limit < work->count3 && !(GM_PlayerStatus & PLAYER_DOWNED))
    {
        work->think2 = 5;
        work->think3 = 24;
        work->count3 = 0;
        return;
    }

    if (work->count3 >= 61)
    {
        work->think3 = 19;
        work->count3 = 0;
        return;
    }

    work->count3++;
}

int s08b_bunsin2_800D0F54(Work *work)
{
    work->command = 7;
    work->dir = work->player_dir;
    if (work->count3 >= 11)
    {
        return 1;
    }
    work->count3++;
    return 0;
}

int s08b_bunsin2_800D0F88(Work *work)
{
    int limit;
    int level;

    if (work->count3 == 0)
    {
        work->dir = work->player_dir;
    }

    level = GM_GameLevel;
    limit = 5;
    if (level == GM_LEVEL_NORMAL)
    {
        work->flags |= NINJA_FLAG_CLOAK;
    }
    else if (level > GM_LEVEL_EASY)
    {
        if (level < GM_LEVEL_EXTREME + 1)
        {
            limit = 1;
            work->flags |= NINJA_FLAG_CLOAK;
        }
        else
        {
            limit = 10;
        }
    }
    else
    {
        limit = 10;
    }

    if (limit < work->count3)
    {
        return 1;
    }

    work->count3++;
    return 0;
}
int s08b_bunsin2_800D1014(Work *work)
{
    int g;
    int threshold;
    int n;

    g = GM_GameLevel;
    if (g == 1)
    {
        threshold = 4;
    }
    else if (g <= 0)
    {
        threshold = 10;
    }
    else if (g < 4)
    {
        threshold = 1;
    }
    else
    {
        threshold = 10;
    }

    if (threshold < work->count3)
    {
        if (GM_PlayerStatus & 0x1060)
        {
            work->command = 18;
        }
        else if (GM_Weapon == -1)
        {
            work->command = 17;
        }
        else
        {
            work->command = 12;
        }
    }
    else
    {
        work->command = 7;
    }

    n = work->count3 + 1;
    work->count3 = n;
    if (n >= 301)
    {
        return 1;
    }
    if (n >= 9)
    {
        return work->actend;
    }
    return 0;
}
int s08b_bunsin2_800D10C4(Work *work)
{
    if (GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND | PLAYER_CB_BOX))
    {
        work->command = 18;
    }
    else if (GM_Weapon == WP_None)
    {
        work->command = 16;
    }
    else
    {
        work->command = 13;
    }
    if (++work->count3 == 1)
    {
        return 0;
    }
    if (work->count3 >= 301)
    {
        return 1;
    }
    return work->actend;
}

int s08b_bunsin2_800D1138(Work *work)
{
    if (work->count3 == 0)
    {
        if (GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND | PLAYER_CB_BOX))
        {
            work->command = 18;
        }
        else
        {
            work->command = 14;
        }
    }
    if (++work->count3 == 1)
    {
        return 0;
    }
    if (work->count3 >= 301)
    {
        return 1;
    }
    return work->actend;
}

int s08b_bunsin2_800D11A8(Work *work)
{
    if (work->count3 == 0)
    {
        if (GM_PlayerStatus & (PLAYER_SQUAT | PLAYER_GROUND | PLAYER_CB_BOX))
        {
            work->command = 18;
        }
        else
        {
            work->command = 15;
        }
    }
    if (++work->count3 == 1)
    {
        return 0;
    }
    if (work->count3 >= 301)
    {
        return 1;
    }
    return work->actend;
}

int s08b_bunsin2_800D1218(Work *work)
{
    int v;
    work->command = 16;
    v = ++work->count3;
    if (v == 1)
    {
        return 0;
    }
    if (v >= 301)
    {
        return 1;
    }
    return work->actend;
}

int s08b_bunsin2_800D125C(Work *work)
{
    int v;
    work->command = 17;
    v = ++work->count3;
    if (v == 1)
    {
        return 0;
    }
    if (v >= 301)
    {
        return 1;
    }
    return work->actend;
}

#pragma INCLUDE_ASM("asm/overlays/s08b/s08b_bunsin2_800D12A0.s")
int s08b_bunsin2_800D12A0(Work *work);

int s08b_bunsin2_800D12EC(Work *work)
{
    work->command = 19;
    if (work->count3 == 0)
    {
        work->dir = work->player_dir;
        work->count3 = 1;
        s08b_bunsin2_800CDF68(work);
        return 0;
    }
    if (++work->count3 >= 301)
    {
        return 1;
    }
    return work->actend;
}

int s08b_bunsin2_800D1348(Work *work)
{
    int v;
    work->command = 20;
    v = ++work->count3;
    if (v == 1)
    {
        return 0;
    }
    if (v >= 301)
    {
        return 1;
    }
    return work->actend;
}

int s08b_bunsin2_800D138C(Work *work)
{
    if (work->count3 == 0)
    {
        work->sphere_state = 1;
        s08b_p_sphere_800D9834(&work->body.objs, &work->sphere_state);
    }
    if (work->count3 >= 31)
    {
        return 1;
    }
    work->command = 28;
    work->count3 = work->count3 + 1;
    return 0;
}
int s08b_bunsin2_800D1400(Work *work)
{
    int cond;

    switch (work->field_19E0)
    {
    case 1:
        cond = work->count3 < 31;
        break;
    case 2:
        cond = work->count3 < 16;
        break;
    default:
        cond = work->count3 < 11;
        break;
    }

    if (!cond)
    {
        return 1;
    }

    if (work->count3 == 4 &&
        work->field_19DC % 3 == 0 &&
        GM_StreamStatus() == -1 &&
        GM_GameOverTimer == 0 &&
        GM_Vitality > 0)
    {
        GM_VoxStream(work->vox[7], 0);
    }
    work->command = 29;
    work->count3 = work->count3 + 1;
    return 0;
}
int s08b_bunsin2_800D1514(Work *work)
{
    int below;

    switch (work->field_19E0)
    {
    case 1:
        below = work->count3 < 61;
        break;
    case 2:
        below = work->count3 < 46;
        break;
    default:
        below = work->count3 < 31;
        break;
    }
    if (below)
    {
        work->command = 30;
        work->count3++;
        return 0;
    }
    return 1;
}

int s08b_bunsin2_800D1588(Work *work)
{
    int s = work->count3;

    if (s == 0)
    {
        if (GM_StreamStatus() == -1 &&
            GM_GameOverTimer == 0 &&
            GM_Vitality > 0)
        {
            GM_VoxStream(work->vox[6], 0);
        }
    }
    if (s == 1)
    {
        return 1;
    }
    work->command = 8;
    work->dir = work->player_dir;
    work->count3 = work->count3 + 1;
    return 0;
}
int s08b_bunsin2_800D1638(Work *work)
{
    int s = work->count3;

    if (s == 10)
    {
        if (GM_GameOverTimer == 0 && GM_Vitality > 0)
        {
            GM_VoxStream(work->vox[3], 0);
        }
    }
    if (s >= 131 && GM_StreamStatus() == -1)
    {
        s08b_ninja_800C79D4(2);
        GM_GameStatus &= ~(STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_PADRELEASE | 0x40);
        s08b_bunsin2_800D5434();
        return 1;
    }
    work->dir = work->player_dir;
    if (s < 100)
    {
        work->command = 8;
    }
    else if (s == 100)
    {
        work->command = 10;
    }
    else if (s >= 205)
    {
        work->command = 8;
    }
    work->count3 = work->count3 + 1;
    return 0;
}
int s08b_bunsin2_800D1738(Work *work)
{
    if (work->count3 == 0)
    {
        if (GM_StreamStatus() == -1 &&
            GM_GameOverTimer == 0 &&
            GM_Vitality > 0)
        {
            GM_VoxStream(work->vox[1], 0);
        }
        if (work->proc_w >= 0)
        {
            GCL_ExecProc(work->proc_w, 0);
        }
    }
    if (work->count3 >= 2)
    {
        return 1;
    }
    work->command = 8;
    work->dir = work->player_dir;
    work->count3 = work->count3 + 1;
    return 0;
}
int s08b_bunsin2_800D17F8(Work *work)
{
    if (work->count3 == 0)
    {
        if (GM_ItemTypes[GM_Item + 1] & 2)
        {
            GM_Item = -1;
        }
        if (GM_WeaponTypes[GM_Weapon + 1] & 0x200)
        {
            GM_Weapon = -1;
        }
        if (GM_GameOverTimer == 0 && GM_Vitality > 0)
        {
            GM_GameStatus |= STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_PADRELEASE | 0x40;
            s08b_ninja_800C79D4(7);
        }
    }
    if (work->count3 == 30)
    {
        if (GM_StreamStatus() == -1 &&
            GM_GameOverTimer == 0 &&
            GM_Vitality > 0)
        {
            GM_VoxStream(work->vox[12], 0);
        }
    }
    work->command = 8;
    work->dir = work->player_dir;
    if (work->count3 >= 31 && GM_StreamStatus() == -1)
    {
        return 1;
    }
    work->count3 = work->count3 + 1;
    return 0;
}
int s08b_bunsin2_800D195C(Work *work)
{
    if (work->count3 == 0)
    {
        if (GM_StreamStatus() == -1 &&
            GM_GameOverTimer == 0 &&
            GM_Vitality > 0)
        {
            GM_VoxStream(work->vox[14], 0);
        }
    }
    work->command = 9;
    work->dir = work->player_dir;
    work->flags |= NINJA_FLAG_CLOAK;
    if (work->count3 >= 31 && GM_StreamStatus() == -1)
    {
        return 1;
    }
    work->count3 = work->count3 + 1;
    return 0;
}
int s08b_bunsin2_800D1A18(Work *work)
{
    work->flags |= NINJA_FLAG_CLOAK;
    if (work->count3 == 0)
    {
        s08b_bunsin2_800CE0A4(work);
        work->command = 5;
    }
    if (work->count3 == 30)
    {
        if (GM_GameOverTimer == 0 && GM_Vitality > 0)
        {
            s08b_ninja_800C79D4(6);
        }
    }
    if (work->count3 >= 131 && GM_StreamStatus() == -1)
    {
        s08b_ninja_800C79D4(1);
        GM_GameStatus &= ~(STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_PADRELEASE | 0x40);
        s08b_bunsin2_800D5434();
        return 1;
    }
    work->count3 = work->count3 + 1;
    return 0;
}
int s08b_bunsin2_800D1AF8(Work *work)
{
    if (work->count3 == 0)
    {
        if (GM_ItemTypes[GM_Item + 1] & 2)
        {
            GM_Item = -1;
        }
        if (GM_WeaponTypes[GM_Weapon + 1] & 0x200)
        {
            GM_Weapon = -1;
        }
        if (GM_GameOverTimer == 0 && GM_Vitality > 0)
        {
            GM_GameStatus |= STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_PADRELEASE | 0x40;
            s08b_ninja_800C79D4(8);
        }
    }
    if (work->count3 == 30)
    {
        if (GM_StreamStatus() == -1 && GM_GameOverTimer == 0 && GM_Vitality > 0)
        {
            GM_VoxStream(work->vox[5], 0);
        }
    }
    if (work->count3 == 130)
    {
        if (GM_StreamStatus() == -1 && GM_GameOverTimer == 0 && GM_Vitality > 0)
        {
            GM_VoxStream(work->vox[10], 0);
        }
    }
    work->dir = work->player_dir;
    if (work->count3 >= 131)
    {
        work->command = 23;
    }
    else
    {
        work->command = 24;
    }
    if (work->count3 >= 231 && GM_StreamStatus() == -1)
    {
        s08b_ninja_800C79D4(1);
        GM_GameStatus &= ~(STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_PADRELEASE | 0x40);
        s08b_bunsin2_800D5434();
        return 1;
    }
    work->count3 = work->count3 + 1;
    return 0;
}
void s08b_bunsin2_800D1CF4(Work *work)
{
    switch (work->think3)
    {
    case 0:
        s08b_bunsin2_800CF704(work);
        break;
    case 1:
        s08b_bunsin2_800CF880(work);
        break;
    }
}

void s08b_bunsin2_800D1D44(Work *work)
{
    switch (work->think3)
    {
    case 24:
        s08b_bunsin2_800D0B4C(work);
        break;
    case 7:
        if (s08b_bunsin2_800CFCF8(work) != 0)
        {
            work->think3 = 24;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;
    case 32:
        s08b_bunsin2_800D0CD8(work);
        break;
    }
}
void s08b_bunsin2_800D1DE0(Work *work)
{
    extern int s08b_bunsin2_800CF958();

    switch (work->think3)
    {
    case 0:
        if (s08b_bunsin2_800CF958(work) != 0)
        {
            work->think2 = 7;
            work->think3 = 24;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;

    case 24:
        s08b_bunsin2_800D0D80(work);
        break;

    case 36:
        if (s08b_bunsin2_800D1588(work) != 0)
        {
            work->think3 = 24;
            work->count3 = 0;
        }

        if (s08b_bunsin2_800CF54C(work) != 0)
        {
            work->count3 = 0;
            work->think_time = 0;
            work->field_19B8 = 1;
        }
        break;

    case 5:
        if (s08b_bunsin2_800D0004(work) != 0)
        {
            work->think3 = 24;
            work->count3 = 0;
        }
        break;

    case 7:
        if (s08b_bunsin2_800CFCF8(work) != 0)
        {
            work->think3 = 24;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D1EC8(Work *work)
{
    extern int s08b_bunsin2_800CF950();
    switch (work->think3)
    {
    case 0:
        if (s08b_bunsin2_800CF950(work) != 0)
        {
            s08b_bunsin2_800CE024(work);
            work->think3 = 5;
            work->count3 = 0;
        }
        break;
    case 5:
        if (s08b_bunsin2_800CFDE0(work) != 0)
        {
            work->think3 = 23;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;
    case 23:
        if (s08b_bunsin2_800D0688(work) >= 151)
        {
            work->think2 = 4;
            work->think3 = 10;
            work->think_time = 0;
            work->count3 = 0;
        }
        else
        {
            work->command = 22;
        }
        break;
    }
}
void s08b_bunsin2_800D1F9C(Work *work)
{
    switch (work->think3)
    {
    case 5:
        if (s08b_bunsin2_800D018C(work) != 0)
        {
            work->think3 = 23;
            work->count3 = 0;
        }
        break;

    case 23:
        if (s08b_bunsin2_800D0688(work) >= 151 || work->player_dist < 3000)
        {
            work->think3 = 0;
            work->count3 = 0;
            return;
        }

        work->command = 22;
        break;

    case 0:
        if (s08b_bunsin2_800CF960(work) != 0)
        {
            s08b_dword_800E4340 = 1;
            s08b_bunsin2_800CE180(work);
            work->think3 = 3;
            work->count3 = 0;
            return;
        }
        break;

    case 3:
        work->flags |= NINJA_FLAG_CLONES;
        if (s08b_bunsin2_800CFD88(work) != 0)
        {
            work->think2 = 2;
            work->think3 = 8;
            work->count3 = 0;
        }
        break;
    }

    if (work->damage_mode != 0)
    {
        work->think2 = 7;
        work->think3 = 31;

        if (work->clone1 != NULL)
        {
            GV_DestroyActor(work->clone1);
            work->clone1 = NULL;
        }

        if (work->clone2 != NULL)
        {
            GV_DestroyActor(work->clone2);
            work->clone2 = NULL;
        }

        work->count3 = 0;
        work->think_time = 0;
    }
}

void s08b_bunsin2_800D2104(Work *work)
{
    if (work->think3 == 0 && s08b_bunsin2_800CFA30(work))
    {
        work->think2 = 1;
        work->think3 = 6;
        work->count3 = 0;
        work->field_19E0 = 0;
    }
}

void s08b_bunsin2_800D2158(Work *work)
{
    if (work->think3 == 0 && s08b_bunsin2_800CFA80(work))
    {
        work->field_19E0 = 0;
        work->field_19DC = 0;
        s08b_bunsin2_800CE9BC(work);
        work->think2 = 1;
        work->think3 = 5;
        work->count3 = 0;
    }
}

void s08b_bunsin2_800D21B8(Work *work)
{
    switch (work->think3)
    {
    case 23:
        if (s08b_bunsin2_800D06A0(work))
        {
            if (work->last_damage_mode == 1)
            {
                if (work->player_dist < 1200)
                {
                    work->think2 = 5;
                    work->think3 = 5;
                }
                else
                {
                    work->think2 = 3;
                    work->think3 = 8;
                }
            }
            else
            {
                if (work->life < 6)
                {
                    work->think1 = 7;
                    work->think2 = 0;
                    work->think3 = 0;
                }
                else
                {
                    work->think3 = 35;
                }
            }
            work->count3 = 0;
        }
        break;
    case 28:
        if (s08b_bunsin2_800D02E8(work))
        {
            work->think3 = 35;
            work->count3 = 0;
        }
        break;
    case 35:
        if (s08b_bunsin2_800D0550(work))
        {
            if (work->player_dist < 1200)
            {
                work->think2 = 5;
                work->think3 = 5;
            }
            else
            {
                work->think2 = 3;
                work->think3 = 8;
            }
            work->count3 = 0;
        }
        else
        {
            work->command = 22;
        }
        break;
    case 5:
        if (s08b_bunsin2_800CFDE0(work))
        {
            work->think2 = 3;
            work->think3 = 8;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D231C(Work *work)
{
    switch (work->think3)
    {
    case 23:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D06A0(work))
        {
            if (work->life < 6)
            {
                work->think1 = 7;
                work->think2 = 0;
                work->think3 = 0;
            }
            else
            {
                work->think3 = 28;
            }
            work->count3 = 0;
        }
        break;
    case 29:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D0330(work))
        {
            work->count3 = 0;
        }
        break;
    case 28:
        if (s08b_bunsin2_800D0410(work))
        {
            if (work->player_dist < 1200)
            {
                work->think2 = 5;
                work->think3 = 5;
            }
            else
            {
                work->think2 = 3;
                work->think3 = 8;
            }
            work->think_time = 0;
            work->count3 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D2420(Work *work)
{
    switch (work->think3)
    {
    case 23:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D06A0(work) != 0)
        {
            if (work->life < 6)
            {
                work->think1 = 7;
                work->think2 = 0;
                work->think3 = 0;
            }
            else
            {
                work->think3 = 28;
            }

            work->count3 = 0;
        }
        break;

    case 29:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D0330(work) != 0)
        {
            work->count3 = 0;
        }
        break;

    case 28:
        if (s08b_bunsin2_800D0410(work) != 0)
        {
            s08b_bunsin2_800CDE74(work);
            work->think2 = 1;
            work->think3 = 26;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D2510(Work *work)
{
    switch (work->think3)
    {
    case 23:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D06A0(work) != 0)
        {
            if (work->life < 6)
            {
                work->think1 = 7;
                work->think2 = 0;
                work->think3 = 0;
            }
            else
            {
                work->think3 = 28;
            }

            work->count3 = 0;
        }
        break;

    case 29:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D0330(work) == 0)
        {
            work->flags |= NINJA_FLAG_CLOAK;
        }
        else
        {
            work->count3 = 0;
        }
        break;

    case 28:
        if (s08b_bunsin2_800D0410(work) != 0)
        {
            work->think2 = 4;
            work->think3 = 10;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D2600(Work *work)
{
    int time;
    int divisor;
    int dist;
    int command;

    switch (work->think3)
    {
    case 23:
        if (s08b_bunsin2_800D06A0(work) != 0)
        {
            time = work->life;
            if (time < 6)
            {
                work->think1 = 7;
                work->think2 = 0;
                work->think3 = 0;
            }
            else
            {
                if (GM_GameStatus & STATE_CHAFF)
                {
                    work->think2 = 9;
                    work->think3 = 28;
                }
                else if (work->last_damage_mode == 3)
                {
                    if (s08b_dword_800C3448 == 0)
                    {
                        s08b_dword_800C3448 = 2;
                        s08b_bunsin2_800CE2E8(work);
                        work->think2 = 8;
                        work->think3 = 5;
                    }
                    else if (time < 121)
                    {
                        s08b_bunsin2_800CE2E8(work);
                        work->think1 = 2;
                        work->think2 = 8;
                        work->think3 = 5;
                    }
                    else
                    {
                        work->field_19DC++;

                        divisor = 3;
                        if (GM_GameLevel != GM_LEVEL_NORMAL)
                        {
                            divisor = 4;
                            if (GM_GameLevel > GM_LEVEL_EASY)
                            {
                                if (GM_GameLevel < GM_LEVEL_EXTREME + 1)
                                {
                                    divisor = 2;
                                }
                            }
                        }

                        if (work->field_19DC % divisor == 0)
                        {
                            work->think2 = 6;
                            work->think3 = 19;
                        }
                        else
                        {
                            work->think3 = 7;
                        }
                    }
                }
                else
                {
                    s08b_bunsin2_800CDE74(work);
                    work->think2 = 1;
                    work->think3 = 26;
                }
            }

            work->think_time = 0;
            work->count3 = 0;
        }
        break;

    case 34:
        if (s08b_bunsin2_800D06A0(work) != 0)
        {
            work->think3 = 7;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;

    case 7:
        if (s08b_bunsin2_800CFCF8(work) != 0)
        {
            dist = work->player_dist;
            if (dist < 1000)
            {
                work->think2 = 6;
                work->think3 = 15;
            }
            else if (dist < 5000)
            {
                work->think2 = 6;
                work->think3 = 16;
            }
            else
            {
                command = 24;
                if (work->field_1A0C != 0)
                {
                    s08b_bunsin2_800CDE74(work);
                    work->think2 = 1;
                    work->think3 = 26;
                }
                else
                {
                    work->think2 = 0;
                    work->think3 = command;
                }
            }

            work->think_time = 0;
            work->count3 = 0;
        }
        break;

    case 5:
        if (s08b_bunsin2_800CFDE0(work) != 0)
        {
            s08b_bunsin2_800CDE74(work);
            work->think2 = 1;
            work->think3 = 26;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D2860(Work *work)
{
    switch (work->think3)
    {
    case 23:
        if (s08b_bunsin2_800D06A0(work) != 0)
        {
            if (work->last_damage_mode == 3)
            {
                work->field_19DC++;
            }

            if (work->life < 6)
            {
                work->think1 = 7;
                work->think2 = 0;
                work->think3 = 0;
            }
            else if (work->field_19DC >= 3)
            {
                s08b_bunsin2_800CE2E8(work);
                work->think2 = 8;
                work->think1 = 0;
                work->think3 = 5;
            }
            else
            {
                work->think2 = 4;
                work->think3 = 10;
            }

            work->think_time = 0;
            work->count3 = 0;
        }
        break;

    case 34:
        if (s08b_bunsin2_800D06A0(work) != 0)
        {
            work->think2 = 4;
            work->think3 = 10;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;

    case 28:
        if (s08b_bunsin2_800D02A0(work) != 0)
        {
            work->think2 = 3;
            work->think1 = 0;
            work->think3 = 8;
            work->count3 = 0;
        }
        break;

    case 25:
        if (s08b_bunsin2_800D0200(work) != 0)
        {
            if (work->life < 91)
            {
                work->think1 = 4;
                work->think2 = 0;
                work->think3 = 0;
            }
            else
            {
                work->think2 = 1;
                work->think3 = 6;
            }

            work->count3 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D29DC(Work *work)
{
    switch (work->think3)
    {
    case 23:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D06A0(work) != 0)
        {
            work->think3 = 28;
            work->think_time = 0;
            work->count3 = 0;
        }
        else
        {
            work->field_1A08 = 1;
        }
        break;

    case 29:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D0330(work) != 0)
        {
            s08b_dword_800C3448 = 0;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;

    case 28:
        if (s08b_bunsin2_800D0410(work) != 0)
        {
            work->think2 = 8;
            work->think3 = 38;
            s08b_dword_800C3448 = 0;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D2AB4(Work *work)
{
    switch (work->think3)
    {
    case 23:
        if (s08b_bunsin2_800D06A0(work) != 0)
        {
            if (GM_GameStatus & STATE_CHAFF)
            {
                work->think2 = 9;
                work->think3 = 28;
            }
            else if (s08b_dword_800C3448 < 2)
            {
                work->think3 = 7;
            }
            else
            {
                s08b_bunsin2_800CE2E8(work);
                work->think2 = 8;
                work->think3 = 5;
            }

            work->think_time = 0;
            work->count3 = 0;
        }
        break;

    case 34:
        if (s08b_bunsin2_800D06A0(work) != 0)
        {
            work->think2 = 0;
            work->think3 = 24;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;

    case 5:
        if (s08b_bunsin2_800CFDE0(work) != 0)
        {
            work->think2 = 8;
            work->think3 = 38;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;

    case 7:
        if (s08b_bunsin2_800CFCF8(work) != 0)
        {
            if (s08b_dword_800C3448 == 0)
            {
                work->think2 = 8;
                work->think3 = 38;
            }
            else
            {
                work->think2 = 0;
                work->think3 = 36;
            }

            work->think_time = 0;
            work->count3 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D2BFC(Work *work)
{
    switch (work->think3)
    {
    case 23:
        if (s08b_bunsin2_800D0688(work) >= 31)
        {
            work->think2 = 0;
            work->think3 = 5;
            work->count3 = 0;
        }
        else
        {
            work->command = 23;
            if (work->damage_mode != 0)
            {
                work->think2 = 7;
                work->think3 = 25;
                work->count3 = 0;
                work->think_time = 0;
            }
        }
        break;

    case 25:
        if (s08b_bunsin2_800D0200(work) != 0)
        {
            if (work->life < 61)
            {
                work->think2 = 3;
                work->think1 = 0;
                work->think3 = 8;
            }
            else
            {
                work->think2 = 0;
                work->think3 = 5;
            }

            work->think_time = 0;
            work->count3 = 0;
        }
        break;

    case 29:
        if (s08b_bunsin2_800D044C(work) != 0)
        {
            GV_DestroyActor(&work->actor);
        }
        break;

    case 31:
        if (s08b_bunsin2_800D0F54(work) != 0)
        {
            work->think2 = 6;
            work->think3 = 14;
            work->count3 = 0;
        }
        break;
    }
}

void s08b_bunsin2_800D2D3C(Work *work)
{
    switch (work->think3)
    {
    case 23:
        if (s08b_bunsin2_800D0278(work))
        {
            work->think3 = 29;
            work->count3 = 0;
        }
        break;
    case 29:
        if (s08b_bunsin2_800D044C(work))
        {
            GV_DestroyActor(&work->actor);
        }
        break;
    }
}

void s08b_bunsin2_800D2DB0(Work *work)
{
    int x;

    switch (work->think3)
    {
    case 23:
        work->field_1A08 = 1;
        if (s08b_bunsin2_800D06A0(work) == 0)
        {
            return;
        }
        if (work->field_19E0 >= 3)
        {
            s08b_bunsin2_800CE064(work);
            x = work->param_e;
            work->think3 = 27;
            work->think2 = 1;
            work->field_19B8 = 3;
            if (x >= 0 && GM_GameOverTimer == 0 && GM_Vitality > 0)
            {
                GCL_ExecProc(x, 0);
            }
        }
        else
        {
            s08b_bunsin2_800CE9BC(work);
            work->think2 = 1;
            work->think3 = 5;
        }
        work->count3 = 0;
        break;
    case 29:
        s08b_bunsin2_800D0530(work);
        break;
    }
}
void s08b_bunsin2_800D2EA0(Work *work)
{
    switch (work->think3)
    {
    case 5:
        if (s08b_bunsin2_800D0078(work) != 0)
        {
            work->think3 = 36;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;

    case 36:
        if (s08b_bunsin2_800D1638(work) != 0)
        {
            work->think1 = 1;
            work->think2 = 2;
            work->think3 = 8;
            work->field_19DC = 0;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;

    case 38:
        if (s08b_bunsin2_800D1738(work) != 0)
        {
            s08b_bunsin2_800CDE74(work);
            work->think1 = 1;
            work->think2 = 1;
            work->think3 = 26;
            work->field_1A0C = 1;
            work->field_19DC = 0;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D2F80(Work *work)
{
    switch (work->think3)
    {
    case 5:
        if (s08b_bunsin2_800D0078(work) != 0)
        {
            work->think3 = 36;
            work->think_time = 0;
            work->count3 = 0;
            work->field_19DC = 0;
        }
        break;

    case 36:
        if (s08b_bunsin2_800D17F8(work) != 0)
        {
            work->think3 = 37;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;

    case 37:
        if (s08b_bunsin2_800D195C(work) != 0)
        {
            work->think3 = 38;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;

    case 38:
        if (s08b_bunsin2_800D1A18(work) != 0)
        {
            work->think2 = 4;
            work->think3 = 11;
            work->think_time = 0;
            work->count3 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D3064(Work *work)
{
    switch (work->think3)
    {
    case 5:
        if (s08b_bunsin2_800D0078(work) == 0)
        {
            return;
        }
        work->think3 = 36;
        break;
    case 36:
        if (s08b_bunsin2_800D1638(work) == 0)
        {
            return;
        }
        work->think2 = 2;
        work->think3 = 8;
        break;
    default:
        return;
    }
    work->think_time = 0;
    work->count3 = 0;
}
void s08b_bunsin2_800D30E0(Work *work)
{
    switch (work->think3)
    {
    case 5:
        if (s08b_bunsin2_800D0078(work) == 0)
        {
            return;
        }
        work->think3 = 36;
        break;
    case 36:
        if (s08b_bunsin2_800D1AF8(work) == 0)
        {
            return;
        }
        work->think2 = 3;
        work->think3 = 8;
        work->field_19DC = 0;
        break;
    default:
        return;
    }
    work->think_time = 0;
    work->count3 = 0;
}
void s08b_bunsin2_800D3160(Work *work)
{
    switch (work->think3)
    {
    case 0:
        if (s08b_bunsin2_800CFB98(work) == 0)
        {
            return;
        }
        s08b_bunsin2_800CE180(work);
        work->think3 = 5;
        break;
    case 5:
        work->flags |= NINJA_FLAG_CLONES;
        if (s08b_bunsin2_800CFD88(work) == 0)
        {
            return;
        }
        work->think2 = 2;
        work->think3 = 8;
        break;
    default:
        return;
    }
    work->count3 = 0;
}
void s08b_bunsin2_800D31EC(Work *work)
{
    int command;

    switch (work->think3)
    {
    case 26:
        switch (s08b_bunsin2_800D0814(work))
        {
        case 1:
            work->think3 = 27;
            work->count3 = 0;
            break;

        case 2:
            s08b_bunsin2_800CDFA0(work);
            work->think3 = 3;
            work->count3 = 0;
            break;
        }
        break;

    case 27:
        if (s08b_bunsin2_800D0864(work) != 0)
        {
            work->think3 = 24;
            work->count3 = 0;
        }
        break;

    case 24:
        if (s08b_bunsin2_800D0A54() != 0)
        {
            if (s08b_bunsin2_800CEA34(work, GM_PlayerAddress) < 0)
            {
                s08b_bunsin2_800CE21C(work);
                command = 5;
            }
            else
            {
                command = 25;
            }

            work->think3 = command;
            work->command = -1;
            work->count3 = 0;
        }
        break;

    case 25:
        switch (s08b_bunsin2_800D08C8())
        {
        case 1:
            work->think3 = 24;
            work->count3 = 0;
            break;

        case 2:
            s08b_bunsin2_800CDFA0(work);
            work->think3 = 4;
            work->count3 = 0;
            break;
        }
        break;

    case 3:
        if (s08b_bunsin2_800CFC90(work) != 0)
        {
            s08b_bunsin2_800CDFF8(work);
            work->think3 = 26;
            work->count3 = 0;
        }
        break;

    case 4:
        if (s08b_bunsin2_800CFC90(work) != 0)
        {
            work->think3 = 24;
            work->count3 = 0;
        }
        break;

    case 5:
        if (s08b_bunsin2_800CFD88(work) != 0)
        {
            work->think3 = 24;
            work->count3 = 0;
        }
        break;
    }

    if (work->damage_mode == 2)
    {
        s08b_bunsin2_800CE21C(work);
        work->think3 = 5;
        work->command = -1;
        work->count3 = 0;
    }
    else if ((unsigned int)(work->damage_mode - 3) < 2)
    {
        work->think2 = 7;
        work->think3 = 23;
        work->count3 = 0;
    }
}
void s08b_bunsin2_800D3394(Work *work)
{
    int weapon;

    if (work->think_time >= 151 && (weapon = GM_Weapon) == -1)
    {
        work->think2 = 2;
        work->think3 = 8;
        work->command = weapon;
        work->think_time = 0;
    }
    else
    {
        s08b_bunsin2_800CEFF4(work);

        switch (s08b_bunsin2_800D0720(work))
        {
        case 0:
            work->think3 = 2;
            break;

        case 1:
            work->think3 = 3;
            break;

        case 5:
            work->think3 = 5;
            break;
        }

        s08b_bunsin2_800CDDD8(work);
        s08b_bunsin2_800CEEB8(work, 500);
    }

    work->count3 = 0;
}
void s08b_bunsin2_800D3468(Work *work)
{
    int count;
    int state;

    switch (work->think3)
    {
    case 26:
        switch (s08b_bunsin2_800D0814(work))
        {
        case 1:
            work->think3 = 2;
            work->count3 = 0;
            break;

        case 2:
            s08b_bunsin2_800CDFA0(work);
            work->think3 = 4;
            work->count3 = 0;
            break;
        }
        break;

    case 4:
        if (s08b_bunsin2_800CFC90(work) != 0)
        {
            s08b_bunsin2_800CDFF8(work);
            work->think3 = 26;
            work->count3 = 0;
        }
        break;

    case 2:
        if (s08b_bunsin2_800CFC64(work) != 0)
        {
            s08b_bunsin2_800D3394(work);

            count = s08b_dword_800C3444 + 1;
            s08b_dword_800C3444 = count;
            if (count == 20)
            {
                s08b_bunsin2_800CDB54(work->vox[2]);
            }
            else if (count == 40)
            {
                s08b_bunsin2_800CDB54(work->vox[1]);
                s08b_dword_800C3444 = 0;
            }
        }

        if (work->think_time >= 451)
        {
            work->think2 = 5;
            work->think3 = 8;
            work->count3 = 0;
            break;
        }

        if (work->think_time >= 151 && work->player_dist < 3000 && work->player_visible == 1 && GM_Weapon != -1)
        {
            work->think2 = 6;
            if (work->player_dist < 1500)
            {
                work->think3 = 14;
            }
            else
            {
                work->think3 = 13;
            }

            work->count3 = 0;
        }
        break;

    case 3:
        if (s08b_bunsin2_800CFC90(work) != 0)
        {
            s08b_bunsin2_800D3394(work);
        }
        break;
    }

    if (s08b_bunsin2_800CF354(work) != 0)
    {
        state = work->last_damage_mode;
        if (state == 3)
        {
            work->field_1A0C = 0;
            work->count3 = 0;
        }
        else if (state == 1)
        {
            work->count3 = state;
        }
        else
        {
            work->count3 = 0;
        }

        work->command = -1;
    }
}
void s08b_bunsin2_800D367C(Work *work)
{
    switch (work->think3)
    {
    case 2:
        if (s08b_bunsin2_800CFC64(work) != 0)
        {
            work->think3 = 6;
            work->count3 = 0;
        }
        break;

    case 3:
        if (s08b_bunsin2_800CFC90(work) != 0)
        {
            work->think3 = 6;
            work->count3 = 0;
        }
        break;

    case 5:
        if (s08b_bunsin2_800CFDE0(work) != 0)
        {
            work->think3 = 6;
            work->count3 = 0;
        }
        break;

    case 6:
        if (work->think_time >= 301)
        {
            work->think2 = 4;
            work->think3 = 10;
            work->think_time = 0;
            return;
        }

        switch (s08b_bunsin2_800D0720(work))
        {
        case 0:
            work->think3 = 2;
            break;

        case 1:
            work->think3 = 3;
            break;

        case 5:
            work->think3 = 5;
            break;
        }

        s08b_bunsin2_800CEFF4(work);
        s08b_bunsin2_800CDDD8(work);
        work->count3 = 0;
        break;
    }

    if ((unsigned int)(work->damage_mode - 3) < 2)
    {
        work->think2 = 7;
        work->think3 = 25;
        work->count3 = 0;
        work->think_time = 0;
    }
}
void s08b_bunsin2_800D37F0(Work *work)
{
    if (GM_PlayerPosition.vx >= -1999)
    {
        if (GM_PlayerPosition.vz >= 2501)
        {
            work->target_pos = s08b_dword_800C3568[0];
            work->target_addr = 10280;
        }
        else
        {
            work->target_pos = s08b_dword_800C3568[1];
            work->target_addr = 7967;
        }
    }
    else
    {
        if (GM_PlayerPosition.vz >= 2501)
        {
            work->target_pos = s08b_dword_800C3568[2];
            work->target_addr = 514;
        }
        else
        {
            work->target_pos = s08b_dword_800C3568[3];
            work->target_addr = 16448;
        }
    }
}
void s08b_bunsin2_800D38F0(Work *work)
{
    s08b_bunsin2_800D37F0(work);

    switch (work->think3)
    {
    case 26:
        switch (s08b_bunsin2_800D0814(work))
        {
        case 1:
            work->think3 = 27;
            work->count3 = 0;
            break;

        case 2:
            s08b_bunsin2_800CDFA0(work);
            work->think3 = 3;
            work->count3 = 0;
            break;
        }
        break;

    case 27:
        if (s08b_bunsin2_800D0864(work) != 0)
        {
            work->think3 = 24;
            work->count3 = 0;
        }
        break;

    case 24:
        if (work->player_dist < 3000)
        {
            work->think3 = 26;
            work->count3 = 0;
        }
        break;

    case 3:
        if (s08b_bunsin2_800CFC90(work) != 0)
        {
            s08b_bunsin2_800CDFF8(work);
            work->think3 = 26;
            work->count3 = 0;
        }
        break;
    }
}
void s08b_bunsin2_800D39F8(Work *work)
{
    int state = work->think3;
    switch (state)
    {
    case 5:
        if (s08b_bunsin2_800CFDE0(work) == 0)
        {
            return;
        }
        work->think3 = 6;
        break;
    case 6:
        if (s08b_bunsin2_800CE8A0(work) != 0)
        {
            work->think2 = state;
            work->think3 = 21;
        }
        else
        {
            work->think3 = 5;
        }
        break;
    default:
        return;
    }
    work->count3 = 0;
}
void s08b_bunsin2_800D3A84(Work *work)
{
    switch (work->think3)
    {
    case 5:
        if (s08b_bunsin2_800CFDE0(work) == 0)
        {
            return;
        }
        work->think2 = 6;
        work->think3 = 0;
        break;
    case 27:
        if (s08b_bunsin2_800D0864(work) == 0)
        {
            return;
        }
        work->think2 = 7;
        work->think3 = 29;
        break;
    default:
        return;
    }
    work->count3 = 0;
}
void s08b_bunsin2_800D3B00(Work *work)
{
    switch (work->think3)
    {
    case 8:
        switch (s08b_bunsin2_800D072C(work))
        {
        case 1:
            work->think3 = 9;
            work->count3 = 0;
            break;

        case 2:
            s08b_bunsin2_800CDFA0(work);
            work->think3 = 3;
            work->count3 = 0;
            break;
        }
        break;

    case 9:
        if (s08b_bunsin2_800D0784(work) != 0)
        {
            work->think3 = 8;
            work->count3 = 0;
        }
        break;

    case 3:
        if (s08b_bunsin2_800CFC90(work) != 0)
        {
            work->think3 = 8;
            work->count3 = 0;
        }
        break;
    }
}

void s08b_bunsin2_800D3BD4(Work *work)
{
    if (s08b_bunsin2_800CF254(work))
    {
        work->count3 = 0;
        work->think_time = 0;
        work->field_19B8 = 1;
    }
    else
    {
        s08b_bunsin2_800D3B00(work);
        work->field_19B8 = 0;

        if (work->player_dist < 1200)
        {
            work->think2 = 5;
            work->think3 = 5;
            work->field_19B8 = 1;
            work->count3 = 0;
        }
    }
}

void s08b_bunsin2_800D3C44(Work *work)
{
    if (s08b_bunsin2_800CF354(work))
    {
        work->count3 = 0;
        work->think_time = 0;
        work->field_19B8 = 1;
        return;
    }
    s08b_bunsin2_800D3B00(work);
    if (work->player_dist < 3000 && work->think3 != 3 && work->player_visible == 1)
    {
        work->think2 = 0;
        work->think3 = 24;
        work->count3 = 0;
        work->think_time = 0;
    }
}
void s08b_bunsin2_800D3CCC(Work *work)
{
    if (s08b_bunsin2_800CF354(work) != 0)
    {
        work->count3 = 0;
        work->think_time = 0;
        work->field_19B8 = 1;
        return;
    }

    s08b_bunsin2_800D3B00(work);

    if (work->player_dist < 3000 && work->think3 != 3 && work->player_visible == 1)
    {
        if (GM_Weapon != -1)
        {
            if ((unsigned int)(s08b_dword_800C3444 - 6) < 9 || (unsigned int)(s08b_dword_800C3444 - 26) < 9)
            {
                s08b_bunsin2_800CDB54(work->vox[11]);
            }

            work->think2 = 6;
            if (work->player_dist < 1500)
            {
                work->think3 = 14;
            }
            else
            {
                work->think3 = 13;
            }
        }
        else
        {
            work->think2 = 0;
            work->think3 = 24;
        }

        work->count3 = 0;
        work->think_time = 0;
    }
}
void s08b_bunsin2_800D3DBC(Work *work)
{
    int limit;

    if (s08b_bunsin2_800CF464(work) != 0)
    {
        work->field_19B8 = 1;
        work->count3 = 0;
        work->think_time = 0;
        work->flags &= ~NINJA_FLAG_CLOAK;
        return;
    }

    s08b_bunsin2_800D3B00(work);
    work->flags |= NINJA_FLAG_CLOAK;

    limit = 3000;
    if (GM_GameLevel < 4)
    {
        if (GM_GameLevel > 0)
        {
            limit = 2000;
        }
    }

    if (work->player_dist < limit && work->think3 != 3 && work->player_visible == 1)
    {
        work->think2 = 6;
        if (work->player_dist < 1500)
        {
            work->think3 = 14;
        }
        else
        {
            work->think3 = 13;
        }

        work->count3 = 0;
        work->think_time = 0;
    }
}
void s08b_bunsin2_800D3EA4(Work *work)
{
    int state;

    s08b_bunsin2_800D3B00(work);

    if (work->player_dist < 2000 && work->think3 != 3)
    {
        work->think2 = 4;
        work->think3 = 10;
        work->count3 = 0;
        work->think_time = 0;
        work->field_19B8 = 1;
        return;
    }

    state = work->damage_mode;
    if (state == 2)
    {
        work->think2 = 4;
        work->think3 = 10;
        work->count3 = 0;
        work->think_time = 0;
        work->field_19B8 = 1;
        return;
    }

    if ((unsigned int)(state - 3) < 2)
    {
        work->think2 = 7;
        work->think3 = 23;
        work->count3 = 0;
        work->field_19B8 = 1;
    }
}
void s08b_bunsin2_800D3F5C(Work *work)
{
    if (s08b_bunsin2_800CF54C(work) != 0)
    {
        work->count3 = 0;
        work->think_time = 0;
        work->field_19B8 = 1;
        return;
    }
    s08b_bunsin2_800D3B00(work);
    work->field_19B8 = 0;
    if (work->player_dist < 2000 && work->player_visible == 1 && work->think3 != 3)
    {
        work->think2 = 0;
        work->think3 = 24;
        work->count3 = 0;
        work->field_19B8 = 1;
        return;
    }
    if (work->player_dist >= 6001 && work->think3 != 3)
    {
        work->think3 = 5;
        work->think2 = 0;
        work->count3 = 0;
        work->field_19B8 = 1;
    }
}
void s08b_bunsin2_800D401C(Work *work)
{
    int result;

    s08b_bunsin2_800D3B00(work);

    if (work->think3 != 3)
    {
        result = s08b_bunsin2_800CF150(work);
        if (result != 0)
        {
            work->think2 = 6;

            switch (result)
            {
            case 12:
                work->think3 = 13;
                break;

            case 13:
                work->think3 = 14;
                break;

            case 16:
                work->think3 = 17;
                break;

            case 17:
                work->think3 = 18;
                break;

            default:
                work->think3 = 19;
                break;
            }

            work->count3 = 0;
            work->think_time = 0;
            return;
        }
    }

    work->flags |= NINJA_FLAG_CLONES;
    if (work->damage_mode != 0)
    {
        work->think2 = 7;
        work->think3 = 25;

        if (work->clone1 != NULL)
        {
            GV_DestroyActor(work->clone1);
            work->clone1 = NULL;
        }

        if (work->clone2 != NULL)
        {
            GV_DestroyActor(work->clone2);
            work->clone2 = NULL;
        }

        work->count3 = 0;
        work->think_time = 0;
    }
}
void s08b_bunsin2_800D4128(Work *work)
{
    int r;

    s08b_bunsin2_800D3B00(work);
    if (work->think3 == 3)
    {
        return;
    }
    r = s08b_bunsin2_800CF150(work);
    if (r == 0)
    {
        return;
    }
    work->think2 = 6;
    switch (r)
    {
    case 12:
        work->think3 = 13;
        break;
    case 13:
        work->think3 = 14;
        break;
    case 16:
        work->think3 = 17;
        break;
    case 17:
        work->think3 = 18;
        break;
    default:
        work->think3 = 19;
        break;
    }
    work->count3 = 0;
    work->think_time = 0;
}
void s08b_bunsin2_800D41DC(Work *work)
{
    switch (work->think3)
    {
    case 10:
        if (s08b_bunsin2_800D093C(work) != 0)
        {
            work->think3 = 11;
            work->count3 = 0;
        }
        break;

    case 11:
        if (s08b_bunsin2_800D09C4(work) != 0)
        {
            work->think2 = 2;
            work->think3 = 8;
            work->count3 = 0;
            work->think_time = 0;
        }

        if (work->player_dist < 1000)
        {
            work->think3 = 12;
            work->count3 = 0;
            work->think_time = 0;
        }
        break;

    case 12:
        if (s08b_bunsin2_800D0F88(work) != 0)
        {
            work->think2 = 6;
            work->think3 = 14;
            work->count3 = 0;
            work->think_time = 0;
        }
        break;
    }

    if (s08b_bunsin2_800CF464(work) != 0)
    {
        work->field_19B8 = 1;
        work->count3 = 0;
        work->think_time = 0;
        work->flags &= ~NINJA_FLAG_CLOAK;
    }
}

int s08b_bunsin2_800D42D8(Work *work)
{
    switch (work->think3)
    {
    case 13:
        if (s08b_bunsin2_800D1014(work) != 0)
        {
            work->command = -1;
            work->think3 = 23;
            work->count3 = 0;
        }
        break;

    case 14:
        if (s08b_bunsin2_800D10C4(work) != 0)
        {
            work->command = -1;
            work->think3 = 23;
            work->count3 = 0;
        }
        break;

    case 15:
        if (s08b_bunsin2_800D1138(work) != 0)
        {
            work->command = -1;
            work->think3 = 23;
            work->count3 = 0;
        }
        break;

    case 16:
        if (s08b_bunsin2_800D11A8(work) != 0)
        {
            work->command = -1;
            work->think3 = 23;
            work->count3 = 0;
        }
        break;

    case 17:
        if (s08b_bunsin2_800D1218(work) != 0)
        {
            work->command = -1;
            work->think3 = 23;
            work->count3 = 0;
        }
        break;

    case 18:
        if (s08b_bunsin2_800D125C(work) != 0)
        {
            work->command = -1;
            work->think3 = 23;
            work->count3 = 0;
        }
        break;

    case 19:
        if (s08b_bunsin2_800D12A0(work) != 0)
        {
            work->command = -1;
            work->think3 = 23;
            work->count3 = 0;
        }
        break;

    case 23:
        if (s08b_bunsin2_800D0688(work) >= 6)
        {
            work->count3 = 0;
            return 1;
        }

        work->command = 8;
        break;
    }

    return 0;
}

void s08b_bunsin2_800D43D8(Work *work)
{
    if (s08b_bunsin2_800CF354(work))
    {
        work->count3 = 0;
        work->think_time = 0;
        work->field_19B8 = 1;
        return;
    }
    if (s08b_bunsin2_800D42D8(work) == 0)
    {
        return;
    }
    if (work->field_1A0C != 0)
    {
        s08b_bunsin2_800CDE74(work);
        work->think2 = 1;
        work->think3 = 26;
    }
    else
    {
        work->think2 = 0;
        work->think3 = 7;
    }
    work->count3 = 0;
    work->think_time = 0;
}
void s08b_bunsin2_800D4460(Work *work)
{
    if (s08b_bunsin2_800CF464(work))
    {
        work->field_19B8 = 1;
        work->count3 = 0;
        work->think_time = 0;
        work->flags &= ~NINJA_FLAG_CLOAK;
    }
    else if (s08b_bunsin2_800D42D8(work))
    {
        work->think2 = 4;
        work->think3 = 10;
        work->count3 = 0;
        work->think_time = 0;
    }
}

void s08b_bunsin2_800D44D0(Work *work)
{
    if (s08b_bunsin2_800CF54C(work))
    {
        work->count3 = 0;
        work->think_time = 0;
        work->field_19B8 = 1;
    }
    else if (s08b_bunsin2_800D42D8(work))
    {
        work->think2 = 0;
        work->think3 = 7;
        work->count3 = 0;
        work->think_time = 0;
    }
}

void s08b_bunsin2_800D452C(Work *work)
{
    if (s08b_bunsin2_800D42D8(work) != 0)
    {
        s08b_dword_800E4340 = 0;
        work->think2 = 7;
        work->think3 = 23;

        if (work->clone1 != NULL)
        {
            GV_DestroyActor(work->clone1);
            work->clone1 = NULL;
        }

        if (work->clone2 != NULL)
        {
            GV_DestroyActor(work->clone2);
            work->clone2 = NULL;
        }

        work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
        work->count3 = 0;
        return;
    }

    if (work->damage_mode != 0)
    {
        work->think2 = 7;
        work->think3 = 25;

        if (work->clone1 != NULL)
        {
            GV_DestroyActor(work->clone1);
            work->clone1 = NULL;
        }

        if (work->clone2 != NULL)
        {
            GV_DestroyActor(work->clone2);
            work->clone2 = NULL;
        }

        work->count3 = 0;
        work->think_time = 0;
        work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
        return;
    }

    work->flags |= NINJA_FLAG_CLONES;
}

void s08b_bunsin2_800D4638(Work *work)
{
    if (s08b_bunsin2_800D42D8(work))
    {
        GV_DestroyActor(work);
        work->count3 = 0;
    }

    if (work->count3 >= 31)
    {
        GV_DestroyActor(work);
    }
}

void s08b_bunsin2_800D468C(Work *work)
{
    switch (work->think3)
    {
    case 24:
        s08b_bunsin2_800D0A90(work);
        break;

    case 5:
        s08b_bunsin2_800CFE54(work);
        break;

    case 32:
        s08b_bunsin2_800D0B1C(work);
        break;

    case 20:
        if (s08b_bunsin2_800D12EC(work) != 0)
        {
            work->command = -1;
            work->think3 = 23;
            work->count3 = 0;
        }
        break;

    case 13:
        if (s08b_bunsin2_800D1014(work) != 0)
        {
            work->command = -1;
            work->think3 = 23;
            work->count3 = 0;
        }
        break;

    case 17:
        if (s08b_bunsin2_800D1218(work) != 0)
        {
            work->command = -1;
            work->think3 = 23;
            work->count3 = 0;
        }
        break;

    case 16:
        if (s08b_bunsin2_800D11A8(work) != 0)
        {
            work->command = -1;
            work->think3 = 23;
            work->count3 = 0;
        }
        break;

    case 19:
        if (s08b_bunsin2_800D12A0(work) != 0)
        {
            work->command = -1;
            work->think3 = 23;
            work->count3 = 0;
        }
        break;

    case 23:
        s08b_bunsin2_800D0EB8(work);
        break;
    }

    if (work->command != 7 && work->count3 != 0)
    {
        if (s08b_bunsin2_800CF254(work) != 0)
        {
            work->count3 = 0;
            work->think_time = 0;
            work->field_19B8 = 1;
            return;
        }
    }

    if (GM_GameLevel == GM_LEVEL_EXTREME)
    {
        work->flags |= NINJA_FLAG_CLOAK;
    }
}
void s08b_bunsin2_800D47E0(Work *work)
{
    if (work->think3 == 21 && s08b_bunsin2_800D1348(work) != 0)
    {
        if (work->field_19E0 < 15)
        {
            work->think2 = 1;
            work->think3 = 6;
        }
        else
        {
            work->think2 = 7;
            work->think3 = 29;
        }
        work->command = -1;
        work->count3 = 0;
    }
    if (work->damage_mode > 2 && work->damage_mode < 5)
    {
        work->think2 = 7;
        work->think3 = 23;
        work->count3 = 0;
    }
}
void s08b_bunsin2_800D4884(Work *work)
{
    switch (work->think3)
    {
    case 0:
        if (s08b_bunsin2_800D138C(work))
        {
            work->sphere_state = 2;
            work->think3 = 23;
            work->count3 = 0;
        }
        break;
    case 22:
        if (s08b_bunsin2_800D1400(work))
        {
            work->sphere_state = 2;
            work->think3 = 23;
            work->count3 = 0;
            work->field_19DC = work->field_19DC + 1;
        }
        if (work->count3 == 5)
        {
            work->sphere_state = 1;
        }
        break;
    case 23:
        if (s08b_bunsin2_800D1514(work))
        {
            work->think3 = 22;
            work->count3 = 0;
        }
        break;
    }

    work->field_1A08 = 1;
    if (work->damage_mode != 0)
    {
        work->sphere_state = 3;
        s08b_bunsin2_800CF660(work);
        work->count3 = 0;
    }
}
void s08b_bunsin2_800D4984(Work *work)
{
    switch (work->think2)
    {
    case 0:
        s08b_bunsin2_800D1CF4(work);
        break;

    case 1:
        s08b_bunsin2_800D31EC(work);
        break;

    case 5:
        s08b_bunsin2_800D468C(work);
        break;

    case 3:
        s08b_bunsin2_800D3BD4(work);
        break;

    case 7:
        s08b_bunsin2_800D21B8(work);
        break;

    case 9:
        s08b_bunsin2_800D231C(work);
        break;

    case 8:
        s08b_bunsin2_800D30E0(work);
        break;
    }
}
void s08b_bunsin2_800D4A34(Work *work)
{
    switch (work->think2)
    {
    case 0:
        s08b_bunsin2_800D1D44(work);
        break;

    case 1:
        s08b_bunsin2_800D3468(work);
        break;

    case 2:
        s08b_bunsin2_800D3C44(work);
        break;

    case 5:
        s08b_bunsin2_800D3CCC(work);
        break;

    case 6:
        s08b_bunsin2_800D43D8(work);
        break;

    case 7:
        s08b_bunsin2_800D2600(work);
        break;

    case 9:
        s08b_bunsin2_800D2420(work);
        break;

    case 8:
        s08b_bunsin2_800D3064(work);
        break;
    }
}
void s08b_bunsin2_800D4AF4(Work *work)
{
    switch (work->think2)
    {
    case 0:
        s08b_bunsin2_800D1EC8(work);
        break;

    case 1:
        s08b_bunsin2_800D367C(work);
        break;

    case 2:
        s08b_bunsin2_800D3DBC(work);
        break;

    case 3:
        s08b_bunsin2_800D3EA4(work);
        break;

    case 4:
        s08b_bunsin2_800D41DC(work);
        break;

    case 6:
        s08b_bunsin2_800D4460(work);
        break;

    case 7:
        s08b_bunsin2_800D2860(work);
        break;

    case 9:
        s08b_bunsin2_800D2510(work);
        break;

    case 8:
        s08b_bunsin2_800D2F80(work);
        break;
    }

    s08b_bunsin2_800CDBAC(work);
}
void s08b_bunsin2_800D4BD4(Work *work)
{
    switch (work->think2)
    {
    case 0:
        s08b_bunsin2_800D1DE0(work);
        break;

    case 1:
        s08b_bunsin2_800D38F0(work);
        break;

    case 3:
        s08b_bunsin2_800D3F5C(work);
        break;

    case 6:
        s08b_bunsin2_800D44D0(work);
        break;

    case 7:
        s08b_bunsin2_800D2AB4(work);
        break;

    case 9:
        s08b_bunsin2_800D29DC(work);
        break;

    case 8:
        s08b_bunsin2_800D2EA0(work);
        break;
    }
}
void s08b_bunsin2_800D4C84(Work *work)
{
    switch (work->think2)
    {
    case 0:
        s08b_bunsin2_800D1F9C(work);
        break;
    case 2:
        s08b_bunsin2_800D401C(work);
        break;
    case 6:
        s08b_bunsin2_800D452C(work);
        break;
    case 7:
        s08b_bunsin2_800D2BFC(work);
        break;
    }
}
void s08b_bunsin2_800D4D18(Work *work)
{
    switch (work->think2)
    {
    case 0:
        s08b_bunsin2_800D3160(work);
        break;
    case 2:
        s08b_bunsin2_800D4128(work);
        break;
    case 6:
        s08b_bunsin2_800D4638(work);
        break;
    }
    work->flags |= NINJA_FLAG_CLONES;
}
void s08b_bunsin2_800D4DA8(Work *work)
{
    switch (work->think2)
    {
    case 0:
        s08b_bunsin2_800D2104(work);
        break;
    case 1:
        s08b_bunsin2_800D39F8(work);
        break;
    case 6:
        s08b_bunsin2_800D47E0(work);
        break;
    case 7:
        s08b_bunsin2_800D2D3C(work);
        break;
    }
}
void s08b_bunsin2_800D4E3C(Work *work)
{
    switch (work->think2)
    {
    case 0:
        s08b_bunsin2_800D2158(work);
        break;
    case 1:
        s08b_bunsin2_800D3A84(work);
        break;
    case 6:
        s08b_bunsin2_800D4884(work);
        break;
    case 7:
        s08b_bunsin2_800D2DB0(work);
        break;
    }
}
void s08b_bunsin2_800D4ED0(Work *work)
{
    int mode = work->think1;

    work->dir = -1;
    work->command = -1;
    work->flags = 0;
    work->field_1A08 = 0;
    work->vox[34] = -1;

    switch (mode)
    {
    case 0:
        s08b_bunsin2_800D4984(work);
        break;

    case 1:
        s08b_bunsin2_800D4A34(work);
        break;

    case 2:
        s08b_bunsin2_800D4AF4(work);
        break;

    case 3:
        s08b_bunsin2_800D4BD4(work);
        break;

    case 4:
        s08b_bunsin2_800D4C84(work);
        break;

    case 5:
        s08b_bunsin2_800D4D18(work);
        break;

    case 6:
        s08b_bunsin2_800D4DA8(work);
        break;

    case 7:
        s08b_bunsin2_800D4E3C(work);
        break;
    }

    work->think_time++;
}
/* sprite animation scripts */
static const char s08b_anim_script_0[] = {
    0x01, 0x56, 0x04, 0x00, 0x0B, 0x00, 0x5E, 0x00, 0xB1, 0x01, 0x09, 0x01,
    0x00, 0x0C, 0x00, 0x04, 0x0A, 0x00, 0x64, 0x00, 0x64, 0x08, 0x32, 0x19,
    0x14, 0x02, 0x00, 0x01, 0x0D, 0x0A, 0x00, 0x64, 0x00, 0x64, 0x08, 0x32,
    0x96, 0xAA, 0x02, 0x00, 0x03, 0x0A, 0xFF, 0x9C, 0xFF, 0x9C, 0x08, 0xCE,
    0x6A, 0x56, 0x02, 0x00, 0x16, 0x0A, 0x01, 0x2C, 0xFE, 0x98, 0x08, 0xCE,
    0xE7, 0xEC, 0x02, 0x00, 0x01, 0x0A, 0x01, 0x2C, 0xFF, 0xE2, 0x08, 0xCE,
    0xE7, 0xEC, 0x02, 0x00, 0x01, 0x0A, 0x01, 0x2C, 0xFF, 0xF4, 0x02, 0x00,
    0x01, 0x0A, 0xFA, 0xBA, 0x00, 0xF0, 0x02, 0x00, 0x01, 0x0F, 0x01, 0x00,
    0x0C, 0x00, 0x04, 0x0A, 0x00, 0x32, 0x00, 0x32, 0x08, 0x32, 0x19, 0x14,
    0x02, 0x00, 0x01, 0x0D, 0x0A, 0x00, 0x32, 0x00, 0x32, 0x08, 0x32, 0x96,
    0xAA, 0x02, 0x00, 0x03, 0x0A, 0xFF, 0xCE, 0xFF, 0xCE, 0x08, 0xCE, 0x6A,
    0x56, 0x02, 0x00, 0x16, 0x0A, 0x00, 0x96, 0xFF, 0x4C, 0x08, 0xCE, 0xE7,
    0xEC, 0x02, 0x00, 0x01, 0x0A, 0x00, 0x96, 0xFF, 0xF1, 0x08, 0xCE, 0xE7,
    0xEC, 0x02, 0x00, 0x01, 0x0A, 0x00, 0x96, 0xFF, 0xFA, 0x02, 0x00, 0x01,
    0x0A, 0xFD, 0x5D, 0x00, 0x78, 0x02, 0x00, 0x01, 0x0F, 0x0A, 0xFF, 0xD8,
    0xFF, 0xD8, 0x01, 0x00, 0x0C, 0x00, 0x04, 0x0A, 0x00, 0x19, 0x00, 0x19,
    0x08, 0x32, 0x19, 0x14, 0x02, 0x00, 0x01, 0x0D, 0x0A, 0x00, 0x19, 0x00,
    0x19, 0x08, 0x32, 0x96, 0xAA, 0x02, 0x00, 0x03, 0x0A, 0xFF, 0xE7, 0xFF,
    0xE7, 0x08, 0xCE, 0x6A, 0x56, 0x02, 0x00, 0x16, 0x0A, 0x00, 0x4B, 0xFF,
    0xA6, 0x08, 0xCE, 0xE7, 0xEC, 0x02, 0x00, 0x01, 0x0A, 0x00, 0x4B, 0xFF,
    0xF9, 0x08, 0xCE, 0xE7, 0xEC, 0x02, 0x00, 0x01, 0x0A, 0x00, 0x4B, 0xFF,
    0xF9, 0x02, 0x00, 0x01, 0x0A, 0xFE, 0xD4, 0x00, 0x3C, 0x02, 0x00, 0x01,
    0x0F, 0x0A, 0xFF, 0xC4, 0xFF, 0xC4, 0x01, 0x00, 0x0C, 0x00, 0x04, 0x0A,
    0x00, 0x0A, 0x00, 0x0A, 0x08, 0x32, 0x19, 0x14, 0x02, 0x00, 0x01, 0x0D,
    0x0A, 0x00, 0x0A, 0x00, 0x0A, 0x08, 0x32, 0x96, 0xAA, 0x02, 0x00, 0x03,
    0x0A, 0xFF, 0xF6, 0xFF, 0xF6, 0x08, 0xCE, 0x6A, 0x56, 0x02, 0x00, 0x16,
    0x0A, 0x00, 0x1E, 0xFF, 0xDC, 0x08, 0xCE, 0xE7, 0xEC, 0x02, 0x00, 0x01,
    0x0A, 0x00, 0x1E, 0xFF, 0xFE, 0x08, 0xCE, 0xE7, 0xEC, 0x02, 0x00, 0x01,
    0x0A, 0x00, 0x1E, 0xFF, 0xFE, 0x02, 0x00, 0x01, 0x0A, 0xFF, 0xB0, 0x00,
    0x0A, 0x02, 0x00, 0x01, 0x0F, 0x00, 0x00, 0x00,
};

static const char s08b_anim_script_1[] = {
    0x00, 0xF9, 0x03, 0x00, 0x09, 0x00, 0x5C, 0x00, 0xAF, 0x01, 0x00, 0x0C,
    0x00, 0x04, 0x0A, 0x00, 0x64, 0x00, 0x64, 0x08, 0x2D, 0x23, 0x14, 0x02,
    0x00, 0x01, 0x0D, 0x0A, 0x00, 0x64, 0x00, 0x64, 0x08, 0x46, 0x6E, 0xAA,
    0x02, 0x00, 0x03, 0x0A, 0xFF, 0x9C, 0xFF, 0x9C, 0x08, 0xBA, 0x92, 0x56,
    0x02, 0x00, 0x16, 0x0A, 0x01, 0x2C, 0xFE, 0x98, 0x08, 0xD3, 0xDD, 0xEC,
    0x02, 0x00, 0x01, 0x0A, 0x01, 0x2C, 0xFF, 0xE2, 0x08, 0xD3, 0xDD, 0xEC,
    0x02, 0x00, 0x01, 0x0A, 0x01, 0x2C, 0xFF, 0xF4, 0x02, 0x00, 0x01, 0x0A,
    0xFA, 0xBA, 0x00, 0xF0, 0x02, 0x00, 0x01, 0x0F, 0x01, 0x00, 0x0C, 0x00,
    0x04, 0x0A, 0x00, 0x32, 0x00, 0x32, 0x08, 0x2D, 0x23, 0x14, 0x02, 0x00,
    0x01, 0x0D, 0x0A, 0x00, 0x32, 0x00, 0x32, 0x08, 0x46, 0x6E, 0xAA, 0x02,
    0x00, 0x03, 0x0A, 0xFF, 0xCE, 0xFF, 0xCE, 0x08, 0xBA, 0x92, 0x56, 0x02,
    0x00, 0x16, 0x0A, 0x00, 0x96, 0xFF, 0x4C, 0x08, 0xD3, 0xDD, 0xEC, 0x02,
    0x00, 0x01, 0x0A, 0x00, 0x96, 0xFF, 0xF1, 0x08, 0xD3, 0xDD, 0xEC, 0x02,
    0x00, 0x01, 0x0A, 0x00, 0x96, 0xFF, 0xFA, 0x02, 0x00, 0x01, 0x0A, 0xFD,
    0x5D, 0x00, 0x78, 0x02, 0x00, 0x01, 0x0F, 0x01, 0x00, 0x0C, 0x00, 0x04,
    0x0A, 0x00, 0x19, 0x00, 0x19, 0x08, 0x32, 0x19, 0x14, 0x02, 0x00, 0x01,
    0x0D, 0x0A, 0x00, 0x19, 0x00, 0x19, 0x08, 0x32, 0x96, 0xAA, 0x02, 0x00,
    0x03, 0x0A, 0xFF, 0xE7, 0xFF, 0xE7, 0x08, 0xCE, 0x6A, 0x56, 0x02, 0x00,
    0x16, 0x0A, 0x00, 0x4B, 0xFF, 0xA6, 0x08, 0xCE, 0xE7, 0xEC, 0x02, 0x00,
    0x01, 0x0A, 0x00, 0x4B, 0xFF, 0xF9, 0x08, 0xCE, 0xE7, 0xEC, 0x02, 0x00,
    0x01, 0x0A, 0x00, 0x4B, 0xFF, 0xF9, 0x02, 0x00, 0x01, 0x0A, 0xFE, 0xD4,
    0x00, 0x3C, 0x02, 0x00, 0x01, 0x0F, 0x00, 0x00,
};

static const char s08b_anim_script_2[] = {
    0x00, 0xF9, 0x03, 0x00, 0x09, 0x00, 0x5C, 0x00, 0xAF, 0x01, 0x00, 0x0C,
    0x00, 0x04, 0x0A, 0x00, 0x64, 0x00, 0x64, 0x08, 0x19, 0x26, 0x2D, 0x02,
    0x00, 0x01, 0x0D, 0x0A, 0x00, 0x64, 0x00, 0x64, 0x08, 0x96, 0x62, 0x46,
    0x02, 0x00, 0x03, 0x0A, 0xFF, 0x9C, 0xFF, 0x9C, 0x08, 0x6A, 0x9E, 0xBA,
    0x02, 0x00, 0x16, 0x0A, 0x01, 0x2C, 0xFE, 0x98, 0x08, 0xE7, 0xDA, 0xD3,
    0x02, 0x00, 0x01, 0x0A, 0x01, 0x2C, 0xFF, 0xE2, 0x08, 0xE7, 0xDA, 0xD3,
    0x02, 0x00, 0x01, 0x0A, 0x01, 0x2C, 0xFF, 0xF4, 0x02, 0x00, 0x01, 0x0A,
    0xFA, 0xBA, 0x00, 0xF0, 0x02, 0x00, 0x01, 0x0F, 0x01, 0x00, 0x0C, 0x00,
    0x04, 0x0A, 0x00, 0x32, 0x00, 0x32, 0x08, 0x2D, 0x23, 0x14, 0x02, 0x00,
    0x01, 0x0D, 0x0A, 0x00, 0x32, 0x00, 0x32, 0x08, 0x46, 0x6E, 0xAA, 0x02,
    0x00, 0x03, 0x0A, 0xFF, 0xCE, 0xFF, 0xCE, 0x08, 0xBA, 0x92, 0x56, 0x02,
    0x00, 0x16, 0x0A, 0x00, 0x96, 0xFF, 0x4C, 0x08, 0xD3, 0xDD, 0xEC, 0x02,
    0x00, 0x01, 0x0A, 0x00, 0x96, 0xFF, 0xF1, 0x08, 0xD3, 0xDD, 0xEC, 0x02,
    0x00, 0x01, 0x0A, 0x00, 0x96, 0xFF, 0xFA, 0x02, 0x00, 0x01, 0x0A, 0xFD,
    0x5D, 0x00, 0x78, 0x02, 0x00, 0x01, 0x0F, 0x01, 0x00, 0x0C, 0x00, 0x04,
    0x0A, 0x00, 0x19, 0x00, 0x19, 0x08, 0x32, 0x19, 0x14, 0x02, 0x00, 0x01,
    0x0D, 0x0A, 0x00, 0x19, 0x00, 0x19, 0x08, 0x32, 0x96, 0xAA, 0x02, 0x00,
    0x03, 0x0A, 0xFF, 0xE7, 0xFF, 0xE7, 0x08, 0xCE, 0x6A, 0x56, 0x02, 0x00,
    0x16, 0x0A, 0x00, 0x4B, 0xFF, 0xA6, 0x08, 0xCE, 0xE7, 0xEC, 0x02, 0x00,
    0x01, 0x0A, 0x00, 0x4B, 0xFF, 0xF9, 0x08, 0xCE, 0xE7, 0xEC, 0x02, 0x00,
    0x01, 0x0A, 0x00, 0x4B, 0xFF, 0xF9, 0x02, 0x00, 0x01, 0x0A, 0xFE, 0xD4,
    0x00, 0x3C, 0x02, 0x00, 0x01, 0x0F, 0x00, 0x00,
};

static const char s08b_anim_script_3[] = {
    0x00, 0x04, 0x01, 0x00, 0x05, 0x02, 0x00, 0x01, 0x0F, 0x00, 0x00, 0x00,
};

static ANIMATION s08b_anim_0 = {56531, 1, 1, 1, 1, 500, 1, 80, 80, 0, NULL, (char *)s08b_anim_script_0};
static ANIMATION s08b_anim_1 = {64211, 1, 1, 1, 1, 500, 1, 80, 80, 0, NULL, (char *)s08b_anim_script_1};
static ANIMATION s08b_anim_2 = {64211, 1, 1, 1, 1, 500, 1, 80, 80, 0, NULL, (char *)s08b_anim_script_2};
static ANIMATION s08b_anim_3 = {6504, 1, 1, 1, 1, 0, 1, 70, 70, 0xFF, NULL, (char *)s08b_anim_script_3};
static unsigned short s08b_anim_tex[3] = {56531, 64211, 6504};

int   s08b_cinema_active_800C3610 = 0;
int   s08b_cinema_time_800C3614 = 0;
void *s08b_cinema_screen_800C3618 = NULL;

void s08b_bunsin2_800D4FBC(MATRIX *world, int type)
{
    PRESCRIPT  prescript;
    ANIMATION *anim;
    SVECTOR   *pos;

    anim = NULL;
    pos = &prescript.pos;
    prescript.pos.vx = 0;
    pos->vy = 800;
    pos->vz = 0;
    prescript.speed = DG_ZeroVector;
    prescript.scr_num = 0;
    prescript.s_anim = 0;

    switch (type)
    {
    case 0:
        anim = &s08b_anim_0;
        anim->tex = s08b_anim_tex[0];
        break;

    case 1:
        anim = &s08b_anim_0;
        anim->tex = s08b_anim_tex[1];
        break;

    case 2:
        anim = &s08b_anim_1;
        anim->tex = s08b_anim_tex[0];
        break;

    case 3:
        anim = &s08b_anim_1;
        anim->tex = s08b_anim_tex[1];
        break;

    case 4:
        anim = &s08b_anim_2;
        anim->tex = s08b_anim_tex[0];
        break;

    case 5:
        anim = &s08b_anim_2;
        anim->tex = s08b_anim_tex[1];
        break;

    case 6:
        anim = &s08b_anim_0;
        prescript.scr_num = 1;
        anim->tex = s08b_anim_tex[2];
        break;
    }

    anim->pre_script = &prescript;
    NewAnime(world, 0, anim);
}

void s08b_bunsin2_800D50F0(MATRIX *world, int type)
{
    PRESCRIPT  prescript;
    ANIMATION *anim;
    SVECTOR   *pos;

    anim = NULL;
    pos = &prescript.pos;
    prescript.pos.vx = 0;
    pos->vy = 600;
    pos->vz = 0;
    prescript.speed = DG_ZeroVector;
    prescript.scr_num = 1;
    prescript.s_anim = 0;

    switch (type)
    {
    case 0:
        anim = &s08b_anim_0;
        anim->tex = s08b_anim_tex[0];
        break;

    case 1:
        anim = &s08b_anim_0;
        anim->tex = s08b_anim_tex[1];
        break;

    case 2:
        anim = &s08b_anim_1;
        anim->tex = s08b_anim_tex[0];
        break;

    case 3:
        anim = &s08b_anim_1;
        anim->tex = s08b_anim_tex[1];
        break;

    case 4:
        anim = &s08b_anim_2;
        anim->tex = s08b_anim_tex[0];
        break;

    case 5:
        anim = &s08b_anim_2;
        anim->tex = s08b_anim_tex[1];
        break;

    case 6:
        anim = &s08b_anim_0;
        prescript.scr_num = 2;
        anim->tex = s08b_anim_tex[2];
        break;
    }

    anim->pre_script = &prescript;
    NewAnime(world, 0, anim);
}

void s08b_bunsin2_800D5228(MATRIX *world, int type)
{
    PRESCRIPT  prescript;
    ANIMATION *anim;
    SVECTOR   *pos;

    anim = NULL;
    pos = &prescript.pos;
    prescript.pos.vx = 0;
    pos->vy = 120;
    pos->vz = 0;
    prescript.speed = DG_ZeroVector;
    prescript.scr_num = 2;
    prescript.s_anim = 0;

    switch (type)
    {
    case 0:
        anim = &s08b_anim_0;
        prescript.scr_num = 3;
        anim->tex = s08b_anim_tex[0];
        break;

    case 1:
        anim = &s08b_anim_0;
        anim->tex = s08b_anim_tex[1];
        break;

    case 2:
        anim = &s08b_anim_1;
        anim->tex = s08b_anim_tex[0];
        break;

    case 3:
        anim = &s08b_anim_1;
        anim->tex = s08b_anim_tex[1];
        break;

    case 4:
        anim = &s08b_anim_2;
        anim->tex = s08b_anim_tex[0];
        break;

    case 5:
        anim = &s08b_anim_2;
        anim->tex = s08b_anim_tex[1];
        break;

    case 6:
        anim = &s08b_anim_0;
        prescript.scr_num = 3;
        anim->tex = s08b_anim_tex[2];
        break;
    }

    anim->pre_script = &prescript;
    NewAnime(world, 0, anim);
}
void s08b_bunsin2_800D5364(SVECTOR *pos)
{
    PRESCRIPT prescript;

    prescript.pos = *pos;
    prescript.speed = DG_ZeroVector;
    prescript.scr_num = 0;
    prescript.s_anim = 0;
    s08b_anim_3.pre_script = &prescript;
    NewAnime(NULL, 0, &s08b_anim_3);
}
void s08b_bunsin2_800D53E8(int type, int time)
{
    void *screen;

    if (s08b_cinema_active_800C3610 == 0)
    {
        s08b_cinema_active_800C3610 = 1;
        s08b_cinema_time_800C3614 = time;
        screen = NewCinemaScreen(time, type);
        s08b_cinema_screen_800C3618 = screen;
    }
}
void s08b_bunsin2_800D5434(void)
{
    if (s08b_cinema_time_800C3614 == 0)
    {
        return;
    }
    if (s08b_cinema_active_800C3610 == 0)
    {
        return;
    }
    if (s08b_cinema_screen_800C3618 == NULL)
    {
        return;
    }
    NewCinemaScreenClose(s08b_cinema_screen_800C3618);
    s08b_cinema_screen_800C3618 = NULL;
    s08b_cinema_active_800C3610 = 0;
}
void s08b_bunsin2_800D5498(void)
{
    int v;

    v = s08b_cinema_time_800C3614;
    if (v != 0)
    {
        v--;
        s08b_cinema_time_800C3614 = v;
        if (v == 0)
        {
            s08b_cinema_screen_800C3618 = NULL;
            s08b_cinema_active_800C3610 = 0;
        }
    }
}
