#include <stdio.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "mgstype.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libgcl/libgcl.h"
#include "game/game.h"

typedef struct _TimerWork
{
    GV_ACT   actor;
    DG_PRIM *prim;
    int      field_24;
    int      field_28;
    int      field_2C;
    int      field_30;
    int      field_34;
    int      field_38;
    int      field_3C;
    int      field_40;
    int      u_origin;
    int      u_span;
    int      v_origin;
    int      v_span;
    int      field_54;
    int      field_58;
    int      time;
    int      proc;
    int      proc2;
} TimerWork;

void s19a_800C4320(TimerWork *work, POLY_FT4 *pack, int num, int count)
{
    int u0;
    int u1;
    int v0;
    int v1;

    u0 = work->u_origin + work->u_span * num / count;
    u1 = work->u_origin + work->u_span * (num + 1) / count;

    v0 = work->v_origin;
    v1 = v0 + work->v_span;
    pack->v0 = v0;
    pack->v1 = v0;
    pack->v2 = v1;
    pack->v3 = v1;
    pack->u0 = u0;
    pack->u2 = u0;
    pack->u1 = u1;
    pack->u3 = u1;
}

void s19a_800C43E4(TimerWork *work)
{
    GCL_ARGS args;
    long     data[1];
    u_char  *prim;
    u_char  *prim2;
    u_char  *p;
    int      time;
    int      seconds;
    int      minutes;
    int      rest;
    int      sec_ones;
    int      sec_tens;
    int      min_ones;
    int      min_tens;
    int      i;

    time = work->time;
    seconds = time / 30;
    prim = (u_char *)work->prim->packs[0];
    prim2 = (u_char *)work->prim->packs[1];

    if (time % 30 == 0)
    {
        if (work->proc >= 0)
        {
            args.argc = 1;
            data[0] = time;
            args.argv = data;
            GCL_ExecProc(work->proc, &args);
        }
    }

    if (seconds == 0)
    {
        if (work->proc2 >= 0)
        {
            GCL_ExecProc(work->proc2, NULL);
            work->proc2 = -1;
        }
    }

    minutes = seconds / 60;
    rest = seconds % 60;
    sec_tens = rest / 10;
    sec_ones = rest % 10;
    min_tens = minutes / 10;
    min_ones = minutes % 10;

    s19a_800C4320(work, (POLY_FT4 *)prim, sec_ones, 10);
    prim += 0x14;
    prim += 0x14;
    s19a_800C4320(work, (POLY_FT4 *)prim2, sec_ones, 10);
    prim2 += 0x14;
    prim2 += 0x14;
    s19a_800C4320(work, (POLY_FT4 *)prim, sec_tens, 10);
    s19a_800C4320(work, (POLY_FT4 *)prim2, sec_tens, 10);
    prim += 0x28;
    prim += 0x28;
    prim2 += 0x50;
    s19a_800C4320(work, (POLY_FT4 *)prim, min_ones, 10);
    s19a_800C4320(work, (POLY_FT4 *)prim2, min_ones, 10);
    prim2 += 0x28;
    s19a_800C4320(work, (POLY_FT4 *)(prim + 0x28), min_tens, 10);
    s19a_800C4320(work, (POLY_FT4 *)prim2, min_tens, 10);

    work->time -= 1;

    p = (u_char *)work->prim->packs[GV_Clock];
    for (i = 4; i >= 0; i--)
    {
        *(u_short *)p = *(u_short *)&work->field_24;
        p += 0x28;
    }
}

void s08b_tenmetu_800D5D40(TimerWork *work)
{
    GM_FreePrim(work->prim);
}

#define INIT_DIGIT_POLY( p, tex, x0_, x1_ )                                          \
    {                                                                                \
        int   u0, u1, v0, v1, t;                                                     \
        short tp;                                                                    \
        u0 = ( tex )->off_x;                                                         \
        u1 = u0 + ( ( tex )->w + 1 ) / 10;                                           \
        t = ( tex )->h + 1;                                                          \
        v0 = ( tex )->off_y;                                                         \
        v1 = v0 + t;                                                                 \
        ( p )->u0 = u0;                                                              \
        ( p )->v0 = v0;                                                              \
        ( p )->u1 = u1;                                                              \
        ( p )->v1 = v0;                                                              \
        ( p )->u2 = u0;                                                              \
        ( p )->v2 = v1;                                                              \
        ( p )->u3 = u1;                                                              \
        ( p )->v3 = v1;                                                              \
        printf( "u0:%d u1:%d v0:%d v1:%d\n", u0, u1, v0, v1 );                       \
        tp = ( tex )->tpage;                                                         \
        ( p )->tpage = tp;                                                           \
        ( p )->clut = ( tex )->clut;                                                 \
        printf( "tpage: (%d,%d,%d,%d)\n",                                            \
                ( ( int )( short )( p )->tpage >> 7 ) & 3,                           \
                ( ( int )( short )( p )->tpage >> 5 ) & 3,                           \
                ( ( int )( short )( p )->tpage << 6 ) & 0x7C0,                       \
                ( ( ( int )( short )( p )->tpage << 4 ) & 0x100 ) +                  \
                ( short )( ( ( int )( short )( p )->tpage >> 2 ) & 0x200 ) );        \
        setRGB0( p, 0xFF, 0xD0, 0xD0 );                                              \
        setXY4( p, ( x0_ ), -0x64, ( x1_ ), -0x64, ( x0_ ), -0x52, ( x1_ ), -0x52 ); \
        SetSemiTrans( p, 1 );                                                        \
    }

#define INIT_DOT_POLY( p, tex, x0_, x1_ )                                            \
    {                                                                                \
        int   u0, u1, v0, v1;                                                        \
        short tp;                                                                    \
        u0 = ( tex )->off_x;                                                         \
        u1 = u0 + ( tex )->w;                                                        \
        v0 = ( tex )->off_y;                                                         \
        v1 = v0 + ( tex )->h;                                                        \
        ( p )->u0 = u0;                                                              \
        ( p )->v0 = v0;                                                              \
        ( p )->u1 = u1;                                                              \
        ( p )->v1 = v0;                                                              \
        ( p )->u2 = u0;                                                              \
        ( p )->v2 = v1;                                                              \
        ( p )->u3 = u1;                                                              \
        ( p )->v3 = v1;                                                              \
        ( p )->tpage = ( tex )->tpage;                                               \
        ( p )->clut = ( tex )->clut;                                                 \
        printf( "u0:%d u1:%d v0:%d v1:%d\n", u0, u1, v0, v1 );                       \
        tp = ( p )->tpage;                                                           \
        printf( "tpage: (%d,%d,%d,%d)\n",                                            \
                ( ( int )tp >> 7 ) & 3,                                              \
                ( ( int )tp >> 5 ) & 3,                                              \
                ( ( int )tp << 6 ) & 0x7C0,                                          \
                ( ( ( int )tp << 4 ) & 0x100 ) + ( short )( ( ( int )tp >> 2 ) & 0x200 ) ); \
        setRGB0( p, 0xFF, 0xD0, 0xD0 );                                              \
        setXY4( p, ( x0_ ), -0x64, ( x1_ ), -0x64, ( x0_ ), -0x52, ( x1_ ), -0x52 ); \
        SetSemiTrans( p, 1 );                                                        \
    }

int s19a_800C4678(TimerWork *work)
{
    u_char   *opt;
    DG_PRIM  *prim;
    POLY_FT4 *p0;
    POLY_FT4 *p1;
    DG_TEX   *tex;

    if ((opt = GCL_GetOption('t')) != NULL)
    {
        work->time = GCL_StrToInt(opt) + 29;
    }
    else
    {
        work->time = 5429;
    }

    if (GCL_GetOption('e') != NULL)
    {
        work->proc = GCL_StrToInt(GCL_NextStr());
    }
    else
    {
        work->proc = -1;
    }

    if (GCL_GetOption('z') != NULL)
    {
        work->proc2 = GCL_StrToInt(GCL_NextStr());
    }
    else
    {
        work->proc2 = -1;
    }

    prim = GM_MakePrim(DG_PRIM_SORTONLY | DG_PRIM_POLY_FT4, 5, NULL, NULL);
    work->prim = prim;

    p0 = (POLY_FT4 *)prim->packs[0];
    p1 = (POLY_FT4 *)prim->packs[1];

    tex = DG_GetTexture(GV_StrCode("0123"));

    setPolyFT4(p0);
    INIT_DIGIT_POLY(p0, tex, 0x86, 0x96);
    p0++;
    setPolyFT4(p1);
    INIT_DIGIT_POLY(p1, tex, 0x86, 0x96);
    p1++;

    setPolyFT4(p0);
    INIT_DIGIT_POLY(p0, tex, 0x76, 0x86);
    p0++;
    setPolyFT4(p1);
    INIT_DIGIT_POLY(p1, tex, 0x76, 0x86);
    p1++;

    tex = DG_GetTexture(GV_StrCode("dot2"));
    printf("offset [%d]\n", tex->off_x);
    setPolyFT4(p0);
    printf("dot init [%d]\n", GV_StrCode("dot"));

    INIT_DOT_POLY(p0, tex, 0x66, 0x76);
    p0++;
    setPolyFT4(p1);
    INIT_DOT_POLY(p1, tex, 0x66, 0x76);
    p1++;

    tex = DG_GetTexture(GV_StrCode("0123"));

    work->u_origin = tex->off_x;
    work->u_span = tex->w + 1;
    work->v_origin = tex->off_y;
    work->v_span = tex->h + 1;

    setPolyFT4(p0);
    INIT_DIGIT_POLY(p0, tex, 0x56, 0x66);
    p0++;
    setPolyFT4(p1);
    INIT_DIGIT_POLY(p1, tex, 0x56, 0x66);
    p1++;

    setPolyFT4(p0);
    INIT_DIGIT_POLY(p0, tex, 0x46, 0x56);
    p0++;
    setPolyFT4(p1);
    INIT_DIGIT_POLY(p1, tex, 0x46, 0x56);

    work->field_24 = 1;
    work->field_28 = 0;
    work->field_2C = 0;
    work->field_30 = 0;
    work->field_34 = 0;
    work->field_38 = 0;
    work->field_3C = 0;
    work->field_40 = 0;
    work->field_54 = 0;

    return 0;
}

void *s19a_800C5330(void)
{
    TimerWork *work;

    work = (TimerWork *)GV_NewActor(5, sizeof(TimerWork));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, (GV_ACTFUNC)s19a_800C43E4,
                         (GV_ACTFUNC)s08b_tenmetu_800D5D40, "timer.c");
        if (s19a_800C4678(work) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }
    return (void *)work;
}
