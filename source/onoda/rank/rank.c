#include <stdio.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

#define N_TEXT 1

typedef struct _TEXT {
    SPRT  sprt[ 2 ];
    SPRT  outline[ 2 ][ 4 ];
    char *string;
    short visible;
    short unused;
    short x;
    short y;
    short w;
    short h;
    short font_x;
    short font_y;
    short clut_x;
    short clut_y;
} TEXT;

typedef struct _TEXT_LOC {
    int   num;
    short x;
    short y;
    int   color;
} TEXT_LOC;

typedef struct _Work {
    GV_ACT   actor;
    GV_PAD  *pad;
    DG_PRIM *prim;
    DG_PRIM *prim_cur;
    POLY_FT4 pol[ 16 ];
    POLY_FT4 pol_cur[ 9 ];
    int      end_proc;
    int      time_proc;
    int      z[ 16 ];
    int      z_cur[ 9 ];
    int      time;
    int      state;
    int      play_hours;
    int      play_minutes;
    int      play_seconds;
    int      player_rank;
    int      mc_no;
    int      radar_used;
    int      stealth_used;
    int      bandana_used;
    int      spe_no;
    int      camera_unlocked;
    int      stealth_unlocked;
    int      bandana_unlocked;
    KCB      kcb[ N_TEXT ];
    char     unused[ 20 ];
    DR_TPAGE tpage;
    TEXT     text[ N_TEXT ];
    int      font_x;
    int      font_y;
    int      clut_x;
    int      clut_y;
    int      select;
    int      count;
    int      mode;
} Work;

// Define the ranks one single time, then auto generate the enum,
//   width array and texture_id array from that list.
#if 0
/* Japanese version. */
#define RANK_LIST(rank) \
    rank(BIGBOSS,         80, 0x3c11) /*GV_StrCode("rank_big")      */ \
    rank(FOX,             44, 0x4ce2) /*GV_StrCode("rank_fox")      */ \
    rank(FALCON,          72, 0xbebf) /*GV_StrCode("rank_condor")   */ \
    rank(CHICKEN,         76, 0x3875) /*GV_StrCode("rank_chicken")  */ \
    rank(TURTLE,          72, 0x20b5) /*GV_StrCode("rank_turtle")   */ \
    rank(PIG,             40, 0x7411) /*GV_StrCode("rank_pig")      */ \
    rank(HIPPOPOTAMUS,   120, 0x83b9) /*GV_StrCode("rank_hipo")     */ \
    rank(LEOPARD,         80, 0xcc73) /*GV_StrCode("rank_leopard")  */ \
    rank(GRIZZLY,         76, 0x096d) /*GV_StrCode("rank_grizzly")  */ \
    rank(JACKAL,          72, 0x6614) /*GV_StrCode("rank_jackal")   */ \
    rank(TARANTULA,       96, 0x63f1) /*GV_StrCode("rank_tara")     */ \
    rank(GAZELLE,         80, 0x305e) /*GV_StrCode("rank_gazelle")  */ \
    rank(JAWS,            52, 0x649e) /*GV_StrCode("rank_jaws")     */
#else
#define RANK_LIST(rank) \
    rank(HOUND,           48, 0x68dd) /*GV_StrCode("hound")         */ \
    rank(DOBERMAN,        76, 0x4e55) /*GV_StrCode("doberman")      */ \
    rank(FOX,             28, 0xa659) /*GV_StrCode("fox")           */ \
    rank(BIGBOSS,         68, 0x238f) /*GV_StrCode("bigboss")       */ \
    rank(PIGEON,          52, 0x0914) /*GV_StrCode("pigeon")        */ \
    rank(FALCON,          56, 0x6c96) /*GV_StrCode("falcon")        */ \
    rank(HAWK,            40, 0x9380) /*GV_StrCode("hawk")          */ \
    rank(EAGLE,           48, 0x3067) /*GV_StrCode("eagle")         */ \
    rank(PIRANHA,         60, 0x1ed0) /*GV_StrCode("piranha")       */ \
    rank(SHARK,           48, 0x9a10) /*GV_StrCode("shark")         */ \
    rank(JAWS,            40, 0x9389) /*GV_StrCode("jaws")          */ \
    rank(ORCA,            40, 0x54fa) /*GV_StrCode("orca")          */ \
    rank(PIG,             24, 0xcd88) /*GV_StrCode("pig")           */ \
    rank(ELEPHANT,        76, 0x66ad) /*GV_StrCode("elephant")      */ \
    rank(MAMMOTH,         64, 0x540c) /*GV_StrCode("mammoth")       */ \
    rank(WHALE,           48, 0x998a) /*GV_StrCode("whale")         */ \
    rank(CAT,             28, 0x9895) /*GV_StrCode("cat")           */ \
    rank(DEER,            40, 0xa145) /*GV_StrCode("deer")          */ \
    rank(ZEBRA,           48, 0x1e75) /*GV_StrCode("zebra")         */ \
    rank(HIPPOPOTAMUS,   104, 0xd1cc) /*GV_StrCode("hippopotamus")  */ \
    rank(KOALA,           48, 0x18ca) /*GV_StrCode("koala")         */ \
    rank(CAPYBARA,        76, 0xbc94) /*GV_StrCode("capibara")      */ \
    rank(SLOTH,           48, 0xd24f) /*GV_StrCode("sloth")         */ \
    rank(GIANTPANDA,      96, 0x0044) /*GV_StrCode("giantpanda")    */ \
    rank(CHICKEN,         60, 0xcfea) /*GV_StrCode("chicken")       */ \
    rank(MOUSE,           48, 0x69ce) /*GV_StrCode("mouse")         */ \
    rank(RABBIT,          52, 0x7fd7) /*GV_StrCode("rabbit")        */ \
    rank(OSTRICH,         60, 0x5e5f) /*GV_StrCode("ostrich")       */ \
    rank(PUMA,            40, 0xe23a) /*GV_StrCode("puma")          */ \
    rank(LEOPARD,         64, 0x63e9) /*GV_StrCode("leopard")       */ \
    rank(PANTHER,         64, 0x764a) /*GV_StrCode("panther")       */ \
    rank(JAGUAR,          56, 0x3ad8) /*GV_StrCode("jaguar")        */ \
    rank(COMODODRAGON,   116, 0xff26) /*GV_StrCode("comododragon")  */ \
    rank(IGUANA,          52, 0xeacd) /*GV_StrCode("iguana")        */ \
    rank(ALLIGATOR,       80, 0x9b70) /*GV_StrCode("alligator")     */ \
    rank(CROCODILE,       80, 0xa5b5) /*GV_StrCode("crocodile")     */ \
    rank(MONGOOSE,        76, 0xf0f2) /*GV_StrCode("mongoose")      */ \
    rank(HYENA,           48, 0x28df) /*GV_StrCode("hyena")         */ \
    rank(JACKAL,          56, 0x12d0) /*GV_StrCode("jackal")        */ \
    rank(TASMANIANDEVIL, 120, 0xe58f) /*GV_StrCode("tasmaniandevil")*/ \
    rank(SPIDER,          52, 0x0a49) /*GV_StrCode("spider")        */ \
    rank(TARANTULA,       84, 0xa222) /*GV_StrCode("tarantula")     */ \
    rank(CENTIPEDE,       80, 0x6b2b) /*GV_StrCode("blackwidow")    */ \
    rank(SCORPION,        68, 0x5b59) /*GV_StrCode("scorpion")      */ \
    rank(FLYINGSQUIRREL, 120, 0x2f91) /*GV_StrCode("flyingsquirrel")*/ \
    rank(BAT,             28, 0x9495) /*GV_StrCode("bat")           */ \
    rank(FLYINGFOX,       84, 0xa8ec) /*GV_StrCode("flyingfox")     */ \
    rank(NIGHTOWL,        76, 0x7321) /*GV_StrCode("nightawol")     */ \
/*  rank(HUSKIE,          52, 0x1111) /*GV_StrCode("huskie")        */ \
/*  rank(THELEGEND,       92, 0x00aa) /*GV_StrCode("legend")        */ \
/*  rank(THEHERO,         72, 0x7952) /*GV_StrCode("thehero")       */ \
/*  rank(THESOLDIER,      96, 0x415a) /*GV_StrCode("thesoldier")    */
#endif

#define RANK_ENUM(name, width, id)    RANK_##name,
#define RANK_WIDTH(name, width, id)   (width)/2,
#define RANK_TEXTURE(name, width, id) (id),

enum {
    RANK_LIST(RANK_ENUM)
};

/*---------------------------------------------------------------------------*/

static TEXT_LOC textloc[] = {
    {1, 160, 200, 0x6739}
};

static u_char rank_width[] = {
    RANK_LIST(RANK_WIDTH)
};

static int rank_tex[] = {
    RANK_LIST(RANK_TEXTURE)
};

/*---------------------------------------------------------------------------*/

static void init_font( Work *work, int index )
{
    RECT rect;
    KCB *kcb;

    kcb = &work->kcb[ index ];

    if ( work->font_y + 21 >= 512 )
    {
        work->font_y = 256;
        work->font_x = 960;
        work->clut_y = 276;
        work->clut_x = work->font_x;
    }

    rect.x = work->font_x;
    rect.y = work->font_y;
    rect.w = 64;
    rect.h = 21;

    work->text[ index ].font_x = work->font_x;
    work->text[ index ].font_y = work->font_y;
    work->font_y += 21;

    font_init_kcb( kcb, &rect, work->clut_x, work->clut_y );

    work->text[ index ].clut_x = work->clut_x;
    work->text[ index ].clut_y = work->clut_y;
    work->clut_y += 21;

    font_set_kcb( kcb, -1, -1, 0, 6, 2, 0 );
    font_set_buffer( kcb, GV_AllocMemory( GV_NORMAL_MEMORY, font_get_buffer_size( kcb ) ) );
    font_set_color( kcb, 0, textloc[ index ].color, 0 );
    font_clut_update( kcb );
}

static void init_text( Work *work, int index )
{
    char     *string;
    KCB      *kcb;
    TEXT_LOC *loc;

    string = work->text[ index ].string;
    if ( string == NULL )
    {
        return;
    }

    kcb = &work->kcb[ index ];
    font_print_string( kcb, string );
    font_update( kcb );
    font_clut_update( kcb );

    work->text[ index ].w = kcb->max_width;
    work->text[ index ].h = kcb->max_height - 1;

    loc = &textloc[ index ];
    if ( loc->num == 0 )
    {
        work->text[ index ].x = loc->x;
        work->text[ index ].y = loc->y;
    }
    else if ( loc->num == 1 )
    {
        work->text[ index ].x = loc->x - kcb->max_width / 2;
        work->text[ index ].y = loc->y - kcb->max_height / 2;
    }

    work->text[ index ].string = NULL;
    work->text[ index ].visible = 1;
}

static void draw_text( Work *work, u_long *ot )
{
    int       index;
    int       i, j, k;
    int       found;
    SPRT     *sprt;
    SPRT     *sprt2;
    DR_TPAGE *tpage;
    DR_TPAGE *tpage2;

    index = 0;

    for ( i = 0; i < N_TEXT / 12; i++ )
    {
        found = 0;

        for ( j = 0; j < 12; j++ )
        {
            if ( work->text[ index ].visible != 1 )
            {
                continue;
            }

            found = 1;

            sprt = &work->text[ index ].sprt[ GV_Clock ];
            LSTORE( 0x00808080, &sprt->r0 );
            LCOPY( &work->text[ index ].x, &sprt->x0 );
            LCOPY( &work->text[ index ].w, &sprt->w );
            setUV0( sprt, 0, work->text[ index ].font_y );
            setClut( sprt, work->text[ index ].clut_x, work->text[ index ].clut_y );
            setSprt( sprt );
            addPrim( ot, sprt );

            sprt2 = work->text[ index ].outline[ GV_Clock ];
            for ( k = 0; k < 8; k += 2 )
            {
                static signed char offset[] = {
                    -1, 0, 1, 0, 0, 1, 0, -1
                };

                *sprt2 = *sprt;
                LSTORE( 0x64000000, &sprt2->r0 );
                sprt2->x0 += offset[ k ];
                sprt2->y0 += offset[ k + 1 ];
                addPrim( ot, sprt2 );
                sprt2++;
            }

            index++;
        }

        if ( found != 0 )
        {
            tpage = &work->tpage + i;
            setDrawTPage( tpage, 1, 0, getTPage( 0, 0, 896 + i * 64, 256 ) );
            addPrim( ot, tpage );
        }
    }

    found = 0;

    for ( j = 0; j < N_TEXT % 12; j++ )
    {
        if ( work->text[ index ].visible != 1 )
        {
            continue;
        }

        found = 1;

        sprt = &work->text[ index ].sprt[ GV_Clock ];
        LSTORE( 0x00808080, &sprt->r0 );
        LCOPY( &work->text[ index ].x, &sprt->x0 );
        LCOPY( &work->text[ index ].w, &sprt->w );
        setUV0( sprt, 0, work->text[ index ].font_y );
        setClut( sprt, work->text[ index ].clut_x, work->text[ index ].clut_y );
        setSprt( sprt );
        addPrim( ot, sprt );

        sprt2 = work->text[ index ].outline[ GV_Clock ];
        for ( k = 0; k < 8; k += 2 )
        {
            static signed char offset[] = {
                -1, 0, 1, 0, 0, 1, 0, -1
            };

            *sprt2 = *sprt;
            LSTORE( 0x64000000, &sprt2->r0 );
            sprt2->x0 += offset[ k + 0 ];
            sprt2->y0 += offset[ k + 1 ];
            addPrim( ot, sprt2 );
            sprt2++;
        }

        index++;
    }

    if ( found != 0 )
    {
        tpage2 = &work->tpage + i;
        setDrawTPage( tpage2, 1, 0, getTPage( 0, 0, 896 + i * 64, 256 ) );
        addPrim( ot, tpage2 );
    }
}

static void set_kcb_color( Work *work, int index, int color )
{
    font_set_color( &work->kcb[ index ], 0, color, 0 );
    font_clut_update( &work->kcb[ index ] );
}

static void *get_buffer_ptr( KCB *kcb )
{
    return kcb->cbuffer;
}

static void Rank_Draw( Work *work )
{
    POLY_FT4 *src;
    POLY_FT4 *dst;
    int       i;

    src = work->pol;
    dst = (POLY_FT4 *)work->prim->packs[ GV_Clock ];
    for ( i = 0; i < 16; i++ )
    {
        *dst = *src;
        SSTOREL( work->z[ i ], dst );
        src++;
        dst++;
    }

    src = work->pol_cur;
    dst = (POLY_FT4 *)work->prim_cur->packs[ GV_Clock ];
    for ( i = 0; i < 9; i++ )
    {
        *dst = *src;
        SSTOREL( work->z_cur[ i ], dst );
        src++;
        dst++;
    }
}

static void DrawResultsText( Work *work )
{
    int minutes;
    int hours;
    int seconds;
    int num;
    int hund;
    int tens;
    int unit;

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 164, 60, 0x11 ); break;
    case 1: MENU_Locate( 164, 57, 0x11 ); break;
    case 2: MENU_Locate( 164, 53, 0x11 ); break;
    case 3: MENU_Locate( 164, 47, 0x11 ); break;
    }

    MENU_Color( 82, 140, 123 );
    MENU_Printf( "PLAY TIME /" );

    hours = work->play_hours;
    minutes = work->play_minutes;
    seconds = work->play_seconds;

    if ( hours > 99 )
    {
        hours   = 99;
        minutes = 59;
        seconds = 59;
    }

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 172, 60, 0x10 ); break;
    case 1: MENU_Locate( 172, 57, 0x10 ); break;
    case 2: MENU_Locate( 172, 53, 0x10 ); break;
    case 3: MENU_Locate( 172, 47, 0x10 ); break;
    }

    MENU_Color( 140, 181, 181 );
    MENU_Printf( "%d", hours / 10 );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 181, 60, 0x10 ); break;
    case 1: MENU_Locate( 181, 57, 0x10 ); break;
    case 2: MENU_Locate( 181, 53, 0x10 ); break;
    case 3: MENU_Locate( 181, 47, 0x10 ); break;
    }

    MENU_Color( 140, 181, 181 );
    MENU_Printf( "%d", hours % 10 );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 193, 60, 0x10 ); break;
    case 1: MENU_Locate( 193, 57, 0x10 ); break;
    case 2: MENU_Locate( 193, 53, 0x10 ); break;
    case 3: MENU_Locate( 193, 47, 0x10 ); break;
    }

    MENU_Color( 140, 181, 181 );
    MENU_Printf( ":", hours % 10 );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 199, 60, 0x10 ); break;
    case 1: MENU_Locate( 199, 57, 0x10 ); break;
    case 2: MENU_Locate( 199, 53, 0x10 ); break;
    case 3: MENU_Locate( 199, 47, 0x10 ); break;
    }

    MENU_Color( 140, 181, 181 );
    MENU_Printf( "%d", minutes / 10 );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 208, 60, 0x10 ); break;
    case 1: MENU_Locate( 208, 57, 0x10 ); break;
    case 2: MENU_Locate( 208, 53, 0x10 ); break;
    case 3: MENU_Locate( 208, 47, 0x10 ); break;
    }

    MENU_Color( 140, 181, 181 );
    MENU_Printf( "%d", minutes % 10 );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 220, 60, 0x10 ); break;
    case 1: MENU_Locate( 220, 57, 0x10 ); break;
    case 2: MENU_Locate( 220, 53, 0x10 ); break;
    case 3: MENU_Locate( 220, 47, 0x10 ); break;
    }

    MENU_Color( 140, 181, 181 );
    MENU_Printf( ":", minutes % 10 );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 226, 60, 0x10 ); break;
    case 1: MENU_Locate( 226, 57, 0x10 ); break;
    case 2: MENU_Locate( 226, 53, 0x10 ); break;
    case 3: MENU_Locate( 226, 47, 0x10 ); break;
    }

    MENU_Color( 140, 181, 181 );
    MENU_Printf( "%d", seconds / 10 );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 235, 60, 0x10 ); break;
    case 1: MENU_Locate( 235, 57, 0x10 ); break;
    case 2: MENU_Locate( 235, 53, 0x10 ); break;
    case 3: MENU_Locate( 235, 47, 0x10 ); break;
    }

    MENU_Color( 140, 181, 181 );
    MENU_Printf( "%d", seconds % 10 );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 164, 74, 0x11 ); break;
    case 1: MENU_Locate( 164, 68, 0x11 ); break;
    case 2: MENU_Locate( 164, 64, 0x11 ); break;
    case 3: MENU_Locate( 164, 58, 0x11 ); break;
    }

    MENU_Color( 82, 140, 123 );
    MENU_Printf( "SAVE /" );

    num = GM_SaveCount;
    if ( num > 999 ) num = 999;

    hund = num / 100;
    tens = ( num % 100 ) / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 172, 74, 0x10 ); break;
        case 1: MENU_Locate( 172, 68, 0x10 ); break;
        case 2: MENU_Locate( 172, 64, 0x10 ); break;
        case 3: MENU_Locate( 172, 58, 0x10 ); break;
        }

        MENU_Color( 140, 181, 181 );
        MENU_Printf( "%d", hund );
    }

    if ( tens != 0 || hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 181, 74, 0x10 ); break;
        case 1: MENU_Locate( 181, 68, 0x10 ); break;
        case 2: MENU_Locate( 181, 64, 0x10 ); break;
        case 3: MENU_Locate( 181, 58, 0x10 ); break;
        }

        MENU_Color( 140, 181, 181 );
        MENU_Printf( "%d", tens );
    }

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 190, 74, 0x10 ); break;
    case 1: MENU_Locate( 190, 68, 0x10 ); break;
    case 2: MENU_Locate( 190, 64, 0x10 ); break;
    case 3: MENU_Locate( 190, 58, 0x10 ); break;
    }

    MENU_Color( 140, 181, 181 );
    MENU_Printf( "%d", unit );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 214, 74, 0x10 ); break;
    case 1: MENU_Locate( 214, 68, 0x10 ); break;
    case 2: MENU_Locate( 214, 64, 0x10 ); break;
    case 3: MENU_Locate( 214, 58, 0x10 ); break;
    }

    MENU_Color( 82, 140, 123 );
    MENU_Printf( "TIMES" );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 164, 88, 0x11 ); break;
    case 1: MENU_Locate( 164, 79, 0x11 ); break;
    case 2: MENU_Locate( 164, 75, 0x11 ); break;
    case 3: MENU_Locate( 164, 69, 0x11 ); break;
    }

    MENU_Color( 82, 140, 123 );
    MENU_Printf( "CONTINUE /" );

    num = GM_ContinueCount;
    if ( num > 999 ) num = 999;

    hund = num / 100;
    tens = ( num % 100 ) / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 172, 88, 0x10 ); break;
        case 1: MENU_Locate( 172, 79, 0x10 ); break;
        case 2: MENU_Locate( 172, 75, 0x10 ); break;
        case 3: MENU_Locate( 172, 69, 0x10 ); break;
        }

        MENU_Color( 140, 181, 181 );
        MENU_Printf( "%d", hund );
    }

    if ( tens != 0 || hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 181, 88, 0x10 ); break;
        case 1: MENU_Locate( 181, 79, 0x10 ); break;
        case 2: MENU_Locate( 181, 75, 0x10 ); break;
        case 3: MENU_Locate( 181, 69, 0x10 ); break;
        }

        MENU_Color( 140, 181, 181 );
        MENU_Printf( "%d", tens );
    }

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 190, 88, 0x10 ); break;
    case 1: MENU_Locate( 190, 79, 0x10 ); break;
    case 2: MENU_Locate( 190, 75, 0x10 ); break;
    case 3: MENU_Locate( 190, 69, 0x10 ); break;
    }

    MENU_Color( 140, 181, 181 );
    MENU_Printf( "%d", unit );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 214, 88, 0x10 ); break;
    case 1: MENU_Locate( 214, 79, 0x10 ); break;
    case 2: MENU_Locate( 214, 75, 0x10 ); break;
    case 3: MENU_Locate( 214, 69, 0x10 ); break;
    }

    MENU_Color( 82, 140, 123 );
    MENU_Printf( "TIMES" );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 164, 102, 0x11 ); break;
    case 1: MENU_Locate( 164, 90, 0x11 ); break;
    case 2: MENU_Locate( 164, 86, 0x11 ); break;
    case 3: MENU_Locate( 164, 80, 0x11 ); break;
    }

    MENU_Color( 82, 140, 123 );
    MENU_Printf( "BEING FOUND /" );

    num = GM_EnemyWatchCount;
    if ( num > 999 ) num = 999;

    hund = num / 100;
    tens = ( num % 100 ) / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 172, 102, 0x10 ); break;
        case 1: MENU_Locate( 172, 90, 0x10 ); break;
        case 2: MENU_Locate( 172, 86, 0x10 ); break;
        case 3: MENU_Locate( 172, 80, 0x10 ); break;
        }

        MENU_Color( 140, 181, 181 );
        MENU_Printf( "%d", hund );
    }

    if ( tens != 0 || hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 181, 102, 0x10 ); break;
        case 1: MENU_Locate( 181, 90, 0x10 ); break;
        case 2: MENU_Locate( 181, 86, 0x10 ); break;
        case 3: MENU_Locate( 181, 80, 0x10 ); break;
        }

        MENU_Color( 140, 181, 181 );
        MENU_Printf( "%d", tens );
    }

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 190, 102, 0x10 ); break;
    case 1: MENU_Locate( 190, 90, 0x10 ); break;
    case 2: MENU_Locate( 190, 86, 0x10 ); break;
    case 3: MENU_Locate( 190, 80, 0x10 ); break;
    }

    MENU_Color( 140, 181, 181 );
    MENU_Printf( "%d", unit );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 214, 102, 0x10 ); break;
    case 1: MENU_Locate( 214, 90, 0x10 ); break;
    case 2: MENU_Locate( 214, 86, 0x10 ); break;
    case 3: MENU_Locate( 214, 80, 0x10 ); break;
    }

    MENU_Color( 82, 140, 123 );
    MENU_Printf( "TIMES" );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 164, 116, 0x11 ); break;
    case 1: MENU_Locate( 164, 101, 0x11 ); break;
    case 2: MENU_Locate( 164, 97, 0x11 ); break;
    case 3: MENU_Locate( 164, 91, 0x11 ); break;
    }

    MENU_Color( 82, 140, 123 );
    MENU_Printf( "ENEMIES /" );

    num = GM_EnemyKillCount;
    if ( num > 999 ) num = 999;

    hund = num / 100;
    tens = ( num % 100 ) / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 172, 116, 0x10 ); break;
        case 1: MENU_Locate( 172, 101, 0x10 ); break;
        case 2: MENU_Locate( 172, 97, 0x10 ); break;
        case 3: MENU_Locate( 172, 91, 0x10 ); break;
        }

        MENU_Color( 140, 181, 181 );
        MENU_Printf( "%d", hund );
    }

    if ( tens != 0 || hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 181, 116, 0x10 ); break;
        case 1: MENU_Locate( 181, 101, 0x10 ); break;
        case 2: MENU_Locate( 181, 97, 0x10 ); break;
        case 3: MENU_Locate( 181, 91, 0x10 ); break;
        }

        MENU_Color( 140, 181, 181 );
        MENU_Printf( "%d", tens );
    }

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 190, 116, 0x10 ); break;
    case 1: MENU_Locate( 190, 101, 0x10 ); break;
    case 2: MENU_Locate( 190, 97, 0x10 ); break;
    case 3: MENU_Locate( 190, 91, 0x10 ); break;
    }

    MENU_Color( 140, 181, 181 );
    MENU_Printf( "%d", unit );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 214, 116, 0x10 ); break;
    case 1: MENU_Locate( 214, 101, 0x10 ); break;
    case 2: MENU_Locate( 214, 97, 0x10 ); break;
    case 3: MENU_Locate( 214, 91, 0x10 ); break;
    }

    MENU_Color( 82, 140, 123 );
    MENU_Printf( "KILLED" );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 164, 130, 0x11 ); break;
    case 1: MENU_Locate( 164, 112, 0x11 ); break;
    case 2: MENU_Locate( 164, 108, 0x11 ); break;
    case 3: MENU_Locate( 164, 102, 0x11 ); break;
    }

    MENU_Color( 82, 140, 123 );
    MENU_Printf( "RATIONS /" );

    num = GM_RationUseCount;
    if ( num > 999 ) num = 999;

    hund = num / 100;
    tens = ( num % 100 ) / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 172, 130, 0x10 ); break;
        case 1: MENU_Locate( 172, 112, 0x10 ); break;
        case 2: MENU_Locate( 172, 108, 0x10 ); break;
        case 3: MENU_Locate( 172, 102, 0x10 ); break;
        }

        MENU_Color( 140, 181, 181 );
        MENU_Printf( "%d", hund );
    }
    if ( tens != 0 || hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 181, 130, 0x10 ); break;
        case 1: MENU_Locate( 181, 112, 0x10 ); break;
        case 2: MENU_Locate( 181, 108, 0x10 ); break;
        case 3: MENU_Locate( 181, 102, 0x10 ); break;
        }

        MENU_Color( 140, 181, 181 );
        MENU_Printf( "%d", tens );
    }
    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 190, 130, 0x10 ); break;
    case 1: MENU_Locate( 190, 112, 0x10 ); break;
    case 2: MENU_Locate( 190, 108, 0x10 ); break;
    case 3: MENU_Locate( 190, 102, 0x10 ); break;
    }

    MENU_Color( 140, 181, 181 );
    MENU_Printf( "%d", unit );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 214, 130, 0x10 ); break;
    case 1: MENU_Locate( 214, 112, 0x10 ); break;
    case 2: MENU_Locate( 214, 108, 0x10 ); break;
    case 3: MENU_Locate( 214, 102, 0x10 ); break;
    }

    MENU_Color( 82, 140, 123 );
    MENU_Printf( "USED" );

    if ( work->mc_no != 0 )
    {
        if ( work->mc_no == 1 )
        {
            if ( work->radar_used != 0 )
            {
                MENU_Locate( 164, 46, 0x11 );
                MENU_Color( 82, 140, 123 );
                MENU_Printf( "GAME LEVEL /" );

                MENU_Locate( 172, 46, 0x10 );
                MENU_Color( 140, 181, 181 );

                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY: MENU_Printf( "VERY EASY" ); break;
                case GM_LEVEL_EASY: MENU_Printf( "EASY" ); break;
                case GM_LEVEL_NORMAL: MENU_Printf( "NORMAL" ); break;
                case GM_LEVEL_HARD: MENU_Printf( "HARD" ); break;
                case GM_LEVEL_EXTREME: MENU_Printf( "EXTREME" ); break;
                }
            }
            else if ( work->stealth_used != 0 )
            {
                MENU_Locate( 164, 112, 0x11 );
                MENU_Color( 82, 140, 123 );
                MENU_Printf( "USED ITEM /" );

                MENU_Locate( 172, 112, 0x10 );
                MENU_Color( 140, 181, 181 );
                MENU_Printf( "STEALTH" );
            }
            else
            {
                MENU_Locate( 164, 112, 0x11 );
                MENU_Color( 82, 140, 123 );
                MENU_Printf( "USED ITEM /" );

                MENU_Locate( 172, 112, 0x10 );
                MENU_Color( 140, 181, 181 );
                MENU_Printf( "BANDANA" );
            }
        }
        else if ( work->mc_no == 2 )
        {
            if ( work->radar_used != 0 )
            {
                MENU_Locate( 164, 42, 0x11 );
                MENU_Color( 82, 140, 123 );
                MENU_Printf( "GAME LEVEL /" );
                MENU_Locate( 172, 42, 0x10 );
                MENU_Color( 140, 181, 181 );

                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY: MENU_Printf( "VERY EASY" ); break;
                case GM_LEVEL_EASY: MENU_Printf( "EASY" ); break;
                case GM_LEVEL_NORMAL: MENU_Printf( "NORMAL" ); break;
                case GM_LEVEL_HARD: MENU_Printf( "HARD" ); break;
                case GM_LEVEL_EXTREME: MENU_Printf( "EXTREME" ); break;
                }

                if ( work->stealth_used != 0 )
                {
                    MENU_Locate( 164, 119, 0x11 );
                    MENU_Color( 82, 140, 123 );
                    MENU_Printf( "USED ITEM /" );

                    MENU_Locate( 172, 119, 0x10 );
                    MENU_Color( 140, 181, 181 );
                    MENU_Printf( "STEALTH" );
                }
                else
                {
                    MENU_Locate( 164, 119, 0x11 );
                    MENU_Color( 82, 140, 123 );
                    MENU_Printf( "USED ITEM /" );

                    MENU_Locate( 172, 119, 0x10 );
                    MENU_Color( 140, 181, 181 );
                    MENU_Printf( "BANDANA" );
                }
            }
            else
            {
                MENU_Locate( 164, 108, 0x11 );
                MENU_Color( 82, 140, 123 );
                MENU_Printf( "USED ITEMS /" );

                MENU_Locate( 172, 108, 0x10 );
                MENU_Color( 140, 181, 181 );
                MENU_Printf( "STEALTH" );

                MENU_Locate( 172, 119, 0x10 );
                MENU_Color( 140, 181, 181 );
                MENU_Printf( "BANDANA" );
            }
        }
        else
        {
            MENU_Locate( 164, 36, 0x11 );
            MENU_Color( 82, 140, 123 );
            MENU_Printf( "GAME LEVEL /" );

            MENU_Locate( 172, 36, 0x10 );
            MENU_Color( 140, 181, 181 );

            switch ( GM_GameLevel )
            {
            case GM_LEVEL_VERYEASY: MENU_Printf( "VERY EASY" ); break;
            case GM_LEVEL_EASY: MENU_Printf( "EASY" ); break;
            case GM_LEVEL_NORMAL: MENU_Printf( "NORMAL" ); break;
            case GM_LEVEL_HARD: MENU_Printf( "HARD" ); break;
            case GM_LEVEL_EXTREME: MENU_Printf( "EXTREME" ); break;
            }

            MENU_Locate( 164, 113, 0x11 );
            MENU_Color( 82, 140, 123 );
            MENU_Printf( "USED ITEMS /" );

            MENU_Locate( 172, 113, 0x10 );
            MENU_Color( 140, 181, 181 );
            MENU_Printf( "STEALTH" );

            MENU_Locate( 172, 124, 0x10 );
            MENU_Color( 140, 181, 181 );
            MENU_Printf( "BANDANA" );
        }
    }

    MENU_Locate( 115 - rank_width[ work->player_rank ], 143, 0x10 );
    MENU_Color( 82, 140, 123 );
    MENU_Printf( "CODE NAME" );

    if ( GM_GameLevel != GM_LEVEL_VERYEASY )
    {
        MENU_Locate( 107, 163, 0x10 );
        MENU_Color( 82, 140, 123 );
        MENU_Printf( "SPECIAL ITEMS" );
    }
}

static void DrawResultsTextFadeOut( Work *work )
{
    int minutes;
    int hours;
    int seconds;
    int num;
    int hund;
    int tens;
    int unit;
    int time;
    int label_r;
    int label_g;
    int label_b;
    int value_r;
    int value_g;
    int value_b;

    time = work->time;
    label_r = 82 - time * 82 / 32;
    label_g = 140 - time * 140 / 32;
    label_b = 123 - time * 123 / 32;
    value_r = 140 - time * 140 / 32;
    value_g = 181 - time * 181 / 32;
    value_b = 181 - time * 181 / 32;

    if ( time > 32 )
    {
        return;
    }

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 164, 60, 0x11 ); break;
    case 1: MENU_Locate( 164, 57, 0x11 ); break;
    case 2: MENU_Locate( 164, 53, 0x11 ); break;
    case 3: MENU_Locate( 164, 47, 0x11 ); break;
    }

    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( "PLAY TIME /" );

    hours = work->play_hours;
    minutes = work->play_minutes;
    seconds = work->play_seconds;

    if ( hours >= 100 )
    {
        hours   = 99;
        minutes = 59;
        seconds = 59;
    }

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 172, 60, 0x10 ); break;
    case 1: MENU_Locate( 172, 57, 0x10 ); break;
    case 2: MENU_Locate( 172, 53, 0x10 ); break;
    case 3: MENU_Locate( 172, 47, 0x10 ); break;
    }

    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( "%d", hours / 10 );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 181, 60, 0x10 ); break;
    case 1: MENU_Locate( 181, 57, 0x10 ); break;
    case 2: MENU_Locate( 181, 53, 0x10 ); break;
    case 3: MENU_Locate( 181, 47, 0x10 ); break;
    }

    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( "%d", hours % 10 );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 193, 60, 0x10 ); break;
    case 1: MENU_Locate( 193, 57, 0x10 ); break;
    case 2: MENU_Locate( 193, 53, 0x10 ); break;
    case 3: MENU_Locate( 193, 47, 0x10 ); break;
    }

    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( ":", hours % 10 );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 199, 60, 0x10 ); break;
    case 1: MENU_Locate( 199, 57, 0x10 ); break;
    case 2: MENU_Locate( 199, 53, 0x10 ); break;
    case 3: MENU_Locate( 199, 47, 0x10 ); break;
    }

    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( "%d", minutes / 10 );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 208, 60, 0x10 ); break;
    case 1: MENU_Locate( 208, 57, 0x10 ); break;
    case 2: MENU_Locate( 208, 53, 0x10 ); break;
    case 3: MENU_Locate( 208, 47, 0x10 ); break;
    }

    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( "%d", minutes % 10 );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 220, 60, 0x10 ); break;
    case 1: MENU_Locate( 220, 57, 0x10 ); break;
    case 2: MENU_Locate( 220, 53, 0x10 ); break;
    case 3: MENU_Locate( 220, 47, 0x10 ); break;
    }

    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( ":", minutes % 10 );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 226, 60, 0x10 ); break;
    case 1: MENU_Locate( 226, 57, 0x10 ); break;
    case 2: MENU_Locate( 226, 53, 0x10 ); break;
    case 3: MENU_Locate( 226, 47, 0x10 ); break;
    }

    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( "%d", seconds / 10 );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 235, 60, 0x10 ); break;
    case 1: MENU_Locate( 235, 57, 0x10 ); break;
    case 2: MENU_Locate( 235, 53, 0x10 ); break;
    case 3: MENU_Locate( 235, 47, 0x10 ); break;
    }

    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( "%d", seconds % 10 );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 164, 74, 0x11 ); break;
    case 1: MENU_Locate( 164, 68, 0x11 ); break;
    case 2: MENU_Locate( 164, 64, 0x11 ); break;
    case 3: MENU_Locate( 164, 58, 0x11 ); break;
    }

    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( "SAVE /" );

    num = GM_SaveCount;
    if ( num > 999 ) num = 999;

    hund = num / 100;
    tens = ( num % 100 ) / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 172, 74, 0x10 ); break;
        case 1: MENU_Locate( 172, 68, 0x10 ); break;
        case 2: MENU_Locate( 172, 64, 0x10 ); break;
        case 3: MENU_Locate( 172, 58, 0x10 ); break;
        }

        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( "%d", hund );
    }

    if ( tens != 0 || hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 181, 74, 0x10 ); break;
        case 1: MENU_Locate( 181, 68, 0x10 ); break;
        case 2: MENU_Locate( 181, 64, 0x10 ); break;
        case 3: MENU_Locate( 181, 58, 0x10 ); break;
        }

        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( "%d", tens );
    }

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 190, 74, 0x10 ); break;
    case 1: MENU_Locate( 190, 68, 0x10 ); break;
    case 2: MENU_Locate( 190, 64, 0x10 ); break;
    case 3: MENU_Locate( 190, 58, 0x10 ); break;
    }

    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( "%d", unit );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 214, 74, 0x10 ); break;
    case 1: MENU_Locate( 214, 68, 0x10 ); break;
    case 2: MENU_Locate( 214, 64, 0x10 ); break;
    case 3: MENU_Locate( 214, 58, 0x10 ); break;
    }

    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( "TIMES" );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 164, 88, 0x11 ); break;
    case 1: MENU_Locate( 164, 79, 0x11 ); break;
    case 2: MENU_Locate( 164, 75, 0x11 ); break;
    case 3: MENU_Locate( 164, 69, 0x11 ); break;
    }

    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( "CONTINUE /" );

    num = GM_ContinueCount;
    if ( num > 999 ) num = 999;

    hund = num / 100;
    tens = ( num % 100 ) / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 172, 88, 0x10 ); break;
        case 1: MENU_Locate( 172, 79, 0x10 ); break;
        case 2: MENU_Locate( 172, 75, 0x10 ); break;
        case 3: MENU_Locate( 172, 69, 0x10 ); break;
        }

        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( "%d", hund );
    }

    if ( tens != 0 || hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 181, 88, 0x10 ); break;
        case 1: MENU_Locate( 181, 79, 0x10 ); break;
        case 2: MENU_Locate( 181, 75, 0x10 ); break;
        case 3: MENU_Locate( 181, 69, 0x10 ); break;
        }

        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( "%d", tens );
    }

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 190, 88, 0x10 ); break;
    case 1: MENU_Locate( 190, 79, 0x10 ); break;
    case 2: MENU_Locate( 190, 75, 0x10 ); break;
    case 3: MENU_Locate( 190, 69, 0x10 ); break;
    }

    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( "%d", unit );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 214, 88, 0x10 ); break;
    case 1: MENU_Locate( 214, 79, 0x10 ); break;
    case 2: MENU_Locate( 214, 75, 0x10 ); break;
    case 3: MENU_Locate( 214, 69, 0x10 ); break;
    }

    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( "TIMES" );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 164, 102, 0x11 ); break;
    case 1: MENU_Locate( 164, 90, 0x11 ); break;
    case 2: MENU_Locate( 164, 86, 0x11 ); break;
    case 3: MENU_Locate( 164, 80, 0x11 ); break;
    }

    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( "BEING FOUND /" );

    num = GM_EnemyWatchCount;
    if ( num > 999 ) num = 999;

    hund = num / 100;
    tens = ( num % 100 ) / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 172, 102, 0x10 ); break;
        case 1: MENU_Locate( 172, 90, 0x10 ); break;
        case 2: MENU_Locate( 172, 86, 0x10 ); break;
        case 3: MENU_Locate( 172, 80, 0x10 ); break;
        }

        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( "%d", hund );
    }

    if ( tens != 0 || hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 181, 102, 0x10 ); break;
        case 1: MENU_Locate( 181, 90, 0x10 ); break;
        case 2: MENU_Locate( 181, 86, 0x10 ); break;
        case 3: MENU_Locate( 181, 80, 0x10 ); break;
        }

        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( "%d", tens );
    }

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 190, 102, 0x10 ); break;
    case 1: MENU_Locate( 190, 90, 0x10 ); break;
    case 2: MENU_Locate( 190, 86, 0x10 ); break;
    case 3: MENU_Locate( 190, 80, 0x10 ); break;
    }

    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( "%d", unit );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 214, 102, 0x10 ); break;
    case 1: MENU_Locate( 214, 90, 0x10 ); break;
    case 2: MENU_Locate( 214, 86, 0x10 ); break;
    case 3: MENU_Locate( 214, 80, 0x10 ); break;
    }

    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( "TIMES" );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 164, 116, 0x11 ); break;
    case 1: MENU_Locate( 164, 101, 0x11 ); break;
    case 2: MENU_Locate( 164, 97, 0x11 ); break;
    case 3: MENU_Locate( 164, 91, 0x11 ); break;
    }

    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( "ENEMIES /" );

    num = GM_EnemyKillCount;
    if ( num > 999 ) num = 999;

    hund = num / 100;
    tens = ( num % 100 ) / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 172, 116, 0x10 ); break;
        case 1: MENU_Locate( 172, 101, 0x10 ); break;
        case 2: MENU_Locate( 172, 97, 0x10 ); break;
        case 3: MENU_Locate( 172, 91, 0x10 ); break;
        }

        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( "%d", hund );
    }

    if ( tens != 0 || hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 181, 116, 0x10 ); break;
        case 1: MENU_Locate( 181, 101, 0x10 ); break;
        case 2: MENU_Locate( 181, 97, 0x10 ); break;
        case 3: MENU_Locate( 181, 91, 0x10 ); break;
        }

        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( "%d", tens );
    }

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 190, 116, 0x10 ); break;
    case 1: MENU_Locate( 190, 101, 0x10 ); break;
    case 2: MENU_Locate( 190, 97, 0x10 ); break;
    case 3: MENU_Locate( 190, 91, 0x10 ); break;
    }

    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( "%d", unit );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 214, 116, 0x10 ); break;
    case 1: MENU_Locate( 214, 101, 0x10 ); break;
    case 2: MENU_Locate( 214, 97, 0x10 ); break;
    case 3: MENU_Locate( 214, 91, 0x10 ); break;
    }

    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( "KILLED" );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 164, 130, 0x11 ); break;
    case 1: MENU_Locate( 164, 112, 0x11 ); break;
    case 2: MENU_Locate( 164, 108, 0x11 ); break;
    case 3: MENU_Locate( 164, 102, 0x11 ); break;
    }

    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( "RATIONS /" );

    num = GM_RationUseCount;
    if ( num > 999 ) num = 999;

    hund = num / 100;
    tens = ( num % 100 ) / 10;
    unit = num % 10;

    if ( hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 172, 130, 0x10 ); break;
        case 1: MENU_Locate( 172, 112, 0x10 ); break;
        case 2: MENU_Locate( 172, 108, 0x10 ); break;
        case 3: MENU_Locate( 172, 102, 0x10 ); break;
        }

        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( "%d", hund );
    }

    if ( tens != 0 || hund != 0 )
    {
        switch ( work->mc_no )
        {
        case 0: MENU_Locate( 181, 130, 0x10 ); break;
        case 1: MENU_Locate( 181, 112, 0x10 ); break;
        case 2: MENU_Locate( 181, 108, 0x10 ); break;
        case 3: MENU_Locate( 181, 102, 0x10 ); break;
        }

        MENU_Color( value_r, value_g, value_b );
        MENU_Printf( "%d", tens );
    }

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 190, 130, 0x10 ); break;
    case 1: MENU_Locate( 190, 112, 0x10 ); break;
    case 2: MENU_Locate( 190, 108, 0x10 ); break;
    case 3: MENU_Locate( 190, 102, 0x10 ); break;
    }

    MENU_Color( value_r, value_g, value_b );
    MENU_Printf( "%d", unit );

    switch ( work->mc_no )
    {
    case 0: MENU_Locate( 214, 130, 0x10 ); break;
    case 1: MENU_Locate( 214, 112, 0x10 ); break;
    case 2: MENU_Locate( 214, 108, 0x10 ); break;
    case 3: MENU_Locate( 214, 102, 0x10 ); break;
    }

    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( "USED" );

    if ( work->mc_no != 0 )
    {
        if ( work->mc_no == 1 )
        {
            if ( work->radar_used != 0 )
            {
                MENU_Locate( 164, 46, 0x11 );
                MENU_Color( label_r, label_g, label_b );
                MENU_Printf( "GAME LEVEL /" );

                MENU_Locate( 172, 46, 0x10 );
                MENU_Color( value_r, value_g, value_b );

                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY: MENU_Printf( "VERY EASY" ); break;
                case GM_LEVEL_EASY: MENU_Printf( "EASY" ); break;
                case GM_LEVEL_NORMAL: MENU_Printf( "NORMAL" ); break;
                case GM_LEVEL_HARD: MENU_Printf( "HARD" ); break;
                case GM_LEVEL_EXTREME: MENU_Printf( "EXTREME" ); break;
                }
            }
            else if ( work->stealth_used != 0 )
            {
                MENU_Locate( 164, 112, 0x11 );
                MENU_Color( label_r, label_g, label_b );
                MENU_Printf( "USED ITEM /" );

                MENU_Locate( 172, 112, 0x10 );
                MENU_Color( value_r, value_g, value_b );
                MENU_Printf( "STEALTH" );
            }
            else
            {
                MENU_Locate( 164, 112, 0x11 );
                MENU_Color( label_r, label_g, label_b );
                MENU_Printf( "USED ITEM /" );

                MENU_Locate( 172, 112, 0x10 );
                MENU_Color( value_r, value_g, value_b );
                MENU_Printf( "BANDANA" );
            }
        }
        else if ( work->mc_no == 2 )
        {
            if ( work->radar_used != 0 )
            {
                MENU_Locate( 164, 42, 0x11 );
                MENU_Color( label_r, label_g, label_b );
                MENU_Printf( "GAME LEVEL /" );

                MENU_Locate( 172, 42, 0x10 );
                MENU_Color( value_r, value_g, value_b );

                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY: MENU_Printf( "VERY EASY" ); break;
                case GM_LEVEL_EASY: MENU_Printf( "EASY" ); break;
                case GM_LEVEL_NORMAL: MENU_Printf( "NORMAL" ); break;
                case GM_LEVEL_HARD: MENU_Printf( "HARD" ); break;
                case GM_LEVEL_EXTREME: MENU_Printf( "EXTREME" ); break;
                }

                if ( work->stealth_used != 0 )
                {
                    MENU_Locate( 164, 119, 0x11 );
                    MENU_Color( label_r, label_g, label_b );
                    MENU_Printf( "USED ITEM /" );

                    MENU_Locate( 172, 119, 0x10 );
                    MENU_Color( value_r, value_g, value_b );
                    MENU_Printf( "STEALTH" );
                }
                else
                {
                    MENU_Locate( 164, 119, 0x11 );
                    MENU_Color( label_r, label_g, label_b );
                    MENU_Printf( "USED ITEM /" );

                    MENU_Locate( 172, 119, 0x10 );
                    MENU_Color( value_r, value_g, value_b );
                    MENU_Printf( "BANDANA" );
                }
            }
            else
            {
                MENU_Locate( 164, 108, 0x11 );
                MENU_Color( label_r, label_g, label_b );
                MENU_Printf( "USED ITEMS /" );

                MENU_Locate( 172, 108, 0x10 );
                MENU_Color( value_r, value_g, value_b );
                MENU_Printf( "STEALTH" );

                MENU_Locate( 172, 119, 0x10 );
                MENU_Color( value_r, value_g, value_b );
                MENU_Printf( "BANDANA" );
            }
        }
        else
        {
            MENU_Locate( 164, 36, 0x11 );
            MENU_Color( label_r, label_g, label_b );
            MENU_Printf( "GAME LEVEL /" );

            MENU_Locate( 172, 36, 0x10 );
            MENU_Color( value_r, value_g, value_b );

            switch ( GM_GameLevel )
            {
            case GM_LEVEL_VERYEASY: MENU_Printf( "VERY EASY" ); break;
            case GM_LEVEL_EASY: MENU_Printf( "EASY" ); break;
            case GM_LEVEL_NORMAL: MENU_Printf( "NORMAL" ); break;
            case GM_LEVEL_HARD: MENU_Printf( "HARD" ); break;
            case GM_LEVEL_EXTREME: MENU_Printf( "EXTREME" ); break;
            }

            MENU_Locate( 164, 113, 0x11 );
            MENU_Color( label_r, label_g, label_b );
            MENU_Printf( "USED ITEMS /" );

            MENU_Locate( 172, 113, 0x10 );
            MENU_Color( value_r, value_g, value_b );
            MENU_Printf( "STEALTH" );

            MENU_Locate( 172, 124, 0x10 );
            MENU_Color( value_r, value_g, value_b );
            MENU_Printf( "BANDANA" );
        }
    }

    MENU_Locate( 115 - rank_width[ work->player_rank ], 143, 0x10 );
    MENU_Color( label_r, label_g, label_b );
    MENU_Printf( "CODE NAME" );

    if ( GM_GameLevel != GM_LEVEL_VERYEASY )
    {
        MENU_Locate( 107, 163, 0x10 );
        MENU_Color( label_r, label_g, label_b );
        MENU_Printf( "SPECIAL ITEMS" );
    }
}

static void InitRankTex( Work *work, int name, POLY_FT4 *poly )
{
    DG_TEX *tex;
    int     x0;
    int     x1;
    int     y0;
    int     y1;

    tex = DG_GetTexture( name );
    x0  = tex->off_x;
    x1  = x0 + tex->w + 1;
    y0  = tex->off_y;
    y1  = y0 + tex->h + 1;
    setUV4( poly, x0, y0, x1, y0, x0, y1, x1, y1 );
    poly->tpage = tex->tpage;
    poly->clut  = tex->clut;
}

static void CalculateRank( Work *work )
{
    POLY_FT4 *polys;
    int       kills;
    int       watch;
    int       conts;
    int       rations;
    int       saves;
    int       hours;
    int       minutes;
    int       seconds;
    int       den;
    int       ratio;
    int       ok;

    polys   = work->pol;
    seconds = GM_PlayTimeSeconds;
    kills   = GM_EnemyKillCount;
    hours   = GM_PlayTimeHours;
    saves   = GM_SaveCount;
    watch   = GM_EnemyWatchCount;
    conts   = GM_ContinueCount;
    minutes = (short)( seconds / 60 );

    den = kills - 25;
    rations = GM_RationUseCount;
    if ( den > 0 )
    {
        ratio = watch * 10 / den;
    }
    else
    {
        ratio = 1000;
    }

    ok = 0;

    if ( conts == 0 && watch < 5 && kills < 26 && rations < 2 && hours < 3 )
    {
        switch ( GM_GameLevel )
        {
        case GM_LEVEL_VERYEASY:
        case GM_LEVEL_EASY:    work->player_rank = RANK_HOUND; break;
        case GM_LEVEL_NORMAL:  work->player_rank = RANK_DOBERMAN; break;
        case GM_LEVEL_HARD:    work->player_rank = RANK_FOX; break;
        case GM_LEVEL_EXTREME: work->player_rank = RANK_BIGBOSS; break;
        }
        ok = 1;
    }

    if ( !ok )
    {
        if ( ( hours == 2 && minutes < 30 ) || hours < 2 )
        {
            switch ( GM_GameLevel )
            {
            case GM_LEVEL_VERYEASY:
            case GM_LEVEL_EASY:    work->player_rank = RANK_PIGEON; break;
            case GM_LEVEL_NORMAL:  work->player_rank = RANK_FALCON; break;
            case GM_LEVEL_HARD:    work->player_rank = RANK_HAWK; break;
            case GM_LEVEL_EXTREME: work->player_rank = RANK_EAGLE; break;
            }
            ok = 1;
        }
    }

    if ( !ok )
    {
        if ( kills >= 250 )
        {
            switch ( GM_GameLevel )
            {
            case GM_LEVEL_VERYEASY:
            case GM_LEVEL_EASY:    work->player_rank = RANK_PIRANHA; break;
            case GM_LEVEL_NORMAL:  work->player_rank = RANK_SHARK; break;
            case GM_LEVEL_HARD:    work->player_rank = RANK_JAWS; break;
            case GM_LEVEL_EXTREME: work->player_rank = RANK_ORCA; break;
            }
            ok = 1;
        }
    }

    if ( !ok )
    {
        if ( hours >= 18 && rations >= 130 && saves >= 80 )
        {
            switch ( GM_GameLevel )
            {
            case GM_LEVEL_VERYEASY:
            case GM_LEVEL_EASY:    work->player_rank = RANK_CHICKEN; break;
            case GM_LEVEL_NORMAL:  work->player_rank = RANK_MOUSE; break;
            case GM_LEVEL_HARD:    work->player_rank = RANK_RABBIT; break;
            case GM_LEVEL_EXTREME: work->player_rank = RANK_OSTRICH; break;
            }
            ok = 1;
        }
    }

    if ( !ok )
    {
        if ( rations >= 130 )
        {
            switch ( GM_GameLevel )
            {
            case GM_LEVEL_VERYEASY:
            case GM_LEVEL_EASY:    work->player_rank = RANK_PIG; break;
            case GM_LEVEL_NORMAL:  work->player_rank = RANK_ELEPHANT; break;
            case GM_LEVEL_HARD:    work->player_rank = RANK_MAMMOTH; break;
            case GM_LEVEL_EXTREME: work->player_rank = RANK_WHALE; break;
            }
            ok = 1;
        }
    }

    if ( !ok )
    {
        if ( saves >= 80 )
        {
            switch ( GM_GameLevel )
            {
            case GM_LEVEL_VERYEASY:
            case GM_LEVEL_EASY:    work->player_rank = RANK_CAT; break;
            case GM_LEVEL_NORMAL:  work->player_rank = RANK_DEER; break;
            case GM_LEVEL_HARD:    work->player_rank = RANK_ZEBRA; break;
            case GM_LEVEL_EXTREME: work->player_rank = RANK_HIPPOPOTAMUS; break;
            }
            ok = 1;
        }
    }

    if ( !ok )
    {
        if ( hours >= 18 )
        {
            switch ( GM_GameLevel )
            {
            case GM_LEVEL_VERYEASY:
            case GM_LEVEL_EASY:    work->player_rank = RANK_KOALA; break;
            case GM_LEVEL_NORMAL:  work->player_rank = RANK_CAPYBARA; break;
            case GM_LEVEL_HARD:    work->player_rank = RANK_SLOTH; break;
            case GM_LEVEL_EXTREME: work->player_rank = RANK_GIANTPANDA; break;
            }
            ok = 1;
        }
    }

    if ( !ok )
    {
        if ( watch < 31 )
        {
            if ( ratio < 9 )
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->player_rank = RANK_PUMA; break;
                case GM_LEVEL_NORMAL:  work->player_rank = RANK_LEOPARD; break;
                case GM_LEVEL_HARD:    work->player_rank = RANK_PANTHER; break;
                case GM_LEVEL_EXTREME: work->player_rank = RANK_JAGUAR; break;
                }
            }
            else if ( ratio < 17 )
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->player_rank = RANK_MONGOOSE; break;
                case GM_LEVEL_NORMAL:  work->player_rank = RANK_HYENA; break;
                case GM_LEVEL_HARD:    work->player_rank = RANK_JACKAL; break;
                case GM_LEVEL_EXTREME: work->player_rank = RANK_TASMANIANDEVIL; break;
                }
            }
            else
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->player_rank = RANK_SPIDER; break;
                case GM_LEVEL_NORMAL:  work->player_rank = RANK_TARANTULA; break;
                case GM_LEVEL_HARD:    work->player_rank = RANK_CENTIPEDE; break;
                case GM_LEVEL_EXTREME: work->player_rank = RANK_SCORPION; break;
                }
            }
            ok = 1;
        }
        else if ( watch < 56 )
        {
            if ( ratio < 5 )
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->player_rank = RANK_COMODODRAGON; break;
                case GM_LEVEL_NORMAL:  work->player_rank = RANK_IGUANA; break;
                case GM_LEVEL_HARD:    work->player_rank = RANK_ALLIGATOR; break;
                case GM_LEVEL_EXTREME: work->player_rank = RANK_CROCODILE; break;
                }
            }
            else if ( ratio < 21 )
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->player_rank = RANK_MONGOOSE; break;
                case GM_LEVEL_NORMAL:  work->player_rank = RANK_HYENA; break;
                case GM_LEVEL_HARD:    work->player_rank = RANK_JACKAL; break;
                case GM_LEVEL_EXTREME: work->player_rank = RANK_TASMANIANDEVIL; break;
                }
            }
            else
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->player_rank = RANK_FLYINGSQUIRREL; break;
                case GM_LEVEL_NORMAL:  work->player_rank = RANK_BAT; break;
                case GM_LEVEL_HARD:    work->player_rank = RANK_FLYINGFOX; break;
                case GM_LEVEL_EXTREME: work->player_rank = RANK_NIGHTOWL; break;
                }
            }
            ok = 1;
        }
        else
        {
            if ( ratio < 9 )
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->player_rank = RANK_COMODODRAGON; break;
                case GM_LEVEL_NORMAL:  work->player_rank = RANK_IGUANA; break;
                case GM_LEVEL_HARD:    work->player_rank = RANK_ALLIGATOR; break;
                case GM_LEVEL_EXTREME: work->player_rank = RANK_CROCODILE; break;
                }
            }
            else if ( ratio < 17 )
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->player_rank = RANK_MONGOOSE; break;
                case GM_LEVEL_NORMAL:  work->player_rank = RANK_HYENA; break;
                case GM_LEVEL_HARD:    work->player_rank = RANK_JACKAL; break;
                case GM_LEVEL_EXTREME: work->player_rank = RANK_TASMANIANDEVIL; break;
                }
            }
            else
            {
                switch ( GM_GameLevel )
                {
                case GM_LEVEL_VERYEASY:
                case GM_LEVEL_EASY:    work->player_rank = RANK_FLYINGSQUIRREL; break;
                case GM_LEVEL_NORMAL:  work->player_rank = RANK_BAT; break;
                case GM_LEVEL_HARD:    work->player_rank = RANK_FLYINGFOX; break;
                case GM_LEVEL_EXTREME: work->player_rank = RANK_NIGHTOWL; break;
                }
            }
            ok = 1;
        }
    }

    if ( !ok )
    {
        printf( "ERROR!!\n" );
    }

    printf( "Your Rank is %d\n", work->player_rank );

    // Use MG.REX background for Big Boss rank
    if ( work->player_rank == RANK_BIGBOSS )
    {
        InitRankTex( work, GV_StrCode( "big_back_l" ), &polys[ 0 ] );
        InitRankTex( work, GV_StrCode( "big_back_r" ), &polys[ 1 ] );
    }

    ratio = rank_width[ work->player_rank ];
    setXY4( &polys[ 12 ], -ratio + 40, 30, ratio + 40, 30, -ratio + 40, 38, ratio + 40, 38 );
    InitRankTex( work, rank_tex[ work->player_rank ], &polys[ 12 ] );

    work->radar_used = 1;
    work->mc_no++;

    if ( GM_StealthFlag > 0 )
    {
        work->stealth_used = 1;
        work->mc_no++;
    }

    if ( GM_BandanaFlag > 0 )
    {
        work->bandana_used = 1;
        work->mc_no++;
    }

    printf( "mc_no = %d\n", work->mc_no );
    printf( "radar stealth mugen = %d %d %d\n", work->radar_used, work->stealth_used, work->bandana_used );

    if ( GM_GameLevel != GM_LEVEL_VERYEASY )
    {
        if ( GM_CameraFlag >= 0 )
        {
            work->camera_unlocked = 1;
            work->spe_no++;
        }

        if ( GM_ClearFlag > 1 )
        {
            work->stealth_unlocked = 1;
            work->spe_no++;
        }

        if ( GM_ClearFlag == 1 || GM_ClearFlag > 2 )
        {
            work->bandana_unlocked = 1;
            work->spe_no++;
        }
    }
    else
    {
        work->camera_unlocked = 0;
        work->stealth_unlocked = 0;
        work->bandana_unlocked = 0;
        work->spe_no = 0;
    }

    printf( "spe_no = %d\n", work->spe_no );
    printf( "camera stealth mugen = %d %d %d\n", work->camera_unlocked, work->stealth_unlocked, work->bandana_unlocked );

    GM_PDA_ClearRank = work->player_rank;
    GM_Result = work->player_rank;
}


static void do_cursor( Work *work, int x, int y, int w, int h, int color, int kind )
{
    POLY_FT4 *poly;
    int       i;

    poly = work->pol_cur;
    for ( i = 0; i < 9; i++ )
    {
        work->z_cur[ i ] = 512;
        poly[ i ].r0 = color;
        poly[ i ].g0 = color;
        poly[ i ].b0 = color;
    }

    if ( kind == 0 )
    {
        int xa = x - 8;
        int ya = y - 8;
        int xb = x + w;
        int xc = xb + 8;
        int yb = y + h;
        int yc = yb + 8;

        setXY4( poly,     xa, ya, x,  ya, xa, y,  x,  y  );
        setXY4( poly + 1, xb, ya, xc, ya, xb, y,  xc, y  );
        setXY4( poly + 2, xa, yb, x,  yb, xa, yc, x,  yc );
        setXY4( poly + 3, xb, yb, xc, yb, xb, yc, xc, yc );
        setXY4( poly + 4, x,  ya, xb, ya, x,  y,  xb, y  );
        setXY4( poly + 5, x,  yb, xb, yb, x,  yc, xb, yc );
        setXY4( poly + 6, xa, y,  x,  y,  xa, yb, x,  yb );
        setXY4( poly + 7, xb, y,  xc, y,  xb, yb, xc, yb );
        setXY4( poly + 8, x,  y,  xb, y,  x,  yb, xb, yb );
    }
    else if ( kind == 1 )
    {
        int xa2 = x - 6;
        int ya2 = y - 6;
        int x2v = x + 2;
        int y2v = y + 2;
        int xb2 = x + w - 2;
        int xc2 = xb2 + 8;
        int yb2 = y + h - 2;
        int yc2 = yb2 + 8;

        setXY4( poly,     xa2, ya2, x2v, ya2, xa2, y2v, x2v, y2v );
        setXY4( poly + 1, xb2, ya2, xc2, ya2, xb2, y2v, xc2, y2v );
        setXY4( poly + 2, xa2, yb2, x2v, yb2, xa2, yc2, x2v, yc2 );
        setXY4( poly + 3, xb2, yb2, xc2, yb2, xb2, yc2, xc2, yc2 );
        setXY4( poly + 4, x2v, ya2, xb2, ya2, x2v, y2v, xb2, y2v );
        setXY4( poly + 5, x2v, yb2, xb2, yb2, x2v, yc2, xb2, yc2 );
        setXY4( poly + 6, xa2, y2v, x2v, y2v, xa2, yb2, x2v, yb2 );
        setXY4( poly + 7, xb2, y2v, xc2, y2v, xb2, yb2, xc2, yb2 );
        setXY4( poly + 8, x2v, y2v, xb2, y2v, x2v, yb2, xb2, yb2 );
    }
}

static void DrawFadeIn( Work *work )
{
    int time, shade, flag;
    POLY_FT4 *p;

    time = work->time;
    p = work->pol;

    if ( time < 9 )
    {
        int y;

        work->z[ 2 ] = 768;
        work->z[ 3 ] = 768;

        y = 206 - time * 30;
        setXYWH( &p[ 2 ], y, -17, 68, 12 );

        y = time * 30 - 274;
        setXYWH( &p[ 3 ], y, -17, 68, 12 );

        if ( time == 1 ) GM_SeSet2( 0, 63, SE_MENU_RANKING );
    }
    else if ( time < 13 )
    {
        /* do nothing */
    }
    else if ( time < 17 )
    {
        shade = ( time - 12 ) * 255 / 4;
        do_cursor( work, -34, -17, 68, 12, shade, 0 );
    }
    else if ( time < 25 )
    {
        shade = 255;
        do_cursor( work, -34, -17, 68, 12, shade, 0 );
    }
    else if ( time < 29 )
    {
        shade = 255 - ( time - 24 ) * 255 / 4;
        do_cursor( work, -34, -17, 68, 12, shade, 0 );
    }
    else if ( time < 33 )
    {
        int y;

        y = -17 - ( time - 28 ) * 20;
        setXYWH( &p[ 2 ], -34, y, 68, 12 );
        setXYWH( &p[ 3 ], -34, y, 68, 12 );
    }
    else if ( time < 43 )
    {
        int s;

        work->z[ 0 ] = 768;
        work->z[ 1 ] = 768;
        work->z[ 2 ] = 256;
        work->z[ 3 ] = 256;

        setXYWH( &p[ 0 ], -160, -112, 160, 224 );
        setXYWH( &p[ 1 ], 0, -112, 160, 224 );

        s = ( time - 32 ) * 64 / 10;
        setRGB0( &p[ 0 ], s, s, s );
        setRGB0( &p[ 1 ], s, s, s );
    }
    else
    {
        work->state = 1;
        work->z[ 4 ] = 256;
        work->z[ 5 ] = 256;

        switch ( work->mc_no )
        {
        case 0:
            setXYWH( &p[ 4 ], 125, -63, 4, 71 );
            setXYWH( &p[ 5 ], -125, -63, 4, 71 );
            break;
        case 1:
            setXYWH( &p[ 4 ], 125, -63, 4, 68 );
            setXYWH( &p[ 5 ], -125, -63, 4, 68 );
            break;
        case 2:
            setXYWH( &p[ 4 ], 125, -67, 4, 79 );
            setXYWH( &p[ 5 ], -125, -67, 4, 79 );
            break;
        case 3:
            setXYWH( &p[ 4 ], 125, -73, 4, 89 );
            setXYWH( &p[ 5 ], -125, -73, 4, 89 );
            break;
        }

        work->z[ 12 ] = 256;
        {
            int x;

            x = rank_width[ work->player_rank ];
            setXY4( &p[ 12 ], -x + 40, 30, x + 40, 30, -x + 40, 38, x + 40, 38 );
        }

        if ( work->spe_no == 1 )
        {
            if ( work->camera_unlocked == 1 )
            {
                work->z[ 13 ] = 256;
                setXYWH( &p[ 13 ], -34, 65, 68, 9 );
            }
            else if ( work->stealth_unlocked == 1 )
            {
                work->z[ 14 ] = 256;
                setXYWH( &p[ 14 ], -38, 65, 76, 9 );
            }
            else if ( work->bandana_unlocked == 1 )
            {
                work->z[ 15 ] = 256;
                setXYWH( &p[ 15 ], -38, 75, 76, 9 );
            }
        }
        else if ( work->spe_no == 2 )
        {
            flag = 0;

            if ( work->camera_unlocked == 1 )
            {
                flag = 1;
                work->z[ 13 ] = 256;
                setXYWH( &p[ 13 ], -34, 65, 68, 9 );
            }

            if ( work->stealth_unlocked == 1 )
            {
                work->z[ 14 ] = 256;

                if ( flag == 0 )
                {
                    setXYWH( &p[ 14 ], -38, 65, 76, 9 );
                }
                else
                {
                    setXYWH( &p[ 14 ], -38, 77, 76, 9 );
                }
            }

            if ( work->bandana_unlocked == 1 )
            {
                work->z[ 15 ] = 256;
                setXYWH( &p[ 15 ], -38, 77, 76, 9 );
            }
        }
        else if ( work->spe_no == 0 )
        {
            work->z[ 13 ] = 0;
            work->z[ 14 ] = 0;
            work->z[ 15 ] = 0;
        }
        else
        {
            work->z[ 13 ] = 256;
            work->z[ 14 ] = 256;
            work->z[ 15 ] = 256;
            setXYWH( &p[ 13 ], -34, 65, 68, 9 );
            setXYWH( &p[ 14 ], -38, 77, 76, 9 );
            setXYWH( &p[ 15 ], -38, 89, 76, 9 );
        }
    }
}

static void CheckPad( Work *work )
{
    if ( work->pad->press != 0 )
    {
        work->state = 2;
        work->time = 0;
    }
}

static void DrawResultsFadeOut( Work *work )
{
    int time, r, g, b, i;
    POLY_FT4 *p;

    time = work->time;
    p = work->pol;

    if ( time <= 32 )
    {
        r = 64 - time * 2;
        g = 64 - time * 2;
        b = 64 - time * 2;
        setRGB0( &p[ 0 ], r, g, b );
        setRGB0( &p[ 1 ], r, g, b );

        r = 46 - time * 46 / 32;
        g = 72 - time * 72 / 32;
        b = 61 - time * 61 / 32;
        setRGB0( &p[ 2 ], r, g, b );
        setRGB0( &p[ 3 ], r, g, b );

        r = 82 - time * 82 / 32;
        g = 140 - time * 140 / 32;
        b = 123 - time * 123 / 32;
        setRGB0( &p[ 4 ], r, g, b );
        setRGB0( &p[ 5 ], r, g, b );

        r = 140 - time * 140 / 32;
        g = 181 - time * 181 / 32;
        b = 181 - time * 181 / 32;
        setRGB0( &p[ 6 ], r, g, b );
        setRGB0( &p[ 7 ], r, g, b );
        setRGB0( &p[ 8 ], r, g, b );
        setRGB0( &p[ 9 ], r, g, b );
        setRGB0( &p[ 10 ], r, g, b );
        setRGB0( &p[ 11 ], r, g, b );

        r = 165 - time * 165 / 32;
        g = 74 - time * 74 / 32;
        b = 74 - time * 74 / 32;
        setRGB0( &p[ 12 ], r, g, b );

        r = 74 - time * 74 / 32;
        g = 107 - time * 107 / 32;
        b = 148 - time * 148 / 32;
        setRGB0( &p[ 13 ], r, g, b );
        setRGB0( &p[ 14 ], r, g, b );
        setRGB0( &p[ 15 ], r, g, b );
    }
    else
    {
        for ( i = 0; i < 16; i++ )
        {
            work->z[ i ] = 0;
        }

        set_kcb_color( work, 0, 0 );

        work->state = 3;
        work->select = 0;
        work->count = 0;

        if ( GM_GameLevel == GM_LEVEL_VERYEASY )
        {
            GCL_ExecProc( work->time_proc, NULL );
            GV_DestroyActor( work );
        }
    }
}

static void hide_cursor( Work *work )
{
    int i;

    for ( i = 0; i < 9; i++ )
    {
        work->z_cur[ i ] = 0;
    }
}

static void DrawSaveDialog( Work *work )
{
    u_long *ot;
    u_short press;

    ot = DG_Chanl( 1 )->ot[ GV_Clock ];
    press = work->pad->press;

    switch ( work->select )
    {
    case 0:
        if ( work->count < 5 )
        {
            MENU_Locate( 45, 90, 0x10 );
            MENU_Color( 86, 137, 116 );
            MENU_Printf( "SAVE COMPLETED MISSION DATA?" );

            do_cursor( work, -115, -27, 230, 15, 255, 1 );
        }
        else if ( work->count < 10 )
        {
            MENU_Locate( 45, 90 - ( work->count - 4 ) * 8, 0x10 );
            MENU_Color( 86, 137, 116 );
            MENU_Printf( "SAVE COMPLETED MISSION DATA?" );

            do_cursor( work, -115, -27, 230, 15, 255, 1 );
        }
        else if ( work->count < 11 )
        {
            MENU_Locate( 45, 50, 0x10 );
            MENU_Color( 86, 137, 116 );
            MENU_Printf( "SAVE COMPLETED MISSION DATA?" );

            MENU_Locate( 100, 105, 0x10 );
            MENU_Color( 192, 192, 192 );
            MENU_Printf( "YES" );

            MENU_Locate( 200, 105, 0x10 );
            MENU_Color( 46, 72, 61 );
            MENU_Printf( "NO" );

            do_cursor( work, -115, -27, 230, 15, 255, 1 );
        }
        else if ( work->count < 14 )
        {
            MENU_Locate( 45, 50, 0x10 );
            MENU_Color( 86, 137, 116 );
            MENU_Printf( "SAVE COMPLETED MISSION DATA?" );

            MENU_Locate( 100, 105, 0x10 );
            MENU_Color( 192, 192, 192 );
            MENU_Printf( "YES" );

            MENU_Locate( 200, 105, 0x10 );
            MENU_Color( 46, 72, 61 );
            MENU_Printf( "NO" );

            do_cursor( work, ( work->count - 10 ) * 47 / 3 - 115, ( work->count - 10 ) * 5 - 27, 230 - ( work->count - 10 ) * 190 / 3, 15, 255, 1 );
        }
        else
        {
            work->select = 1;

            MENU_Locate( 45, 50, 0x10 );
            MENU_Color( 86, 137, 116 );
            MENU_Printf( "SAVE COMPLETED MISSION DATA?" );

            MENU_Locate( 100, 105, 0x10 );
            MENU_Color( 192, 192, 192 );
            MENU_Printf( "YES" );

            MENU_Locate( 200, 105, 0x10 );
            MENU_Color( 46, 72, 61 );
            MENU_Printf( "NO" );

            do_cursor( work, -68, -12, 40, 15, 255, 1 );
            set_kcb_color( work, 0, 0x6739 );
        }
        break;
    case 1:
        MENU_Locate( 45, 50, 0x10 );
        MENU_Color( 86, 137, 116 );
        MENU_Printf( "SAVE COMPLETED MISSION DATA?" );

        MENU_Locate( 100, 105, 0x10 );
        MENU_Color( 192, 192, 192 );
        MENU_Printf( "YES" );

        MENU_Locate( 200, 105, 0x10 );
        MENU_Color( 46, 72, 61 );
        MENU_Printf( "NO" );

        do_cursor( work, -68, -12, 40, 15, 255, 1 );

        if ( press & PAD_RIGHT )
        {
            work->select = 2;
            GM_SeSet2( 0, 63, SE_MENU_CURSOR );
        }
        else if ( press & PAD_CIRCLE )
        {
            GCL_ExecProc( work->end_proc, NULL );
            GV_DestroyActor( work );
        }
        else if ( press & PAD_CROSS )
        {
            GM_SeSet2( 0, 63, SE_MENU_EXIT );
            work->state = 4;
            work->time = 0;
            hide_cursor( work );
        }
        break;
    case 2:
        MENU_Locate( 45, 50, 0x10 );
        MENU_Color( 86, 137, 116 );
        MENU_Printf( "SAVE COMPLETED MISSION DATA?" );

        MENU_Locate( 100, 105, 0x10 );
        MENU_Color( 46, 72, 61 );
        MENU_Printf( "YES" );

        MENU_Locate( 200, 105, 0x10 );
        MENU_Color( 192, 192, 192 );
        MENU_Printf( "NO" );

        do_cursor( work, 28, -12, 40, 15, 255, 1 );

        if ( press & PAD_LEFT )
        {
            work->select = 1;
            GM_SeSet2( 0, 63, SE_MENU_CURSOR );
        }
        else if ( press & PAD_CIRCLE )
        {
            GM_SeSet2( 0, 63, SE_MENU_EXIT );
            work->state = 4;
            work->time = 0;
            hide_cursor( work );
        }
        else if ( press & PAD_CROSS )
        {
            GM_SeSet2( 0, 63, SE_MENU_EXIT );
            work->state = 4;
            work->time = 0;
            hide_cursor( work );
        }
        break;
    }

    draw_text( work, ot );
    work->count++;
}

static void DrawSaveDialogFadeOut( Work *work )
{
    u_long *ot;
    int shade, color, i;

    ot = DG_Chanl( 1 )->ot[ GV_Clock ];

    shade = 25 - work->time * 25 / 16;
    color = shade << 10 | shade << 5 | shade;

    if ( work->time <= 16 )
    {
        for ( i = 0; i < 1; i++ )
        {
            set_kcb_color( work, i, color );
        }
    }
    else
    {
        GCL_ExecProc( work->time_proc, NULL );
        GV_DestroyActor( work );
    }

    draw_text( work, ot );
}

static void Act( Work *work )
{
    switch ( work->state )
    {
    case 0:
        DrawFadeIn( work );
        break;
    case 1:
        DrawResultsText( work );
        CheckPad( work );
        break;
    case 2:
        DrawResultsFadeOut( work );
        DrawResultsTextFadeOut( work );
        break;
    case 3:
        DrawSaveDialog( work );
        break;
    case 4:
        DrawSaveDialogFadeOut( work );
        break;
    }

    Rank_Draw( work );
    work->time++;
}

static void Die( Work *work )
{
    int i;
    void *buffer;

    GM_FreePrim( work->prim );
    GM_FreePrim( work->prim_cur );

    for ( i = 0; i < 1; i++ )
    {
        buffer = get_buffer_ptr( &work->kcb[ i ] );
        GV_FreeMemory( GV_NORMAL_MEMORY, buffer );
    }
}

static void Init_Res_NT( Work *work, POLY_FT4 *poly, int x0, int y0, int x1, int y1, int abe )
{
    setPolyFT4( poly );
    setRGB0( poly, 64, 64, 64 );
    setXY4( poly, x0, y0, x1, y0, x0, y1, x1, y1 );
    SetSemiTrans( poly, abe );
}

static inline void InitTex( POLY_FT4 *poly, DG_TEX *tex, int x, int y )
{
    int x0, x1, y0, y1;

    x0 = tex->off_x;
    x1 = x0 + tex->w + x;
    y0 = tex->off_y;
    y1 = y0 + tex->h + y;

    setUV4( poly, x0, y0, x1, y0, x0, y1, x1, y1 );
    poly->tpage = tex->tpage;
    poly->clut = tex->clut;
}

static void Init_Res( Work *work, int name, POLY_FT4 *poly, int x0, int y0, int x1, int y1, int abe, int mode )
{
    DG_TEX *tex;

    Init_Res_NT( work, poly, x0, y0, x1, y1, abe );
    tex = DG_GetTexture( name );

    if ( mode == 0 )
    {
        InitTex( poly, tex, 1, 1 );
    }
    else if ( mode == 1 )
    {
        InitTex( poly, tex, 1, 0 );
    }
    else if ( mode == 2 )
    {
        InitTex( poly, tex, 0, 1 );
    }
    else if ( mode == 3 )
    {
        InitTex( poly, tex, 0, 0 );
    }
}

static int GetResources( Work *work, int map )
{
    POLY_FT4 *po;
    int i;

    GM_SetCurrentMap( map );

    work->font_x = 896;
    work->font_y = 256;
    work->clut_x = 896;
    work->clut_y = 276;

    work->prim = GM_MakePrim( DG_PRIM_SORTONLY | DG_PRIM_POLY_FT4, 16, NULL, NULL );
    work->prim_cur = GM_MakePrim( DG_PRIM_SORTONLY | DG_PRIM_POLY_FT4, 9, NULL, NULL );

    po = work->pol;
    i = 0;

    Init_Res( work, GV_StrCode( "back_l" ), po, -160, -112, 0, 112, 0, 0 );
    po++;
    work->z[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "back_r" ), po, 0, -112, 160, 112, 0, 0 );
    po++;
    work->z[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "rank_rank" ), po, -34, -94, 34, -82, 1, 0 );
    setRGB0( po, 46, 72, 61 );
    po++;
    work->z[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "rank_rank" ), po, -34, -94, 34, -82, 1, 0 );
    setRGB0( po, 46, 72, 61 );
    po++;
    work->z[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "rank_line1" ), po, 125, -57, 129, 13, 0, 1 );
    setRGB0( po, 82, 140, 123 );
    po++;
    work->z[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "rank_line1" ), po, -125, -57, -121, 13, 0, 1 );
    setRGB0( po, 82, 140, 123 );
    po++;
    work->z[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "rank_line2" ), po, 8, -52, 90, -51, 0, 2 );
    setRGB0( po, 140, 181, 181 );
    po++;
    work->z[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "rank_line2" ), po, 8, -38, 44, -37, 0, 2 );
    setRGB0( po, 140, 181, 181 );
    po++;
    work->z[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "rank_line2" ), po, 8, -24, 44, -23, 0, 2 );
    setRGB0( po, 140, 181, 181 );
    po++;
    work->z[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "rank_line2" ), po, 8, -10, 44, -9, 0, 2 );
    setRGB0( po, 140, 181, 181 );
    po++;
    work->z[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "rank_line2" ), po, 8, 4, 44, 5, 0, 2 );
    setRGB0( po, 140, 181, 181 );
    po++;
    work->z[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "rank_line2" ), po, 8, 18, 44, 19, 0, 2 );
    setRGB0( po, 140, 181, 181 );
    po++;
    work->z[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "rank_fox" ), po, -22, 34, 22, 42, 0, 0 );
    setRGB0( po, 165, 74, 74 );
    po++;
    work->z[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "rank_spe_camera" ), po, -22, 33, 22, 42, 0, 0 );
    setRGB0( po, 74, 107, 148 );
    po++;
    work->z[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "rank_spe_stealth" ), po, -22, 33, 22, 42, 0, 0 );
    setRGB0( po, 74, 107, 148 );
    po++;
    work->z[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "rank_spe_mugen" ), po, -22, 33, 22, 42, 0, 0 );
    setRGB0( po, 74, 107, 148 );
    po++;
    work->z[ i ] = 0;
    i++;

    po = work->pol_cur;
    i = 0;

    Init_Res( work, GV_StrCode( "cur_lu" ), po, 0, 0, 0, 0, 1, 0 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "cur_ru" ), po, 0, 0, 0, 0, 1, 0 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "cur_ld" ), po, 0, 0, 0, 0, 1, 0 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "cur_rd" ), po, 0, 0, 0, 0, 1, 0 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "cur_u" ), po, 0, 0, 0, 0, 1, 2 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "cur_d" ), po, 0, 0, 0, 0, 1, 2 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "cur_l" ), po, 0, 0, 0, 0, 1, 1 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "cur_r" ), po, 0, 0, 0, 0, 1, 1 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    Init_Res( work, GV_StrCode( "cur_c" ), po, 0, 0, 0, 0, 1, 3 );
    po++;
    work->z_cur[ i ] = 0;
    i++;

    work->pad = &GV_PadData[ 2 ];

    if ( GCL_GetOption( 'x' ) )
    {
        work->mode = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        work->mode = 0;
    }

    if ( GCL_GetOption( 'e' ) )
    {
        work->end_proc = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        work->end_proc = -1;
    }

    if ( GCL_GetOption( 't' ) )
    {
        work->time_proc = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        work->time_proc = -1;
    }

    for ( i = 0; i < 1; i++ )
    {
        work->text[ i ].string = GCL_GetString( GCL_NextStr() );
        work->text[ i ].visible = 0;
        init_font( work, i );
    }

    for ( i = 0; i < 1; i++ )
    {
        init_text( work, i );
        set_kcb_color( work, i, 0 );
    }

    if ( work->mode == 0 )
    {
        work->time = 0;
        work->state = 0;

        work->play_hours = GM_PlayTimeHours;
        work->play_minutes = GM_PlayTimeSeconds / 60;
        work->play_seconds = GM_PlayTimeSeconds % 60;

        work->mc_no = 0;
        work->radar_used = 0;
        work->stealth_used = 0;
        work->bandana_used = 0;
        work->spe_no = 0;
        work->camera_unlocked = 0;
        work->stealth_unlocked = 0;
        work->bandana_unlocked = 0;

        work->count = 0;
        CalculateRank( work );
    }
    else if ( work->mode == 1 )
    {
        for ( i = 0; i < 16; i++ )
        {
            work->z[ i ] = 0;
        }

        set_kcb_color( work, 0, 0 );
        work->state = 3;

        work->select = 0;
        work->count = 0;
    }

    Rank_Draw( work );
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewRanking( int name, int where )
{
    Work *work;

    GM_GameStatus |= STATE_ALL_OFF;

    work = GV_NewActor( GV_ACTOR_MANAGER, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "rank.c" );
        if ( GetResources( work, where ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}
