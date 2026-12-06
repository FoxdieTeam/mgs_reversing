#include "telop.h"

#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game/game.h"
#include "takabe/thing.h"

/*---------------------------------------------------------------------------*/

typedef struct {
    DR_TPAGE    tpage1;
    SPRT        sprt1;
    DR_TPAGE    tpage2;
    SPRT        sprt2;
} PRIM_WORK;

typedef struct {
    PRIM_WORK   prims[2];
    int         state;
    int         timer;
    int         reload;
    int         visible;
    int         shade;
} TelopSub;

typedef struct {
    GV_ACT      actor;
    TelopSub    *sub;
} Work_P;

typedef struct {
    GV_ACT      actor;
    TelopSub    *sub;
    int         count;
} Work_S;

/*---------------------------------------------------------------------------*/

static void InitTelop( TelopSub *sub, int x, int y, DG_TEX *tex1, DG_TEX *tex2 )
{
    SPRT    *sprt;
    int     tpage;

    sprt = &sub->prims[0].sprt1;
    SetSprt( sprt );
    SetSemiTrans( sprt, 1 );
    setRGB0( sprt, 0, 0, 0 );
    setXY0( sprt, x, y );
    setUV0( sprt, tex2->off_x, tex2->off_y );
    setWH( sprt, tex2->w + 1, tex2->h + 1 );
    sprt->clut = tex2->clut;

    sub->prims[0].sprt2 = sub->prims[0].sprt1;

    sprt = &sub->prims[0].sprt2;
    setUV0( sprt, tex1->off_x, tex1->off_y );
    setWH( sprt, tex1->w + 1, tex1->h + 1 );
    sprt->clut = tex1->clut;

    tpage = tex1->tpage & ~0x60;
    SetDrawTPage( &sub->prims[0].tpage2, 0, 1, tpage | 0x20 );

    tpage = tex2->tpage & ~0x60;
    SetDrawTPage( &sub->prims[0].tpage1, 0, 1, tpage | 0x40 );

    MargePrim( &sub->prims[0].tpage1, &sub->prims[0].sprt1 );
    MargePrim( &sub->prims[0].tpage2, &sub->prims[0].sprt2 );
    MargePrim( &sub->prims[0].tpage1, &sub->prims[0].tpage2 );

    sub->prims[1] = sub->prims[0];

    sub->state = 0;
    sub->shade = 0;
    sub->visible = 0;
}

static void DrawTelop( u_long *ot, TelopSub *sub )
{
    int         shade;
    PRIM_WORK   *prims;

    shade = 0;

    if ( GV_PauseLevel == 0 ) {
        switch ( sub->state ) {
        case 0:
            sub->timer -= GV_PassageTime;
            if ( sub->timer <= 0 ) {
                shade = 0;
                sub->timer = 16;
                sub->shade = 0;
                sub->visible = 1;
                sub->state++;
            }
            break;

        case 1:
            sub->timer--;

            shade = sub->shade;
            shade = MIN( shade + 8, 128 );
            sub->shade = shade;
            shade = (shade | (shade << 8) | (shade << 16));

            if ( sub->timer <= 0 ) {
                sub->timer = sub->reload * 2;
                sub->state++;
            }
            break;

        case 2:
            shade = COLOR_GRAY;
            sub->timer -= GV_PassageTime;

            if ( sub->timer <= 0 ) {
                sub->timer = 16;
                sub->shade = 128;
                sub->state++;
            }
            break;

        case 3:
            sub->timer--;

            shade = sub->shade;
            shade = MAX( shade - 8, 0 );
            sub->shade = shade;
            shade = (shade | (shade << 8) | (shade << 16));

            if ( sub->timer <= 0 ) {
                sub->visible = 0;
                sub->state++;
            }
            break;

        case 4:
            break;
        }
    } else {
        shade = sub->shade;
        shade = MAKE_RGB( shade, shade, shade );
    }

    if ( sub->visible != 0 ) {
        prims = &sub->prims[GV_Clock];
        shade |= LLOAD( &prims->sprt1.r0 ) & RGBA_A_MASK;
        LSTORE( shade, &prims->sprt1.r0 );
        LSTORE( shade, &prims->sprt2.r0 );
        addPrim( ot, &prims->tpage1 );
    }
}

/*---------------------------------------------------------------------------*/

static void Act_S( Work_S *work )
{
    TelopSub    *sub;
    u_long      *ot;
    int         found;
    int         i;

    sub = work->sub;
    ot = DG_ChanlOTag( 1 );

    found = 0;
    for ( i = work->count; i > 0; i--, sub++ ) {
        DrawTelop( ot, sub );

        if ( sub->state == 4 ) {
            found++;
        }
    }

    if ( found == work->count ) {
        GV_DestroyActor( &work->actor );
    }
}

static void Die_S( Work_S *work )
{
    if ( work->sub ) {
        GV_DelayedFree( work->sub );
    }
}

static int GetResources_S( Work_S *work, int name, int where )
{
    TelopSub    *sub;
    int         i;
    int         x, y;
    DG_TEX      *tex;

    work->count = THING_Gcl_GetIntDefault( 'n', 1 );
    sub = GV_Malloc( sizeof( TelopSub ) * work->count );
    work->sub = sub;
    if ( sub == NULL || !GCL_GetOption( 'd' ) ) {
        return -1;
    }

    for ( i = work->count; i > 0; i--, sub++ ) {
        x = GCL_StrToInt( GCL_NextStr() );
        y = GCL_StrToInt( GCL_NextStr() );

        sub->timer = GCL_StrToInt( GCL_NextStr() ) * 2;
        sub->reload = GCL_StrToInt( GCL_NextStr() ) - 16;

        tex = DG_GetTexture( GCL_StrToInt( GCL_NextStr() ) );
        InitTelop( sub, x, y, tex, tex );
    }

    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewTelopSet( int name, int where )
{
    Work_S *work;

    work = GV_NewActor( GV_ACTOR_PREV2, sizeof( Work_S ) );
    if ( work != NULL ) {
        GV_SetNamedActor( &work->actor, Act_S, Die_S, "telop.c" );
        if ( GetResources_S( work, name, where ) < 0 ) {
            GV_DestroyActor( &work->actor );
            return NULL;
        }
    }
    return (void *)work;
}

/*---------------------------------------------------------------------------*/

static void Act_P( Work_P *work )
{
    TelopSub *sub;

    sub = work->sub;
    DrawTelop( DG_ChanlOTag( 1 ), sub );

    if ( sub->state == 4 ) {
        GV_DestroyActor( &work->actor );
    }
}

static void Die_P( Work_P *work )
{
    if ( work->sub ) {
        GV_DelayedFree( work->sub );
    }
}

/*---------------------------------------------------------------------------*/

void *NewTelop2( int x, int y, int timer, int reload, int tex1, int tex2 )
{
    Work_P      *work;
    TelopSub    *sub;
    DG_TEX      *texp1;
    DG_TEX      *texp2;

    work = GV_NewActor( GV_ACTOR_PREV2, sizeof( Work_P ) );
    if ( work != NULL ) {
        GV_SetNamedActor( &work->actor, Act_P, Die_P, "telop.c" );

        work->sub = GV_Malloc( sizeof( TelopSub ) );
        sub = work->sub;
        if ( sub == NULL ) {
            GV_DestroyActor( &work->actor );
            return NULL;
        }

        sub->timer = timer * 2;
        sub->reload = reload - 16;

        if ( ( tex1 & 0xFFFF0000 ) == 0 ) {
            texp1 = DG_GetTexture( tex1 );
            texp2 = DG_GetTexture( tex2 );
        } else {
            texp1 = (DG_TEX *)tex1;
            texp2 = (DG_TEX *)tex2;
        }

        InitTelop( sub, x, y, texp1, texp2 );
    }
    return (void *)work;
}

void *NewTelop( int x, int y, int timer, int reload, int tex )
{
    return NewTelop2( x, y, timer, reload, tex, tex );
}
