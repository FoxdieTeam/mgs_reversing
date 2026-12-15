#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

#include "strcode.h"
#include "takabe/prim.h"

typedef struct _DrumSmkeWork {
    GV_ACT   actor;
    int      where;
    DG_PRIM *prim;
    DG_TEX  *tex;
    MATRIX   world;
    MATRIX  *parent;
    SVECTOR  offset;
    int      flag;
    int      time;
    int      fade;
    int      unk64;
    int      unk68;
    SVECTOR  verts[ 16 ];
    SVECTOR  speeds[ 16 ];
    DVECTOR  flags[ 16 ];
} DrumSmkeWork;

void s17a_800D28D0( DrumSmkeWork *work );
void s17a_800D2994( DrumSmkeWork *work, int mode );

void s17a_800D2500( DrumSmkeWork *work )
{
    GM_CurrentMap = work->where;

    if ( work->flag & 1 )
    {
        work->world = *work->parent;
    }

    if ( work->time > 0 )
    {
        s17a_800D2994( work, 1 );
    }
    else
    {
        s17a_800D2994( work, 1 );
        if ( work->fade == 0 )
        {
            GV_DestroyActor( &work->actor );
            return;
        }
        work->fade--;
    }

    work->time--;
}

void s17a_800D25DC( DrumSmkeWork *work )
{
    DG_PRIM *prim;

    prim = work->prim;
    if ( prim != NULL )
    {
        DG_DequeuePrim( prim );
        DG_FreePrim( prim );
    }
}

int s17a_800D2618( DrumSmkeWork *work, MATRIX *mat, int flag, int time )
{
    work->parent = mat;
    work->where = GM_CurrentMap;
    work->world = *mat;
    work->flag = flag;
    work->time = time;
    s17a_800D28D0( work );
    work->fade = 80;
    return 0;
}

void *s08b_bunsin2_800D594C( MATRIX *mat, int flag, int time )
{
    DrumSmkeWork *work;

    work = (DrumSmkeWork *)GV_NewActor( 5, sizeof( DrumSmkeWork ) );
    if ( work != NULL )
    {
        GV_SetNamedActor( &work->actor, s17a_800D2500, s17a_800D25DC, "drumsmke.c" );
        if ( s17a_800D2618( work, mat, flag, time ) < 0 )
        {
            GV_DestroyActor( &work->actor );
            return NULL;
        }
    }
    return (void *)work;
}

void *s17a_800D2744( MATRIX *mat, SVECTOR *offset, int flag, int time )
{
    DrumSmkeWork *work;

    work = (DrumSmkeWork *)GV_NewActor( 5, sizeof( DrumSmkeWork ) );
    if ( work != NULL )
    {
        GV_SetNamedActor( &work->actor, s17a_800D2500, s17a_800D25DC, "drumsmke.c" );
        if ( s17a_800D2618( work, mat, flag, time ) < 0 )
        {
            GV_DestroyActor( &work->actor );
            return NULL;
        }
        work->offset = *offset;
    }
    return (void *)work;
}

static void InitPacks( POLY_FT4 *packs, DG_TEX *tex, int n_packs )
{
    int x, y, w, h;

    while ( --n_packs != -1 )
    {
        setPolyFT4( packs );
        setSemiTrans( packs, 1 );

        x = tex->off_x;
        w = tex->w;
        packs->u0 = packs->u2 = x;
        packs->u1 = packs->u3 = x + ( w + 1 ) / 4 - 1;

        y = tex->off_y;
        h = tex->h;
        packs->v0 = packs->v1 = y;
        packs->v2 = packs->v3 = y + ( h + 1 ) / 4 - 1;

        packs->tpage = tex->tpage;
        packs->clut = tex->clut;

        packs->tpage = ( packs->tpage & ~0x60 ) | ( 2 << 5 );

        setRGB0( packs, 0, 0, 0 );
        packs++;
    }
}

void s17a_800D28D0( DrumSmkeWork *work )
{
    DG_TEX  *tex;
    DG_PRIM *prim;

    work->tex = tex = DG_GetTexture( PCX_SMOKE );
    work->prim = prim = Takabe_MakeIndividualRect3DPrim( 16, work->verts );

    InitPacks( prim->packs[ 0 ], tex, 16 );
    InitPacks( prim->packs[ 1 ], tex, 16 );

    prim->world = DG_ZeroMatrix;
    prim->raise = 500;
}

void s17a_800D2994( DrumSmkeWork *work, int mode )
{
    DVECTOR  *flag;
    SVECTOR  *vert;
    POLY_FT4 *packs;
    SVECTOR  *speed;
    int       i;
    int       xs, ys;
    int       x, y, w, h;
    int       shade;

    flag = work->flags;
    vert = work->verts;
    packs = work->prim->packs[ GV_Clock ];
    speed = work->speeds;

    if ( mode != 0 )
    {
        if ( work->unk64 < 0 )
        {
            work->flags[ work->unk68 ].vx = work->fade;
            work->flags[ work->unk68 ].vy = GV_RandU( 16 );

            DG_SetPos( &work->world );
            DG_PutVector( &work->offset, &work->verts[ work->unk68 ], 1 );
            work->verts[ work->unk68 ].pad = 750;

            work->speeds[ work->unk68 ].vx = GV_RandS( 8 );
            work->speeds[ work->unk68 ].vy = GV_RandS( 8 ) + 30;
            work->speeds[ work->unk68 ].vz = GV_RandS( 8 );

            work->unk64 = 12;
            work->unk68 = ( work->unk68 + 1 ) & 15;
        }
        else
        {
            work->unk64--;
        }
    }

    for ( i = 16; i > 0; i-- )
    {
        if ( flag->vx != 0 )
        {
            vert->pad += 5;

            vert->vx += speed->vx;
            vert->vy += speed->vy;
            vert->vz += speed->vz;

            xs = flag->vy & 7;
            ys = flag->vy / 8;

            x = work->tex->off_x;
            w = work->tex->w + 1;
            packs->u0 = packs->u2 = x + ( w * xs ) / 8;
            packs->u1 = packs->u3 = x + ( w * ( xs + 1 ) ) / 8 - 1;

            y = work->tex->off_y;
            h = work->tex->h + 1;
            packs->v0 = packs->v1 = y + ( h * ys ) / 4;
            packs->v2 = packs->v3 = y + ( h * ( ys + 1 ) ) / 4 - 1;

            if ( ++flag->vy >= 30 )
            {
                flag->vy = 0;
            }

            shade = MIN( flag->vx * 2, 255 );
            setRGB0( packs, shade, shade, shade );
            flag->vx--;
        }
        else
        {
            vert->pad = 0;
            setRGB0( packs, 0, 0, 0 );
        }

        vert++;
        speed++;
        flag++;
        packs++;
    }
}
