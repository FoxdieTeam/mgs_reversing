#include "game.h"
#include "pocket.h"

typedef struct _Work
{
    /* 0x00 */ GV_ACT      actor;
    /* 0x20 */ int         time;
    /* 0x24 */ int         state;
    /* 0x28 */ int         field_28;
    /* 0x2C */ DG_PRIM    *prim_ft4;
    /* 0x30 */ DG_PRIM    *prim_gt4;
    /* 0x34 */ int         n_requests;
    /* 0x38 */ PKT_REQUEST requests[ PKT_MAX_REQUESTS ];
    /* 0x58 */ GV_PAD     *pad;
    /* 0x5C */ u_int       flags;
    /* 0x60 */ int         field_60;
    /* 0x64 */ int         procs[ 1 ];
    /* 0x68 */ int         field_68;
} Work;

extern int         rank_dword_800E1970; /* number of jobs */
extern PKT_JOB    *rank_dword_800E1974; /* job list */
extern char        rank_dword_800E07D4[];
extern const char  rank_dword_800E07DC[];
extern int         rank_dword_800CB334[];

void rank_800CF938( Work *work, PKT_JOB *job );
void rank_800CFD00( Work *work, PKT_JOB *job );
void rank_800D0258( Work *work, PKT_JOB *job );

PKT_JOB *rank_800CEE0C( void )
{
    PKT_JOB *job;
    PKT_JOB *old;

    if ( rank_dword_800E1970 == 8 )
    {
        return NULL;
    }

    job = GV_Malloc( sizeof( PKT_JOB ) );
    if ( job == NULL )
    {
        return NULL;
    }

    GV_ZeroMemory( job, sizeof( PKT_JOB ) );

    job->next = NULL;
    job->prev = NULL;

    old = rank_dword_800E1974;
    rank_dword_800E1974 = job;
    job->next = old;
    old->prev = job;
    rank_dword_800E1970++;

    return job;
}

void rank_800CEE90( PKT_JOB *job )
{
    PKT_JOB *next;

    if ( job == rank_dword_800E1974 )
    {
        next = job->next;
        rank_dword_800E1974 = next;
        next->prev = NULL;
    }
    else
    {
        job->prev->next = job->next;
        job->next->prev = job->prev;
    }

    if ( job->id < 128 )
    {
        GV_DelayedFree( job->prims );
    }
    GV_DelayedFree( job );
    rank_dword_800E1970--;
}

void *rank_800CEF28( int count, int flag )
{
    int size;

    size = sizeof( POLY_GT4 );
    if ( flag == 0 )
    {
        size = sizeof( POLY_FT4 );
    }

    return GV_Malloc( count * size );
}

static inline void set_tex_ft4( POLY_FT4 *poly, DG_TEX *tex )
{
    int u, v, w, h;

    u = tex->off_x;
    w = tex->w;
    v = tex->off_y;
    h = tex->h;
    setUV4( poly, u, v, u + w + 1, v, u, v + h + 1, u + w + 1, v + h + 1 );
    poly->tpage = tex->tpage;
    poly->clut = tex->clut;
}

static inline void set_tex_gt4( POLY_GT4 *poly, DG_TEX *tex )
{
    int u, v, w, h;

    u = tex->off_x;
    w = tex->w;
    v = tex->off_y;
    h = tex->h;
    setUV4( poly, u, v, u + w + 1, v, u, v + h + 1, u + w + 1, v + h + 1 );
    poly->tpage = tex->tpage;
    poly->clut = tex->clut;
}

int rank_800CEF5C( void *prim, int gouraud, u_short tex_id, int x, int y, int abe )
{
    DG_TEX *tex;
    int     x1;
    int     y1;

    tex = DG_GetTexture( tex_id );
    x1 = x + tex->w + 1;
    y1 = y + tex->h + 1;

    if ( tex == NULL )
    {
        return -1;
    }

    if ( gouraud == 0 )
    {
        POLY_FT4 *poly = prim;

        setPolyFT4( poly );
        set_tex_ft4( poly, tex );
        setXY4( poly, x, y, x1, y, x, y1, x1, y1 );
        setSemiTrans( poly, abe );
    }
    else
    {
        POLY_GT4 *poly = prim;

        setPolyGT4( poly );
        set_tex_gt4( poly, tex );
        setXY4( poly, x, y, x1, y, x, y1, x1, y1 );
        setSemiTrans( poly, abe );
    }

    return 0;
}
void rank_800CF11C( Work *work, int id, int state )
{
    if ( work->n_requests != PKT_MAX_REQUESTS )
    {
        work->requests[ work->n_requests ].id = id;
        work->requests[ work->n_requests ].state = state;
        work->n_requests++;
    }
}

void rank_800CF160( Work *work )
{
    PKT_REQUEST *request;
    PKT_JOB     *job;
    int          i;

    request = work->requests;
    i = 0;
    if ( work->n_requests > 0 )
    {
        do
        {
            for ( job = rank_dword_800E1974; job; job = job->next )
            {
                if ( job->id == request->id )
                {
                    job->state = request->state;
                    break;
                }
            }
            request++;
        } while ( work->n_requests > ++i );
    }
    work->n_requests = 0;
}

void rank_800CF1D4( PKT_JOB *job )
{
    job->field_13 = 0;
    job->state = 0;
    job->time2 = 0;
    job->time = 0;
    job->field_18 = 0;
    job->field_14 = 0;
    job->flags = 0;
}

PKT_JOB *rank_800CF1F4( int id, int count, int flag, int a3 )
{
    PKT_JOB *job;
    void    *buf;

    job = rank_800CEE0C();
    if ( !job )
    {
        return 0;
    }

    job->n_prims = count;
    job->gouraud = flag;
    job->field_1C = a3;

    if ( count > 0 )
    {
        buf = rank_800CEF28( count, flag );
        if ( !buf )
        {
            return 0;
        }

        job->prims = buf;
    }

    job->id = id;
    return job;
}

int rank_800CF288( int max )
{
    int pow2;
    int half;
    int diff;
    int result;

    half = max;
    pow2 = 1;

    if ( max >= 2 )
    {
        do
        {
            half /= 2;
            pow2 *= 2;
        } while ( half >= 2 );
    }

    pow2 *= 2;
    diff = pow2 - max;

    do
    {
        result = GV_RandU( pow2 ) - diff;
    } while ( result < 0 );

    return result;
}

/* Change the semi-transparency rate of a poly's tpage */
void rank_800CF2F0( POLY_FT4 *poly, int abr )
{
    int            tpage;
    unsigned short tpage2;

    tpage = tpage2 = poly->tpage;
    poly->tpage = ( tpage & 0x180 ) | ( ( abr & 3 ) << 5 ) | ( poly->tpage & 0x10 ) | ( poly->tpage & 0xF ) | ( tpage & 0x800 );
}

PKT_JOB *rank_800CF328( int id )
{
    PKT_JOB *job;

    for ( job = rank_dword_800E1974; job; job = job->next )
    {
        if ( job->id == id )
        {
            return job;
        }
    }

    return 0;
}

void rank_800CF36C( int id, int mask )
{
    rank_800CF328( id )->flags &= ~mask;
}

void rank_800CF3A0( int id )
{
    rank_800CF1D4( rank_800CF328( id ) );
}

void rank_800CF3C8( Work *work )
{
    GCL_ExecProc( work->procs[ 0 ], NULL );
    GV_DestroyActor( work );
}

void rank_800CF3FC( int num, int den, int unused )
{
    PKT_JOB    *job;
    POLY_GT4   *gt4;
    POLY_FT4   *ft4;
    int         i;

    job = rank_dword_800E1974;
    ft4 = NULL;
    gt4 = NULL;

    for ( ; job; job = job->next )
    {
        if ( !job->field_13 ) continue;
        if ( !( job->id < 128 ) ) continue;

        if ( job->gouraud == 1 ) gt4 = job->prims;
        else                      ft4 = job->prims;

        i = job->n_prims;
        i -= 1;
        for ( ; i >= 0; i-- )
        {
            if ( job->gouraud == 1 )
            {
                gt4->r0 = gt4->r0 * num / den;
                gt4->g0 = gt4->g0 * num / den;
                gt4->b0 = gt4->b0 * num / den;
                gt4->r1 = gt4->r1 * num / den;
                gt4->g1 = gt4->g1 * num / den;
                gt4->b1 = gt4->b1 * num / den;
                gt4->r2 = gt4->r2 * num / den;
                gt4->g2 = gt4->g2 * num / den;
                gt4->b2 = gt4->b2 * num / den;
                gt4->r3 = gt4->r3 * num / den;
                gt4->g3 = gt4->g3 * num / den;
                gt4->b3 = gt4->b3 * num / den;
                gt4++;
            }
            else
            {
                ft4->r0 = ft4->r0 * num / den;
                ft4->g0 = ft4->g0 * num / den;
                ft4->b0 = ft4->b0 * num / den;
                ft4++;
            }
        }
    }
}

void rank_800CF938( Work *work, PKT_JOB *job )
{
    POLY_FT4 *poly;
    int       time;
    int       color;
    int       i;

    poly = job->prims;
    time = job->time;
    job->time++;
    job->time2++;

    color = 0;

    if ( !( job->flags & 1 ) )
    {
        job->flags |= 1;
    }
    job->field_13 = 1;

    switch ( job->field_14 )
    {
    case 0:
        if ( time == 0 )
        {
            rank_800CEF5C( &poly[ 0 ], 0, 0xFBF1, -160, -112, 0 );
            rank_800CEF5C( &poly[ 1 ], 0, 0xFBF7,    0, -112, 0 );
            rank_800CEF5C( &poly[ 2 ], 0, 0xFBF1,  160, -112, 0 );
        }
        if ( work->flags & 0x100000 )
        {
            color = 0x40;
        }
        else
        {
            color = time;
        }
        if ( time == 0x40 )
        {
            job->field_14++;
        }
        break;

    case 1:
        color = 0x40;
        if ( time == 0xA0 )
        {
            rank_800CEF5C( &poly[ 0 ], 0, 0xFBF7, -160, -112, 0 );
            rank_800CEF5C( &poly[ 1 ], 0, 0xFBF1,    0, -112, 0 );
            rank_800CEF5C( &poly[ 2 ], 0, 0xFBF7,  160, -112, 0 );
            job->time = 1;
            job->field_14++;
        }
        break;

    case 2:
        color = 0x40;
        if ( time == 0xA0 )
        {
            rank_800CEF5C( &poly[ 0 ], 0, 0xFBF1, -160, -112, 0 );
            rank_800CEF5C( &poly[ 1 ], 0, 0xFBF7,    0, -112, 0 );
            rank_800CEF5C( &poly[ 2 ], 0, 0xFBF1,  160, -112, 0 );
            job->time = 1;
            job->field_14 = 1;
        }
        break;
    }

    for ( i = 0; i < 3; i++ )
    {
        setXY4( &poly[ i ],
            poly[ i ].x0 - 1, poly[ i ].y0,
            poly[ i ].x1 - 1, poly[ i ].y1,
            poly[ i ].x2 - 1, poly[ i ].y2,
            poly[ i ].x3 - 1, poly[ i ].y3 );
        setRGB0( &poly[ i ], color, color, color );
    }
}
void rank_800CFBD8( POLY_FT4 *poly, DG_TEX *tex, int div, int w, int h )
{
    int qw;
    int qh;
    int th;
    int ox;
    int oy;
    int x0;
    int y0;
    int tw;
    int r;
    int x1;
    int y1;
    int r2;

    qw = w / div;
    qh = h / div;

    tw = tex->w;
    th = tex->h;
    ox = tex->off_x;
    oy = tex->off_y;

    tw += 1;
    th += 1;

    r  = rank_800CF288( tw - qw );
    r2 = rank_800CF288( th - qh );

    x0 = ox + r;
    y0 = oy + r2;
    x1 = x0 + qw;
    y1 = y0 + qh;

    setUV4( poly, x0, y0, x1, y0, x0, y1, x1, y1 );

    poly->tpage = tex->tpage;
    poly->clut = tex->clut;
}

void rank_800CFD00( Work *work, PKT_JOB *job )
{
    POLY_FT4 *poly;
    u_char    color;
    int       time;
    DG_TEX   *tex;

    color = 0;
    job->field_13 = 1;
    time = job->time;
    job->time++;
    job->time2++;
    poly = job->prims;

    switch ( job->field_14 )
    {
    case 0:
        if ( time == 0 )
        {
            tex = DG_GetTexture( 0xFBF1 );
            rank_800CFBD8( poly, tex, 6, 320, 500 );
            setXY4( poly, -160, -112, 160, -112, -160, 388, 160, 388 );
            setPolyFT4( poly );
            setSemiTrans( poly, 1 );
            rank_800CF2F0( poly, 2 );
            job->field_18 = 0xFBF1;
        }
        color = time;
        if ( time == 0x40 )
        {
            job->time = 1;
            job->field_14++;
        }
        break;

    case 1:
        color = 0x40;
        if ( time == 0x94 )
        {
            job->time = 1;
            job->field_14++;
        }
        break;

    case 2:
        color = 0x40 - time;
        if ( time == 0x40 )
        {
            tex = DG_GetTexture( job->field_18 );
            rank_800CFBD8( poly, tex, 6, 320, 500 );
            setXY4( poly, -160, -112, 160, -112, -160, 373, 160, 373 );
            rank_800CF2F0( poly, 2 );
            job->field_18 = ( job->field_18 == 0xFBF1 ) ? 0xFBF7 : 0xFBF1;
            job->time = 1;
            job->field_14 = 0;
        }
        break;
    }

    setRGB0( poly, color, color, color );
    poly->y0 -= 1;
    poly->y1 -= 1;
    poly->y2 -= 1;
    poly->y3 -= 1;
}
void rank_800CFF1C( PKT_JOB *job, PKT_JOB *from )
{
    POLY_FT4 *d;
    POLY_FT4 *s;
    POLY_FT4 *d2;
    int       left;
    int       right;
    int       u0;
    int       u1;

    d = job->prims;
    s = from->prims;

    d[ 0 ] = s[ 0 ];
    d[ 1 ] = s[ 1 ];
    d[ 2 ] = s[ 2 ];

    left = (u_char)s[ 0 ].x0 + 0xA0;
    u0 = s[ 0 ].u0 - left;
    d[ 0 ].x2 = -0xA0;
    d[ 0 ].x0 = -0xA0;
    d2 = &d[ 2 ];
    d[ 0 ].u2 = u0;
    d[ 0 ].u0 = u0;

    right = (u_char)s[ 2 ].x1 + 0x60;
    u1 = s[ 2 ].u1 - right;
    d2->u3 = u1;
    d[ 2 ].u1 = u1;
    d2->x3 = 0xA0;
    d[ 2 ].x1 = 0xA0;

    d[ 0 ].code |= 2;
    d[ 1 ].code |= 2;
    d[ 2 ].code |= 2;

    job->field_18 = d[ 0 ].x1;
}

void rank_800D007C( POLY_FT4 *poly, int age, int x )
{
    int scale;
    int right;
    int left;
    int bottom;
    int top;
    int mid;
    int zoom;

    scale = rank_dword_800CB334[ 64 ];
    zoom = scale + age;
    right = zoom * 160;
    left = -right / scale;
    bottom = zoom * 112;
    top = -bottom / scale;
    right /= scale;
    bottom /= scale;
    mid = x * zoom / scale;
    x = ( x + 160 ) * zoom / scale;

    poly[ 0 ].x0 = left;
    poly[ 0 ].y0 = top;
    poly[ 0 ].y1 = top;
    poly[ 0 ].x2 = left;
    poly[ 0 ].y2 = bottom;
    poly[ 0 ].y3 = bottom;
    poly[ 1 ].y0 = top;
    poly[ 1 ].y1 = top;
    poly[ 1 ].y2 = bottom;
    poly[ 1 ].y3 = bottom;
    poly[ 2 ].y0 = top;
    poly[ 2 ].x1 = right;
    poly[ 2 ].y1 = top;
    poly[ 2 ].y2 = bottom;
    poly[ 2 ].x3 = right;
    poly[ 2 ].y3 = bottom;
    poly[ 0 ].x1 = mid;
    poly[ 0 ].x3 = mid;
    poly[ 1 ].x0 = mid;
    poly[ 1 ].x2 = mid;
    poly[ 1 ].x1 = x;
    poly[ 1 ].x3 = x;
    poly[ 2 ].x0 = x;
    poly[ 2 ].x2 = x;
}

void rank_800D0258( Work *work, PKT_JOB *job )
{
    POLY_FT4 *poly;
    PKT_JOB  *src;
    u_char    fade;
    int       time;
    int       time2;
    int       i;

    fade = 0;
    time = job->time;
    time2 = job->time2;
    poly = job->prims;
    job->time++;
    job->time2++;
    job->field_13 = 1;

    src = rank_800CF328( 0 );
    if ( job == NULL )
    {
        GV_Assert( rank_dword_800E07D4, 235 );
    }

    switch ( job->field_14 )
    {
    case 0:
        if ( time == 0 )
        {
            rank_800CFF1C( job, src );
        }
        fade = time;
        if ( time == 0x40 )
        {
            job->time = 1;
            job->field_14++;
        }
        break;

    case 1:
        fade = 0x40;
        if ( time == 0x40 )
        {
            job->time = 1;
            job->field_14++;
        }
        break;

    case 2:
        fade = 0x40 - ( time / 2 );
        if ( time == 0x80 )
        {
            rank_800CFF1C( job, src );
            job->time = 1;
            job->field_14 = 0;
            job->time2 = 0;
        }
        break;
    }

    for ( i = 0; i < 3; i++ )
    {
        setRGB0( &poly[ i ], fade, fade, fade );
    }

    rank_800D007C( poly, time2, job->field_18 );
}
void rank_800D03E8( Work *work, PKT_JOB *job )
{
    int time = job->time;
    int fade = time * 4 / 3;

    job->time++;
    job->time2++;

    rank_800CF3FC( ( -0x80 - fade ) & 0xFF, 0x80, fade );

    if ( time == 0x60 )
    {
        rank_800CF3A0( 0 );
        rank_800CF3A0( 1 );
        rank_800CF3A0( 2 );
        rank_800CF1D4( job );
        GCL_ExecProc( work->procs[ 0 ], NULL );
        GV_DestroyActor( work );
    }
}

void rank_800D04A8( Work *work )
{
    int time;
    int phase;

    time = work->time;
    phase = work->state;

    if ( time <= 999999 )
    {
        work->time = time + 1;
    }

    switch ( phase )
    {
    case 0:
        if ( time == 0 )
        {
            rank_800CF11C( work, 0, 1 );
        }
        if ( time == 0x1F )
        {
            work->state = 1;
            work->time = 0;
        }
        break;
    case 1:
        if ( time == 0 )
        {
            rank_800CF11C( work, 0, 1 );
            rank_800CF11C( work, 1, 1 );
        }
        if ( time == 0x5F )
        {
            work->state = 2;
            work->time = 0;
        }
        break;
    case 2:
        if ( time == 0 )
        {
            rank_800CF11C( work, 0, 1 );
            rank_800CF11C( work, 1, 1 );
            rank_800CF11C( work, 2, 1 );
        }
        break;
    case 3:
        if ( time == 0 )
        {
            work->field_28 = 0;
            GM_SetSound( 0x1FFFF0C, 0 );
            rank_800CF11C( work, 0, 0 );
            rank_800CF11C( work, 1, 0 );
            rank_800CF11C( work, 2, 0 );
            rank_800CF11C( work, 0x80, 1 );
            rank_800CF36C( 0, 1 );
        }
        break;
    }
}

void rank_800D0648( Work *work )
{
    PKT_JOB    *job;
    POLY_FT4   *ft4;
    POLY_GT4   *gt4;
    POLY_FT4   *out_ft4;
    POLY_GT4   *out_gt4;
    int         no_sort;
    int         z;
    int         zz;
    int         i;
    int         flag;

    job     = rank_dword_800E1974;
    out_ft4 = work->prim_ft4->packs[ GV_Clock ];
    out_gt4 = work->prim_gt4->packs[ GV_Clock ];
    flag    = work->flags & 0x1000000;
    no_sort = ( flag != 0 );

    if ( job == NULL )
    {
        return;
    }

    do
    {
        if ( job->id < 128 )
        {
            if ( job->gouraud == 0 )
            {
                ft4 = job->prims;
                z = 0;
                if ( job->field_13 && !no_sort )
                {
                    z = job->field_1C << 8;
                }
                for ( i = 0; i < job->n_prims; i++ )
                {
                    zz = z;
                    if ( ( LLOAD( &ft4->r0 ) & 0xFFFFFF ) == 0 )
                    {
                        zz = 0;
                    }
                    SSTOREL( zz, &ft4->tag );
                    *out_ft4++ = *ft4++;
                }
            }
            else
            {
                gt4 = job->prims;
                z = 0;
                if ( job->field_13 && !no_sort )
                {
                    z = job->field_1C << 8;
                }
                for ( i = 0; i < job->n_prims; i++ )
                {
                    SSTOREL( z, &gt4->tag );
                    *out_gt4++ = *gt4++;
                }
            }
        }
        job = job->next;
    } while ( job != NULL );
}

void rank_800D0820( Work *work )
{
    PKT_JOB *job;

    if ( work->flags & 0x10000 )
    {
        rank_800CF3C8( work );
        return;
    }

    rank_800D04A8( work );
    rank_800CF160( work );

    job = rank_dword_800E1974;
    while ( job != NULL )
    {
        if ( job->state == 1 )
        {
            job->func( work, job );

            if ( job->time >= 0x7531 )
            {
                job->time = 0x2710;
            }
            if ( job->time2 >= 0x7531 )
            {
                job->time2 = 0x2710;
            }
        }
        job = job->next;
    }

    rank_800D0648( work );
}

void rank_800D090C( Work *work )
{
    DG_PRIM *prim;

    if ( rank_dword_800E1970 > 0 )
    {
        do
        {
            rank_800CEE90( rank_dword_800E1974 );
        } while ( rank_dword_800E1970 > 0 );
    }

    prim = work->prim_ft4;
    if ( prim )
    {
        DG_DequeuePrim( prim );
        DG_FreePrim( prim );
    }

    prim = work->prim_gt4;
    if ( prim )
    {
        DG_DequeuePrim( prim );
        DG_FreePrim( prim );
    }
}

void rank_800D09AC( Work *work )
{
    int   i;
    char *str;
    int  *dst;

    if ( GCL_GetOption( 'p' ) )
    {
        i = 0;
        dst = work->procs;

        for ( ;; )
        {
            str = GCL_NextStr();

            if ( !str )
            {
                break;
            }

            if ( i == 1 )
            {
                break;
            }

            *dst++ = GCL_StrToInt( str );
            i++;
        }
    }
}

int rank_800D0A24( Work *work )
{
    PKT_JOB *job;

    job = rank_800CF1F4( 0, 3, 0, 7 );
    if ( !job )
    {
        return -1;
    }

    job->func = (PKT_JOB_FUNC)rank_800CF938;
    return 0;
}

int rank_800D0A70( Work *work )
{
    PKT_JOB *job;

    job = rank_800CF1F4( 1, 1, 0, 6 );
    if ( !job )
    {
        return -1;
    }

    job->func = (PKT_JOB_FUNC)rank_800CFD00;
    return 0;
}

int rank_800D0ABC( Work *work )
{
    PKT_JOB *job;

    job = rank_800CF1F4( 2, 3, 0, 5 );
    if ( !job )
    {
        return -1;
    }

    job->func = (PKT_JOB_FUNC)rank_800D0258;
    return 0;
}

int rank_800D0B08( Work *work )
{
    PKT_JOB *job;

    job = rank_800CF1F4( 0x80, 0, 0, 0 );
    if ( !job )
    {
        return -1;
    }

    job->func = (PKT_JOB_FUNC)rank_800D03E8;
    return 0;
}

int rank_800D0B54( Work *work )
{
    if ( rank_800D0B08( work ) < 0 )
    {
        return -1;
    }

    if ( rank_800D0ABC( work ) < 0 )
    {
        return -1;
    }

    if ( rank_800D0A70( work ) < 0 )
    {
        return -1;
    }

    if ( rank_800D0A24( work ) < 0 )
    {
        return -1;
    }

    return 0;
}

int rank_800D0BC0( Work *work )
{
    PKT_JOB *job;
    int         n_ft4, n_gt4;
    DG_PRIM    *prim;
    DG_PRIM    *prim_ft4;
    DG_PRIM    *prim_gt4;

    n_ft4 = n_gt4 = 0;
    for ( job = rank_dword_800E1974; job; job = job->next )
    {
        if ( job->id < 128 )
        {
            if ( job->gouraud == 0 )
            {
                n_ft4 += job->n_prims;
            }
            else
            {
                n_gt4 += job->n_prims;
            }
        }
    }

    prim_ft4 = prim_gt4 = NULL;
    if ( n_ft4 != 0 )
    {
        prim = DG_MakePrim( DG_PRIM_SORTONLY | DG_PRIM_POLY_FT4, n_ft4, 0, NULL, NULL );
        if ( prim != NULL )
        {
            DG_QueuePrim( prim );
            DG_GroupPrim( prim, GM_CurrentMap );
        }
        work->prim_ft4 = prim_ft4 = prim;
    }
    if ( n_gt4 != 0 )
    {
        prim = DG_MakePrim( DG_PRIM_SORTONLY | DG_PRIM_POLY_GT4, n_gt4, 0, NULL, NULL );
        if ( prim != NULL )
        {
            DG_QueuePrim( prim );
            DG_GroupPrim( prim, GM_CurrentMap );
        }
        work->prim_gt4 = prim_gt4 = prim;
    }

    if ( n_ft4 != 0 && prim_ft4 == NULL )
    {
        return -1;
    }
    if ( n_gt4 == 0 || prim_gt4 != NULL )
    {
        return 0;
    }
    return -1;
}

int rank_800D0D24( Work *work, int map )
{
    GM_CurrentMap = map;
    rank_800D09AC( work );

    if ( rank_800D0B54( work ) < 0 )
    {
        return -1;
    }

    if ( rank_800D0BC0( work ) < 0 )
    {
        return -1;
    }

    work->pad = &GV_PadData[ 2 ];
    work->state = 0;
    work->flags |= 0x100000;
    rank_800D0820( work );
    return 0;
}

void *rank_800D0DA0( int a0, int a1 )
{
    Work *work;

    rank_dword_800E1970 = 0;
    GM_GameStatus |= STATE_ALL_OFF;
    rank_dword_800E1974 = 0;

    work = GV_NewActor( 5, sizeof( Work ) );
    if ( work )
    {
        GV_SetNamedActor( work, rank_800D0820, rank_800D090C, rank_dword_800E07DC );

        if ( rank_800D0D24( work, a1 ) < 0 )
        {
            GV_DestroyActor( work );
            return 0;
        }
    }

    return work;
}
