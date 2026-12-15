#include <stdio.h>

#include "game.h"
#include "menu/radio.h"
#include "pocket.h"

/* Same as in onoda/rank/rank.c, though size is different */
typedef struct _TEXT
{
    /* 0x00 */ SPRT  sprt[ 2 ];          /* per GV_Clock */
    /* 0x28 */ SPRT  outline[ 2 ][ 4 ];  /* sprt shifted by small offsets, per GV_Clock */
    /* 0xC8 */ char *string;             /* pending string, rendered then cleared */
    /* 0xCC */ short visible;
    /* 0xCE */ short unused;
    /* 0xD0 */ short x;
    /* 0xD2 */ short y;
    /* 0xD4 */ short w;
    /* 0xD6 */ short h;
    /* 0xD8 */ short font_x;
    /* 0xDA */ short font_y;
    /* 0xDC */ short clut_x;
    /* 0xDE */ short clut_y;
} TEXT;

typedef struct _TEXT_LOC
{
    int   align; /* 0: x/y is the top left corner, 1: x/y is the center */
    short x;
    short y;
    int   color;
} TEXT_LOC;

#define PKT_MAX_TEXTS 24

typedef struct PKT_FONT
{
    /* 0x0000 */ int      font_x;
    /* 0x0004 */ int      font_y;
    /* 0x0008 */ int      clut_x;
    /* 0x000C */ int      clut_y;
    /* 0x0010 */ KCB      kcb[ PKT_MAX_TEXTS ];
    /* 0x0430 */ int      n_texts;
    /* 0x0434 */ TEXT     text[ PKT_MAX_TEXTS ];
    /* 0x1934 */ DR_TPAGE tpage[ 3 ];
} PKT_FONT;

typedef struct _Work
{
    /* 0x0000 */ GV_ACT      actor;
    /* 0x0020 */ int         time;
    /* 0x0024 */ int         state;
    /* 0x0028 */ int         field_28;
    /* 0x002C */ int         field_2C;
    /* 0x0030 */ PKT_FONT    font;
    /* 0x197C */ char        pad197C[ 0x14 ];
    /* 0x1990 */ DG_PRIM    *prim_ft4;
    /* 0x1994 */ DG_PRIM    *prim_gt4;
    /* 0x1998 */ int         n_requests;
    /* 0x199C */ PKT_REQUEST requests[ PKT_MAX_REQUESTS ];
    /* 0x19BC */ GV_PAD     *pad;
    /* 0x19C0 */ u_int       flags;
    /* 0x19C4 */ int         field_19C4;
    /* 0x19C8 */ int         procs[ 4 ];
    /* 0x19D8 */ int         exit_proc;  /* not set by this file */
    /* 0x19DC */ char        pad19DC[ 0x18 ];
    /* 0x19F4 */ int         field_19F4;
    /* 0x19F8 */ int         field_19F8; /* GCL option 'f' */
    /* 0x19FC */ int         field_19FC;
} Work;

extern MenuPrim      rank_dword_800E1978;
extern Menu_Triangle rank_dword_800CB454;
extern TextConfig    rank_dword_800E1998;
extern PKT_JOB      *rank_dword_800E59F4; /* job list */
extern int           rank_dword_800E59F0; /* number of jobs */
extern char          rank_dword_800CB438[];
extern TEXT_LOC      rank_dword_800CB464[];
extern u_char        rank_dword_800E19A8[ 2 ][ 0x2000 ]; /* rank_dword_800E1978 buffers */
extern SPRT          rank_dword_800E59A8;
extern POLY_FT4      rank_dword_800E59C8;

extern const char rank_dword_800E0930[];
extern const char rank_dword_800E0938[];
extern const char rank_dword_800E0940[];
extern const char rank_dword_800E0948[];
extern const char rank_dword_800E0950[];
extern const char rank_dword_800E0958[];
extern const char rank_dword_800E0960[];
extern const char rank_dword_800E0968[];
extern const char rank_dword_800E0970[];
extern char       rank_dword_800E0978[];

void rank_800D0E4C( TextConfig *config )
{
    MenuPrim *prim;
    DR_TPAGE *tpage;

    prim = &rank_dword_800E1978;
    _NEW_PRIM( tpage, prim );
    setDrawTPage( tpage, 1, 1, ( ( config->flags >> 3 ) & 0x60 ) | 0x1F );
    addPrim( prim->ot, tpage );
}

void rank_800D0ECC( char *str, int flag )
{
    char       *p;
    MenuPrim   *prim;
    TextConfig *config;
    int         x;
    u_long     *ot;
    int         clut;
    int         c;
    int         u;
    int         v;
    int         w;
    int         idx;
    char       *tbl;
    SPRT       *sprt;
    POLY_FT4   *poly;

    p      = str;
    prim   = &rank_dword_800E1978;
    config = &rank_dword_800E1998;
    x      = config->xpos;
    ot     = prim->ot;
    clut   = config->color;

    for ( ; *p; p++ )
    {
        c = *p | 0x20;
        if ( (unsigned)( c - '0' ) < 10 )
        {
            u = ( c - '0' ) * 8;
            v = 0xF8;
            w = 9;
        }
        else if ( (unsigned)( c - 'a' ) < 26 )
        {
            if ( c == 'i' )
            {
                x += ( flag + 1 ) * 3;
                u = 0x40;
                v = 0xF2;
                w = 6;
            }
            else
            {
                u = ( c - 'a' ) * 8;
                v = 0xF2;
                w = 9;
            }
        }
        else if ( c == ' ' )
        {
            x += ( flag + 1 ) * 9;
            continue;
        }
        else
        {
            idx = 0;
            for ( tbl = rank_dword_800CB438; ; tbl += 2, idx += 8 )
            {
                if ( *tbl == c )
                {
                    if ( c == '!' || c == ':' || c == '[' || c == ']' )
                    {
                        x += ( flag + 1 ) * 3;
                        u = idx + 0x50;
                        v = 0xF8;
                        w = 6;
                    }
                    else
                    {
                        u = idx + 0x50;
                        v = 0xF8;
                        w = 9;
                    }
                    break;
                }
            }
        }

        if ( flag == 0 )
        {
            _NEW_PRIM( sprt, prim );
            *sprt = rank_dword_800E59A8;
            LSTORE( clut, &sprt->r0 );
            sprt->x0 = x;
            sprt->y0 = config->ypos;
            sprt->u0 = u;
            sprt->v0 = v;
            x += w;
            addPrim( ot, sprt );
        }
        else
        {
            _NEW_PRIM( poly, prim );
            *poly = rank_dword_800E59C8;
            LSTORE( clut, &poly->r0 );
            poly->x0 = x;
            poly->y0 = config->ypos;
            poly->x1 = x + 17;
            poly->y1 = config->ypos;
            poly->x2 = x;
            poly->y2 = config->ypos + 12;
            poly->x3 = x + 17;
            poly->y3 = config->ypos + 12;
            poly->u0 = u;
            poly->v0 = v;
            poly->u1 = u + 7;
            poly->v1 = v;
            poly->u2 = u;
            poly->v2 = v + 5;
            poly->u3 = u + 7;
            poly->v3 = v + 5;
            poly->tpage = ( ( config->flags >> 3 ) & 0x60 ) | 0x1F;
            x += w * 2;
            addPrim( ot, poly );
        }
    }
}

void rank_800D11EC( void )
{
    menu_draw_triangle( &rank_dword_800E1978, &rank_dword_800CB454 );
}

void rank_800D1218( int x, int y, int flags )
{
    TextConfig *config;

    config = &rank_dword_800E1998;
    config->xpos = x;
    config->ypos = y;
    config->flags = flags;
}

void rank_800D1230( char *fmt, int flag )
{
    char        buf[ 64 ];
    TextConfig *config;

    sprintf( buf, fmt );
    config = &rank_dword_800E1998;
    rank_800D0ECC( buf, flag );
    if ( flag == 0 )
    {
        rank_800D0E4C( config );
    }
}

void rank_800D128C( int r, int g, int b, int a3 )
{
    TextConfig *config;
    int         packed;
    int         code;

    config = &rank_dword_800E1998;

    if ( a3 == 0 )
    {
        packed = r | ( g << 8 ) | ( b << 16 );
        code = 0x64000000;
    }
    else
    {
        packed = r | ( g << 8 ) | ( b << 16 );
        code = 0x2C000000;
    }

    config->color = packed | code;
}

void rank_800D12D0( void )
{
    RECT      rect; /* set up but never used */
    SPRT     *sprt;
    POLY_FT4 *poly;
    MenuPrim *prim;

    rect.x = 976;
    rect.y = 511;
    rect.w = 16;
    rect.h = 1;

    sprt = &rank_dword_800E59A8;
    sprt->v0 = 0xF2;
    sprt->w = 8;
    sprt->h = 6;
    setlen( sprt, 4 );
    LSTORE( 0x80808080, &sprt->r0 );
    sprt->u0 = 0;
    setcode( sprt, 0x64 );
    sprt->clut = 0x7FFD;

    poly = &rank_dword_800E59C8;
    setlen( poly, 9 );
    LSTORE( 0x80808080, &poly->r0 );
    setcode( poly, 0x2C );
    poly->clut = 0x7FFD;

    prim = &rank_dword_800E1978;
    prim->buf[ 0 ] = rank_dword_800E19A8[ 0 ];
    prim->buf[ 1 ] = rank_dword_800E19A8[ 1 ];
}

void rank_800D1380( void )
{
    MenuPrim *prim;

    prim = &rank_dword_800E1978;
    prim->ot = DG_Chanl( 1 )->ot[ GV_Clock ];
    prim->next = prim->buf[ GV_Clock ];
}

void rank_800D13B8( PKT_FONT *font, int index )
{
    RECT rect;
    KCB *kcb;

    kcb = &font->kcb[ index ];

    if ( font->font_y + 21 >= 512 )
    {
        font->font_y = 256;
        font->font_x = 896;
        font->clut_y = 276;
        font->clut_x = font->font_x;
    }

    rect.x = font->font_x;
    rect.y = font->font_y;
    rect.w = 64;
    rect.h = 21;

    font->text[ index ].font_x = font->font_x;
    font->text[ index ].font_y = font->font_y;
    font->font_y += 21;

    font_init_kcb( kcb, &rect, font->clut_x, font->clut_y );

    font->text[ index ].clut_x = font->clut_x;
    font->text[ index ].clut_y = font->clut_y;
    font->clut_y += 21;

    font_set_kcb( kcb, -1, -1, 0, 6, 2, 0 );
    font_set_buffer( kcb, GV_AllocMemory( GV_NORMAL_MEMORY, font_get_buffer_size( kcb ) ) );
    font_set_color( kcb, 0, rank_dword_800CB464[ index ].color, 0 );
    font_clut_update( kcb );
}

void rank_800D152C( PKT_FONT *font, int index )
{
    char     *string;
    KCB      *kcb;
    TEXT_LOC *loc;

    string = font->text[ index ].string;
    if ( string == NULL )
    {
        return;
    }

    kcb = &font->kcb[ index ];
    font_print_string( kcb, string );
    font_update( kcb );
    font_clut_update( kcb );

    font->text[ index ].w = kcb->max_width;
    font->text[ index ].h = kcb->max_height - 1;

    loc = &rank_dword_800CB464[ index ];
    if ( loc->align == 0 )
    {
        font->text[ index ].x = loc->x;
        font->text[ index ].y = loc->y;
    }
    else if ( loc->align == 1 )
    {
        font->text[ index ].x = loc->x - kcb->max_width / 2;
        font->text[ index ].y = loc->y - kcb->max_height / 2;
    }

    font->text[ index ].string = NULL;
    font->text[ index ].visible = 1;
}

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800D1670.s")
void rank_800D1670( PKT_FONT *font, u_long *ot );

void rank_800D1988( PKT_FONT *font, int index, int color )
{
    KCB *kcb;

    kcb = &font->kcb[ index ];
    font_set_color( kcb, 0, color, 0 );
    font_clut_update( kcb );
}

void *rank_800D19D8( KCB *kcb )
{
    return kcb->cbuffer;
}

void rank_800D19E4( PKT_FONT *font )
{
    int i;

    for ( i = 0; i < font->n_texts; i++ )
    {
        rank_800D1988( font, i, 0 );
    }
}

void rank_800D1A40( Work *work, int index )
{
    rank_800D1988( &work->font, index, 0x6739 );
}

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800D1A64.s")
#pragma INCLUDE_ASM("asm/overlays/rank/rank_800D1AF4.s")
PKT_JOB *rank_800D1AF4( int id );

void rank_800D1B78( PKT_JOB *job )
{
    PKT_JOB *next;

    if ( job == rank_dword_800E59F4 )
    {
        next = job->next;
        rank_dword_800E59F4 = next;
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
    rank_dword_800E59F0--;
}

void *rank_800D1C10( int count, int flag )
{
    int size;

    size = sizeof( POLY_GT4 );
    if ( flag == 0 )
    {
        size = sizeof( POLY_FT4 );
    }

    return GV_Malloc( count * size );
}

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800D1C44.s")
#pragma INCLUDE_ASM("asm/overlays/rank/rank_800D1E00.s")
void rank_800D1FC0( Work *work, int id, int state )
{
    if ( work->n_requests != PKT_MAX_REQUESTS )
    {
        work->requests[ work->n_requests ].id = id;
        work->requests[ work->n_requests ].state = state;
        work->n_requests++;
    }
}

void rank_800D2004( Work *work )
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
            for ( job = rank_dword_800E59F4; job; job = job->next )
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

int rank_800D2078( int proc_id, long *argv, int argc )
{
    GCL_ARGS  args;
    GCL_ARGS *pArgs;

    pArgs = NULL;
    if ( argc )
    {
        pArgs = &args;
        args.argc = argc;
        args.argv = argv;
    }

    return GCL_ExecProc( proc_id, pArgs );
}

PKT_JOB *rank_800D20B0( int id, int count, int flag, int a3 )
{
    PKT_JOB *job;
    void    *buf;

    job = rank_800D1AF4( id );
    if ( !job )
    {
        return 0;
    }

    job->n_prims = count;
    job->gouraud = flag;
    job->field_1C = a3;

    if ( count > 0 )
    {
        buf = rank_800D1C10( count, flag );
        if ( !buf )
        {
            return 0;
        }

        job->prims = buf;
    }

    job->id = id;
    return job;
}

PKT_JOB *rank_800D2144( int id )
{
    PKT_JOB *job;

    for ( job = rank_dword_800E59F4; job; job = job->next )
    {
        if ( job->id == id )
        {
            return job;
        }
    }

    return 0;
}

void rank_800D2188( int id, int mask )
{
    rank_800D2144( id )->flags |= mask;
}

/* Set the color of a POLY_FT4, keeping its semi-transparency bit */
void rank_800D21BC( POLY_FT4 *poly, unsigned int color )
{
    unsigned int code;

    code = poly->code;
    code &= 2;
    code |= 0x2C;
    code <<= 24;
    color |= code;
    LSTORE( color, &poly->r0 );
}

void rank_800D21DC( Work *work )
{
    long argv[ 1 ];

    argv[ 0 ] = 0;
    rank_800D2078( work->exit_proc, argv, 1 );
    GV_DestroyActor( work );
}

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800D2218.s")
void rank_800D2218( POLY_FT4 *poly, int tex_id, int abe, int rot );

void rank_800D23F0( void )
{
    /* do nothing */
}

void rank_800D23F8( Work *work )
{
    if ( work->state == 0 )
    {
        rank_800D2188( 0, 4 );
    }
}

void rank_800D2428( Work *work )
{
    if ( work->state == 0 )
    {
        rank_800D2188( 0, 1 );
    }
}

void rank_800D2458( Work *work, int status, int press )
{
    if ( work->state != 0 )
    {
        return;
    }
    if ( press & PAD_UP )
    {
        work->field_28 = 0;
        work->field_2C = 4;
        return;
    }
    if ( press & PAD_DOWN )
    {
        work->field_28 = 1;
        work->field_2C = 4;
        return;
    }
    if ( press & PAD_LEFT )
    {
        work->field_28 = 2;
        work->field_2C = 4;
        return;
    }
    if ( press & PAD_RIGHT )
    {
        work->field_28 = 3;
        work->field_2C = 4;
        return;
    }
    if ( status & PAD_UP )
    {
        if ( work->field_28 == 0 )
        {
            work->field_2C += 1;
            return;
        }
    }
    if ( status & PAD_DOWN )
    {
        if ( work->field_28 == 1 )
        {
            work->field_2C += 1;
            return;
        }
    }
    if ( status & PAD_LEFT )
    {
        if ( work->field_28 == 2 )
        {
            work->field_2C += 1;
            return;
        }
    }
    if ( status & PAD_RIGHT )
    {
        if ( work->field_28 == 3 )
        {
            work->field_2C += 1;
            return;
        }
    }
    work->field_28 = -1;
    work->field_2C = 0;
}

void rank_800D2544( Work *work )
{
    if ( work->state == 0 )
    {
        rank_800D2188( 0, 2 );
    }
}

void rank_800D2574( Work *work )
{
    int status;
    int press;

    if ( work->flags & 0x1000 )
    {
        return;
    }

    status = work->pad->status;
    press = work->pad->press;

    if ( status != 0 )
    {
        rank_800D23F0();
    }
    if ( press & PAD_START )
    {
        rank_800D23F8( work );
        return;
    }
    if ( status & PAD_UDLR )
    {
        rank_800D2458( work, status, press );
        return;
    }
    if ( press & PAD_CIRCLE )
    {
        rank_800D2428( work );
        return;
    }
    if ( press & PAD_CROSS )
    {
        rank_800D2544( work );
    }
}

void rank_800D263C( void )
{
    /* do nothing */
}

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800D2644.s")

void rank_800D2830( int arg0 )
{
    PKT_JOB *job;

    job = rank_800D2144( 1 );
    job->field_13 = 1;
    job->field_1C = arg0;
}

void rank_800D2864( void )
{
    PKT_JOB *job;

    job = rank_800D2144( 1 );
    job->field_13 = 0;
}

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800D2888.s")
#pragma INCLUDE_ASM("asm/overlays/rank/rank_800D28D4.s")
#pragma INCLUDE_ASM("asm/overlays/rank/rank_800D3678.s")

void rank_800D369C( Work *work )
{
    int time;
    int state;

    time = work->time;
    state = work->state;

    if ( time <= 999999 )
    {
        work->time = time + 1;
    }

    if ( state == 0 && time == 0 )
    {
        rank_800D1FC0( work, 0, 1 );
        rank_800D1FC0( work, 1, 1 );
    }
}

void rank_800D3708( Work *work )
{
    PKT_JOB  *job;
    POLY_FT4 *ft4;
    POLY_GT4 *gt4;
    POLY_FT4 *out_ft4;
    POLY_GT4 *out_gt4;
    int       no_sort;
    int       z;
    int       zz;
    int       i;
    int       flag;

    job     = rank_dword_800E59F4;
    out_ft4 = work->prim_ft4->packs[ GV_Clock ];
    out_gt4 = work->prim_gt4->packs[ GV_Clock ];
    flag    = work->flags & 0x100;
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

void rank_800D38D8( Work *work )
{
    PKT_FONT *font;
    PKT_JOB  *job;

    if ( work->flags & 1 )
    {
        rank_800D21DC( work );
        return;
    }

    font = &work->font;
    rank_800D1380();
    rank_800D19E4( font );
    rank_800D2574( work );
    rank_800D369C( work );
    rank_800D2004( work );

    job = rank_dword_800E59F4;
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

    rank_800D3708( work );

    if ( work->flags & 0x10100 )
    {
        rank_800D19E4( font );
    }

    rank_800D1670( font, (u_long *)DG_ChanlOTag( 1 ) );
}

void rank_800D3A28( Work *work )
{
    DG_PRIM *prim;
    int      i;

    if ( rank_dword_800E59F0 > 0 )
    {
        do
        {
            rank_800D1B78( rank_dword_800E59F4 );
        } while ( rank_dword_800E59F0 > 0 );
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

    for ( i = 0; i < work->font.n_texts; i++ )
    {
        GV_FreeMemory( 2, rank_800D19D8( &work->font.kcb[ i ] ) );
    }
}

void rank_800D3B04( Work *work )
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

            if ( i == 4 )
            {
                break;
            }

            *dst++ = GCL_StrToInt( str );
            i++;
        }
    }
}

int rank_800D3B7C( Work *work )
{
    PKT_FONT *font;
    TEXT     *text;
    int       i;
    char     *str;

    i = 0;
    font = &work->font;
    font->font_x = 0x340;
    font->font_y = 0x100;
    font->clut_x = 0x340;
    font->clut_y = 0x114;

    GCL_GetOption( 't' );

    text = font->text;
    do
    {
        str = GCL_NextStr();
        if ( str == NULL )
        {
            break;
        }
        text->string = GCL_GetString( str );
        text->visible = 0;
        rank_800D13B8( font, i );
        rank_800D152C( font, i );
        rank_800D1988( font, i, 0 );
        i++;
        text++;
    } while ( i != PKT_MAX_TEXTS );

    font->n_texts = i;
    return 0;
}

void rank_800D28D4( void *work, PKT_JOB *job );

int rank_800D3C44( Work *work )
{
    PKT_JOB *job;

    job = rank_800D20B0( 0, 4, 0, 2 );
    if ( !job )
    {
        return -1;
    }

    job->func = rank_800D28D4;
    work->field_28 = -1;
    work->field_2C = 0;
    return 0;
}

int rank_800D3CA4( Work *work )
{
    PKT_JOB  *job;
    POLY_FT4 *prims;

    job = rank_800D20B0( 1, 9, 0, 2 );
    if ( job == NULL )
    {
        return -1;
    }

    prims = job->prims;
    job->func = (PKT_JOB_FUNC)rank_800D263C;

    rank_800D2218( &prims[ 0 ], GV_StrCode( rank_dword_800E0930 ), 1, 0 );
    rank_800D2218( &prims[ 1 ], GV_StrCode( rank_dword_800E0938 ), 1, 0 );
    rank_800D2218( &prims[ 2 ], GV_StrCode( rank_dword_800E0940 ), 1, 0 );
    rank_800D2218( &prims[ 3 ], GV_StrCode( rank_dword_800E0948 ), 1, 0 );
    rank_800D2218( &prims[ 4 ], GV_StrCode( rank_dword_800E0950 ), 1, 2 );
    rank_800D2218( &prims[ 5 ], GV_StrCode( rank_dword_800E0958 ), 1, 2 );
    rank_800D2218( &prims[ 6 ], GV_StrCode( rank_dword_800E0960 ), 1, 1 );
    rank_800D2218( &prims[ 7 ], GV_StrCode( rank_dword_800E0968 ), 1, 1 );
    rank_800D2218( &prims[ 8 ], GV_StrCode( rank_dword_800E0970 ), 1, 3 );
    return 0;
}

int rank_800D3E18( Work *work )
{
    PKT_JOB *job;
    int      n_ft4, n_gt4;
    DG_PRIM *prim;
    DG_PRIM *prim_ft4;
    DG_PRIM *prim_gt4;

    n_ft4 = n_gt4 = 0;
    for ( job = rank_dword_800E59F4; job; job = job->next )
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
    if ( n_gt4 != 0 && prim_gt4 == NULL )
    {
        return -1;
    }
    printf( rank_dword_800E0978, n_ft4, n_gt4 );
    return 0;
}

int rank_800D3F94( Work *work, int map )
{
    GM_CurrentMap = map;
    rank_800D3B04( work );

    if ( rank_800D3B7C( work ) < 0 )
    {
        return -1;
    }
    if ( rank_800D3C44( work ) < 0 )
    {
        return -1;
    }
    if ( rank_800D3CA4( work ) < 0 )
    {
        return -1;
    }
    if ( rank_800D3E18( work ) < 0 )
    {
        return -1;
    }

    work->pad = &GV_PadData[ 2 ];
    if ( GCL_GetOption( 'f' ) )
    {
        work->field_19F8 = GCL_GetNextInt();
    }
    rank_800D12D0();
    work->state = 0;
    rank_800D38D8( work );
    return 0;
}

extern const char rank_dword_800E098C[];

void *rank_800D4084( int a0, int a1 )
{
    Work *work;

    rank_dword_800E59F0 = 0;
    GM_GameStatus |= STATE_ALL_OFF;
    rank_dword_800E59F4 = 0;

    work = GV_NewActor( 6, sizeof( Work ) );
    if ( work )
    {
        GV_SetNamedActor( work, rank_800D38D8, rank_800D3A28, rank_dword_800E098C );

        if ( rank_800D3F94( work, a1 ) < 0 )
        {
            GV_DestroyActor( work );
            return 0;
        }
    }

    return work;
}
