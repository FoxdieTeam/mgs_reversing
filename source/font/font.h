#ifndef __MGS_FONT_H__
#define __MGS_FONT_H__

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#define TOP_KINSOKU_MASK    0x4000
#define BACK_KINSOKU_MASK   0x2000

#define FONT_SIZE_W     12
#define FONT_SIZE_H     12

#define RUBI_SIZE_W     6
#define RUBI_SIZE_H     6

#define FONT_ONE_SIZE   (FONT_SIZE_W*FONT_SIZE_H/4)
#define FONT_LINE_LEN   18

#define FONT_HIRA_NUM   0x53
#define FONT_KATA_NUM   0x56
#define FONT_KIGOU_NUM  0x1E

#define FONT_HIRA_TOP   0
#define FONT_KATA_TOP   (FONT_HIRA_NUM)
#define FONT_KIGOU_TOP  (FONT_HIRA_NUM+FONT_KATA_NUM)
#define FONT_ZEN_TOP    (FONT_HIRA_NUM+FONT_KATA_NUM+FONT_KIGOU_NUM)

#define SP_COMMAND  0x8023
#define SP_SOUKON   0x8123
#define SP_SPACE    0x9001
#define SP_JTEN	    0x9002
#define SP_JMARU    0x9003
#define SP_JTOUTEN  0x9004
#define SP_MACRON   0x9006
#define SP_CHEVRON  0x9015
#define SP_CROSS    0x9018
#define SP_SQUARE   0x901D
#define SP_TRIANGLE 0x901E
#define SP_CIRCLE   0x9024

#define CODE( a )       ( (a) | 0x8000 )
#define IS_HANKAKU( a ) ( (a) < 0x8100 )

#define IS_BLOCK_END_CODE( _code ) \
	( ( (_code) == SP_JTEN ) || ( (_code) == SP_JTOUTEN ) || ( (_code) == CODE( '}' ) ) )

#define IS_BRACKET_CODE( _code ) \
    ( (_code) == 0x9009 || (_code) == 0x900A || \
      (_code) == 0x900B || (_code) == 0x900C || \
      (_code) == 0x900D || (_code) == 0x900E || \
      (_code) == SP_CHEVRON )

typedef struct _KCB {
    char  c_width;
    char  c_height;
    char  c_skip;
    char  l_skip;
    char  t_skip;
    char  color;
    char  flag;
    char  max_width;
    RECT *rect_ptr;
    RECT  rect;
    void *buffer;
    short row;
    short width;
    short height;
    short max_height;
    RECT  crect;
    void *cbuffer;
} KCB;

#define FONT_TYPE( _code )  (((_code)-0x9A00)/0x200)

#define FONT_NO_ORIKAESHI   0x01    // No line break
#define FONT_NO_KINSOKU     0x02    // No line break control
#define FONT_CLEAN          0x10

/* font.c */
void  font_load( void );
void  font_set_font_addr( int type, void *addr );
void  font_free( void );
int   font_init_kcb( KCB *kcb, RECT *rect, int x, int y );
int   font_set_kcb( KCB *kcb, int width, int height, int c_skip, int l_skip, int t_skip, int flag );
void  font_set_color( KCB *kcb, int code, int fore, int back );
int   font_get_buffer_size( KCB *kcb );
void  font_set_buffer( KCB *kcb, void *buf );
void *font_get_buffer_ptr( KCB *kcb );
void  font_set_rubi_display_mode( int flag );
long  font_draw_string( KCB *kcb, long xtop, long ytop, const char *string, long color );
void  font_clear( KCB *kcb );
void  font_update( KCB *kcb );
void  font_clut_update( KCB *kcb );
void  font_print_string( KCB *kcb, const char *string );

#endif // __MGS_FONT_H__
