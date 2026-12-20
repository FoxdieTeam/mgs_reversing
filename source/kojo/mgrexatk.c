/******************************************************************************
 * System   : METALGEAR^3 for PlayStation
 * Computer : PlayStation
 * OS       : PlayStation
 * Compiler : psyq
 * Module   :
 */

/******************************************************************************
 * included
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "common.h"
#include "mgrex.h"

#include "chara/snake/sna_init.h"
#include "okajima/bullet.h"

extern int s17a_800E5E30;

/******************************************************************************
 * definitions and typedefs and structures
 */

/* FIXME: scratch access */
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

typedef struct
{
    SVECTOR vec[5];
    MATRIX  mtx;
} MGRexScratch;

typedef struct
{
    MATRIX m;
    VECTOR v1, v2, v3;
    MATRIX m1;
    MATRIX m2;
} SCRATCH;

/******************************************************************************
 * locals
 */

static SVECTOR s17a_800C5248[ 14 ] = {
    { -320, 0, -780, 113 },
    { -780, 0, -1490, 227 },
    { -1360, 0, -1970, 341 },
    { -2040, 0, -1960, 455 },
    { -2100, 0, -1550, 568 },
    { -1910, 0, -1200, 682 },
    { 320, 0, -860, -113 },
    { 790, 0, -1530, -227 },
    { 1380, 0, -1970, -341 },
    { 2050, 0, -1960, -455 },
    { 1620, 0, -1610, -568 },
    { 2430, 0, -1460, -682 },
    { 0, 0, 5000, 0 },
    { 0, 0, -5000, 0 },
};

static int s17a_800C52B8 = 0;

static const SVECTOR s17a_800E5C84 = {0, 0, 20000};
static const SVECTOR s17a_800E5C8C = {20000, 0, 0};
static const SVECTOR s17a_800E5C94 = {-20000, 0, 0};

static SVECTOR s17a_800C52BC[5] = {
    {0, 0, 8000},
    {5000, 0, 0},
    {-5000, 0, 0},
    {2000, 0, -5000},
    {-2000, 0, -5000},
};

static SVECTOR s17a_800C52E4[2] = {
    {4000, 0, 6500},
    {-4000, 0, 6500}
};

static SVECTOR s17a_800C52F4 = {4000, 1000, 4000};
static VECTOR s17a_800C52FC = {0, -4096, 0};
static SVECTOR s17a_800C530C = {-512, 200, 0};
static SVECTOR s17a_800C5314 = {-512, -200, 0};

static SVECTOR s17a_800C531C[3] = {
    {400, -434, 5098},
    {-400, -878, 5450},
    {400, -1322, 5802},
};

static SVECTOR s17a_800C5334[3] = {
    {-400, -434, 5098},
    {400, -878, 5450},
    {-400, -1322, 5802},
};

static TARGET SECTION(".bss") s17a_800E5E60;

/******************************************************************************
 * functions
 */

extern void *NewMGHatch(MATRIX *mat);
extern void *NewHellfireMissile(MATRIX *world, SVECTOR *target_pos, int side);
extern void *NewMGLaser(MATRIX *root, int side, int vital, int life);
extern void *NewWindCircle(MATRIX *, int);

static void s17a_800E085C(SVECTOR *from, SVECTOR *to, MATRIX *mat);

/******************************************************************************
 * publics
 */

void s17a_800DD910(LPMGREXACT lpAct)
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

    if (lpAct->field_1960 == 0)
    {
        return;
    }

    hp = lpAct->field_1A38;
    dmg = lpAct->field_1A34;
    ahp = abs(hp);
    rcos(hp);

    if (ahp >= (th = (lpAct->field_1A58 == 0 ? 0x71 : 0x238)))
    {
        lpAct->field_1A58 = 0;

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

        if (s17a_800DE8CC(lpAct, tbl, tbl->pad) == 0 || dmg >= 0x4269)
        {
            s17a_800DEBB4(lpAct, 3, anim);
            return;
        }

        if (hp >= 0x401 && s17a_800C52B8 == 0 &&
            s17a_800DE8CC(lpAct, (tbl = &s17a_800C5248[11]), tbl->pad) == 0)
        {
            s17a_800DEBB4(lpAct, 3, 0x1F);
            s17a_800C52B8 = 1;
            return;
        }
        if (hp < 0x400 && s17a_800C52B8 == 0 &&
            s17a_800DE8CC(lpAct, (tbl = &s17a_800C5248[5]), tbl->pad) == 0)
        {
            s17a_800DEBB4(lpAct, 3, 0x19);
            s17a_800C52B8 = 1;
            return;
        }
        s17a_800C52B8 = 0;

        if (s17a_800DE8CC(lpAct, &s17a_800C5248[12], 0) == 0)
        {
            s17a_800DEBB4(lpAct, 1, 0);
            return;
        }
        if (lpAct->field_1950 == 2)
        {
            s17a_800DEBB4(lpAct, 1, 0);
            return;
        }
        s17a_800DEBB4(lpAct, 2, 0);
    }
    else if (dmg < 0x2710 && (lpAct->field_1980 != 1 || lpAct->field_1950 != 1))
    {
        int fwd_hit;
        int nr;
        int a;
        int b;
        int c;

        lpAct->field_1A58 = 0;

        if (s17a_800DE8CC(lpAct, &s17a_800C5248[13], 0) == 0)
        {
            s17a_800DEBB4(lpAct, 2, 0);
            return;
        }

        nr = fwd_hit = 0;

        hit.hit3.fwd = s17a_800E5C84;
        hit.hit3.right = s17a_800E5C8C;
        hit.hit3.left = s17a_800E5C94;

        ReadRotMatrix(&mat);
        pos.vx = mat.t[0];
        pos.vy = mat.t[1];
        pos.vz = mat.t[2];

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
            nr = 1;
        }

        if (fwd_hit)
        {
            s17a_800DEBB4(lpAct, 3, 0x16);
            return;
        }
        if (nr)
        {
            s17a_800DEBB4(lpAct, 3, 0x1C);
            return;
        }
        if (lpAct->field_1950 == 1)
        {
            s17a_800DEBB4(lpAct, 2, 0);
            return;
        }
        s17a_800DEBB4(lpAct, 1, 0);
    }
    else if (dmg >= 0x61A9)
    {
        int     a;
        int     b;

        if (s17a_800DE8CC(lpAct, &s17a_800C5248[12], 0) == 0)
        {
            s17a_800DEBB4(lpAct, 1, 0);
            return;
        }

        hit.hit2.right = s17a_800E5C8C;
        hit.hit2.left = s17a_800E5C94;
        lpAct->field_1A58 = 1;

        ReadRotMatrix(&mat);
        pos.vx = mat.t[0];
        pos.vy = mat.t[1];
        pos.vz = mat.t[2];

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
            s17a_800DEBB4(lpAct, 3, 0x16);
            return;
        }
        s17a_800DEBB4(lpAct, 3, 0x1C);
    }
    else
    {
        lpAct->field_1A58 = 0;
        s17a_800DEBB4(lpAct, 0, 0);
    }
}

void s17a_800DDFC4(LPMGREXACT lpAct)
{
    SVECTOR rot;
    VECTOR  diff;
    int     dist;
    int     ang;
    int     d;
    int     t;

    t = 0;

    if (lpAct->field_1960 == 0)
    {
        return;
    }

    if (lpAct->field_1950 != 0)
    {
        s17a_800DEBB4(lpAct, 0, 0);
        return;
    }

    if (lpAct->field_0720 == 1)
    {
        rot = lpAct->field_0688;
    }
    else if (lpAct->field_0720 == 2)
    {
        rot = lpAct->field_06A8;
    }

    diff.vx = (rot.vx - lpAct->control.mov.vx) >> 2;
    diff.vy = (rot.vy - lpAct->control.mov.vy) >> 2;
    diff.vz = (rot.vz - lpAct->control.mov.vz) >> 2;

    dist = SquareRoot0(diff.vx * diff.vx + diff.vz * diff.vz) * 4;
    ang = ratan2(diff.vx, diff.vz);

    d = ang - lpAct->field_1A3C;
    d &= 4095;
    if (d < -0x800)
    {
        d += 0x1000;
    }
    if (d > 0x800)
    {
        d -= 0x1000;
    }

    if (lpAct->field_0724 == 0)
    {
        if (ABS(d) < 0x400)
        {
            lpAct->field_0724 = 1;
        }
        else
        {
            lpAct->field_0724 = 2;
        }
    }

    if (dist < 0x1389)
    {
        lpAct->field_0724 = 9;
    }
    else if (dist < 0x3A99)
    {
        if (lpAct->field_0724 == 3)
        {
            lpAct->field_0724 = 5;
        }
        else if (lpAct->field_0724 == 4)
        {
            lpAct->field_0724 = 6;
        }
    }

    if (lpAct->field_0720 == 1)
    {
        if (lpAct->field_0688.pad == 0)
        {
            lpAct->field_0724 = 9;
        }
        if (lpAct->field_0690.pad == 0)
        {
            lpAct->field_0724 = -1;
        }
    }
    else if (lpAct->field_0720 == 2)
    {
        if (lpAct->field_06A8.pad == 0)
        {
            lpAct->field_0724 = 9;
        }
        if (lpAct->field_06B0.pad == 0)
        {
            lpAct->field_0724 = -1;
        }
    }

    if (lpAct->field_0724 == 3 || lpAct->field_0724 == 7)
    {
        s17a_800DEBB4(lpAct, 1, 0);
        return;
    }
    if (lpAct->field_0724 == 4 || lpAct->field_0724 == 8)
    {
        s17a_800DEBB4(lpAct, 2, 0);
        return;
    }
    if (lpAct->field_0724 != 1 && lpAct->field_0724 != 2 && lpAct->field_0724 != 5 &&
        lpAct->field_0724 != 6 && lpAct->field_0724 != 9)
    {
        return;
    }

    if (lpAct->field_0724 == 2 || lpAct->field_0724 == 6)
    {
        d = (d + 0x800) & 4095;
        if (d >= 0x801)
        {
            d -= 0x1000;
        }
    }
    else if (lpAct->field_0724 == 9)
    {
        if (lpAct->field_0720 == 1)
        {
            t = lpAct->field_0690.vy;
        }
        else if (lpAct->field_0720 == 2)
        {
            t = lpAct->field_06B0.vy;
        }
        d = (t - (u_short)lpAct->field_1A3C) & 4095;
        if (d >= 0x801)
        {
            d -= 0x1000;
        }
    }

    if (d >= 0x239)
    {
        s17a_800DEBB4(lpAct, 3, 0x19);
        return;
    }
    if (d >= 0x1C8)
    {
        s17a_800DEBB4(lpAct, 3, 0x18);
        return;
    }
    if (d >= 0x156)
    {
        s17a_800DEBB4(lpAct, 3, 0x17);
        return;
    }
    if (d >= 0xE4)
    {
        s17a_800DEBB4(lpAct, 3, 0x16);
        return;
    }
    if (d >= 0xAB)
    {
        s17a_800DEBB4(lpAct, 3, 0x15);
        return;
    }
    if (d >= 0x72)
    {
        s17a_800DEBB4(lpAct, 3, 0x14);
        return;
    }
    if (d < -0x238)
    {
        s17a_800DEBB4(lpAct, 3, 0x1F);
        return;
    }
    if (d < -0x1C7)
    {
        s17a_800DEBB4(lpAct, 3, 0x1E);
        return;
    }
    if (d < -0x155)
    {
        s17a_800DEBB4(lpAct, 3, 0x1D);
        return;
    }
    if (d < -0xE3)
    {
        s17a_800DEBB4(lpAct, 3, 0x1C);
        return;
    }
    if (d < -0xAA)
    {
        s17a_800DEBB4(lpAct, 3, 0x1B);
        return;
    }
    if (d < -0x71)
    {
        s17a_800DEBB4(lpAct, 3, 0x1A);
        return;
    }

    if (lpAct->field_0724 == 1)
    {
        lpAct->field_0724 = 3;
    }
    else if (lpAct->field_0724 == 2)
    {
        lpAct->field_0724 = 4;
    }
    else if (lpAct->field_0724 == 5)
    {
        lpAct->field_0724 = 7;
    }
    else if (lpAct->field_0724 == 6)
    {
        lpAct->field_0724 = 8;
    }
    else if (lpAct->field_0724 == 9)
    {
        lpAct->field_0724 = -1;
    }

    s17a_800DEBB4(lpAct, 0, 0);
}

void s17a_800DE43C(LPMGREXACT lpAct)
{
    SVECTOR rot;
    VECTOR  diff;
    int     dist;
    int     ang;
    int     d;
    int     t;

    t = 0;

    if (lpAct->field_1960 == 0)
    {
        return;
    }

    if (lpAct->field_0720 == 1)
    {
        rot = lpAct->field_0688;
    }
    else if (lpAct->field_0720 == 2)
    {
        rot = lpAct->field_06A8;
    }

    diff.vx = (rot.vx - lpAct->control.mov.vx) >> 2;
    diff.vy = (rot.vy - lpAct->control.mov.vy) >> 2;
    diff.vz = (rot.vz - lpAct->control.mov.vz) >> 2;

    dist = SquareRoot0(diff.vx * diff.vx + diff.vz * diff.vz) * 4;
    ang = ratan2(diff.vx, diff.vz);

    d = ang - lpAct->field_1A3C;
    d &= 4095;
    if (d < -0x800)
    {
        d += 0x1000;
    }
    if (d > 0x800)
    {
        d -= 0x1000;
    }

    if (lpAct->field_0724 == 0)
    {
        if (ABS(d) < 0x400)
        {
            lpAct->field_0724 = 1;
        }
        else
        {
            lpAct->field_0724 = 2;
        }
    }

    if (dist < 0x1389)
    {
        lpAct->field_0724 = 9;
    }
    else if (dist < 0x3A99)
    {
        if (lpAct->field_0724 == 3)
        {
            lpAct->field_0724 = 5;
        }
        else if (lpAct->field_0724 == 4)
        {
            lpAct->field_0724 = 6;
        }
    }

    if (lpAct->field_0720 == 1)
    {
        if (lpAct->field_0688.pad == 0)
        {
            lpAct->field_0724 = 9;
        }
        if (lpAct->field_0690.pad == 0)
        {
            lpAct->field_0724 = -1;
        }
    }
    else if (lpAct->field_0720 == 2)
    {
        if (lpAct->field_06A8.pad == 0)
        {
            lpAct->field_0724 = 9;
        }
        if (lpAct->field_06B0.pad == 0)
        {
            lpAct->field_0724 = -1;
        }
    }

    if (lpAct->field_0724 == 3 || lpAct->field_0724 == 7)
    {
        s17a_800DEBB4(lpAct, 0xA, 0);
        return;
    }
    if (lpAct->field_0724 == 4 || lpAct->field_0724 == 8)
    {
        s17a_800DEBB4(lpAct, 0xB, 0);
        return;
    }
    if (lpAct->field_0724 != 1 && lpAct->field_0724 != 2 && lpAct->field_0724 != 5 &&
        lpAct->field_0724 != 6 && lpAct->field_0724 != 9)
    {
        return;
    }

    if (lpAct->field_0724 == 2 || lpAct->field_0724 == 6)
    {
        d = (d + 0x800) & 4095;
        if (d >= 0x801)
        {
            d -= 0x1000;
        }
    }
    else if (lpAct->field_0724 == 9)
    {
        if (lpAct->field_0720 == 1)
        {
            t = lpAct->field_0690.vy;
        }
        else if (lpAct->field_0720 == 2)
        {
            t = lpAct->field_06B0.vy;
        }

        d = (t - (u_short)lpAct->field_1A3C) & 4095;
        if (d >= 0x801)
        {
            d -= 0x1000;
        }
    }

    if (d >= 0x72)
    {
        s17a_800DEBB4(lpAct, 3, 0x2A);
        return;
    }
    if (d < -0x71)
    {
        s17a_800DEBB4(lpAct, 3, 0x2B);
        return;
    }

    if (lpAct->field_0724 == 1)
    {
        lpAct->field_0724 = 3;
    }
    else if (lpAct->field_0724 == 2)
    {
        lpAct->field_0724 = 4;
    }
    else if (lpAct->field_0724 == 5)
    {
        lpAct->field_0724 = 7;
    }
    else if (lpAct->field_0724 == 6)
    {
        lpAct->field_0724 = 8;
    }
    else if (lpAct->field_0724 == 9)
    {
        lpAct->field_0724 = -1;
    }

    s17a_800DEBB4(lpAct, 0, 0);
}

int s17a_800DE7B4(SVECTOR *pos, int angle, SVECTOR *mov, int rot)
{
    MGRexScratch *s;
    SVECTOR      *vec;
    int           i;
    int           result;

    s = (MGRexScratch *)SCRPAD_ADDR;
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

int s17a_800DE8CC(LPMGREXACT lpAct, SVECTOR *mov, int rot)
{
    return s17a_800DE7B4(&lpAct->control.mov, lpAct->control.rot.vy, mov, rot);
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

int s17a_800DEBB4(LPMGREXACT lpAct, int action, int arg)
{
    if (lpAct->field_1960 == 1 && lpAct->field_1954 != action)
    {
        lpAct->field_1954 = action;
        lpAct->field_1958 = arg;
        lpAct->field_1960 = 0;
        return 1;
    }

    return 0;
}

void s17a_800DEBEC(LPMGREXACT lpAct, int action, int arg)
{
    if (lpAct->objWaist.action != action)
    {
        lpAct->field_070C = action;
        GM_ConfigObjectAction(&lpAct->objWaist, action, 0, arg);
        GM_ConfigObjectAction(&lpAct->objLeftLeg, action, 0, arg);
        GM_ConfigObjectAction(&lpAct->objRightLeg, action, 0, arg);
    }
}

void s17a_800DEC6C(LPMGREXACT lpAct)
{
    if (lpAct->objWaist.m_ctrl->info1.field_14 == 1)
    {
        lpAct->objWaist.m_ctrl->info1.field_14 = 0;
        lpAct->objLeftLeg.m_ctrl->info1.field_14 = 0;
        lpAct->objRightLeg.m_ctrl->info1.field_14 = 0;
    }
}

void s17a_800DECA8(LPMGREXACT lpAct)
{
    if (lpAct->objWaist.m_ctrl->info1.frames_left != 1
        || lpAct->objWaist.m_ctrl->info1.frame != 0)
    {
        lpAct->objWaist.m_ctrl->info1.field_14 = 1;
        lpAct->objLeftLeg.m_ctrl->info1.field_14 = 1;
        lpAct->objRightLeg.m_ctrl->info1.field_14 = 1;
    }
}

int s17a_800DECE4(LPMGREXACT lpAct)
{
    int arg = 2;

    if (lpAct->objWaist.action != 0 && lpAct->objWaist.action != 0x2F && lpAct->objWaist.action != 0x31)
    {
        if (lpAct->objWaist.action == 0xD)
        {
            if (lpAct->objWaist.m_ctrl->info1.frame != 0x18 && lpAct->objWaist.is_end == 0)
            {
                return 0;
            }
        }
        else if (lpAct->objWaist.action == 0xE)
        {
            if (lpAct->objWaist.m_ctrl->info1.frame != 0x17 && lpAct->objWaist.is_end == 0)
            {
                return 0;
            }
        }
        else if (lpAct->objWaist.is_end == 0)
        {
            return 0;
        }
    }

    switch (lpAct->field_1950)
    {
    case 0:
        s17a_800DEBEC(lpAct, 0, arg);
        if (lpAct->field_1954 != 0)
        {
            lpAct->field_1950 = lpAct->field_1954;
            lpAct->field_195C = 0;
            lpAct->field_1960 = 0;
        }
        else
        {
            lpAct->field_195C = 1;
            lpAct->field_1960 = 1;
        }
        break;

    case 1:
        if (lpAct->field_1954 != 1)
        {
            if (lpAct->objWaist.action == 1 || lpAct->objWaist.action == 2)
            {
                s17a_800DEBEC(lpAct, 5, arg);
                lpAct->field_195C = 0;
                lpAct->field_1960 = 0;
                lpAct->field_1950 = lpAct->field_1954;
            }
            else
            {
                s17a_800DEBEC(lpAct, 4, arg);
                lpAct->field_195C = 0;
                lpAct->field_1960 = 0;
                lpAct->field_1950 = lpAct->field_1954;
            }
        }
        else if (lpAct->field_195C != 1)
        {
            s17a_800DEBEC(lpAct, 1, arg);
            lpAct->field_195C = 1;
            lpAct->field_1960 = 1;
        }
        else
        {
            if (lpAct->objWaist.action == 1 || lpAct->objWaist.action == 2)
            {
                s17a_800DEBEC(lpAct, 3, arg);
            }
            else
            {
                s17a_800DEBEC(lpAct, 2, arg);
            }
        }
        break;

    case 2:
        if (lpAct->field_1954 != 2)
        {
            if (lpAct->objWaist.action == 0xF || lpAct->objWaist.action == 0x11)
            {
                s17a_800DEBEC(lpAct, 0x12, arg);
                lpAct->field_195C = 0;
                lpAct->field_1960 = 0;
                lpAct->field_1950 = lpAct->field_1954;
            }
            else
            {
                s17a_800DEBEC(lpAct, 0x13, arg);
                lpAct->field_195C = 0;
                lpAct->field_1960 = 0;
                lpAct->field_1950 = lpAct->field_1954;
            }
        }
        else if (lpAct->field_195C != 1)
        {
            s17a_800DEBEC(lpAct, 0xF, arg);
            lpAct->field_195C = 1;
            lpAct->field_1960 = 1;
        }
        else
        {
            if (lpAct->objWaist.action == 0xF || lpAct->objWaist.action == 0x11)
            {
                s17a_800DEBEC(lpAct, 0x10, 0);
            }
            else
            {
                s17a_800DEBEC(lpAct, 0x11, 0);
            }
        }
        break;

    case 3:
        if (lpAct->field_195C != 1)
        {
            s17a_800DEBEC(lpAct, lpAct->field_1958, arg);
            GM_SeSetMode(&lpAct->control.mov, 0xBC, GM_SEMODE_BOMB);
            lpAct->field_195C = 1;
            lpAct->field_1960 = 0;
        }
        else
        {
            lpAct->control.rot.vy += lpAct->waistRots[0].vy;
            lpAct->control.turn.vy += lpAct->waistRots[0].vy;
            if ((short)lpAct->control.rot.vy < -0x800)
            {
                lpAct->control.rot.vy += 0x1000;
            }
            if ((short)lpAct->control.rot.vy >= 0x801)
            {
                lpAct->control.rot.vy -= 0x1000;
            }
            if ((short)lpAct->control.turn.vy < -0x800)
            {
                lpAct->control.turn.vy += 0x1000;
            }
            if ((short)lpAct->control.turn.vy >= 0x801)
            {
                lpAct->control.turn.vy -= 0x1000;
            }
            s17a_800DEBEC(lpAct, 0, 0);
            lpAct->field_1954 = 0;
            lpAct->field_1950 = 0;
            lpAct->field_195C = 0;
        }
        break;

    case 4:
        if (lpAct->field_1954 != 4)
        {
            s17a_800DEBEC(lpAct, 9, arg);
            GM_SeSetMode(&lpAct->control.mov, 0xBF, GM_SEMODE_BOMB);
            lpAct->field_195C = 0;
            lpAct->field_1960 = 0;
            lpAct->field_1950 = lpAct->field_1954;
        }
        else if (lpAct->field_195C != 1)
        {
            s17a_800DEBEC(lpAct, 6, arg);
            GM_SeSetMode(&lpAct->control.mov, 0xBD, GM_SEMODE_BOMB);
            lpAct->field_195C = 1;
        }
        else
        {
            s17a_800DEBEC(lpAct, 8, arg);
            lpAct->field_1960 = 1;
        }
        break;

    case 5:
        if (lpAct->field_1954 != 5)
        {
            s17a_800DEBEC(lpAct, 0xC, arg);
            lpAct->field_195C = 0;
            lpAct->field_1960 = 0;
            lpAct->field_1950 = lpAct->field_1954;
        }
        else if (lpAct->field_195C != 1)
        {
            s17a_800DEBEC(lpAct, 0xA, arg);
            lpAct->field_195C = 1;
        }
        else
        {
            s17a_800DEBEC(lpAct, 0xB, arg);
            lpAct->field_1960 = 1;
        }
        break;

    case 6:
        if (lpAct->field_1954 != 6)
        {
            s17a_800DEBEC(lpAct, 0, arg);
            lpAct->field_195C = 0;
            lpAct->field_1960 = 0;
            lpAct->field_1950 = lpAct->field_1954;
        }
        else if (lpAct->field_195C != 1)
        {
            s17a_800DEBEC(lpAct, 0, arg);
            lpAct->field_195C = 1;
        }
        else
        {
            s17a_800DEBEC(lpAct, 0, arg);
            lpAct->field_1960 = 1;
        }
        break;

    case 7:
        if (lpAct->field_1954 != 7)
        {
            s17a_800DECA8(lpAct);
            lpAct->field_195C = 0;
            lpAct->field_1960 = 0;
            lpAct->field_1950 = lpAct->field_1954;
        }
        else if (lpAct->field_195C != 1)
        {
            s17a_800DEBEC(lpAct, 0xD, arg);
            lpAct->field_195C = 1;
        }
        else
        {
            s17a_800DEC6C(lpAct);
            lpAct->field_1960 = 1;
        }
        break;

    case 8:
        if (lpAct->field_1954 != 8)
        {
            s17a_800DECA8(lpAct);
            lpAct->field_195C = 0;
            lpAct->field_1960 = 0;
            lpAct->field_1950 = lpAct->field_1954;
        }
        else if (lpAct->field_195C != 1)
        {
            s17a_800DEBEC(lpAct, 0xE, arg);
            lpAct->field_195C = 1;
        }
        else
        {
            s17a_800DEC6C(lpAct);
            lpAct->field_1960 = 1;
        }
        break;

    case 9:
        if (lpAct->field_195C != 1)
        {
            s17a_800DEBEC(lpAct, 0x2C, arg);
            lpAct->field_195C = 1;
            lpAct->field_1960 = 0;
            lpAct->field_1954 = 0;
        }
        else
        {
            s17a_800DEBEC(lpAct, 0, arg);
            lpAct->field_195C = 0;
            lpAct->field_1960 = 0;
            lpAct->field_1950 = lpAct->field_1954;
        }
        break;

    case 10:
        if (lpAct->field_1954 != 0xA)
        {
            if (lpAct->objWaist.action == 0x20 || lpAct->objWaist.action == 0x21)
            {
                s17a_800DEBEC(lpAct, 0x24, arg);
                lpAct->field_195C = 0;
                lpAct->field_1960 = 0;
                lpAct->field_1950 = lpAct->field_1954;
            }
            else
            {
                s17a_800DEBEC(lpAct, 0x23, arg);
                lpAct->field_195C = 0;
                lpAct->field_1960 = 0;
                lpAct->field_1950 = lpAct->field_1954;
            }
        }
        else
        {
            GM_SeSetMode(&lpAct->control.mov, 0xB4, GM_SEMODE_BOMB);
            if (lpAct->field_195C != 1)
            {
                s17a_800DEBEC(lpAct, 0x20, arg);
                lpAct->field_195C = 1;
                lpAct->field_1960 = 1;
            }
            else
            {
                if (lpAct->objWaist.action == 0x20 || lpAct->objWaist.action == 0x21)
                {
                    s17a_800DEBEC(lpAct, 0x22, arg);
                }
                else
                {
                    s17a_800DEBEC(lpAct, 0x21, arg);
                }
            }
        }
        break;

    case 11:
        if (lpAct->field_1954 != 0xB)
        {
            if (lpAct->objWaist.action == 0x25 || lpAct->objWaist.action == 0x27)
            {
                s17a_800DEBEC(lpAct, 0x28, arg);
                lpAct->field_195C = 0;
                lpAct->field_1960 = 0;
                lpAct->field_1950 = lpAct->field_1954;
            }
            else
            {
                s17a_800DEBEC(lpAct, 0x29, arg);
                lpAct->field_195C = 0;
                lpAct->field_1960 = 0;
                lpAct->field_1950 = lpAct->field_1954;
            }
        }
        else
        {
            GM_SeSetMode(&lpAct->control.mov, 0xB4, GM_SEMODE_BOMB);
            if (lpAct->field_195C != 1)
            {
                s17a_800DEBEC(lpAct, 0x25, arg);
                lpAct->field_195C = 1;
                lpAct->field_1960 = 1;
            }
            else
            {
                if (lpAct->objWaist.action == 0x25 || lpAct->objWaist.action == 0x27)
                {
                    s17a_800DEBEC(lpAct, 0x26, 0);
                }
                else
                {
                    s17a_800DEBEC(lpAct, 0x27, 0);
                }
            }
        }
        break;

    case 12:
        if (lpAct->field_1954 != 0xC)
        {
            s17a_800DEBEC(lpAct, 0x30, arg);
            GM_SeSetMode(&lpAct->control.mov, 0xBF, GM_SEMODE_BOMB);
            lpAct->field_195C = 0;
            lpAct->field_1960 = 0;
            lpAct->field_1950 = lpAct->field_1954;
        }
        else
        {
            if (lpAct->field_195C != 1)
            {
                lpAct->field_195C = 1;
            }
            s17a_800DEBEC(lpAct, 0x2F, 0);
            lpAct->field_1960 = 1;
        }
        break;

    case 13:
        if (lpAct->field_1954 != 0xD)
        {
            s17a_800DEBEC(lpAct, 0, arg);
            GM_SeSetMode(&lpAct->control.mov, 0xBF, GM_SEMODE_BOMB);
            lpAct->field_195C = 0;
            lpAct->field_1960 = 0;
            lpAct->field_1950 = lpAct->field_1954;
        }
        else
        {
            if (lpAct->field_195C != 1)
            {
                lpAct->field_195C = 1;
            }
            s17a_800DEBEC(lpAct, 0x31, 0);
            lpAct->field_1960 = 1;
        }
        break;
    }

    return 0;
}

int s17a_800DF3E8(LPMGREXACT lpAct)
{
    SVECTOR vec;
    SVECTOR out[2];
    SVECTOR diff;
    int     d0;
    int     d1;
    int     y;

    if (lpAct->field_1988 == 0)
    {
        vec = GM_PlayerPosition;
    }
    else
    {
        vec = lpAct->field_1A2C;
    }

    if (lpAct->field_1960 != 1)
    {
        return -1;
    }

    if (lpAct->field_06FC > 2 && lpAct->field_06FC < 7)
    {
        return -1;
    }

    DG_SetPos2(&lpAct->control.mov, &lpAct->control.rot);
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
            s17a_800DEBB4(lpAct, 7, 0);
        }
        else
        {
            s17a_800DEBB4(lpAct, 8, 0);
        }
        lpAct->field_1A64 = 0x1A;
        lpAct->field_0700 = 4;
        lpAct->field_1A60 = 0;
        lpAct->field_06FC = 6;
        return 0;
    }

    if (lpAct->field_0764 == 0 && lpAct->field_1A5C == 0)
    {
        y = lpAct->field_1A38;
        if (lpAct->field_1A34 > 3000 && lpAct->field_1A34 < 15000 && ABS(y) < 113)
        {
            s17a_800DEBB4(lpAct, 5, 0);
            lpAct->field_1A60 = 0;
            lpAct->field_1A64 = (GM_GameLevel <= 0) ? 0x28 : 0x19;
            lpAct->field_0700 = 2;
            lpAct->field_06FC = 4;
            return 0;
        }
    }

    if (lpAct->field_075C == 0 && lpAct->field_1A5C == 0)
    {
        y = lpAct->field_1A38;
        if (lpAct->field_1A34 > 13000 && lpAct->field_1A34 < 20000 && ABS(y) < 113)
        {
            s17a_800DEBB4(lpAct, 6, 0);
            lpAct->field_0700 = 1;
            lpAct->field_1A64 = lpAct->field_05F0 << 1;
            lpAct->field_1A60 = 0;
            lpAct->field_06FC = 5;
            return 0;
        }
    }

    if (lpAct->field_0768 != 0 && lpAct->field_1A5C == 0)
    {
        lpAct->field_06FC = 2;
        return 0;
    }

    y = lpAct->field_1A38;
    if ( lpAct->field_1A34 > 15000 && lpAct->field_1A34 < 25000 && ABS(y) < 227)
    {
        s17a_800DEBB4(lpAct, 4, 0);
        lpAct->field_1A64 = 0x78;
        lpAct->field_1A60 = 0;
        lpAct->field_0700 = 3;
        lpAct->field_06FC = 3;
        return 0;
    }

    lpAct->field_06FC = 2;
    return 0;
}

int s17a_800DF720(LPMGREXACT lpAct)
{
    TARGET  *target;
    DG_OBJ  *obj;
    SVECTOR  vec;
    MATRIX   mat;
    int      n;
    int      ret;
    int      vital;

    if (lpAct->field_1A64 == 0)
    {
        lpAct->field_06FC = 2;
        s17a_800DEBB4(lpAct, 0, 0);
        return -1;
    }

    if (!(lpAct->field_1950 > 6 && lpAct->field_1950 < 9 && lpAct->field_1960 == 1))
    {
        if (lpAct->field_1A60 == 0)
        {
            if (lpAct->objWaist.action == 0xD)
            {
                lpAct->field_1948->class &= ~TARGET_PUSH;
            }
            else if (lpAct->objWaist.action == 0xE)
            {
                lpAct->field_194C->class &= ~TARGET_PUSH;
            }
            return 0;
        }

        lpAct->field_06FC = 2;
        s17a_800DEBB4(lpAct, 0, 0);
        return -1;
    }

    if (lpAct->field_1950 == 7)
    {
        obj = &lpAct->objLeftLeg.objs->objs[8];
        target = &lpAct->target1;
    }
    else
    {
        obj = &lpAct->objRightLeg.objs->objs[8];
        target = &lpAct->target2;
    }

    if (lpAct->field_1A60 == 0)
    {
        lpAct->field_1A60 = 1;
    }

    n = lpAct->field_1A64 - 1;
    lpAct->field_1A64 = n;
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
        lpAct->field_1A60 = 2;
    }

    if (lpAct->field_1A64 == 0x19)
    {
        SetRotMatrix(&DG_ZeroMatrix);
        if (lpAct->field_1950 == 7)
        {
            SetTransMatrix(&lpAct->objLeftLeg.objs->objs[8].world);
        }
        else
        {
            SetTransMatrix(&lpAct->objRightLeg.objs->objs[8].world);
        }
        ReadRotMatrix(&mat);
        mat.t[1] = 0;
        NewWindCircle(&mat, 4000);
        return 0;
    }

    if (lpAct->field_1A64 == 0x18)
    {
        lpAct->field_1948->class |= TARGET_PUSH;
        lpAct->field_194C->class |= TARGET_PUSH;
        if (lpAct->field_1A60 == 2)
        {
            lpAct->field_1A64 = -1;
        }
        if (GM_GameLevel > 0)
        {
            GM_SetTarget(&s17a_800E5E60, TARGET_POWER, NO_SIDE, &s17a_800C52F4);
            GM_SetPowerTarget(&s17a_800E5E60, POWER_DECREASE, -1, 0, 0,
                              &DG_ZeroVector);
            s17a_800E5E60.center.vx = (u_short)obj->world.t[0];
            s17a_800E5E60.center.vy = (u_short)obj->world.t[1];
            s17a_800E5E60.center.vz = (u_short)obj->world.t[2];
            GM_PowerTarget(&s17a_800E5E60);
        }
        return 0;
    }

    if (lpAct->field_1A64 == -0x14 || lpAct->field_1A64 == -0x3C
        || lpAct->field_1A64 == -0x46)
    {
        if (lpAct->field_1950 == 7)
        {
            if (lpAct->objLeftLeg.action2 != 0x2D)
            {
                GM_ConfigObjectOverride(&lpAct->objLeftLeg, 0x2D, 0, 4, 0xF00);
            }
        }
        else
        {
            if (lpAct->objRightLeg.action2 != 0x2E)
            {
                GM_ConfigObjectOverride(&lpAct->objRightLeg, 0x2E, 0, 4, 0xF00);
            }
        }
        return 0;
    }

    if (lpAct->field_1A64 == -0x64)
    {
        if (GM_GameOverTimer == 0)
        {
            lpAct->field_1A64 = 3;
        }
        return 0;
    }

    if (lpAct->field_1950 == 7)
    {
        if (lpAct->objLeftLeg.time2 != 0)
        {
            lpAct->objLeftLeg.action2 = 0;
            lpAct->objLeftLeg.m_ctrl->info1.mask = 0;
            lpAct->objLeftLeg.m_ctrl->info2.mask = 0xFFFF;
        }
    }
    else
    {
        if (lpAct->objRightLeg.time2 != 0)
        {
            lpAct->objRightLeg.action2 = 0;
            lpAct->objRightLeg.m_ctrl->info1.mask = 0;
            lpAct->objRightLeg.m_ctrl->info2.mask = 0xFFFF;
        }
    }
    return 0;
}

int s17a_800DFAE8(LPMGREXACT lpAct)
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

    pos = lpAct->field_1A2C;
    pos.vy = 0;

    if (lpAct->field_1A60 == 0)
    {
        off = DG_ZeroVector;
        DG_SetPos2(&pos, &lpAct->control.rot);
        if (lpAct->field_1A38 > 0)
        {
            off.vx = -0x1770;
            off.vz = 0;
            lpAct->field_1A70 = 0xC8;
            lpAct->field_1A74 = lpAct->field_1A3C + 0x400;
        }
        else
        {
            off.vx = 0x1770;
            off.vz = 0;
            lpAct->field_1A70 = 0xC8;
            lpAct->field_1A74 = lpAct->field_1A3C - 0x400;
        }
        DG_PutVector(&off, &lpAct->field_1A68, 1);
        lpAct->lpLaser = 0;
        lpAct->field_1A60 = 1;
    }

    obj = &lpAct->objWaist.objs->objs[9];
    s = (SCRATCH *)getScratchAddr(0);
    s->v1.vx = (lpAct->field_1A68.vx - obj->world.t[0]) >> 2;
    s->v1.vy = (lpAct->field_1A68.vy - obj->world.t[1]) >> 2;
    s->v1.vz = (lpAct->field_1A68.vz - obj->world.t[2]) >> 2;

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

    s->m1 = lpAct->objWaist.objs->objs[0].world;
    DG_TransposeMatrix(&s->m1, &s->m1);
    MulMatrix0(&s->m1, &s->m, &s->m2);

    m02 = s->m2.m[0][2];
    m22 = s->m2.m[2][2];
    m12 = s->m2.m[1][2];

    a021 = ratan2(m02, m22) & 4095;
    len = SquareRoot0(m02 * m02 + m22 * m22);
    a120 = ratan2(-m12, len) & 4095;

    if (a120 >= 0x801)
    {
        a120 -= 0x1000;
    }
    if (a021 >= 0x801)
    {
        a021 -= 0x1000;
    }
    lpAct->field_0794.vx = a120;
    lpAct->field_0794.vy = a021;
    lpAct->field_0794.vz = 0;

    if (lpAct->field_1A64 == 0 || lpAct->field_1950 != 5 || (n = lpAct->field_1960) != 1)
    {
        if (lpAct->field_1A64 != 0 && lpAct->field_1A60 == 1)
        {
            lpAct->field_1A74 = ratan2(lpAct->field_1A2C.vx - lpAct->field_1A68.vx,
                                      lpAct->field_1A2C.vz - lpAct->field_1A68.vz);
            return 0;
        }
        lpAct->field_06FC = 2;
        lpAct->field_0794 = DG_ZeroVector;
        lpAct->field_0794.pad = 0;
        lpAct->field_0764 = lpAct->field_0628;
        return -1;
    }

    angle = lpAct->field_1A74;
    speed = lpAct->field_1A70;
    lpAct->field_1A60 = 2;
    lpAct->field_1A68.vx += (rsin(angle) * speed) / 4096;
    lpAct->field_1A68.vz += (rcos(angle) * speed) / 4096;
    lpAct->field_0794.pad = n;
    if (GM_GameLevel <= 0)
    {
        lpAct->field_1A70 = GV_NearSpeed(lpAct->field_1A70, 0x12C, 0x14);
    }
    else
    {
        lpAct->field_1A70 = GV_NearSpeed(lpAct->field_1A70, 0x258, 0x28);
    }

    if (lpAct->lpLaser == NULL)
    {
        lpAct->lpLaser = NewMGLaser(&lpAct->objWaist.objs->objs[9].world, ENEMY_SIDE, lpAct->field_0644, lpAct->field_1A64 - 1);
    }

    lpAct->field_1A64--;
    return 0;
}

int s17a_800DFF74(LPMGREXACT lpAct)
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

    if (lpAct->field_1A64 == 0)
    {
        lpAct->field_06FC = 2;
        lpAct->field_075C = lpAct->field_05F4;
        return -1;
    }

    if (lpAct->field_1950 != 6 || (n = lpAct->field_1960) != 1)
    {
        if (lpAct->field_1A60 == 0)
        {
            return 0;
        }
        lpAct->field_06FC = 2;
        lpAct->field_075C = lpAct->field_05F4;
        return -1;
    }

    if (lpAct->field_1A60 == 0)
    {
        rot = DG_ZeroVector;
        rot.vy = lpAct->field_1A38 + lpAct->field_1A3C;
        DG_SetPos2(&lpAct->control.mov, &rot);
        mov = DG_ZeroVector;
        mov.vz = (lpAct->field_1A34) - 0x1388;
        DG_PutVector(&mov, &lpAct->field_1A68, 1);
        lpAct->field_1A70 = (GM_GameLevel <= 0) ? 0xC8 : 0x190;
        lpAct->field_1A74 = rot.vy;
        lpAct->field_1A68.vy = lpAct->field_1A2C.vy;
        lpAct->field_1A60 = n;
        lpAct->field_0604 = lpAct->waistAdjust[2].vy;
    }

    if (lpAct->field_1A60 == 1)
    {
        DG_SetPos(&lpAct->objWaist.objs->objs[2].world);
        if (lpAct->field_1A64 & 1)
        {
            DG_PutVector(&lpAct->field_06B8, &from, 1);
            to = DG_ZeroVector;
            to.vx = GM_GameLevel > 0 ? 0 : 0x320;
        }
        else
        {
            DG_PutVector(&lpAct->field_06C0, &from, 1);
            to = DG_ZeroVector;
            to.vx = GM_GameLevel > 0 ? 0 : -0x320;
        }
        DG_SetPos2(&lpAct->field_1A68, &lpAct->control.rot);
        DG_PutVector(&to, &to, 1);
        s17a_800E085C(&from, &to, &mat);
        RotMatrixY(lpAct->waistAdjust[2].vy - lpAct->field_0604, &mat);
        GM_SeSetMode(&from, 0xC4, GM_SEMODE_BOMB);
        NewBulletEx(0x520, &mat, 2, 1, 0,
                    lpAct->field_0614, lpAct->field_0618,
                    lpAct->field_061C, lpAct->field_0620);

        lpAct->field_1A64--;

        if (lpAct->field_1A60 == 1)
        {
        angle = lpAct->field_1A74;
        speed = lpAct->field_1A70;
        lpAct->field_1A68.vx += (rsin(angle) * speed) / 4096;
        lpAct->field_1A68.vz += (rcos(angle) * speed) / 4096;
        dx = GM_PlayerPosition.vx - lpAct->field_1A68.vx;
        dz = GM_PlayerPosition.vz - lpAct->field_1A68.vz;
        if (abs(dx) < 0x1388 && abs(dz) < 0x1388)
        {
            s17a_800E5E30 = 0x2D;
        }
        }
    }

    lpAct->field_1A60++;
    if (lpAct->field_1A60 >= (lpAct->field_05F8 + 1) / 2)
    {
        lpAct->field_1A60 = 1;
    }
    return 0;
}

int s17a_800E0328(LPMGREXACT lpAct)
{
    MATRIX    m;
    MATRIX    mat;
    SVECTOR   rot;
    SVECTOR  *rotp;
    SVECTOR  *off;
    MATRIX   *mtx;
    OBJECT_NO_ROTS *obj;

    if (lpAct->field_1A64 == 0)
    {
        lpAct->field_06FC = 2;
        lpAct->field_0768 = 0x3C;
        return -1;
    }
    if (lpAct->field_1950 != 4 || lpAct->field_1960 != 1)
    {
        if (lpAct->field_1A60 == 0)
        {
            return 0;
        }
        lpAct->field_06FC = 2;
        lpAct->field_0768 = 0x3C;
        return -1;
    }

    if (lpAct->field_1A60 == 0)
    {
        lpAct->field_1A68 = lpAct->field_1A2C;

        if (lpAct->field_1A38 > 0)
        {
            lpAct->field_1A60 = 1;
            lpAct->field_1978++;
            if (lpAct->field_1978 >= 3)
            {
                lpAct->field_1978 = 0;
            }
        }
        else
        {
            lpAct->field_1A60 = 2;
            lpAct->field_197C++;
            if (lpAct->field_197C >= 3)
            {
                lpAct->field_197C = 0;
            }
        }
    }

    if (lpAct->field_1A64 == 0x6E || lpAct->field_1A64 == 0x64 ||
        lpAct->field_1A64 == 0x50 || lpAct->field_1A64 == 0x3C)
    {
        if (lpAct->field_1A60 == 1)
        {
            rotp = &s17a_800C530C;
            mtx = &lpAct->objLeftLeg.objs->objs[1].world;
            off = s17a_800C531C + lpAct->field_1978;
        }
        else
        {
            rotp = &s17a_800C5314;
            mtx = &lpAct->objRightLeg.objs->objs[1].world;
            off = s17a_800C5334 + lpAct->field_197C;
        }

        if (lpAct->field_1A64 == 0x6E)
        {
            if (lpAct->field_1A60 == 1)
            {
                if (lpAct->field_1970 < 3)
                {
                    obj = &lpAct->objLeftHatch;
                    GM_FreeObject((OBJECT *)obj);
                    GM_InitObjectNoRots(obj,
                                        GV_StrCode("l_hatch2") + lpAct->field_1970,
                                        0x15D, 0);
                    GM_ConfigObjectLight((OBJECT *)obj, lpAct->light);
                    GM_ConfigObjectRoot((OBJECT *)obj, &lpAct->objLeftLeg, 1);
                    rot = *rotp;
                    if (lpAct->field_1970 != 0)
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
                    NewMGHatch(&m);
                    lpAct->field_1970++;
                }
            }
            else
            {
                if (lpAct->field_1974 < 3)
                {
                    obj = &lpAct->objRightHatch;
                    GM_FreeObject((OBJECT *)obj);
                    GM_InitObjectNoRots(obj,
                                        GV_StrCode("l_hatch2") + lpAct->field_1974,
                                        0x15D, 0);
                    GM_ConfigObjectLight((OBJECT *)obj, lpAct->light);
                    GM_ConfigObjectRoot((OBJECT *)obj, &lpAct->objRightLeg, 1);
                    rot = *rotp;
                    if (lpAct->field_1974 != 0)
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
                    NewMGHatch(&m);
                    lpAct->field_1974++;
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
            NewHellfireMissile(&m, &lpAct->field_1A2C, ENEMY_SIDE);
        }
    }

    lpAct->field_1A64--;
    return 0;
}

int s17a_800E0710(LPMGREXACT lpAct)
{
    SVECTOR pos;
    DG_OBJ *obj;
    int power;

    if (lpAct->field_1950 == 0 && lpAct->field_1960 == 1)
    {
        lpAct->field_06FC = 2;
        lpAct->field_1948->class = TARGET_PUSH;
        lpAct->field_194C->class = TARGET_PUSH;
        s17a_800DEBB4(lpAct, 0, 0);
        return -1;
    }

    if (lpAct->field_1A60 == 0)
    {
        lpAct->field_1A60 = 1;
    }

    lpAct->field_1A64--;

    obj = &lpAct->objLeftLeg.objs->objs[8];
    DG_COPY_VEC(&pos, (VECTOR *)obj->world.t);
    GM_MoveTarget(&lpAct->target1, &pos);

    obj = &lpAct->objRightLeg.objs->objs[8];
    DG_COPY_VEC(&pos, (VECTOR *)obj->world.t);
    GM_MoveTarget(&lpAct->target2, &pos);

    power = GM_PowerTarget(&lpAct->target1);
    power += GM_PowerTarget(&lpAct->target2);

    if (power != 0 && GM_GameOverTimer == 0 && !sna_ration_available_8004FB4C())
    {
        lpAct->field_1A64 = -1;
    }

    return 0;
}

/******************************************************************************
 * statics
 */

static VECTOR Up = {0, -4096, 0};

static void s17a_800E085C(SVECTOR *from, SVECTOR *to, MATRIX *mat)
{
    VECTOR forward, up, right;

    mat->t[0] = from->vx;
    mat->t[1] = from->vy;
    mat->t[2] = from->vz;

    forward.vx = to->vx - from->vx;
    forward.vy = to->vy - from->vy;
    forward.vz = to->vz - from->vz;

    OuterProduct12(&Up, &forward, &right);
    VectorNormal(&right, &right);
    VectorNormal(&forward, &forward);
    OuterProduct12(&forward, &right, &up);

    mat->m[0][0] = right.vx;
    mat->m[0][1] = up.vx;
    mat->m[0][2] = forward.vx;
    mat->m[1][0] = right.vy;
    mat->m[1][1] = up.vy;
    mat->m[1][2] = forward.vy;
    mat->m[2][0] = right.vz;
    mat->m[2][1] = up.vz;
    mat->m[2][2] = forward.vz;
}
