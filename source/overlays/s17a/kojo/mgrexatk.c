#include "mgrex.h"
#include "okajima/bullet.h"


/* Scratch area shared by the three-vector and the two-vector hit probes of
   s17a_800DD910; both views live in the same 0x50 byte stack slot. */
typedef union _MGRexHitScratch
{
    struct
    {
        SVECTOR fwd;
        SVECTOR right;
        SVECTOR left;
        VECTOR  vf;
        VECTOR  vr;
        VECTOR  vl;
        SVECTOR out;
    } hit3;
    struct
    {
        SVECTOR right;
        SVECTOR left;
        VECTOR  vr;
        VECTOR  vl;
        SVECTOR out;
    } hit2;
} MGRexHitScratch;

/* Hit reaction pose table: movement offset plus the reaction angle in pad.
   Entries 12/13 hold the front/back probe offsets, entry 14 the latched
   reaction flag. */
extern SVECTOR s17a_800C5248[14];
extern int     s17a_800C52B8[];

/* Front / right / left probe offsets (in .rodata). */
static const SVECTOR s17a_800E5C84 = { 0, 0, 20000, 0 };
static const SVECTOR s17a_800E5C8C = { 20000, 0, 0, 0 };
static const SVECTOR s17a_800E5C94 = { -20000, 0, 0, 0 };

extern int  s17a_800DE8CC(LPMGREXACT work, SVECTOR *mov, int rot);
extern int  s17a_800DE900(SVECTOR *base, VECTOR *vec, SVECTOR *out, int len);
extern int  s17a_800DEBB4(LPMGREXACT work, int action, int arg);

void s17a_800DD910(LPMGREXACT work)
{
    MATRIX          mat;
    SVECTOR         pos;
    MGRexHitScratch hit;
    long            flag3;
    long            flag2;
    int             hp;
    int             dmg;
    int             anim;
    int             th;
    int             ahp;
    SVECTOR        *tbl;

    if (work->field_1960 == 0)
    {
        return;
    }

    hp = work->field_1A38;
    dmg = work->field_1A34;
    ahp = abs(hp);
    rcos(hp);

    if (ahp >= (th = (work->field_1A58 == 0 ? 0x71 : 0x238)))
    {
        work->field_1A58 = 0;

        if (hp > 0)
        {
            if (hp >= 0x2AB)
            {
                anim = 0x19;
                tbl = &s17a_800C5248[5];
            }
            else if (hp >= 0x239)
            {
                anim = 0x18;
                tbl = &s17a_800C5248[4];
            }
            else if (hp >= 0x1C8)
            {
                anim = 0x17;
                tbl = &s17a_800C5248[3];
            }
            else if (hp >= 0x156)
            {
                anim = 0x16;
                tbl = &s17a_800C5248[2];
            }
            else if (hp >= 0xE4)
            {
                anim = 0x15;
                tbl = &s17a_800C5248[1];
            }
            else
            {
                anim = 0x14;
                tbl = &s17a_800C5248[0];
            }
        }
        else
        {
            if (hp < -0x2AA)
            {
                anim = 0x1F;
                tbl = &s17a_800C5248[11];
            }
            else if (hp < -0x238)
            {
                anim = 0x1E;
                tbl = &s17a_800C5248[10];
            }
            else if (hp < -0x1C7)
            {
                anim = 0x1D;
                tbl = &s17a_800C5248[9];
            }
            else if (hp < -0x155)
            {
                anim = 0x1C;
                tbl = &s17a_800C5248[8];
            }
            else if (hp < -0xE3)
            {
                anim = 0x1B;
                tbl = &s17a_800C5248[7];
            }
            else
            {
                anim = 0x1A;
                tbl = &s17a_800C5248[12];
            }
        }

        if (s17a_800DE8CC(work, tbl, tbl->pad) == 0 || dmg >= 0x4269)
        {
            s17a_800DEBB4(work, 3, anim);
            return;
        }

        if (hp >= 0x401 && s17a_800C52B8[0] == 0 &&
            s17a_800DE8CC(work, (tbl = &s17a_800C5248[11]), tbl->pad) == 0)
        {
            s17a_800DEBB4(work, 3, 0x1F);
            s17a_800C52B8[0] = 1;
            return;
        }
        if (hp < 0x400 && s17a_800C52B8[0] == 0 &&
            s17a_800DE8CC(work, (tbl = &s17a_800C5248[5]), tbl->pad) == 0)
        {
            s17a_800DEBB4(work, 3, 0x19);
            s17a_800C52B8[0] = 1;
            return;
        }
        s17a_800C52B8[0] = 0;

        if (s17a_800DE8CC(work, &s17a_800C5248[12], 0) == 0)
        {
            s17a_800DEBB4(work, 1, 0);
            return;
        }
        if (work->field_1950 == 2)
        {
            s17a_800DEBB4(work, 1, 0);
            return;
        }
        s17a_800DEBB4(work, 2, 0);
    }
    else if (dmg < 0x2710 && (work->field_1980 != 1 || work->field_1950 != 1))
    {
        int     a;
        int     b;
        int     c;
        int     fwd_hit;
        int     near;

        work->field_1A58 = 0;

        if (s17a_800DE8CC(work, &s17a_800C5248[13], 0) == 0)
        {
            s17a_800DEBB4(work, 2, 0);
            return;
        }

        near = fwd_hit = 0;

        hit.hit3.fwd = s17a_800E5C84;
        hit.hit3.right = s17a_800E5C8C;
        hit.hit3.left = s17a_800E5C94;

        ReadRotMatrix(&mat);
        pos.vx = *(u_short *)&mat.t[0];
        pos.vy = *(u_short *)&mat.t[1];
        pos.vz = *(u_short *)&mat.t[2];

        RotTrans(&hit.hit3.fwd, &hit.hit3.vf, &flag3);
        RotTrans(&hit.hit3.right, &hit.hit3.vr, &flag3);
        RotTrans(&hit.hit3.left, &hit.hit3.vl, &flag3);

        hit.hit3.vf.vx *= 4;
        hit.hit3.vf.vy *= 4;
        hit.hit3.vf.vz *= 4;
        hit.hit3.vr.vx *= 4;
        hit.hit3.vr.vy *= 4;
        hit.hit3.vr.vz *= 4;
        hit.hit3.vl.vx *= 4;
        hit.hit3.vl.vy *= 4;
        hit.hit3.vl.vz *= 4;

        a = s17a_800DE900(&pos, &hit.hit3.vf, &hit.hit3.out, 0x13880);
        b = s17a_800DE900(&pos, &hit.hit3.vr, &hit.hit3.out, 0x13880);
        c = s17a_800DE900(&pos, &hit.hit3.vl, &hit.hit3.out, 0x13880);

        if (c < b)
        {
            fwd_hit = (a < b);
        }
        else if (a < c)
        {
            near = 1;
        }

        if (fwd_hit)
        {
            s17a_800DEBB4(work, 3, 0x16);
            return;
        }
        if (near)
        {
            s17a_800DEBB4(work, 3, 0x1C);
            return;
        }
        if (work->field_1950 == 1)
        {
            s17a_800DEBB4(work, 2, 0);
            return;
        }
        s17a_800DEBB4(work, 1, 0);
    }
    else if (dmg >= 0x61A9)
    {
        int     a;
        int     b;

        if (s17a_800DE8CC(work, &s17a_800C5248[12], 0) == 0)
        {
            s17a_800DEBB4(work, 1, 0);
            return;
        }

        hit.hit2.right = s17a_800E5C8C;
        hit.hit2.left = s17a_800E5C94;
        work->field_1A58 = 1;

        ReadRotMatrix(&mat);
        pos.vx = *(u_short *)&mat.t[0];
        pos.vy = *(u_short *)&mat.t[1];
        pos.vz = *(u_short *)&mat.t[2];

        RotTrans(&hit.hit2.right, &hit.hit2.vr, &flag2);
        RotTrans(&hit.hit2.left, &hit.hit2.vl, &flag2);

        hit.hit2.vr.vx *= 4;
        hit.hit2.vr.vy *= 4;
        hit.hit2.vr.vz *= 4;
        hit.hit2.vl.vx *= 4;
        hit.hit2.vl.vy *= 4;
        hit.hit2.vl.vz *= 4;

        a = s17a_800DE900(&pos, &hit.hit2.vr, &hit.hit2.out, 0x13880);
        b = s17a_800DE900(&pos, &hit.hit2.vl, &hit.hit2.out, 0x13880);

        if (b < a)
        {
            s17a_800DEBB4(work, 3, 0x16);
            return;
        }
        s17a_800DEBB4(work, 3, 0x1C);
    }
    else
    {
        work->field_1A58 = 0;
        s17a_800DEBB4(work, 0, 0);
    }
}

void s17a_800DDFC4(LPMGREXACT work)
{
    SVECTOR rot;
    VECTOR  diff;
    int     dist;
    int     ang;
    int     d;
    int     t;

    t = 0;

    if (work->field_1960 == 0)
    {
        return;
    }

    if (work->field_1950 != 0)
    {
        s17a_800DEBB4(work, 0, 0);
        return;
    }

    if (work->field_0720 == 1)
    {
        rot = work->field_0688;
    }
    else if (work->field_0720 == 2)
    {
        rot = work->field_06A8;
    }

    diff.vx = (rot.vx - work->control.mov.vx) >> 2;
    diff.vy = (rot.vy - work->control.mov.vy) >> 2;
    diff.vz = (rot.vz - work->control.mov.vz) >> 2;

    dist = SquareRoot0(diff.vx * diff.vx + diff.vz * diff.vz) * 4;
    ang = ratan2(diff.vx, diff.vz);

    d = ang - work->field_1A3C;
    d &= 0xFFF;
    if (d < -0x800)
    {
        d += 0x1000;
    }
    if (d > 0x800)
    {
        d -= 0x1000;
    }

    if (work->field_0724 == 0)
    {
        if (ABS(d) < 0x400)
        {
            work->field_0724 = 1;
        }
        else
        {
            work->field_0724 = 2;
        }
    }

    if (dist < 0x1389)
    {
        work->field_0724 = 9;
    }
    else if (dist < 0x3A99)
    {
        if (work->field_0724 == 3)
        {
            work->field_0724 = 5;
        }
        else if (work->field_0724 == 4)
        {
            work->field_0724 = 6;
        }
    }

    if (work->field_0720 == 1)
    {
        if (work->field_0688.pad == 0)
        {
            work->field_0724 = 9;
        }
        if (work->field_0690.pad == 0)
        {
            work->field_0724 = -1;
        }
    }
    else if (work->field_0720 == 2)
    {
        if (work->field_06A8.pad == 0)
        {
            work->field_0724 = 9;
        }
        if (work->field_06B0.pad == 0)
        {
            work->field_0724 = -1;
        }
    }

    if (work->field_0724 == 3 || work->field_0724 == 7)
    {
        s17a_800DEBB4(work, 1, 0);
        return;
    }
    if (work->field_0724 == 4 || work->field_0724 == 8)
    {
        s17a_800DEBB4(work, 2, 0);
        return;
    }
    if (work->field_0724 != 1 && work->field_0724 != 2 && work->field_0724 != 5 &&
        work->field_0724 != 6 && work->field_0724 != 9)
    {
        return;
    }

    if (work->field_0724 == 2 || work->field_0724 == 6)
    {
        d = (d + 0x800) & 0xFFF;
        if (d >= 0x801)
        {
            d -= 0x1000;
        }
    }
    else if (work->field_0724 == 9)
    {
        if (work->field_0720 == 1)
        {
            t = work->field_0690.vy;
        }
        else if (work->field_0720 == 2)
        {
            t = work->field_06B0.vy;
        }
        d = (t - *(u_short *)&work->field_1A3C) & 0xFFF;
        if (d >= 0x801)
        {
            d -= 0x1000;
        }
    }

    if (d >= 0x239)
    {
        s17a_800DEBB4(work, 3, 0x19);
        return;
    }
    if (d >= 0x1C8)
    {
        s17a_800DEBB4(work, 3, 0x18);
        return;
    }
    if (d >= 0x156)
    {
        s17a_800DEBB4(work, 3, 0x17);
        return;
    }
    if (d >= 0xE4)
    {
        s17a_800DEBB4(work, 3, 0x16);
        return;
    }
    if (d >= 0xAB)
    {
        s17a_800DEBB4(work, 3, 0x15);
        return;
    }
    if (d >= 0x72)
    {
        s17a_800DEBB4(work, 3, 0x14);
        return;
    }
    if (d < -0x238)
    {
        s17a_800DEBB4(work, 3, 0x1F);
        return;
    }
    if (d < -0x1C7)
    {
        s17a_800DEBB4(work, 3, 0x1E);
        return;
    }
    if (d < -0x155)
    {
        s17a_800DEBB4(work, 3, 0x1D);
        return;
    }
    if (d < -0xE3)
    {
        s17a_800DEBB4(work, 3, 0x1C);
        return;
    }
    if (d < -0xAA)
    {
        s17a_800DEBB4(work, 3, 0x1B);
        return;
    }
    if (d < -0x71)
    {
        s17a_800DEBB4(work, 3, 0x1A);
        return;
    }

    if (work->field_0724 == 1)
    {
        work->field_0724 = 3;
    }
    else if (work->field_0724 == 2)
    {
        work->field_0724 = 4;
    }
    else if (work->field_0724 == 5)
    {
        work->field_0724 = 7;
    }
    else if (work->field_0724 == 6)
    {
        work->field_0724 = 8;
    }
    else if (work->field_0724 == 9)
    {
        work->field_0724 = -1;
    }

    s17a_800DEBB4(work, 0, 0);
}

void s17a_800DE43C(LPMGREXACT work)
{
    SVECTOR rot;
    VECTOR  diff;
    int     dist;
    int     ang;
    int     d;
    int     t;

    t = 0;

    if (work->field_1960 == 0)
    {
        return;
    }

    if (work->field_0720 == 1)
    {
        rot = work->field_0688;
    }
    else if (work->field_0720 == 2)
    {
        rot = work->field_06A8;
    }

    diff.vx = (rot.vx - work->control.mov.vx) >> 2;
    diff.vy = (rot.vy - work->control.mov.vy) >> 2;
    diff.vz = (rot.vz - work->control.mov.vz) >> 2;

    dist = SquareRoot0(diff.vx * diff.vx + diff.vz * diff.vz) * 4;
    ang = ratan2(diff.vx, diff.vz);

    d = ang - work->field_1A3C;
    d &= 0xFFF;
    if (d < -0x800)
    {
        d += 0x1000;
    }
    if (d > 0x800)
    {
        d -= 0x1000;
    }

    if (work->field_0724 == 0)
    {
        if (ABS(d) < 0x400)
        {
            work->field_0724 = 1;
        }
        else
        {
            work->field_0724 = 2;
        }
    }

    if (dist < 0x1389)
    {
        work->field_0724 = 9;
    }
    else if (dist < 0x3A99)
    {
        if (work->field_0724 == 3)
        {
            work->field_0724 = 5;
        }
        else if (work->field_0724 == 4)
        {
            work->field_0724 = 6;
        }
    }

    if (work->field_0720 == 1)
    {
        if (work->field_0688.pad == 0)
        {
            work->field_0724 = 9;
        }
        if (work->field_0690.pad == 0)
        {
            work->field_0724 = -1;
        }
    }
    else if (work->field_0720 == 2)
    {
        if (work->field_06A8.pad == 0)
        {
            work->field_0724 = 9;
        }
        if (work->field_06B0.pad == 0)
        {
            work->field_0724 = -1;
        }
    }

    if (work->field_0724 == 3 || work->field_0724 == 7)
    {
        s17a_800DEBB4(work, 0xA, 0);
        return;
    }
    if (work->field_0724 == 4 || work->field_0724 == 8)
    {
        s17a_800DEBB4(work, 0xB, 0);
        return;
    }
    if (work->field_0724 != 1 && work->field_0724 != 2 && work->field_0724 != 5 &&
        work->field_0724 != 6 && work->field_0724 != 9)
    {
        return;
    }

    if (work->field_0724 == 2 || work->field_0724 == 6)
    {
        d = (d + 0x800) & 0xFFF;
        if (d >= 0x801)
        {
            d -= 0x1000;
        }
    }
    else if (work->field_0724 == 9)
    {
        if (work->field_0720 == 1)
        {
            t = work->field_0690.vy;
        }
        else if (work->field_0720 == 2)
        {
            t = work->field_06B0.vy;
        }
        d = (t - *(u_short *)&work->field_1A3C) & 0xFFF;
        if (d >= 0x801)
        {
            d -= 0x1000;
        }
    }

    if (d >= 0x72)
    {
        s17a_800DEBB4(work, 3, 0x2A);
        return;
    }
    if (d < -0x71)
    {
        s17a_800DEBB4(work, 3, 0x2B);
        return;
    }

    if (work->field_0724 == 1)
    {
        work->field_0724 = 3;
    }
    else if (work->field_0724 == 2)
    {
        work->field_0724 = 4;
    }
    else if (work->field_0724 == 5)
    {
        work->field_0724 = 7;
    }
    else if (work->field_0724 == 6)
    {
        work->field_0724 = 8;
    }
    else if (work->field_0724 == 9)
    {
        work->field_0724 = -1;
    }

    s17a_800DEBB4(work, 0, 0);
}

typedef struct
{
    /* 0x00 */ char  pad_00[4];
    /* 0x04 */ int   field_04;
    /* 0x08 */ char  pad_08[0x10];
    /* 0x18 */ short field_18;
} MGRexLimb;


typedef struct
{
    SVECTOR vec[5];
    MATRIX  mtx;
} MGRexScratch;

extern MATRIX  DG_ZeroMatrix;
SVECTOR s17a_800C52BC[5] = {
    {     0, 0,  8000 }, {  5000, 0,     0 }, { -5000, 0,     0 },
    {  2000, 0, -5000 }, { -2000, 0, -5000 },
};

int s17a_800DE7B4(SVECTOR *pos, int angle, SVECTOR *mov, int rot)
{
    MGRexScratch *s;
    SVECTOR      *vec;
    int           i;
    int           result;

    s = (MGRexScratch *)0x1F800000;
    s->mtx = DG_ZeroMatrix;
    s->mtx.t[0] = pos->vx;
    s->mtx.t[2] = pos->vz;
    RotMatrixY(angle + rot, &s->mtx);
    DG_SetPos(&s->mtx);
    DG_MovePos(mov);
    DG_PutVector(s17a_800C52BC, s->vec, 5);

    result = 0;
    vec = s->vec;
    for (i = 5; i > 0; i--) {
        int vx;
        int vz;
        vx = vec->vx;
        vz = vec->vz;
        if (vx > 0x32C8) {
            result = -1;
        }
        if (vx < -0x32C8) {
            result = -1;
        }
        if (vz > 0x61A8) {
            result = -1;
        }
        if (vz < -0x61A8) {
            result = -1;
        }
        vec++;
    }
    return result;
}

int s17a_800DE8CC(LPMGREXACT work, SVECTOR *mov, int rot)
{
    return s17a_800DE7B4(&work->control.mov, work->control.rot.vy, mov, rot);
}

int s17a_800DE900(SVECTOR *base, VECTOR *vec, SVECTOR *out, int len)
{
    VECTOR v;
    VECTOR d;
    int    old;
    int    scale;
    int    flag;

    flag = 0;
    v = *vec;
    old = v.vx;
    if (old < -0x32C8) {
        scale = -0x32C8;
        v.vx = scale;
        scale = (v.vx - base->vx) >> 4;
        old = (old - base->vx) >> 4;
        v.vy = (v.vy - base->vy) * scale / old + base->vy;
        v.vz = (v.vz - base->vz) * scale / old + base->vz;
        flag = 1;
    } else if (old > 0x32C8) {
        scale = 0x32C8;
        v.vx = scale;
        scale = (v.vx - base->vx) >> 4;
        old = (old - base->vx) >> 4;
        v.vy = (v.vy - base->vy) * scale / old + base->vy;
        v.vz = (v.vz - base->vz) * scale / old + base->vz;
        flag = 1;
    }
    old = v.vz;
    if (old < -0x61A8) {
        scale = -0x61A8;
        v.vz = scale;
        scale = (v.vz - base->vz) >> 4;
        old = (old - base->vz) >> 4;
        v.vy = (v.vy - base->vy) * scale / old + base->vy;
        v.vx = (v.vx - base->vx) * scale / old + base->vx;
        flag = 1;
    } else if (old > 0x61A8) {
        scale = 0x61A8;
        v.vz = scale;
        scale = (v.vz - base->vz) >> 4;
        old = (old - base->vz) >> 4;
        v.vy = (v.vy - base->vy) * scale / old + base->vy;
        v.vx = (v.vx - base->vx) * scale / old + base->vx;
        flag = 1;
    }
    if (flag == 1 || len == -1) {
        d.vx = (v.vx - base->vx) >> 4;
        d.vy = (v.vy - base->vy) >> 4;
        d.vz = (v.vz - base->vz) >> 4;
        Square0(&d, &d);
        len = SquareRoot0(d.vx + d.vy + d.vz) << 4;
    }
    out->vx = v.vx;
    out->vy = v.vy;
    out->vz = v.vz;
    return len;
}

int s17a_800DEBB4(LPMGREXACT work, int action, int arg)
{
    if (work->field_1960 == 1) {
        if (work->field_1954 != action) {
            work->field_1954 = action;
            work->field_1958 = arg;
            work->field_1960 = 0;
            return 1;
        }
    }
    return 0;
}

void s17a_800DEBEC(LPMGREXACT work, int action, int arg)
{
    if (work->body[0].action == action) {
        return;
    }
    work->field_070C = action;
    GM_ConfigObjectAction(&work->body[0], action, 0, arg);
    GM_ConfigObjectAction(&work->body[1], action, 0, arg);
    GM_ConfigObjectAction(&work->body[2], action, 0, arg);
}

void s17a_800DEC6C(LPMGREXACT work)
{
    MGRexLimb *limb;

    limb = (MGRexLimb *)work->body[0].m_ctrl;
    if (limb->field_18 != 1) {
        return;
    }
    limb->field_18 = 0;
    ((MGRexLimb *)work->body[1].m_ctrl)->field_18 = 0;
    ((MGRexLimb *)work->body[2].m_ctrl)->field_18 = 0;
}

void s17a_800DECA8(LPMGREXACT work)
{
    MGRexLimb *limb;

    limb = (MGRexLimb *)work->body[0].m_ctrl;
    if (limb->field_04 == 1) {
        return;
    }
    limb->field_18 = 1;
    ((MGRexLimb *)work->body[1].m_ctrl)->field_18 = 1;
    ((MGRexLimb *)work->body[2].m_ctrl)->field_18 = 1;
}



extern void GM_SeSetMode(SVECTOR *pos, int se, int mode);

int s17a_800DECE4(LPMGREXACT work)
{
    int arg = 2;

    if (work->body[0].action != 0 && work->body[0].action != 0x2F && work->body[0].action != 0x31)
    {
        if (work->body[0].action == 0xD)
        {
            if (work->body[0].m_ctrl->info1.frame != 0x18 && work->body[0].is_end == 0)
            {
                return 0;
            }
        }
        else if (work->body[0].action == 0xE)
        {
            if (work->body[0].m_ctrl->info1.frame != 0x17 && work->body[0].is_end == 0)
            {
                return 0;
            }
        }
        else if (work->body[0].is_end == 0)
        {
            return 0;
        }
    }

    switch (work->field_1950)
    {
    case 0:
        s17a_800DEBEC(work, 0, arg);
        if (work->field_1954 != 0)
        {
            work->field_1950 = work->field_1954;
            work->field_195C = 0;
            work->field_1960 = 0;
        }
        else
        {
            work->field_195C = 1;
            work->field_1960 = 1;
        }
        break;

    case 1:
        if (work->field_1954 != 1)
        {
            if (work->body[0].action == 1 || work->body[0].action == 2)
            {
                s17a_800DEBEC(work, 5, arg);
                work->field_195C = 0;
                work->field_1960 = 0;
                work->field_1950 = work->field_1954;
            }
            else
            {
                s17a_800DEBEC(work, 4, arg);
                work->field_195C = 0;
                work->field_1960 = 0;
                work->field_1950 = work->field_1954;
            }
        }
        else if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, 1, arg);
            work->field_195C = 1;
            work->field_1960 = 1;
        }
        else
        {
            if (work->body[0].action == 1 || work->body[0].action == 2)
            {
                s17a_800DEBEC(work, 3, arg);
            }
            else
            {
                s17a_800DEBEC(work, 2, arg);
            }
        }
        break;

    case 2:
        if (work->field_1954 != 2)
        {
            if (work->body[0].action == 0xF || work->body[0].action == 0x11)
            {
                s17a_800DEBEC(work, 0x12, arg);
                work->field_195C = 0;
                work->field_1960 = 0;
                work->field_1950 = work->field_1954;
            }
            else
            {
                s17a_800DEBEC(work, 0x13, arg);
                work->field_195C = 0;
                work->field_1960 = 0;
                work->field_1950 = work->field_1954;
            }
        }
        else if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, 0xF, arg);
            work->field_195C = 1;
            work->field_1960 = 1;
        }
        else
        {
            if (work->body[0].action == 0xF || work->body[0].action == 0x11)
            {
                s17a_800DEBEC(work, 0x10, 0);
            }
            else
            {
                s17a_800DEBEC(work, 0x11, 0);
            }
        }
        break;

    case 3:
        if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, work->field_1958, arg);
            GM_SeSetMode(&work->control.mov, 0xBC, 1);
            work->field_195C = 1;
            work->field_1960 = 0;
        }
        else
        {
            work->control.rot.vy += work->rots0[0].vy;
            work->control.turn.vy += work->rots0[0].vy;
            if ((short)work->control.rot.vy < -0x800)
            {
                work->control.rot.vy += 0x1000;
            }
            if ((short)work->control.rot.vy >= 0x801)
            {
                work->control.rot.vy -= 0x1000;
            }
            if ((short)work->control.turn.vy < -0x800)
            {
                work->control.turn.vy += 0x1000;
            }
            if ((short)work->control.turn.vy >= 0x801)
            {
                work->control.turn.vy -= 0x1000;
            }
            s17a_800DEBEC(work, 0, 0);
            work->field_1954 = 0;
            work->field_1950 = 0;
            work->field_195C = 0;
        }
        break;

    case 4:
        if (work->field_1954 != 4)
        {
            s17a_800DEBEC(work, 9, arg);
            GM_SeSetMode(&work->control.mov, 0xBF, 1);
            work->field_195C = 0;
            work->field_1960 = 0;
            work->field_1950 = work->field_1954;
        }
        else if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, 6, arg);
            GM_SeSetMode(&work->control.mov, 0xBD, 1);
            work->field_195C = 1;
        }
        else
        {
            s17a_800DEBEC(work, 8, arg);
            work->field_1960 = 1;
        }
        break;

    case 5:
        if (work->field_1954 != 5)
        {
            s17a_800DEBEC(work, 0xC, arg);
            work->field_195C = 0;
            work->field_1960 = 0;
            work->field_1950 = work->field_1954;
        }
        else if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, 0xA, arg);
            work->field_195C = 1;
        }
        else
        {
            s17a_800DEBEC(work, 0xB, arg);
            work->field_1960 = 1;
        }
        break;

    case 6:
        if (work->field_1954 != 6)
        {
            s17a_800DEBEC(work, 0, arg);
            work->field_195C = 0;
            work->field_1960 = 0;
            work->field_1950 = work->field_1954;
        }
        else if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, 0, arg);
            work->field_195C = 1;
        }
        else
        {
            s17a_800DEBEC(work, 0, arg);
            work->field_1960 = 1;
        }
        break;

    case 7:
        if (work->field_1954 != 7)
        {
            s17a_800DECA8(work);
            work->field_195C = 0;
            work->field_1960 = 0;
            work->field_1950 = work->field_1954;
        }
        else if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, 0xD, arg);
            work->field_195C = 1;
        }
        else
        {
            s17a_800DEC6C(work);
            work->field_1960 = 1;
        }
        break;

    case 8:
        if (work->field_1954 != 8)
        {
            s17a_800DECA8(work);
            work->field_195C = 0;
            work->field_1960 = 0;
            work->field_1950 = work->field_1954;
        }
        else if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, 0xE, arg);
            work->field_195C = 1;
        }
        else
        {
            s17a_800DEC6C(work);
            work->field_1960 = 1;
        }
        break;

    case 9:
        if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, 0x2C, arg);
            work->field_195C = 1;
            work->field_1960 = 0;
            work->field_1954 = 0;
        }
        else
        {
            s17a_800DEBEC(work, 0, arg);
            work->field_195C = 0;
            work->field_1960 = 0;
            work->field_1950 = work->field_1954;
        }
        break;

    case 10:
        if (work->field_1954 != 0xA)
        {
            if (work->body[0].action == 0x20 || work->body[0].action == 0x21)
            {
                s17a_800DEBEC(work, 0x24, arg);
                work->field_195C = 0;
                work->field_1960 = 0;
                work->field_1950 = work->field_1954;
            }
            else
            {
                s17a_800DEBEC(work, 0x23, arg);
                work->field_195C = 0;
                work->field_1960 = 0;
                work->field_1950 = work->field_1954;
            }
        }
        else
        {
            GM_SeSetMode(&work->control.mov, 0xB4, 1);
            if (work->field_195C != 1)
            {
                s17a_800DEBEC(work, 0x20, arg);
                work->field_195C = 1;
                work->field_1960 = 1;
            }
            else
            {
                if (work->body[0].action == 0x20 || work->body[0].action == 0x21)
                {
                    s17a_800DEBEC(work, 0x22, arg);
                }
                else
                {
                    s17a_800DEBEC(work, 0x21, arg);
                }
            }
        }
        break;

    case 11:
        if (work->field_1954 != 0xB)
        {
            if (work->body[0].action == 0x25 || work->body[0].action == 0x27)
            {
                s17a_800DEBEC(work, 0x28, arg);
                work->field_195C = 0;
                work->field_1960 = 0;
                work->field_1950 = work->field_1954;
            }
            else
            {
                s17a_800DEBEC(work, 0x29, arg);
                work->field_195C = 0;
                work->field_1960 = 0;
                work->field_1950 = work->field_1954;
            }
        }
        else
        {
            GM_SeSetMode(&work->control.mov, 0xB4, 1);
            if (work->field_195C != 1)
            {
                s17a_800DEBEC(work, 0x25, arg);
                work->field_195C = 1;
                work->field_1960 = 1;
            }
            else
            {
                if (work->body[0].action == 0x25 || work->body[0].action == 0x27)
                {
                    s17a_800DEBEC(work, 0x26, 0);
                }
                else
                {
                    s17a_800DEBEC(work, 0x27, 0);
                }
            }
        }
        break;

    case 12:
        if (work->field_1954 != 0xC)
        {
            s17a_800DEBEC(work, 0x30, arg);
            GM_SeSetMode(&work->control.mov, 0xBF, 1);
            work->field_195C = 0;
            work->field_1960 = 0;
            work->field_1950 = work->field_1954;
        }
        else
        {
            if (work->field_195C != 1)
            {
                work->field_195C = 1;
            }
            s17a_800DEBEC(work, 0x2F, 0);
            work->field_1960 = 1;
        }
        break;

    case 13:
        if (work->field_1954 != 0xD)
        {
            s17a_800DEBEC(work, 0, arg);
            GM_SeSetMode(&work->control.mov, 0xBF, 1);
            work->field_195C = 0;
            work->field_1960 = 0;
            work->field_1950 = work->field_1954;
        }
        else
        {
            if (work->field_195C != 1)
            {
                work->field_195C = 1;
            }
            s17a_800DEBEC(work, 0x31, 0);
            work->field_1960 = 1;
        }
        break;
    }

    return 0;
}


extern SVECTOR  GM_PlayerPosition;
extern int      GM_GameOverTimer;
extern MATRIX   DG_ZeroMatrix;
extern SVECTOR  DG_ZeroVector;

SVECTOR  s17a_800C52E4[2] = { { 4000, 0, 6500 }, { -4000, 0, 6500 } };
SVECTOR  s17a_800C52F4 = { 4000, 1000, 4000 };
TARGET   SECTION(".bss") s17a_800E5E60;

extern void *NewWindCircle(MATRIX *world, int arg1);

int s17a_800DF3E8(LPMGREXACT work)
{
    SVECTOR vec;
    SVECTOR out[2];
    SVECTOR diff;
    int     d0;
    int     d1;
    int     y;

    if (work->field_1988 == 0)
    {
        vec = GM_PlayerPosition;
    }
    else
    {
        vec = work->field_1A2C;
    }

    if (work->field_1960 != 1)
    {
        return -1;
    }

    /* states 3..6 already own the actor this frame */
    if ((unsigned int)(work->field_06FC - 3) < 4)
    {
        return -1;
    }

    DG_SetPos2(&work->control.mov, &work->control.rot);
    DG_PutVector(s17a_800C52E4, out, 2);

    diff.vy = 0;
    diff.vx = (vec.vx - out[0].vx) >> 2;
    diff.vz = (vec.vz - out[0].vz) >> 2;
    d0 = GV_VecLen3(&diff) << 2;

    diff.vy = 0;
    diff.vx = (vec.vx - out[1].vx) >> 2;
    diff.vz = (vec.vz - out[1].vz) >> 2;
    d1 = GV_VecLen3(&diff) << 2;

    if (d0 < 2500 || d1 < 2500)
    {
        if (d0 < d1)
        {
            s17a_800DEBB4(work, 7, 0);
        }
        else
        {
            s17a_800DEBB4(work, 8, 0);
        }
        work->field_1A64 = 0x1A;
        work->field_0700 = 4;
        work->field_1A60 = 0;
        work->field_06FC = 6;
        return 0;
    }

    if (work->field_0764 == 0 && work->field_1A5C == 0)
    {
        y = work->field_1A38;
        /* z window 0xBB9..0x3A97, |dy| < 0x71 */
        if ((unsigned int)(work->field_1A34 - 0xBB9) < 0x2EDF && ABS(y) < 0x71)
        {
            s17a_800DEBB4(work, 5, 0);
            work->field_1A60 = 0;
            /* inverted condition: keeps cc1psx's bgtz + swapped constants */
            work->field_1A64 = (GM_GameLevel <= 0) ? 0x28 : 0x19;
            work->field_0700 = 2;
            work->field_06FC = 4;
            return 0;
        }
    }

    if (work->field_075C == 0 && work->field_1A5C == 0)
    {
        y = work->field_1A38;
        /* z window 0x32C9..0x4E1F, |dy| < 0x71 */
        if ((unsigned int)(work->field_1A34 - 0x32C9) < 0x1B57 && ABS(y) < 0x71)
        {
            s17a_800DEBB4(work, 6, 0);
            work->field_0700 = 1;
            work->field_1A64 = work->field_05F0 << 1;
            work->field_1A60 = 0;
            work->field_06FC = 5;
            return 0;
        }
    }

    if (work->field_0768 != 0 && work->field_1A5C == 0)
    {
        work->field_06FC = 2;
        return 0;
    }

    y = work->field_1A38;
    /* z window 0x3A99..0x61A7, |dy| < 0xE3 */
    if ((unsigned int)(work->field_1A34 - 0x3A99) < 0x270F && ABS(y) < 0xE3)
    {
        s17a_800DEBB4(work, 4, 0);
        work->field_1A64 = 0x78;
        work->field_1A60 = 0;
        work->field_0700 = 3;
        work->field_06FC = 3;
        return 0;
    }

    work->field_06FC = 2;
    return 0;
}

int s17a_800DF720(LPMGREXACT work)
{
    TARGET  *target;
    DG_OBJ  *obj;
    SVECTOR  vec;
    MATRIX   mat;
    int      n;
    int      ret;
    int      vital;

    if (work->field_1A64 == 0)
    {
        work->field_06FC = 2;
        s17a_800DEBB4(work, 0, 0);
        return -1;
    }

    if (!((unsigned int)(work->field_1950 - 7) < 2 && work->field_1960 == 1))
    {
        if (work->field_1A60 == 0)
        {
            if (work->body[0].action == 0xD)
            {
                work->field_1948->class &= ~TARGET_PUSH;
            }
            else if (work->body[0].action == 0xE)
            {
                work->field_194C->class &= ~TARGET_PUSH;
            }
            return 0;
        }

        work->field_06FC = 2;
        s17a_800DEBB4(work, 0, 0);
        return -1;
    }

    if (work->field_1950 == 7)
    {
        obj = &work->body[1].objs->objs[8];
        target = &work->target[0];
    }
    else
    {
        obj = &work->body[2].objs->objs[8];
        target = &work->target[1];
    }

    if (work->field_1A60 == 0)
    {
        work->field_1A60 = 1;
    }

    n = work->field_1A64 - 1;
    work->field_1A64 = n;
    /* target keeps following the body while the timer is still above 0x18 */
    if (n >= 0x19)
    {
        /* retail reads the low half of each fixed point translation word */
        vec.vx = (u_short)obj->world.t[0];
        vec.vy = (u_short)obj->world.t[1];
        vec.vz = (u_short)obj->world.t[2];
        GM_MoveTarget(target, &vec);
        vital = target->vital;
        ret = GM_PowerTarget(target);
        target->vital = vital;
    }
    else
    {
        ret = 0;
    }

    if (ret != 0 && GM_GameOverTimer == 0)
    {
        work->field_1A60 = 2;
    }

    if (work->field_1A64 == 0x19)
    {
        SetRotMatrix(&DG_ZeroMatrix);
        if (work->field_1950 == 7)
        {
            SetTransMatrix(&work->body[1].objs->objs[8].world);
        }
        else
        {
            SetTransMatrix(&work->body[2].objs->objs[8].world);
        }
        ReadRotMatrix(&mat);
        mat.t[1] = 0;
        NewWindCircle(&mat, 4000);
        return 0;
    }

    if (work->field_1A64 == 0x18)
    {
        work->field_1948->class |= TARGET_PUSH;
        work->field_194C->class |= TARGET_PUSH;
        if (work->field_1A60 == 2)
        {
            work->field_1A64 = -1;
        }
        if (GM_GameLevel > 0)
        {
            GM_SetTarget(&s17a_800E5E60, 4, NO_SIDE, &s17a_800C52F4);
            GM_SetPowerTarget(&s17a_800E5E60, POWER_DECREASE, -1, 0, 0,
                              &DG_ZeroVector);
            s17a_800E5E60.center.vx = (u_short)obj->world.t[0];
            s17a_800E5E60.center.vy = (u_short)obj->world.t[1];
            s17a_800E5E60.center.vz = (u_short)obj->world.t[2];
            GM_PowerTarget(&s17a_800E5E60);
        }
        return 0;
    }

    if (work->field_1A64 == -0x14 || work->field_1A64 == -0x3C
        || work->field_1A64 == -0x46)
    {
        if (work->field_1950 == 7)
        {
            if (work->body[1].action2 != 0x2D)
            {
                GM_ConfigObjectOverride(&work->body[1], 0x2D, 0, 4, 0xF00);
            }
        }
        else
        {
            if (work->body[2].action2 != 0x2E)
            {
                GM_ConfigObjectOverride(&work->body[2], 0x2E, 0, 4, 0xF00);
            }
        }
        return 0;
    }

    if (work->field_1A64 == -0x64)
    {
        if (GM_GameOverTimer == 0)
        {
            work->field_1A64 = 3;
        }
        return 0;
    }

    if (work->field_1950 == 7)
    {
        if (work->body[1].time2 != 0)
        {
            work->body[1].action2 = 0;
            work->body[1].m_ctrl->info1.mask = 0;
            work->body[1].m_ctrl->info2.mask = 0xFFFF;
        }
    }
    else
    {
        if (work->body[2].time2 != 0)
        {
            work->body[2].action2 = 0;
            work->body[2].m_ctrl->info1.mask = 0;
            work->body[2].m_ctrl->info2.mask = 0xFFFF;
        }
    }
    return 0;
}

typedef struct { MATRIX m; VECTOR v1, v2, v3; MATRIX m1; MATRIX m2; } SCRATCH;

VECTOR  s17a_800C52FC = { 0, -4096, 0 };
SVECTOR s17a_800C530C = { -512, 200, 0 };
SVECTOR s17a_800C5314 = { -512, -200, 0 };
SVECTOR s17a_800C531C[3] = {
    { 400, -434, 5098 }, { -400, -878, 5450 }, { 400, -1322, 5802 },
};
SVECTOR s17a_800C5334[3] = {
    { -400, -434, 5098 }, { 400, -878, 5450 }, { -400, -1322, 5802 },
};
VECTOR  s17a_800C534C = { 0, -4096, 0 };
extern int     s17a_800E5E30;
extern int     GM_GameOverTimer;


extern int   sna_ration_available_8004FB4C(void);
extern void *s17a_800E2EE4(MATRIX *mat);
extern void *s17a_800E1140(MATRIX *world, SVECTOR *target_pos, int side);
extern int   s17a_800E27F0(DG_OBJ *obj, int a1, int a2, int a3);

int  s17a_800DFAE8(LPMGREXACT work);
int  s17a_800DFF74(LPMGREXACT work);
int  s17a_800E0328(LPMGREXACT work);
int  s17a_800E0710(LPMGREXACT work);
void s17a_800E085C(SVECTOR *from, SVECTOR *to, MATRIX *mat);
int s17a_800DFAE8(LPMGREXACT work)
{
    SVECTOR  pos;
    SVECTOR  off;
    DG_OBJ  *obj;
    SCRATCH *s;
    int      m02;
    int      m22;
    int      m12;
    int      a021;
    int      a120;
    int      len;
    int      angle;
    int      speed;
    int      n;

    pos = *(SVECTOR *)&work->field_1A2C;
    pos.vy = 0;

    if (work->field_1A60 == 0)
    {
        off = DG_ZeroVector;
        DG_SetPos2(&pos, &work->control.rot);
        if (work->field_1A38 > 0)
        {
            off.vx = -0x1770;
            off.vz = 0;
            work->field_1A70 = 0xC8;
            work->field_1A74 = work->field_1A3C + 0x400;
        }
        else
        {
            off.vx = 0x1770;
            off.vz = 0;
            work->field_1A70 = 0xC8;
            work->field_1A74 = work->field_1A3C - 0x400;
        }
        DG_PutVector(&off, &work->field_1A68, 1);
        work->field_1A78 = 0;
        work->field_1A60 = 1;
    }

    obj = &work->body[0].objs->objs[9];
    s = (SCRATCH *)getScratchAddr(0);
    s->v1.vx = (work->field_1A68.vx - obj->world.t[0]) >> 2;
    s->v1.vy = (work->field_1A68.vy - obj->world.t[1]) >> 2;
    s->v1.vz = (work->field_1A68.vz - obj->world.t[2]) >> 2;

    OuterProduct12(&s17a_800C52FC, &s->v1, &s->v3);
    VectorNormal(&s->v3, &s->v3);
    VectorNormal(&s->v1, &s->v1);
    OuterProduct12(&s->v1, &s->v3, &s->v2);

    s->m.m[0][0] = s->v3.vx;
    s->m.m[0][1] = s->v2.vx;
    s->m.m[0][2] = s->v1.vx;
    s->m.m[1][0] = s->v3.vy;
    s->m.m[1][1] = s->v2.vy;
    s->m.m[1][2] = s->v1.vy;
    s->m.m[2][0] = s->v3.vz;
    s->m.m[2][1] = s->v2.vz;
    s->m.m[2][2] = s->v1.vz;
    s->m.t[0] = obj->world.t[0];
    s->m.t[1] = obj->world.t[1];
    s->m.t[2] = obj->world.t[2];

    s->m1 = work->body[0].objs->objs[0].world;
    DG_TransposeMatrix(&s->m1, &s->m1);
    MulMatrix0(&s->m1, &s->m, &s->m2);

    m02 = s->m2.m[0][2];
    m22 = s->m2.m[2][2];
    m12 = s->m2.m[1][2];

    a021 = ratan2(m02, m22) & 0xFFF;
    len = SquareRoot0(m02 * m02 + m22 * m22);
    a120 = ratan2(-m12, len) & 0xFFF;

    if (a120 >= 0x801)
    {
        a120 -= 0x1000;
    }
    if (a021 >= 0x801)
    {
        a021 -= 0x1000;
    }
    work->field_0794.vx = a120;
    work->field_0794.vy = a021;
    work->field_0794.vz = 0;

    if (work->field_1A64 == 0 || work->field_1950 != 5 || (n = work->field_1960) != 1)
    {
        if (work->field_1A64 != 0 && work->field_1A60 == 1)
        {
            work->field_1A74 = ratan2(work->field_1A2C.vx - work->field_1A68.vx,
                                      work->field_1A2C.vz - work->field_1A68.vz);
            return 0;
        }
        work->field_06FC = 2;
        *(SVECTOR *)&work->field_0794.vx = DG_ZeroVector;
        work->field_0794.pad = 0;
        work->field_0764 = work->field_0628;
        return -1;
    }

    angle = work->field_1A74;
    speed = work->field_1A70;
    work->field_1A60 = 2;
    work->field_1A68.vx += (rsin(angle) * speed) / 4096;
    work->field_1A68.vz += (rcos(angle) * speed) / 4096;
    work->field_0794.pad = n;
    if (linkvarbuf[1] <= 0)
    {
        work->field_1A70 = GV_NearSpeed(work->field_1A70, 0x12C, 0x14);
    }
    else
    {
        work->field_1A70 = GV_NearSpeed(work->field_1A70, 0x258, 0x28);
    }
    if (work->field_1A78 == 0)
    {
        work->field_1A78 = s17a_800E27F0(&work->body[0].objs->objs[9],
                                         2, work->field_0644,
                                         work->field_1A64 - 1);
    }
    work->field_1A64--;
    return 0;
}

int s17a_800DFF74(LPMGREXACT work)
{
    SVECTOR mov;
    SVECTOR rot;
    SVECTOR from;
    SVECTOR to;
    MATRIX  mat;
    int     n;
    int     angle;
    int     speed;
    int     dx;
    int     dz;

    if (work->field_1A64 == 0)
    {
        work->field_06FC = 2;
        work->field_075C = work->field_05F4;
        return -1;
    }

    if (work->field_1950 != 6 || (n = work->field_1960) != 1)
    {
        if (work->field_1A60 == 0)
        {
            return 0;
        }
        work->field_06FC = 2;
        work->field_075C = work->field_05F4;
        return -1;
    }

    if (work->field_1A60 == 0)
    {
        rot = DG_ZeroVector;
        rot.vy = (u_short)work->field_1A38 + (u_short)work->field_1A3C;
        DG_SetPos2(&work->control.mov, &rot);
        mov = DG_ZeroVector;
        mov.vz = (*(u_short *)&work->field_1A34) - 0x1388;
        DG_PutVector(&mov, &work->field_1A68, 1);
        work->field_1A70 = (linkvarbuf[1] <= 0) ? 0xC8 : 0x190;
        work->field_1A74 = rot.vy;
        *(u_short *)&work->field_1A68.vy = *(u_short *)&work->field_1A2C.vy;
        work->field_1A60 = n;
        work->field_0604 = work->adjust0[2].vy;
    }

    if (work->field_1A60 == 1)
    {
        DG_SetPos(&work->body[0].objs->objs[2].world);
        if (work->field_1A64 & 1)
        {
            DG_PutVector(&work->field_06B8, &from, 1);
            to = DG_ZeroVector;
            to.vx = linkvarbuf[1] > 0 ? 0 : 0x320;
        }
        else
        {
            DG_PutVector(&work->field_06C0, &from, 1);
            to = DG_ZeroVector;
            to.vx = linkvarbuf[1] > 0 ? 0 : -0x320;
        }
        DG_SetPos2(&work->field_1A68, &work->control.rot);
        DG_PutVector(&to, &to, 1);
        s17a_800E085C(&from, &to, &mat);
        RotMatrixY(work->adjust0[2].vy - work->field_0604, &mat);
        GM_SeSetMode(&from, 0xC4, 1);
        NewBulletEx(0x520, &mat, 2, 1, 0,
                    work->field_0614, work->field_0618,
                    work->field_061C, work->field_0620);

        work->field_1A64--;

        if (work->field_1A60 == 1)
        {
        angle = work->field_1A74;
        speed = work->field_1A70;
        work->field_1A68.vx += (rsin(angle) * speed) / 4096;
        work->field_1A68.vz += (rcos(angle) * speed) / 4096;
        dx = GM_PlayerPosition.vx - work->field_1A68.vx;
        dz = GM_PlayerPosition.vz - work->field_1A68.vz;
        if (abs(dx) < 0x1388 && abs(dz) < 0x1388)
        {
            s17a_800E5E30 = 0x2D;
        }
        }
    }

    work->field_1A60++;
    if (work->field_1A60 >= (work->field_05F8 + 1) / 2)
    {
        work->field_1A60 = 1;
    }
    return 0;
}

int s17a_800E0328(LPMGREXACT work)
{
    MATRIX    m;
    MATRIX    mat;
    SVECTOR   rot;
    SVECTOR  *rotp;
    SVECTOR  *off;
    MATRIX   *mtx;
    OBJECT_NO_ROTS *obj;

    if (work->field_1A64 == 0)
    {
        work->field_06FC = 2;
        work->field_0768 = 0x3C;
        return -1;
    }
    if (work->field_1950 != 4 || work->field_1960 != 1)
    {
        if (work->field_1A60 == 0)
        {
            return 0;
        }
        work->field_06FC = 2;
        work->field_0768 = 0x3C;
        return -1;
    }

    if (work->field_1A60 == 0)
    {
        *(SVECTOR *)&work->field_1A68 = *(SVECTOR *)&work->field_1A2C;
        if (work->field_1A38 > 0)
        {
            work->field_1A60 = 1;
            work->field_1978++;
            if (work->field_1978 >= 3)
            {
                work->field_1978 = 0;
            }
        }
        else
        {
            work->field_1A60 = 2;
            work->field_197C++;
            if (work->field_197C >= 3)
            {
                work->field_197C = 0;
            }
        }
    }

    if (work->field_1A64 == 0x6E || work->field_1A64 == 0x64 ||
        work->field_1A64 == 0x50 || work->field_1A64 == 0x3C)
    {
        if (work->field_1A60 == 1)
        {
            rotp = &s17a_800C530C;
            mtx = &work->body[1].objs->objs[1].world;
            off = s17a_800C531C + work->field_1978;
        }
        else
        {
            rotp = &s17a_800C5314;
            mtx = &work->body[2].objs->objs[1].world;
            off = s17a_800C5334 + work->field_197C;
        }

        if (work->field_1A64 == 0x6E)
        {
            if (work->field_1A60 == 1)
            {
                if (work->field_1970 < 3)
                {
                    obj = &work->l_hatch;
                    GM_FreeObject((OBJECT *)obj);
                    GM_InitObjectNoRots(obj,
                                        GV_StrCode("l_hatch2") + work->field_1970,
                                        0x15D, 0);
                    GM_ConfigObjectLight((OBJECT *)obj, &work->light);
                    GM_ConfigObjectRoot((OBJECT *)obj, &work->body[1], 1);
                    rot = *rotp;
                    if (work->field_1970 != 0)
                    {
                        rot.vy = 0x190;
                    }
                    else
                    {
                        rot.vy = -0x190;
                    }
                    RotMatrix_gte(&rot, &mat);
                    DG_SetPos(mtx);
                    DG_MovePos(off);
                    ReadRotMatrix(&m);
                    MulMatrix0(&m, &mat, &m);
                    s17a_800E2EE4(&m);
                    work->field_1970++;
                }
            }
            else
            {
                if (work->field_1974 < 3)
                {
                    obj = &work->r_hatch;
                    GM_FreeObject((OBJECT *)obj);
                    GM_InitObjectNoRots(obj,
                                        GV_StrCode("l_hatch2") + work->field_1974,
                                        0x15D, 0);
                    GM_ConfigObjectLight((OBJECT *)obj, &work->light);
                    GM_ConfigObjectRoot((OBJECT *)obj, &work->body[2], 1);
                    rot = *rotp;
                    if (work->field_1974 != 0)
                    {
                        rot.vy = -0x190;
                    }
                    else
                    {
                        rot.vy = 0x190;
                    }
                    RotMatrix_gte(&rot, &mat);
                    DG_SetPos(mtx);
                    DG_MovePos(off);
                    ReadRotMatrix(&m);
                    MulMatrix0(&m, &mat, &m);
                    s17a_800E2EE4(&m);
                    work->field_1974++;
                }
            }
        }
        else
        {
            RotMatrix_gte(rotp, &mat);
            DG_SetPos(mtx);
            DG_MovePos(off);
            ReadRotMatrix(&m);
            MulMatrix0(&m, &mat, &m);
            s17a_800E1140(&m, &work->field_1A2C, 2);
        }
    }

    work->field_1A64--;
    return 0;
}

int s17a_800E0710(LPMGREXACT work)
{
    SVECTOR vec;
    DG_OBJ *obj;
    int     power;

    if (work->field_1950 == 0 && work->field_1960 == 1) {
        work->field_06FC = 2;
        work->field_1948->class = 8;
        work->field_194C->class = 8;
        s17a_800DEBB4(work, 0, 0);
        return -1;
    }

    if (work->field_1A60 == 0) {
        work->field_1A60 = 1;
    }

    work->field_1A64--;

    obj = &work->body[1].objs->objs[8];
    vec.vx = obj->world.t[0];
    vec.vy = obj->world.t[1];
    vec.vz = obj->world.t[2];
    GM_MoveTarget(&work->target[0], &vec);

    obj = &work->body[2].objs->objs[8];
    vec.vx = obj->world.t[0];
    vec.vy = obj->world.t[1];
    vec.vz = obj->world.t[2];
    GM_MoveTarget(&work->target[1], &vec);

    power = GM_PowerTarget(&work->target[0]);
    power += GM_PowerTarget(&work->target[1]);

    if (power != 0) {
        if (GM_GameOverTimer != 0) {
            return 0;
        }
        if (sna_ration_available_8004FB4C() != 0) {
            return 0;
        }
        work->field_1A64 = -1;
    }
    return 0;
}

void s17a_800E085C(SVECTOR *from, SVECTOR *to, MATRIX *mat)
{
    VECTOR diff;
    VECTOR dir;
    VECTOR side;

    mat->t[0] = from->vx;
    mat->t[1] = from->vy;
    mat->t[2] = from->vz;

    diff.vx = to->vx - from->vx;
    diff.vy = to->vy - from->vy;
    diff.vz = to->vz - from->vz;

    OuterProduct12(&s17a_800C534C, &diff, &side);
    VectorNormal(&side, &side);
    VectorNormal(&diff, &diff);
    OuterProduct12(&diff, &side, &dir);

    mat->m[0][0] = side.vx;
    mat->m[0][1] = dir.vx;
    mat->m[0][2] = diff.vx;
    mat->m[1][0] = side.vy;
    mat->m[1][1] = dir.vy;
    mat->m[1][2] = diff.vy;
    mat->m[2][0] = side.vz;
    mat->m[2][1] = dir.vz;
    mat->m[2][2] = diff.vz;
}
