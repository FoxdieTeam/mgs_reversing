#include "democame.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

void s19b_democame_800DB578( SVECTOR *in, SVECTOR *out, SVECTOR *angle, int *length );
void s19b_democame_800DB5C4( SVECTOR *out, SVECTOR *in, SVECTOR *angle, int *length );

/*---------------------------------------------------------------------------*/

void s19b_democame_800DB470(DemoCameraWork *work)
{
    switch (work->type)
    {
    case 0:
        break;
    case 1:
        s19b_democame_800DB578(&work->eye, &work->center, &work->rotate, &work->track);
        break;
    case 2:
        s19b_democame_800DB5C4(&work->eye, &work->center, &work->rotate, &work->track);
        break;
    }
}

void s19b_democame_800DB4E0(SVECTOR *from, SVECTOR *to, SVECTOR *out, int *length)
{
    SVECTOR diff;

    GV_SubVec3(to, from, &diff);
    *length = GV_VecLen3(&diff);

    out->vz = 0;
    out->vy = GV_VecDir2(&diff);
    out->vx = ratan2(-diff.vy, SquareRoot0(diff.vx * diff.vx + diff.vz * diff.vz));
}

void s19b_democame_800DB578(SVECTOR *in, SVECTOR *out, SVECTOR *angle, int *length)
{
    SVECTOR dir;

    GV_DirVec3(angle, *length, &dir);
    GV_AddVec3(in, &dir, out);
}

void s19b_democame_800DB5C4(SVECTOR *out, SVECTOR *in, SVECTOR *angle, int *length)
{
    SVECTOR dir;

    GV_DirVec3(angle, *length, &dir);
    GV_SubVec3(in, &dir, out);
}

int s19b_democame_800DB610(int from, int to, int interp)
{
    return GV_NearExp2(from, to);
}

int s19b_democame_800DB630(int from, int to, int interp)
{
    return GV_NearExp4(from, to);
}

int s19b_democame_800DB650(int from, int to, int interp)
{
    return GV_NearExp8(from, to);
}

int s19b_democame_800DB670(int from, int to, int interp)
{
    return GV_NearTime(from, to, interp);
}

void s19b_democame_800DB690(SVECTOR *from, SVECTOR *to, int interp)
{
    GV_NearExp2V((short *)from, (short *)to, 3);
}

void s19b_democame_800DB6B0(SVECTOR *from, SVECTOR *to, int interp)
{
    GV_NearExp4V((short *)from, (short *)to, 3);
}

void s19b_democame_800DB6D0(SVECTOR *from, SVECTOR *to, int interp)
{
    GV_NearExp8V((short *)from, (short *)to, 3);
}

void s19b_democame_800DB6F0(SVECTOR *from, SVECTOR *to, int interp)
{
    GV_NearTimeV((short *)from, (short *)to, interp, 3);
}

void s19b_democame_800DB710(SVECTOR *from, SVECTOR *to, int interp)
{
    GV_NearExp2PV((short *)from, (short *)to, 3);
}

void s19b_democame_800DB730(SVECTOR *from, SVECTOR *to, int interp)
{
    GV_NearExp4PV((short *)from, (short *)to, 3);
}

void s19b_democame_800DB750(SVECTOR *from, SVECTOR *to, int interp)
{
    GV_NearExp8PV((short *)from, (short *)to, 3);
}

void s19b_democame_800DB770(SVECTOR *from, SVECTOR *to, int interp)
{
    GV_NearTimePV((short *)from, (short *)to, interp, 3);
}

INTERP1 s19b_dword_800C3AE0[] = {
    s19b_democame_800DB610,
    s19b_democame_800DB630,
    s19b_democame_800DB650,
    s19b_democame_800DB670
};

INTERP2 s19b_dword_800C3AF0[4] = {
    s19b_democame_800DB690,
    s19b_democame_800DB6B0,
    s19b_democame_800DB6D0,
    s19b_democame_800DB6F0
};

INTERP2 s19b_dword_800C3B00[4] = {
    s19b_democame_800DB710,
    s19b_democame_800DB730,
    s19b_democame_800DB750,
    s19b_democame_800DB770
};

void s19b_democame_800DB790(DemoCameraWork *work, DEMOCAMKEY *key)
{
    int index;

    switch (key->f8)
    {
    case 0:
        work->field_50 = key->fC;
        work->field_58 = key->f14;
        s19b_democame_800DB4E0(&work->field_50, &work->field_58, &work->field_60, &work->field_68);
        work->type = 0;
        break;

    case 1:
        work->field_50 = key->fC;
        work->field_60.vx = key->f14.vx;
        work->field_60.vy = key->f14.vy;
        work->field_60.vz = 0;
        work->field_68 = key->f14.vz;
        s19b_democame_800DB578(&work->field_50, &work->field_58, &work->field_60, &work->field_68);
        work->type = 1;
        break;

    case 2:
        work->field_58 = key->fC;
        work->field_60.vx = key->f14.vx;
        work->field_60.vy = key->f14.vy;
        work->field_60.vz = 0;
        work->field_68 = key->f14.vz;
        s19b_democame_800DB5C4(&work->field_50, &work->field_58, &work->field_60, &work->field_68);
        work->type = 2;
        break;
    }

    work->field_6C = key->f0;
    work->field_70 = key->f4;
    work->field_74 = key->f1C;

    index = work->field_6C;
    work->field_78 = s19b_dword_800C3AE0[index];
    work->field_7C = s19b_dword_800C3AF0[index];
    work->field_80 = s19b_dword_800C3B00[index];
}

#pragma INCLUDE_ASM("asm/overlays/s19b/s19b_democame_800DB968.s")
void s19b_democame_800DB968(DemoCameraWork *);

void s19b_democame_800DBD38(void)
{
    /* do nothing */
}

/*---------------------------------------------------------------------------*/

void *NewDemoCamera( DEMOCAMKEY *key )
{
    DemoCameraWork *work;

    work = GV_NewActor( GV_ACTOR_AFTER, sizeof(DemoCameraWork) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, s19b_democame_800DB968, s19b_democame_800DBD38, "democame.c" );
        work->eye = GM_RenderCamera.position;
        work->center = GM_RenderCamera.target;
        work->rotate = GM_RenderCamera.rotate;
        work->track = GM_RenderCamera.track;
        work->type = GM_RenderCamera.type;
        s19b_democame_800DB470( work );
        s19b_democame_800DB790( work, key );
        work->field_84 = key + 1;
        work->field_8C = 1;
    }
    return (void *)work;
}
