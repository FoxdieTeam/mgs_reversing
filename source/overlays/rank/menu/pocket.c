#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "mts.h"
#include "taskid.h"
#include "game.h"
#include "menu/radio.h"
#include "menu/menuman.h"

/*---------------------------------------------------------------------------*/

typedef struct _Work {
    GV_ACT    actor;
    KCB       kcb;
    int       proc_id;
    int       field_50;
    MenuPrim *prim_ptr;
    MenuPrim  prim;
    char      primbuf[2][0x2000];
} Work;

const char rank_dword_800E03BC[] = "id::%d\n";
const char rank_dword_800E03C4[] = "------------\n";
const char rank_dword_800E03D4[] = "SERIAL:0x%08x=%d(10)\n";
const char rank_dword_800E03EC[] = "------------CHANGE BIGBOSS\n";
const char rank_dword_800E0408[] = "------------%08x\n";
const char rank_dword_800E041C[] = "-----------------------------\n";

/*---------------------------------------------------------------------------*/

extern GV_PAD *GM_CurrentPadData;

extern char  rank_dword_800C326C[];
extern char  rank_dword_800E06E4[];

extern int    rank_dword_800E1870;
extern int    rank_dword_800E1874;
extern int    rank_dword_800E1878;
extern int    rank_dword_800E187C;
extern MENU_OBJBUF *pocket_objbuf;
extern int    rank_dword_800E18A0;
extern char  *rank_dword_800C330C[];

void rank_800CDFC8( MenuPrim *prim, SELECT_INFO *info );

/*---------------------------------------------------------------------------*/

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CBD14.s")
#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CC014.s")
#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CC104.s")
#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CC19C.s")
#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CC1E0.s")
#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CC260.s")

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CC3D4.s") // pocket_cardman_save_file
#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CC658.s") // pocket_cardman_load_file

int pocket_cardman_send_result( int arg0 )
{
    rank_dword_800E1874 = arg0;
    mts_slp_tsk();
    return rank_dword_800E1878;
}

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CC738.s") // pocket_cardman_task
#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CC798.s") // pocket_cardman_init

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CC7C0.s")
#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CCDC4.s")
#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CCEC4.s")
#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CCF10.s")
#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CCF64.s")
#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CCFC4.s")

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CD074.s")
void rank_800CD074( Work *work );

void move_coord( int *coord, int num )
{
    int i;

    for ( i = 0; i < num; i++, coord += 2 )
    {
        coord[ 0 ] += coord[ 1 ];
    }
}

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CD1A8.s") // pocket_do_obj_moji
void rank_800CD1A8( MenuPrim *prim, MENU_OBJENT *obj );

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CD230.s") // pocket_do_obj_line
void rank_800CD230( MenuPrim *prim, MENU_OBJENT *obj );

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CD32C.s") // pocket_do_cursor
void rank_800CD32C( MenuPrim *prim, MENU_OBJENT *obj );

void pocket_do_obj_menu( MenuPrim *prim, MENU_OBJENT *obj )
{
    MENU_OBJ *menu;

    menu = obj->data;

    if ( obj->state == 1 )
    {
        move_coord( &menu->x, 2 );
    }

    menu->info->xofs = menu->x >> 16;
    menu->info->yofs = menu->y >> 16;
    rank_800CDFC8( prim, menu->info );
}

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CD4E4.s") // pocket_init_objects
void rank_800CD4E4( void );

void pocket_close_objects( void )
{
    GV_FreeMemory( GV_PACKET_MEMORY0, pocket_objbuf );
}

void pocket_set_moji_obj( int index, int x, int y, int time, int message )
{
    MENU_OBJENT *obj;
    MOJI_OBJ *moji;

    obj = &pocket_objbuf->obj[ index ];
    moji = &pocket_objbuf->moji[ index ];

    moji->message = rank_dword_800C330C[ message ];

    obj->func = rank_800CD1A8;
    obj->data = moji;

    if ( message < 0 )
    {
        obj->state = 0;
        return;
    }

    if ( time <= 0 )
    {
        moji->x = x << 16;
        moji->y = y << 16;
        obj->state = 2;
    }
    else
    {
        moji->dx = ( ( x << 16 ) - moji->x ) / time;
        moji->dy = ( ( y << 16 ) - moji->y ) / time;
        obj->state = 1;
    }

    moji->color = 0x748956;
    obj->time = time;
}

void pocket_set_menu_obj( int index, int x, int y, int time, SELECT_INFO *info )
{
    MENU_OBJENT *obj;
    MENU_OBJ *menu;

    obj = &pocket_objbuf->obj[ index ];
    menu = &pocket_objbuf->menu;

    obj->func = pocket_do_obj_menu;
    obj->data = menu;

    if ( time <= 0 )
    {
        menu->x = x << 16;
        menu->y = y << 16;
        obj->state = 2;
    }
    else
    {
        menu->dx = ( ( x << 16 ) - menu->x ) / time;
        menu->dy = ( ( y << 16 ) - menu->y ) / time;
        obj->state = 1;
    }

    menu->info = info;
    obj->time = time;
}

void pocket_set_line_obj( int index, int x0, int y0, int x1, int y1, int time )
{
    MENU_OBJENT *obj;
    LINE_OBJ *line;

    obj = &pocket_objbuf->obj[ index ];
    line = &pocket_objbuf->line[ index - 5 ];

    obj->func = rank_800CD230;
    obj->data = line;

    if ( time <= 0 )
    {
        line->x0 = x0 << 16;
        line->y0 = y0 << 16;
        line->x1 = x1 << 16;
        line->y1 = y1 << 16;
        obj->state = 2;
    }
    else
    {
        line->dx0 = ( ( x0 << 16 ) - line->x0 ) / time;
        line->dy0 = ( ( y0 << 16 ) - line->y0 ) / time;
        line->dx1 = ( ( x1 << 16 ) - line->x1 ) / time;
        line->dy1 = ( ( y1 << 16 ) - line->y1 ) / time;
        obj->state = 1;
    }

    line->color = 0x3d482e;
    obj->time = time;
}

void pocket_set_obj_off( int index )
{
    pocket_objbuf->obj[ index ].state = 0;
}

void pocket_set_cursor( int x, int y, int w, int h, int time )
{
    MENU_OBJENT *obj;
    CURSOR_OBJ *cursor;

    obj = &pocket_objbuf->obj[ 11 ];
    cursor = &pocket_objbuf->cursor;

    obj->func = rank_800CD32C;
    obj->data = cursor;

    if ( time <= 0 )
    {
        cursor->x = x << 16;
        cursor->y = y << 16;
        cursor->w = w << 16;
        cursor->h = h << 16;
        obj->state = 2;
    }
    else
    {
        cursor->dx = ( ( x << 16 ) - cursor->x ) / time;
        cursor->dy = ( ( y << 16 ) - cursor->y ) / time;
        cursor->dw = ( ( w << 16 ) - cursor->w ) / time;
        cursor->dh = ( ( h << 16 ) - cursor->h ) / time;
        obj->state = 1;
    }

    obj->time = time;
}

void pocket_do_objects( void *prim )
{
    MENU_OBJENT *obj;
    int i;

    obj = pocket_objbuf->obj;

    for ( i = 0; i < 12; i++, obj++ )
    {
        if ( obj->state == 0 ) continue;

        if ( obj->time < 0 )
        {
            obj->time++;
        }
        else
        {
            obj->func( prim, obj );
            if ( obj->state == 1 && --obj->time == 0 ) obj->state = 2;
        }
    }
}

void pocket_set_sprt_default( SPRT *sprt )
{
    LSTORE( 0x80808080, &sprt->r0 );
    setSprt( sprt );
    setClut( sprt, 960, 510 );
}

void pocket_draw_string( Work *work, char *string )
{
    KCB *kcb;
    int height;

    kcb = &work->kcb;

    height = kcb->height;
    kcb->height = 14;
    font_clear( kcb );
    kcb->height = height;

    font_draw_string( kcb, 0, 0, string, 0 );
    font_update( kcb );
}

void pocket_show_message( Work *work, u_long *ot )
{
    KCB *kcb;
    SPRT *sprt;

    kcb = &work->kcb;
    _NEW_PRIM( sprt, work->prim_ptr );
    pocket_set_sprt_default( sprt );
    setXY0( sprt, 160 - kcb->max_width / 2, 200 );
    setUV0( sprt, 0, 4 );
    setWH( sprt, 252, 14 );
    addPrim( ot, sprt );
}

void pocket_close_select_info( SELECT_INFO *info )
{
    if ( info != NULL )
    {
        GV_FreeMemory( GV_PACKET_MEMORY0, info );
    }
}

void pocket_alloc_select_info( SELECT_INFO **info, int num )
{
    if ( *info == NULL )
    {
        *info = GV_AllocMemory( GV_PACKET_MEMORY0, sizeof(SELECT_INFO) + num * sizeof(MENU_CURPOS) );
        if ( *info == NULL )
        {
            printf( rank_dword_800E06E4 );
        }
    }
}

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CDCF4.s")

void rank_800CDEB8( Work *work, char **mes, int menu_num, int initial, char *message, SELECT_INFO *info )
{
    MENU_CURPOS *menu;
    int i;

    menu = info->menu;
    for ( i = 0; i < menu_num; i++ )
    {
        strcpy( menu->mes, mes[ i ] );
        menu->num = i;
        menu++;
    }

    info->kcb = &work->kcb;
    info->max_num = menu - info->menu;
    info->current = initial;
    info->top = 0;
    info->message = message;
    info->field_E = 1;
    info->xofs = 160;
    info->yofs = 128;
    info->width = 64;
    info->height = 32;
    info->move_dir = 0;
    info->enable = 1;
}

void rank_800CDFC8( MenuPrim *prim, SELECT_INFO *info )
{
    int        i;
    int        xpos, ypos;
    TextConfig config;

    config.flags = 0x12;
    if ( info->enable != 0 )
    {
        config.color = 0x66748956;
    }
    else
    {
        config.color = 0x663d482e;
    }
    config.xpos = info->xofs;
    config.ypos = info->yofs;
    _menu_number_draw_string2( prim, &config, info->message );

    if ( info->max_num == 1 )
    {
        xpos = info->xofs;
    }
    else
    {
        xpos = info->xofs - info->width / 2;
    }

    for ( i = 0; i < info->max_num; i++, xpos += info->width )
    {
        config.xpos = xpos;
        ypos = info->yofs;
        config.ypos = ypos + 12;

        if ( i == info->current )
        {
            config.color = 0x66748956;
            if ( info->enable != 0 )
            {
                ypos += 16;
                pocket_set_cursor( config.xpos, ypos, info->height, 12, 2 );
            }
        }
        else
        {
            config.color = 0x663d482e;
        }
        _menu_number_draw_string2( prim, &config, info->menu[ i ].mes );
    }
}

int rank_800CE148( GV_PAD *pad, int *res, SELECT_INFO *info )
{
    u_short status;

    status = pad->status;
    if ( info->max_num > 1 )
    {
        if ( status & PAD_LEFT )
        {
            if ( info->current != 0 )
            {
                GM_SeSet2( 0, 63, SE_MENU_CURSOR );
                info->current = 0;
            }
        }
        else if ( status & PAD_RIGHT )
        {
            if ( info->current == 0 )
            {
                GM_SeSet2( 0, 63, SE_MENU_CURSOR );
                info->current = 1;
            }
        }
    }

    if ( pad->press & PAD_CIRCLE )
    {
        *res = info->menu[ info->current ].num;
        GM_SeSet2( 0, 63, SE_MENU_SELECT );
        return 1;
    }

    if ( pad->press & PAD_CROSS )
    {
        GM_SeSet2( 0, 63, SE_MENU_EXIT );
        *res = info->field_E;
        return 1;
    }

    return 0;
}

void rank_800CE260( MenuPrim *prim, u_long *ot )
{
    POLY_F3 *poly;

    if ( ( GV_Time % 16 ) >= 4 )
    {
        _NEW_PRIM( poly, prim );

        poly->x1 = 288;
        poly->y1 = 210;
        poly->x0 = poly->x1 - 4;
        poly->x2 = poly->x1 + 4;
        poly->y2 = poly->y1 - 4;
        poly->y0 = poly->y2;

        LSTORE( 0x80808080, &poly->r0 );
        setPolyF3( poly );
        addPrim( ot, poly );
    }
}

#pragma INCLUDE_ASM("asm/overlays/rank/rank_800CE330.s")
int rank_800CE330( Work *work, GV_PAD *pad, int field_50 );

void rank_800CEBA8( Work *work ) // Act
{
    u_long *ot;

    work->prim_ptr->next = work->prim_ptr->buf[ GV_Clock ];
    work->prim_ptr->end = work->prim_ptr->next + 0x2000;

    ot = DG_Chanl( 1 )->ot[ GV_Clock ];
    work->prim_ptr->ot = ot;

    if ( rank_800CE330( work, &GM_CurrentPadData[ 2 ], work->field_50 ) )
    {
        GV_DestroyActor( work );
    }
}

void rank_800CEC40( Work *work ) // Die
{
    GCL_ARGS arg;
    long data[2];

    GV_ResetPacketMemory();
    GV_PauseLevel &= ~GV_PAUSE_STOP;
    DG_RestartMainChanlSystem();

    if ( work->proc_id >= 0 )
    {
        arg.argc = 2;
        arg.argv = data;
        data[ 0 ] = rank_dword_800E1870;
        data[ 1 ] = rank_dword_800C326C[ 1 ] - 48;
        GCL_ForceExecProc( work->proc_id, &arg );
    }
}

void *rank_800CECC0( int arg0 )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_MANAGER, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, rank_800CEBA8, rank_800CEC40, "pocket.c" );

        if ( GCL_GetOption( 'p' ) )
        {
            work->proc_id = GCL_GetNextInt();
        }
        else
        {
            work->proc_id = -1;
        }

        work->prim.buf[ 0 ] = work->primbuf[ 0 ];
        work->prim.buf[ 1 ] = work->primbuf[ 1 ];
        work->prim_ptr = &work->prim;

        GV_PauseLevel |= GV_PAUSE_STOP;

        DG_StopMainChanlSystem();
        DG_BackGroundBlack();
        GV_SetPacketTempMemory();

        rank_800CD074( work );
        rank_800CD4E4();

        work->field_50 = arg0;

        if ( arg0 == 0 )
        {
            rank_dword_800E187C = 2;
        }
        else
        {
            rank_dword_800E187C = 3;
        }

        rank_dword_800E1878 = -1;

        mts_wup_tsk( MTSID_POCKET );

        rank_dword_800E18A0 = 0;
    }
    return (void *)work;
}

void *rank_800CEDCC( void )
{
    return rank_800CECC0( 0 );
}

void *rank_800CEDEC( void )
{
    return rank_800CECC0( 1 );
}
