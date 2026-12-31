#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

extern void *NewSpark2M( MATRIX * );
extern void s19b_jeep_gls_800CEC24( int, SVECTOR * );

static int s19b_dword_800C3AD4 = 0;

/*---------------------------------------------------------------------------*/

int s19b_spark2_m_800D9C90( CONTROL *ctl, VECTOR *world_pos, int *unused_arg, SVECTOR *out )
{
    SVECTOR near;
    int     unused[2];
    SVECTOR hit;
    SVECTOR pos;
    MATRIX  m;
    int     len;

    (void)unused;
    pos = ctl->mov;
    pos.vy += 250;
    if (HZD_NearHazardCheck(ctl->map->hzd, &pos, 475, HZD_CHK_SEGMENT, 0) > 0)
    {
        HZD_GetNearVector(&near);
        hit = near;
        len = GV_VecLen3(&near);
        GV_AddVec3(&near, &pos, &hit);
        if (len < 0x1E5)
        {
            m = DG_ZeroMatrix;
            m.t[0] = hit.vx;
            m.t[1] = hit.vy;
            m.t[2] = hit.vz;
            NewSpark2M(&m);
            s19b_dword_800C3AD4 += GV_PassageTime;
            if (s19b_dword_800C3AD4 >= 7)
            {
                s19b_dword_800C3AD4 -= 6;
                GM_SeSetMode(&hit, 0xC3, GM_SEMODE_BOMB);
            }
        }
        if (len < 0x1DB)
        {
            GV_LenVec3(&near, &near, len, -0x1DB);
            GV_AddVec3(&near, &hit, &hit);
            GV_SubVec3(&pos, &hit, out);
            ctl->mov = hit;
            /* sic: the original subtracts out->vx three times from world_pos->vx */
            world_pos->vx -= out->vx;
            world_pos->vx -= out->vx;
            world_pos->vx -= out->vx;
            return 1;
        }
    }
    return 0;
}

int s19b_spark2_m_800D9EC0( SVECTOR *pos, SVECTOR *rot, SVECTOR *cur, SVECTOR *prev )
{
    int     vz = pos->vz;
    SVECTOR ahead;
    SVECTOR step;
    SVECTOR dir;
    SVECTOR yaw;
    SVECTOR far;
    int     d;
    int     abs;

    dir = (SVECTOR){ 0, 0, 562 };
    yaw = DG_ZeroVector;
    yaw.vy = rot->vy;
    DG_SetPos2(&DG_ZeroVector, &yaw);
    DG_RotVector(&dir, &dir, 1);
    s19b_jeep_gls_800CEC24(vz, &ahead);
    s19b_jeep_gls_800CEC24(vz + dir.vz, &step);
    pos->vy = ahead.vy;
    GV_SubVec3(&ahead, &step, &ahead);
    s19b_jeep_gls_800CEC24(vz + 0x400, &far);
    rot->vx = -ratan2(far.vy - pos->vy, 0x400);

    d = (-cur->vx * prev->vz + cur->vz * prev->vx) >> 9;
    *prev = *cur;
    rot->vz -= d;
    abs = rot->vz;
    if (abs < 0)
    {
        abs = -abs;
    }
    rot->vz = GV_NearSpeed(rot->vz, 0, (200 - abs) / 32 + 1);
    if (rot->vz < -140)
    {
        rot->vz = -140;
    }
    if (rot->vz > 140)
    {
        rot->vz = 140;
    }
    return pos->vy;
}

void s19b_spark2_m_800DA0B4( SVECTOR *rots, int arg1, SVECTOR *from, SVECTOR *to )
{
    int d = (arg1 << 12) / 1178;
    int dy;
    int step;

    rots[1].vx += d;
    rots[2].vx += d;
    rots[3].vx += d;
    rots[4].vx += d;

    dy = from->vy - to->vy;
    if (arg1 < 0)
    {
        dy = -dy;
    }
    step = dy * 4;
    rots[3].vy = GV_NearExp4P(rots[3].vy, step);
    rots[4].vy = GV_NearExp4P(rots[4].vy, step);
    *to = *from;
}
