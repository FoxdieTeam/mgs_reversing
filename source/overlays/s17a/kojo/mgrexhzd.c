#include "mgrex.h"

extern int     amissile_alive_8009F490;
extern SVECTOR svector_8009F494;
extern int     dword_8009F49C;

/* overlay .data wall description tables */
typedef struct _MghWall
{
    SVECTOR pos;
    SVECTOR vec;
    SVECTOR rot;
    int     index;
} MghWall;

MghWall s17a_800C5438[ 2 ] = {
    { { 0, -550, 1900, 0 }, { 1000, 1000, 3500, 0 }, { 135, 0, 0, 0 }, 1 },
    { { -63, -1700, 1900, 0 }, { 1000, 1000, 3500, 0 }, { 210, 0, 0, 0 }, 4 }
};
MghWall s17a_800C5470[ 2 ] = {
    { { 0, -550, 1900, 0 }, { 1000, 1000, 3500, 0 }, { 135, 0, 0, 0 }, 1 },
    { { 63, -1700, 1900, 0 }, { 1000, 1000, 3500, 0 }, { 210, 0, 0, 0 }, 4 }
};
MghWall s17a_800C54A8[ 7 ] = {
    { { 0, 6700, -700, 0 }, { 1000, 1000, 3100, 0 }, { 230, 0, 0, 0 }, 0 },
    { { 0, 750, -2300, 0 }, { 3200, 1350, 2000, 0 }, { 125, 0, 0, 0 }, 2 },
    { { 0, 1200, 1000, 0 }, { 700, 500, 2000, 0 }, { 125, 0, 0, 0 }, 2 },
    { { 0, -425, 1900, 0 }, { 650, 550, 2400, 0 }, { 150, 0, 0, 0 }, 3 },
    { { 0, 800, -1000, 0 }, { 2500, 1000, 2500, 0 }, { 0, 0, 0, 0 }, 4 },
    { { 640, 0, 900, 0 }, { 1000, 1000, 2200, 0 }, { 0, 0, 0, 0 }, 6 },
    { { 0, 0, 5400, 0 }, { 1000, 1000, 7750, 0 }, { 0, 0, 0, 0 }, 8 }
};


SVECTOR s17a_800C556C[] = {
    { -3500, 0, -3600, 3000 },
    { -3500, 0, -600, 3000 },
    { -1000, 0, 400, 3000 },
    { -500, 0, 3900, 3000 },
    { 500, 0, 3900, 3000 },
    { 1000, 0, 400, 3000 },
    { 3500, 0, -600, 3000 },
    { 3200, 0, -3600, 3000 },
};
SVECTOR s17a_800C55AC[] = {
    { -2000, 0, -3700, 3000 },
    { -2000, 0, 2300, 3000 },
    { 2000, 0, 2300, 3000 },
    { 2000, 0, -3700, 3000 },
};
SVECTOR s17a_800C55CC[] = {
    { -500, 0, -1000, 3000 },
    { -500, 0, 3500, 3000 },
    { 2000, 0, 3500, 3000 },
    { 2500, 0, 2500, 3000 },
    { 1000, 0, -1000, 3000 },
};
SVECTOR s17a_800C55F4[] = {
    { -850, 0, -3000, 3000 },
    { -350, 0, 14000, 3000 },
    { 150, 0, 14000, 3000 },
    { 650, 0, -3000, 3000 },
};
SVECTOR s17a_800C5614[] = {
    { -1050, 0, -1500, 3000 },
    { -1050, -2000, 6000, 3000 },
    { 950, -2000, 6000, 3000 },
    { 950, 0, -1500, 3000 },
};
SVECTOR s17a_800C5634[] = {
    { -1050, -2000, -3500, 1000 },
    { -1050, -3000, 4000, 1000 },
    { 950, -3000, 4000, 1000 },
    { 950, -2000, -3500, 1000 },
};
SVECTOR s17a_800C5654[] = {
    { 1050, 1000, -1500, 3000 },
    { 1050, -2000, 6000, 3000 },
    { -950, -2000, 6000, 3000 },
    { -950, 1000, -1500, 3000 },
};
SVECTOR s17a_800C5674[] = {
    { 1050, -2000, -3500, 1000 },
    { 1050, -3000, 4000, 1000 },
    { -950, -3000, 4000, 1000 },
    { -950, -2000, -3500, 1000 },
};
SVECTOR s17a_800C5694[] = {
    { 500, -200, 500, 0 },
    { -500, -200, 500, 0 },
    { -500, -200, -1500, 0 },
    { 500, -200, -1500, 0 },
};
SVECTOR s17a_800C56B4[] = {
    { 500, -200, 500, 0 },
    { -500, -200, 500, 0 },
    { -500, -200, -1500, 0 },
    { 500, -200, -1500, 0 },
};

/*---------------------------------------------------------------------------*/

typedef struct _MghScrEntry              /* 0x24 */
{
    SVECTOR *vec;                        /* 0x00 */
    MATRIX   mat;                        /* 0x04 */
} MghScrEntry;

int MGRexOnlineHazardCheck( HZD_HDL *hzd, SVECTOR *from, SVECTOR *to, int chk_flag, int seg_flag )
{
    SVECTOR p1;
    SVECTOR p2;
    SVECTOR step;
    int     dx;
    int     dy;
    int     dz;
    int     dist;
    int     n;
    int     i;
    int     seg;

    dx = ( to->vx - from->vx ) / 4;
    dy = ( to->vy - from->vy ) / 4;
    dz = ( to->vz - from->vz ) / 4;

    dist = SquareRoot0( dx * dx + dy * dy + dz * dz ) * 4;

    n = dist / 20000 + 1;

    step.vx = dx / n;
    step.vy = dy / n;
    step.vz = dz / n;

    p1 = *from;
    p2 = *from;

    p2.vx += step.vx;
    p2.vy += step.vy;
    p2.vz += step.vz;

    seg = 0;

    for ( i = 0; i < n; i++ )
    {
        seg += 20000;

        if ( dist < seg )
        {
            p2 = *to;
        }

        if ( HZD_OnlineHazardCheck( hzd, &p1, &p2, chk_flag, seg_flag ) )
        {
            return 1;
        }

        p1.vx += step.vx;
        p1.vy += step.vy;
        p1.vz += step.vz;
        p2.vx += step.vx;
        p2.vy += step.vy;
        p2.vz += step.vz;
    }

    return 0;
}

int s17a_800E3248( HZD_HDL *hzd, SVECTOR *from, SVECTOR *to, int chk_flag, int seg_flag )
{
    if ( ( (u_short)( GM_PlayerPosition.vx + 0x3E80 ) < 0x7D01 ) &&
         ( GM_PlayerPosition.vy >= 0 ) &&
         ( GM_PlayerPosition.vz >= -0x6D60 ) &&
         ( GM_PlayerPosition.vz < 0x6979 ) )
    {
        return 0;
    }

    return MGRexOnlineHazardCheck( hzd, from, to, chk_flag, seg_flag );
}

extern void s17a_800E3BA8( LPMGREXACT work, int action );

void s17a_800E32B4( LPMGREXACT work )
{
    MghScrEntry *scr;
    MghWall *wall;
    SVECTOR *vec;
    DG_OBJS *objs;
    DG_OBJ *obj;
    int i;
    int count;
    int vx;
    int vy;
    int vz;
    int *p;
    int *spad;
    int t;
    int v;
    spad = (int *)getScratchAddr(0);
    dword_8009F49C = 0;
    if (!amissile_alive_8009F490)
    {
        return;
    }
    scr = (MghScrEntry *) (spad + 4);
    wall = s17a_800C5438;
    objs = work->body[1].objs;
    count = 0;
    for (i = 0; i < 2; i++, scr++, wall++, count++)
    {
        obj = &objs->objs[wall->index];
        RotMatrix_gte(&wall->rot, &scr->mat);
        scr->mat.t[2] = 0;
        scr->mat.t[1] = 0;
        scr->mat.t[0] = 0;
        CompMatrix(&obj->world, &scr->mat, &scr->mat);
        DG_SetPos(&scr->mat);
        DG_MovePos(&wall->pos);
        ReadRotMatrix(&scr->mat);
        scr->vec = &wall->vec;
    }

    objs = work->body[2].objs;
    wall = s17a_800C5470;
    for (i = 0; i < 2; count++, i++, scr++, wall++)
    {
        obj = &objs->objs[wall->index];
        RotMatrix_gte(&wall->rot, &scr->mat);
        scr->mat.t[2] = 0;
        scr->mat.t[1] = 0;
        scr->mat.t[0] = 0;
        CompMatrix(&obj->world, &scr->mat, &scr->mat);
        DG_SetPos(&scr->mat);
        DG_MovePos(&wall->pos);
        ReadRotMatrix(&scr->mat);
        scr->vec = &wall->vec;
    }

    objs = work->body[0].objs;
    wall = s17a_800C54A8;
    for (i = 0; i < 7; count++, i++, scr++, wall++)
    {
        obj = &objs->objs[wall->index];
        RotMatrix_gte(&wall->rot, &scr->mat);
        scr->mat.t[2] = 0;
        scr->mat.t[1] = 0;
        scr->mat.t[0] = 0;
        CompMatrix(&obj->world, &scr->mat, &scr->mat);
        DG_SetPos(&scr->mat);
        DG_MovePos(&wall->pos);
        ReadRotMatrix(&scr->mat);
        scr->vec = &wall->vec;
    }

    scr = (MghScrEntry *) (spad + 4);
    for (i = count; i > 0; scr++, i--)
    {
        DG_TransposeMatrix(&scr->mat, &scr->mat);
        p = (int *)getScratchAddr(0);
        v = svector_8009F494.vx;
        t = scr->mat.t[0];
        v -= t;
        *p = v;
        v = svector_8009F494.vy;
        t = scr->mat.t[1];
        v -= t;
        *++p = v;
        v = svector_8009F494.vz;
        t = scr->mat.t[2];
        v -= t;
        *++p = v;
        p = (int *)getScratchAddr(0);
        ApplyMatrixLV(&scr->mat, (VECTOR *)p, (VECTOR *)p);
        vec = scr->vec;
        vx = vec->vx;
        vy = vec->vy;
        vz = vec->vz;
        if (((((((*((int *)getScratchAddr(0))) < vx) && ((-vx) < (*((int *)getScratchAddr(0))))) && ((*((int *)getScratchAddr(1))) < vy)) && ((-vy) < (*((int *)getScratchAddr(1))))) && ((*((int *)getScratchAddr(2))) < vz)) && ((-vz) < (*((int *)getScratchAddr(2)))))
        {
            dword_8009F49C = 1;
            if (linkvarbuf[1] > 0)
            {
                s17a_800E3BA8(work, 2);
                work->field_1A2C = GM_PlayerControl->mov;
            }
        }
    }

}

void s17a_800E3678( HZD_SEG *seg, SVECTOR *vec, SVECTOR *src, int n )
{
    SVECTOR *v;
    SVECTOR *next;
    int      i;

    v = vec;

    for ( i = n; i > 0; i-- )
    {
        *v = *src;
        src++;
        v++;
    }

    DG_PutVector( vec, vec, n );

    v = vec;
    next = vec + 1;

    for ( i = n; i > 0; i-- )
    {
        if ( i == 1 )
        {
            next = vec;
        }

        seg->p1.x = v->vx;
        seg->p1.z = v->vz;
        seg->p1.y = v->pad;
        seg->p1.h = 2000;

        seg->p2.x = next->vx;
        seg->p2.z = next->vz;
        seg->p2.y = next->pad;
        seg->p2.h = 2000;

        v++;
        next++;
        seg++;
    }
}

void s17a_800E377C( HZD_SEG *seg, HZD_SEG *in, int n )
{
    int i;

    for ( i = n; i > 0; i-- )
    {
        HZD_SetDynamicSegment( seg, in );
        seg++;
        in++;
    }
}

void s17a_800E37D4( LPMGREXACT work, HZD_SEG *seg )
{
    DG_SetPos( &work->body[ 0 ].objs->objs[ 2 ].world );
    s17a_800E3678( (HZD_SEG *)getScratchAddr( 16 ),
                   (SVECTOR *)getScratchAddr( 0 ), s17a_800C556C, 8 );
    s17a_800E377C( (HZD_SEG *)getScratchAddr( 16 ), seg, 8 );
    seg += 8;

    DG_SetPos( &work->body[ 0 ].objs->objs[ 4 ].world );
    s17a_800E3678( (HZD_SEG *)getScratchAddr( 16 ),
                   (SVECTOR *)getScratchAddr( 0 ), s17a_800C55AC, 4 );
    s17a_800E377C( (HZD_SEG *)getScratchAddr( 16 ), seg, 4 );
    seg += 4;

    DG_SetPos( &work->body[ 0 ].objs->objs[ 6 ].world );
    s17a_800E3678( (HZD_SEG *)getScratchAddr( 16 ),
                   (SVECTOR *)getScratchAddr( 0 ), s17a_800C55CC, 5 );
    s17a_800E377C( (HZD_SEG *)getScratchAddr( 16 ), seg, 5 );
    seg += 5;

    DG_SetPos( &work->body[ 0 ].objs->objs[ 8 ].world );
    s17a_800E3678( (HZD_SEG *)getScratchAddr( 16 ),
                   (SVECTOR *)getScratchAddr( 0 ), s17a_800C55F4, 4 );
    s17a_800E377C( (HZD_SEG *)getScratchAddr( 16 ), seg, 4 );
    seg += 4;

    DG_SetPos( &work->body[ 1 ].objs->objs[ 1 ].world );
    s17a_800E3678( (HZD_SEG *)getScratchAddr( 16 ),
                   (SVECTOR *)getScratchAddr( 0 ), s17a_800C5614, 4 );
    s17a_800E377C( (HZD_SEG *)getScratchAddr( 16 ), seg, 4 );
    seg += 4;

    DG_SetPos( &work->body[ 1 ].objs->objs[ 7 ].world );
    s17a_800E3678( (HZD_SEG *)getScratchAddr( 16 ),
                   (SVECTOR *)getScratchAddr( 0 ), s17a_800C5634, 4 );
    s17a_800E377C( (HZD_SEG *)getScratchAddr( 16 ), seg, 4 );
    seg += 4;

    DG_SetPos( &work->body[ 2 ].objs->objs[ 1 ].world );
    s17a_800E3678( (HZD_SEG *)getScratchAddr( 16 ),
                   (SVECTOR *)getScratchAddr( 0 ), s17a_800C5654, 4 );
    s17a_800E377C( (HZD_SEG *)getScratchAddr( 16 ), seg, 4 );
    seg += 4;

    DG_SetPos( &work->body[ 2 ].objs->objs[ 7 ].world );
    s17a_800E3678( (HZD_SEG *)getScratchAddr( 16 ),
                   (SVECTOR *)getScratchAddr( 0 ), s17a_800C5674, 4 );
    s17a_800E377C( (HZD_SEG *)getScratchAddr( 16 ), seg, 4 );
}

void s17a_800E39FC( HZD_SEG *seg, SVECTOR *vec, SVECTOR *src, int n )
{
    SVECTOR *v;
    SVECTOR *next;
    int      i;

    v = vec;

    for ( i = n; i > 0; i-- )
    {
        *v = *src;
        src++;
        v++;
    }

    DG_PutVector( vec, vec, n );

    v = vec;
    next = vec + 1;

    for ( i = n; i > 0; i-- )
    {
        if ( i == 1 )
        {
            next = vec;
        }

        seg->p1.x = v->vx;
        seg->p1.z = v->vz;
        seg->p1.y = v->vy;
        seg->p1.h = 3000;

        seg->p2.x = next->vx;
        seg->p2.z = next->vz;
        seg->p2.y = next->vy;
        seg->p2.h = 3000;

        v++;
        next++;
        seg++;
    }
}

void s17a_800E3B00( LPMGREXACT work, HZD_SEG *seg )
{
    DG_SetPos( &work->body[ 1 ].objs->objs[ 8 ].world );
    s17a_800E39FC( (HZD_SEG *)getScratchAddr( 16 ),
                   (SVECTOR *)getScratchAddr( 0 ), s17a_800C5694, 4 );
    s17a_800E377C( (HZD_SEG *)getScratchAddr( 16 ), seg, 4 );
    seg += 4;

    DG_SetPos( &work->body[ 2 ].objs->objs[ 8 ].world );
    s17a_800E39FC( (HZD_SEG *)getScratchAddr( 16 ),
                   (SVECTOR *)getScratchAddr( 0 ), s17a_800C56B4, 4 );
    s17a_800E377C( (HZD_SEG *)getScratchAddr( 16 ), seg, 4 );
}
