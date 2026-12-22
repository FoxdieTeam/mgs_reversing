#include "ninja.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "anime/animconv/anime.h"
#include "bullet/blast.h"
#include "takabe/cineutil.h"

/*---------------------------------------------------------------------------*/

typedef struct {
    u_char      node;
    signed char next[3];
} ROUTE2;

/*---------------------------------------------------------------------------*/

extern void *AN_HeadMark(MATRIX *world, int mark);
extern void *NewPlasmaSphere(DG_OBJS **, int *);

extern int okajima_CHAF_LIFE;
extern BLAST_DATA blast_data_8009F4B8[];

extern int s08b_dword_800E4340;

static int s08b_dword_800C3440 = 0;
static int s08b_dword_800C3444 = 0;
static int s08b_dword_800C3448 = 0;
static int s08b_dword_800C344C = 0;
static int s08b_dword_800C3450 = 0;
static int s08b_dword_800C3454 = 18;

static SVECTOR s08b_dword_800C3458 = {2000, 1000, 0};

static SVECTOR s08b_dword_800C3460[6] = {
    {4000, 1000, 6000},
    {-8000, 1000, -4000},
    {6200, 1000, 0},
    {2000, 1000, 0},
    {-2500, 1000, 0},
    {-11000, 1000, -2250}
};

static SVECTOR s08b_dword_800C3490[4] = {
    {-7000, 1000, 500},
    {3500, 1000, -500},
    {3500, 1000, 6000},
    {-7000, 1000, 6000}
};

static SVECTOR s08b_dword_800C34B0[4] = {
    {-1000, 1000, 2000},
    {4000, 1000, 6500},
    {-5500, 1000, -1500},
    {3000, 1000, -2500}
};

static SVECTOR s08b_dword_800C34D0[5] = {
    {-6000, 1000, -1500},
    {2000, 1000, -1500},
    {-1500, 1000, 3000},
    {-7000, 1000, 5500},
    {4000, 1000, 4500}
};

static SVECTOR s08b_dword_800C34F8[3] = {
    {-4500, 1000, -2000},
    {0, 1000, 2000},
    {1000, 1000, -2000}
};

static short s08b_dword_800C3510[2][2] = {
    {10, 16},
    {13, 45}
};

static ROUTE2 s08b_dword_800C3518[] = {
    { 0, {10, 23, 30}},
    { 2, { 5, 34, -1}},
    { 4, { 6, 14, -1}},
    { 5, { 2, 34, -1}},
    { 6, { 4, 14, -1}},
    { 8, {12, 33, 35}},
    {10, { 0, 23, 30}},
    {12, { 8, 33, 35}},
    {14, { 4,  6, -1}},
    {16, {18, 28, -1}},
    {18, {16, 28, -1}},
    {23, { 0, 10, 30}},
    {28, {16, 18, -1}},
    {29, {31, 32, -1}},
    {30, { 0, 10, 23}},
    {31, {29, 32, -1}},
    {32, {29, 31, -1}},
    {33, { 8, 12, 35}},
    {34, { 2,  5, -1}},
    {35, { 8, 12, 33}}
};

static SVECTOR s08b_dword_800C3568[] = {
    {4000, 1000, 6000},
    {3000, 1000, -1000},
    {-7500, 1000, 6500},
    {-7500, 1000, -1500}
};

static int s08b_dword_800C3588 = 0;
static SVECTOR s08b_dword_800C358C = {-2000, 2000, -1250};
static int s08b_dword_800C3594 = 74;

/*---------------------------------------------------------------------------*/

void s08b_bunsin2_800CDB54(int vox_code)
{
    if (GM_StreamStatus() == -1 &&
        GM_GameOverTimer == 0 &&
        GM_Vitality > 0)
    {
        GM_VoxStream(vox_code, 0);
    }
}

void s08b_bunsin2_800CDBAC(Work *work)
{
    if (s08b_dword_800C3440 % 12 == 1)
    {
        if (GM_StreamStatus() == -1)
        {
            if (GM_GameOverTimer == 0 && GM_Vitality > 0)
            {
                GM_VoxStream(work->vox[1], 0);
            }
            s08b_dword_800C3440 = s08b_dword_800C3440 + 1;
        }
    }
    else if (s08b_dword_800C3440 % 12 == 5)
    {
        if (GM_StreamStatus() == -1)
        {
            if (GM_GameOverTimer == 0 && GM_Vitality > 0)
            {
                GM_VoxStream(work->vox[2], 0);
            }
            s08b_dword_800C3440 = s08b_dword_800C3440 + 1;
        }
    }
    if (s08b_dword_800C3450 == 2)
    {
        if (GM_StreamStatus() == -1)
        {
            if (GM_GameOverTimer == 0 && GM_Vitality > 0)
            {
                GM_VoxStream(work->vox[15], 0);
            }
            s08b_dword_800C3450 = s08b_dword_800C3450 + 1;
        }
    }
    else if (s08b_dword_800C3450 == 4)
    {
        if (GM_StreamStatus() == -1)
        {
            if (GM_GameOverTimer == 0 && GM_Vitality > 0)
            {
                GM_VoxStream(work->vox[16], 0);
            }
            s08b_dword_800C3450 = s08b_dword_800C3450 + 1;
        }
    }
    else if (s08b_dword_800C3450 == 6)
    {
        if (GM_StreamStatus() == -1)
        {
            if (GM_GameOverTimer == 0 && GM_Vitality > 0)
            {
                GM_VoxStream(work->vox[14], 0);
            }
            s08b_dword_800C3450 = 0;
        }
    }
    s08b_dword_800C3588 = s08b_dword_800C3588 + 1;
}

void s08b_bunsin2_800CDDD8(Work *work)
{
    ROUTE *c = &work->routes[work->route];
    int i = work->route_point + 1;
    MAP *map;

    if (i >= c->n_points)
    {
        i = 0;
    }
    work->route_point = i;
    work->target_pos = c->points[i];
    map = work->control.map;
    work->target_addr = HZD_GetAddress(map->hzd, &work->target_pos, -1);
}

void s08b_bunsin2_800CDE74(Work *work)
{
    ROUTE *r;
    int         route;
    int         point;

    route = GV_Time % work->n_routes;
    r = &work->routes[route];
    work->route = route;

    point = GV_Time % r->n_points;
    work->route_point = point;

    work->target_pos = r->points[point];
    work->target_addr = HZD_GetAddress(work->control.map->hzd, &work->target_pos, -1);
}

void s08b_bunsin2_800CDF68(Work *work)
{
    work->target_pos = GM_PlayerPosition;
    work->target_addr = GM_PlayerAddress;
}

void s08b_bunsin2_800CDFA0(Work *work)
{
    work->saved_pos = work->target_pos;
    work->saved_addr = work->target_addr;
    work->target_pos = work->field_1980;
    work->target_addr = work->field_197C;
}

void s08b_bunsin2_800CDFF8(Work *work)
{
    work->target_pos = work->saved_pos;
    work->target_addr = work->saved_addr;
}

void s08b_bunsin2_800CE024(Work *work)
{
    work->target_pos = s08b_dword_800C358C;
    work->target_addr = s08b_dword_800C3594 | (s08b_dword_800C3594 << 8);
}

void s08b_bunsin2_800CE064(Work *work)
{
    work->target_pos = s08b_dword_800C3458;
    work->target_addr = s08b_dword_800C3454 | (s08b_dword_800C3454 << 8);
}

void s08b_bunsin2_800CE0A4(Work *work)
{
    int index;

    index = GV_Time % 6;
    if (GV_DiffVec3(&s08b_dword_800C3460[index], &GM_PlayerPosition) < 3000)
    {
        index++;
        if (index >= 6)
        {
            index = 0;
        }
    }

    work->target_pos = s08b_dword_800C3460[index];
    work->target_addr = HZD_GetAddress(work->control.map->hzd, &work->target_pos, -1);
}

void s08b_bunsin2_800CE180(Work *work)
{
    int time;
    int index;

    time = GV_Time;
    index = time % 4;
    index += work->index;
    if (index >= 4)
    {
        index -= 4;
    }

    work->target_pos = s08b_dword_800C3490[index];
    work->target_addr = HZD_GetAddress(work->control.map->hzd, &work->target_pos, -1);
}

void s08b_bunsin2_800CE21C(Work *work)
{
    int index;

    index = GV_Time % 4;
    if (GV_DiffVec3(&s08b_dword_800C34B0[index], &GM_PlayerPosition) < 3000)
    {
        index++;
        if (index >= 6)
        {
            index = 0;
        }
    }

    work->target_pos = s08b_dword_800C34B0[index];
    work->target_addr = HZD_GetAddress(work->control.map->hzd, &work->target_pos, -1);
}

void s08b_bunsin2_800CE2E8(Work *work)
{
    int dist1;
    int dist2;
    int index;

    dist1 = GV_DiffVec3(&s08b_dword_800C34B0[2], &GM_PlayerPosition);
    dist2 = GV_DiffVec3(&s08b_dword_800C34B0[3], &GM_PlayerPosition);

    if (dist1 < dist2)
    {
        index = 3;
    }
    else
    {
        index = 2;
    }

    work->target_pos = s08b_dword_800C34B0[index];
    work->target_addr = HZD_GetAddress(work->control.map->hzd, &work->target_pos, -1);
}

void s08b_bunsin2_800CE398(Work *work)
{
    CONTROL *control;
    int yaw;
    int direction;
    int i;

    control = &work->control;
    yaw = GM_PlayerControl->rot.vy / 512;
    direction = GV_Time % 4;
    if (direction >= 6)
    {
        direction = (yaw + 7) / 2;
    }
    else if (direction >= 3)
    {
        direction = (yaw + 5) / 2;
    }
    else if (direction > 0)
    {
        direction = (yaw + 3) / 2;
    }
    if (direction >= 4)
    {
        direction -= 4;
    }
    work->target_pos.vy = GM_PlayerPosition.vy;
    for (i = 0; i < 4; i++)
    {
        if (direction & 1)
        {
            work->target_pos.vx = GM_PlayerPosition.vx - (short)(direction / 2 * 2000 - 1000);
            work->target_pos.vz = GM_PlayerPosition.vz;
        }
        else
        {
            work->target_pos.vx = GM_PlayerPosition.vx;
            work->target_pos.vz = GM_PlayerPosition.vz - (short)(direction / 2 * 2000 - 1000);
        }
        if (HZD_OnlineHazardCheck(control->map->hzd, &GM_PlayerPosition, &work->target_pos, 15, 2) == 0)
        {
            break;
        }
        direction++;
        if (direction >= 4)
        {
            direction = 0;
        }
        if (i == 3)
        {
            work->target_pos = control->mov;
            break;
        }
    }
    work->target_addr = HZD_GetAddress(work->control.map->hzd, &work->target_pos, -1);
}

int s08b_bunsin2_800CE584(Work *work)
{
    SVECTOR  hit;
    SVECTOR  from;
    SVECTOR  to;
    CONTROL *control;
    int      direction;
    int      i;

    control = &work->control;
    direction = GV_Time % 4;
    work->target_pos.vy = 0;
    for (i = 0; i < 4; i++)
    {
        if (direction & 1)
        {
            work->target_pos.vx = control->mov.vx - (short)(direction / 2 * 6000 - 3000);
            work->target_pos.vz = control->mov.vz;
        }
        else
        {
            work->target_pos.vx = control->mov.vx;
            work->target_pos.vz = control->mov.vz - (short)(direction / 2 * 6000 - 3000);
        }
        from.vx = control->mov.vx;
        from.vy = 1000;
        from.vz = control->mov.vz;
        to.vx = work->target_pos.vx;
        to.vy = 1000;
        to.vz = work->target_pos.vz;
        if (HZD_OnlineHazardCheck(control->map->hzd, &from, &to, 15, 2) == 0)
        {
            if (direction & 1)
            {
                work->target_pos.vx = control->mov.vx - (short)(direction / 2 * 5600 - 2800);
            }
            else
            {
                work->target_pos.vz = control->mov.vz - (short)(direction / 2 * 5600 - 2800);
            }
            break;
        }
        if (GM_OnlineTargetCheckAny(&to, &from, control->map->index, &hit) != 0)
        {
            if (direction & 1)
            {
                work->target_pos.vx = control->mov.vx - (short)(direction / 2 * 5600 - 2800);
            }
            else
            {
                work->target_pos.vz = control->mov.vz - (short)(direction / 2 * 5600 - 2800);
            }
            break;
        }
        direction++;
        if (i == 3)
        {
            work->target_pos = control->mov;
            break;
        }
        if (direction >= 4)
        {
            direction = 0;
        }
    }
    work->target_addr = HZD_GetAddress(work->control.map->hzd, &work->target_pos, -1);
    return direction;
}

void s08b_bunsin2_800CE800(Work *work, int direction)
{
    int quadrant;
    int yaw;

    quadrant = work->control.rot.vy / 1024;
    yaw = quadrant * 1024;
    work->control.turn.vy = yaw;
    direction += 4;
    direction -= quadrant;
    if (direction >= 4)
    {
        direction -= 4;
    }

    switch (direction)
    {
    case 0:
        work->field_1B28 = yaw;
        work->command = 1;
        break;
    case 1:
        work->command = 2;
        break;
    case 2:
        work->command = 4;
        break;
    case 3:
        work->command = 3;
        break;
    }
}

int s08b_bunsin2_800CE8A0(Work *work)
{
    int n = ++work->field_19E0;
    int idx;

    if ((n + 1) % 6 == 0)
    {
        idx = (n + 1) / 6 - 1;
    }
    else
    {
        idx = (GV_Time + GM_PlayerPosition.vy) % 5;
    }

    work->target_pos = s08b_dword_800C34D0[idx];
    work->target_addr = HZD_GetAddress(work->control.map->hzd, &work->target_pos, -1);

    if (n % 6 == 0)
    {
        return 1;
    }
    return 0;
}

void s08b_bunsin2_800CE9BC(Work *work)
{
    int idx = work->field_19E0;
    MAP *map;

    work->field_19E0 = idx + 1;
    work->target_pos = s08b_dword_800C34F8[idx];
    map = work->control.map;
    work->target_addr = HZD_GetAddress(map->hzd, &work->target_pos, -1);
}

int s08b_bunsin2_800CEA34(Work *work, int address)
{
    HZD_HDL *hzd;
    HZD_ZON *zone;
    int      from;
    int      to;
    int      dist;
    int      zone_index;

    hzd = work->control.map->hzd;
    from = HZD_GetAddress(hzd, &work->target_pos, -1) & 0xFF;
    to = address & 0xFF;

    zone_index = HZD_FarZoneNavigate(hzd, from, to, &dist);
    if (dist < HZD_GetRoute(hzd, from, to))
    {
        return -1;
    }

    zone = HZD_GetZone(hzd, zone_index);
    work->target_pos.vx = zone->x;
    work->target_pos.vy = zone->y;
    work->target_pos.vz = zone->z;
    work->target_addr = (zone_index << 8) | zone_index;

    work->saved_pos = work->target_pos;
    work->saved_addr = work->target_addr;
    return dist;
}

void s08b_bunsin2_800CEB40(Work *work)
{
    HZD_ZON *zone;
    int      index;
    int      map;

    index = HZD_GetAddress(work->control.map->hzd, &work->control.mov, -1) & 0xFF;
    map = (unsigned char)GM_PlayerAddress;

    switch (index)
    {
    case 4:
        index = (map == 11 || map == 12) ? 40 : 20;
        break;
    case 68:
        index = (map == 60) ? 63 : 4;
        break;
    case 63:
        index = (map == 15) ? 68 : 20;
        break;
    case 20:
        index = (map == 16) ? 40 : 4;
        break;
    case 40:
        index = (map == 25 || map == 29 || map == 37) ? 68 : 20;
        break;
    default:
        index = 4;
        break;
    }

    zone = &work->control.map->hzd->def->zones[index];
    work->target_pos.vx = zone->x;
    work->target_pos.vy = zone->y;
    work->target_pos.vz = zone->z;
    work->target_addr = (index << 8) | index;
    work->saved_pos = work->target_pos;
    work->saved_addr = work->target_addr;
}

int s08b_bunsin2_800CECB4(Work *work)
{
    SVECTOR  delta;
    HZD_HDL *hzd;
    HZD_ZON *zone;
    int      address;
    int      target;
    int      reachable;
    int      index;

    hzd = work->control.map->hzd;
    target = work->target_addr;
    address = HZD_GetAddress(hzd, &work->control.mov, work->field_1978);
    work->field_1978 = address;
    reachable = HZD_ReachTo(hzd, address, work->field_197C);

    if (target != work->field_1974 || reachable <= 0)
    {
        work->field_1974 = target;
        if (HZD_ReachTo(hzd, address, target) < 2)
        {
            work->field_1980 = work->target_pos;
            work->field_197C = target;
            GV_SubVec3(&work->field_1980, &work->control.mov, &delta);
            work->dir = GV_VecDir2(&delta);
            return -1;
        }

        index = HZD_Navigate(hzd, address, target, &work->control.mov);
        zone = &hzd->def->zones[index];
        work->field_1980.vx = zone->x;
        work->field_1980.vy = zone->y;
        work->field_1980.vz = zone->z;
        index &= 0xFF;
        work->field_197C = index | (index << 8);
    }

    GV_SubVec3(&work->field_1980, &work->control.mov, &delta);
    return GV_VecDir2(&delta);
}

int s08b_bunsin2_800CEE18(Work *work)
{
    int ret;
    if ((work->count3 & 0x1F) == 0)
    {
        work->field_1978 = -1;
        work->field_1974 = -1;
        s08b_bunsin2_800CECB4(work);
    }
    ret = s08b_bunsin2_800CECB4(work);
    work->dir = ret;
    return (unsigned int)ret >> 31;
}

int s08b_bunsin2_800CEE68(Work *work)
{
    int ret;
    if ((work->count3 & 0x1F) == 0)
    {
        work->field_1978 = -1;
        work->field_1974 = -1;
        s08b_bunsin2_800CECB4(work);
    }
    ret = s08b_bunsin2_800CECB4(work);
    work->dir = ret;
    return (unsigned int)ret >> 31;
}

int s08b_bunsin2_800CEEB8(Work *work, int arg1)
{
    SVECTOR vec;
    int     dx, dz;

    dx = work->target_pos.vx - work->control.mov.vx;
    vec.vx = dx;
    dz = work->target_pos.vz - work->control.mov.vz;
    vec.vz = dz;

    if (dx > -arg1 && dx < arg1 && dz > -arg1 && dz < arg1)
    {
        return 1;
    }
    work->dir = GV_VecDir2(&vec);
    return 0;
}

int s08b_bunsin2_800CEF34(int a, int b)
{
    short *p;
    int    i;

    if (a > b)
    {
        SWAP(a, b);
    }
    p = s08b_dword_800C3510[0];
    for (i = 0; i < 2; i++, p += 2)
    {
        if (a == p[0] && b == p[1])
        {
            return 1;
        }
    }
    return 0;
}

int s08b_bunsin2_800CEF94(ROUTE *p, int n, int initial)
{
    int sum = 0;
    int i;
    for (i = 0; i < n; i++)
    {
        sum += p->n_points;
        p++;
    }
    return sum + initial;
}

void s08b_bunsin2_800CEFC0(ROUTE *routes, int val, short *out_count, short *out_rem)
{
    int cur = val;
    int count = -1;

    while (cur >= 0)
    {
        val = cur;
        count++;
        cur = val - routes->n_points;
        routes++;
    }
    *out_count = count;
    *out_rem = val;
}

void s08b_bunsin2_800CEFF4(Work *work)
{
    int value;
    int i;
    int count;
    int choice;

    value = s08b_bunsin2_800CEF94(work->routes, work->route, work->route_point);
    for (i = 0; i < 20; i++)
    {
        if (s08b_dword_800C3518[i].node == value)
        {
            count = 0;
            while (s08b_dword_800C3518[i].next[count++] >= 0 && count < 3);
            count--;
            choice = (GV_Time + GV_RandU(8)) % count;
            s08b_bunsin2_800CEFC0(work->routes, s08b_dword_800C3518[i].next[choice], &work->route, &work->route_point);
            work->target_pos = work->routes[work->route].points[work->route_point];
            break;
        }
    }
}

int s08b_bunsin2_800CF150(Work *work)
{
    CONTROL *control = &work->control;
    int      hit;

    if (work->player_dist < 1000 && GV_DiffDirAbs(control->rot.vy, work->player_dir) < 1024)
    {
        if (HZD_OnlineHazardCheck(control->map->hzd, &GM_PlayerPosition, &control->mov, 0xF, 2) == 0)
        {
            if (GV_Time & 1)
            {
                return 13;
            }

            return 16;
        }

        return 0;
    }

    if (work->player_dist < 2000)
    {
        if (GV_DiffDirAbs(control->rot.vy, work->player_dir) < 512)
        {
            hit = HZD_OnlineHazardCheck(control->map->hzd, &GM_PlayerPosition, &control->mov, 0xF, 2);
            if (hit != 0)
            {
                return 18;
            }

            return 12;
        }

        return 0;
    }

    return 0;
}

int s08b_bunsin2_800CF254(Work *work)
{
    int state = work->damage_mode;

    if (state != 0)
    {
        switch (state)
        {
        case 2:
            s08b_bunsin2_800CE21C(work);
            work->think2 = 7;
            work->think3 = 5;
            work->last_damage_mode = state;
            break;

        case 1:
            work->think2 = 7;
            work->think3 = 23;
            work->last_damage_mode = state;
            break;

        case 3:
        case 4:
            work->think2 = 7;
            work->think3 = 23;
            work->last_damage_mode = 3;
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

    if (s == 0)
    {
        s08b_dword_800C3440 = 0;
        s08b_dword_800C3444 = 0;
        s08b_dword_800C3448 = 0;
        s08b_dword_800C344C = 0;
        s08b_dword_800C3450 = 0;
        GM_AlertModeSet(4);
        OpenCinemaScreen(1, 60000);
        GM_GameStatus |= STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_PADRELEASE | STATE_CUT_IN;
        GM_VoxStream(work->vox[0], 0);
        NINJA_SetCameraMode(0);
        work->dir = work->player_dir;
    }
    if (s >= 11)
    {
        if (GM_StreamStatus() == -1)
        {
            NINJA_SetCameraMode(2);
            CloseCinemaScreen();
            work->route = 0;
            work->route_point = -1;
            work->think_time = 0;
            GM_GameStatus &= ~(STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_PADRELEASE | STATE_CUT_IN);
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

void s08b_bunsin2_800CF880(Work *work)
{
    if (work->count3 == 0)
    {
        GM_VoxStream(work->vox[1], 0);
        work->dir = work->player_dir;
    }
    if (work->count3 >= 11)
    {
        if (GM_StreamStatus() == -1)
        {
            work->route = 0;
            work->route_point = -1;
            work->think_time = 0;
            GM_GameStatus &= ~(STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_PADRELEASE | STATE_CUT_IN);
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
        work->clone2 = NewNinjaClone(control->name, GM_CurrentMap, control, 2);
    }
    else if (work->count3 == 4)
    {
        work->clone1 = NewNinjaClone(control->name, GM_CurrentMap, control, 1);
    }

    if (work->count3 >= 6)
    {
        work->flag |= NINJA_FLAG_CLONES;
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
        NewPlasmaSphere(&work->body.objs, &work->sphere_state);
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

int s08b_bunsin2_800CFB98(Work *work)
{
    CONTROL *control = &work->control;
    SVECTOR  vec;
    int      dir;

    if (work->count3 < 10)
    {
        if (work->index == 1)
        {
            dir = control->rot.vy + 1024;
        }
        else
        {
            dir = control->rot.vy - 1024;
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
    if (++work->count3 > 300)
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
    if (work->count3 > 300)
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
        work->flag |= NINJA_FLAG_CLOAK;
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
            work->think3 = 32;
            work->field_19DC = 0;
            work->count3 = 0;
            return;
        }

        if (GM_PlayerStatus & (PLAYER_CB_BOX | PLAYER_GROUND | PLAYER_SQUAT))
        {
            work->think3 = 19;
        }
        else
        {
            work->think3 = 20;
        }

        if (GM_GameLevel > GM_LEVEL_EASY)
        {
            if (work->life < 41)
            {
                work->field_19DC = GV_Time % 2;
                printf(" d_count = %d \n", work->field_19DC);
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
            GM_Item = IT_None;
        }

        if (GM_WeaponTypes[GM_Weapon + 1] & 0x200)
        {
            GM_Weapon = WP_None;
        }

        if (GM_GameOverTimer == 0 && GM_Vitality > 0)
        {
            GM_GameStatus |= STATE_PADRELEASE | STATE_MENU_DISABLE | STATE_LIFE_OFF | STATE_RADIO_OFF | STATE_CUT_IN;
            NINJA_SetCameraMode(5);
        }

        OpenCinemaScreen(0, 60000);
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
    if (v > 300)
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
    if (v > 300)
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

    if (work->count3 > 300)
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
    if (n > 300)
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
    if (GV_VecLen3(&vec) < 300)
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
        work->flag |= NINJA_FLAG_CLOAK;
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
    int threshold;

    if (work->count3 == 0)
    {
        work->dir = work->player_dir;
        s08b_dword_800C3450 = s08b_dword_800C3450 + 1;
    }
    work->flag |= NINJA_FLAG_CLOAK;

    switch (GM_GameLevel)
    {
    case GM_LEVEL_NORMAL:
        threshold = 150;
        break;
    case GM_LEVEL_HARD:
    case GM_LEVEL_EXTREME:
        threshold = 90;
        break;
    default:
        threshold = 450;
        break;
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
    int threshold;

    work->command = 8;
    work->dir = work->player_dir;
    if (work->count3 == 0)
    {
        work->field_19DC = work->field_19DC + 1;
    }

    switch (GM_GameLevel)
    {
    case GM_LEVEL_NORMAL:
        threshold = 15;
        break;
    case GM_LEVEL_HARD:
    case GM_LEVEL_EXTREME:
        threshold = 1;
        break;
    default:
        threshold = 60;
        break;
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
        work->think3 = 32;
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

    if (distance >= 4001)
    {
        work->think2 = 2;
        work->think3 = 8;
        work->count3 = 0;
        return;
    }

    if (distance < 1000 && (!(GM_PlayerStatus & (PLAYER_CB_BOX | PLAYER_GROUND | PLAYER_SQUAT)) || !(GV_Time & 3)))
    {
        work->field_19E0++;
    }

    if (distance < 500 || work->field_19E0 >= 16)
    {
        work->think2 = 6;
        work->think3 = 15;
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
        work->think3 = distance < 1000 ? 15 : 16;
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
        AN_HeadMark(&work->body.objs->objs[6].world, 0);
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

    switch (GM_GameLevel)
    {
    case GM_LEVEL_NORMAL:
        limit = 15;
        break;
    case GM_LEVEL_HARD:
    case GM_LEVEL_EXTREME:
        limit = 5;
        break;
    default:
        limit = 30;
        break;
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

    if (work->count3 == 0)
    {
        work->dir = work->player_dir;
    }

    switch (GM_GameLevel)
    {
    case GM_LEVEL_NORMAL:
        limit = 5;
        work->flag |= NINJA_FLAG_CLOAK;
        break;
    case GM_LEVEL_HARD:
    case GM_LEVEL_EXTREME:
        limit = 1;
        work->flag |= NINJA_FLAG_CLOAK;
        break;
    default:
        limit = 10;
        break;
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
    int threshold;
    int n;

    switch (GM_GameLevel)
    {
    case GM_LEVEL_NORMAL:
        threshold = 4;
        break;
    case GM_LEVEL_HARD:
    case GM_LEVEL_EXTREME:
        threshold = 1;
        break;
    default:
        threshold = 10;
        break;
    }

    if (threshold < work->count3)
    {
        if (GM_PlayerStatus & (PLAYER_CB_BOX | PLAYER_GROUND | PLAYER_SQUAT))
        {
            work->command = 18;
        }
        else if (GM_Weapon == WP_None)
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
    if (n > 300)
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
    if (work->count3 > 300)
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
    if (work->count3 > 300)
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
    if (work->count3 > 300)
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
    if (v > 300)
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
    if (v > 300)
    {
        return 1;
    }
    return work->actend;
}

int s08b_bunsin2_800D12A0(Work *work)
{
    work->command = 18;

    if (work->count3 == 0)
    {
        /* Redundant store present in retail (copied from sibling state above) */
        work->command = 18;
        work->count3++;
        return 0;
    }

    work->count3++;

    if (work->count3 > 300)
    {
        return 1;
    }

    return work->actend;
}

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

    if (++work->count3 > 300)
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

    if (v > 300)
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
        NewPlasmaSphere(&work->body.objs, &work->sphere_state);
    }

    if (work->count3 > 30)
    {
        return 1;
    }

    work->command = 28;
    work->count3++;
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
        NINJA_SetCameraMode(2);
        GM_GameStatus &= ~(STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_PADRELEASE | STATE_CUT_IN);
        CloseCinemaScreen();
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
            GM_Item = IT_None;
        }
        if (GM_WeaponTypes[GM_Weapon + 1] & 0x200)
        {
            GM_Weapon = WP_None;
        }
        if (GM_GameOverTimer == 0 && GM_Vitality > 0)
        {
            GM_GameStatus |= STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_PADRELEASE | STATE_CUT_IN;
            NINJA_SetCameraMode(7);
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
    work->flag |= NINJA_FLAG_CLOAK;
    if (work->count3 >= 31 && GM_StreamStatus() == -1)
    {
        return 1;
    }
    work->count3 = work->count3 + 1;
    return 0;
}

int s08b_bunsin2_800D1A18(Work *work)
{
    work->flag |= NINJA_FLAG_CLOAK;
    if (work->count3 == 0)
    {
        s08b_bunsin2_800CE0A4(work);
        work->command = 5;
    }
    if (work->count3 == 30)
    {
        if (GM_GameOverTimer == 0 && GM_Vitality > 0)
        {
            NINJA_SetCameraMode(6);
        }
    }
    if (work->count3 >= 131 && GM_StreamStatus() == -1)
    {
        NINJA_SetCameraMode(1);
        GM_GameStatus &= ~(STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_PADRELEASE | STATE_CUT_IN);
        CloseCinemaScreen();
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
            GM_Item = IT_None;
        }
        if (GM_WeaponTypes[GM_Weapon + 1] & 0x200)
        {
            GM_Weapon = WP_None;
        }
        if (GM_GameOverTimer == 0 && GM_Vitality > 0)
        {
            GM_GameStatus |= STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_PADRELEASE | STATE_CUT_IN;
            NINJA_SetCameraMode(8);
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
        NINJA_SetCameraMode(1);
        GM_GameStatus &= ~(STATE_RADIO_OFF | STATE_LIFE_OFF | STATE_MENU_DISABLE | STATE_PADRELEASE | STATE_CUT_IN);
        CloseCinemaScreen();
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
        work->flag |= NINJA_FLAG_CLONES;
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
            work->flag |= NINJA_FLAG_CLOAK;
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

                        switch (GM_GameLevel)
                        {
                        case GM_LEVEL_NORMAL:
                            divisor = 3;
                            break;
                        case GM_LEVEL_HARD:
                        case GM_LEVEL_EXTREME:
                            divisor = 2;
                            break;
                        default:
                            divisor = 4;
                            break;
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
            work->think3 = 27;
            work->think2 = 1;
            work->field_19B8 = 3;
            if (work->param_e >= 0 && GM_GameOverTimer == 0 && GM_Vitality > 0)
            {
                GCL_ExecProc(work->param_e, 0);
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
        work->flag |= NINJA_FLAG_CLONES;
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
        /* BUG: retail omits work (jal delay slot is nop; $a0 still holds work from entry) */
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
        /* BUG: retail omits work (jal delay slot is nop; $a0 still holds work from entry) */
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
    if (work->think_time >= 151 && GM_Weapon == WP_None)
    {
        work->think2 = 2;
        work->think3 = 8;
        work->command = -1;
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

        if (work->think_time >= 151 && work->player_dist < 3000 && work->player_visible == 1 && GM_Weapon != WP_None)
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
        if (work->think_time > 300)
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
            work->think2 = 6;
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
        if (GM_Weapon != WP_None)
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
        work->flag &= ~NINJA_FLAG_CLOAK;
        return;
    }

    s08b_bunsin2_800D3B00(work);
    work->flag |= NINJA_FLAG_CLOAK;

    switch (GM_GameLevel)
    {
    case GM_LEVEL_NORMAL:
    case GM_LEVEL_HARD:
    case GM_LEVEL_EXTREME:
        limit = 2000;
        break;
    default:
        limit = 3000;
        break;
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

    work->flag |= NINJA_FLAG_CLONES;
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
        work->flag &= ~NINJA_FLAG_CLOAK;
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
        work->flag &= ~NINJA_FLAG_CLOAK;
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

    work->flag |= NINJA_FLAG_CLONES;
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
        work->flag |= NINJA_FLAG_CLOAK;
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
    work->flag |= NINJA_FLAG_CLONES;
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

/*---------------------------------------------------------------------------*/

void NinjaThink(Work *work)
{
    int mode = work->think1;

    work->dir = -1;
    work->command = -1;
    work->flag = 0;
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
