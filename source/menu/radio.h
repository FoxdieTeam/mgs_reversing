#ifndef __MGS_MENU_RADIO_H__
#define __MGS_MENU_RADIO_H__

#include "menuman.h"

typedef struct RadioIncomingCall {
    short field_0;
    short field_2_timer; // counts down then call is missed
    int   field_4;
    int   field_8;
} RadioIncomingCall;

typedef struct RadioCoordsStru_8009E6FC {
    char field_0;
    char field_1;
    char field_2;
    char field_3;
    char field_4;
    char field_5;
} RadioCoordsStru_8009E6FC;

typedef struct MENU_CURPOS {
    char mes[ 32 ];
    int  num;
} MENU_CURPOS;

typedef struct SELECT_INFO {
    short       xofs;
    short       yofs;
    short       current;
    short       top;
    char        max_num;
    short       move_dir;
    short       move_dir_delay;

    // TODO: investigate, some number value
    short       field_E;

    short       width;
    short       height;
    short       enable;
    short       open_count;

    // TODO: investigate, probably upper_n
    short       field_18;

    KCB        *kcb;
    const char *message;
    MENU_CURPOS menu[ 0 ];
} SELECT_INFO;

struct _MENU_OBJENT;

typedef void ( *MENUOBJFUNC )( MenuPrim *, struct _MENU_OBJENT * );

typedef struct _MENU_OBJENT {
    int state;
    int time;
    MENUOBJFUNC func;
    void *data;
} MENU_OBJENT;

typedef struct _MOJI_OBJ {
    char pad[4];
    const char *message;
    int x;
    int dx;
    int y;
    int dy;
    int color;
} MOJI_OBJ;

typedef struct _LINE_OBJ {
    char pad[4];
    int x0;
    int dx0;
    int y0;
    int dy0;
    int x1;
    int dx1;
    int y1;
    int dy1;
    int color;
} LINE_OBJ;

typedef struct _CURSOR_OBJ {
    char pad[4];
    int x;
    int dx;
    int y;
    int dy;
    int w;
    int dw;
    int h;
    int dh;
    int color; /* unused */
} CURSOR_OBJ;

typedef struct _MENU_OBJ {
    char pad[4];
    int x;
    int dx;
    int y;
    int dy;
    SELECT_INFO *info;
} MENU_OBJ;

typedef struct MENU_OBJBUF {
    MENU_OBJENT obj[12];
    MOJI_OBJ moji[4];
    LINE_OBJ line[6];
    MENU_OBJ menu;
    CURSOR_OBJ cursor;
} MENU_OBJBUF;

typedef struct _RadioUnknown
{
    char         coords[7][4];
    unsigned int color1;
    unsigned int color2;
} RadioUnknown;

typedef struct Radio_8009E664
{
    unsigned char x0, y0, w, h;
    unsigned char r0, g0, b0, code;
} Radio_8009E664;

// Those structs describe the structure of
// ".res" files.
//
// Note that 'r' (0x72) can be either a ".rar",
// ".res" or ".rpk" file. It looks like different
// ".res" files could have different data structure,
// for example "rubi.res" file has a different structure
// and it is not described by those structs.
//
// TODO: Is radio.h the right header file for this?
typedef struct TIM_DATA
{
    u_int   bnum;
    RECT    rect;
    u_short data[0];
} TIM_DATA;

typedef struct TIM
{
    int      id;
    int      flag;
    TIM_DATA clut;
    u_short  clut_data[16];
    TIM_DATA pixel;
} TIM;

/* radio.c */
void FadeCodecScreen(MenuWork *work, u_long *ot, int opacity);
void sub_8003FD50(MenuPrim *pMenuPrim, int xoff, int yoff, int param_4, RadioUnknown *pRadioUnknown, int abe);
void sub_8003FFB0(MenuPrim *pGlue, int x0, int y0, int rgb);
void menu_radio_codec_helper_helper14_helper_80040034(MenuPrim *pGlue, int param_2, int param_3, int param_4);
void menu_radio_codec_helper_helper14_helper2_800401AC(MenuPrim *pGlue, int param_2, int param_3);
void menu_radio_codec_helper_helper14_helper5_800402A0(MenuPrim *pGlue, int param_2, int param_3, int param_4);
void menu_RadioCall_helper_800403E4(void);
void menu_radio_update_helper3_80040498(MenuPrim *pGlue);
void menu_radio_codec_helper_helper14_helper3_80040590(MenuPrim *pGlue, Radio_8009E664 *param_2, int cnt, int xoff, int yoff);
void menu_radio_codec_helper_helper14_helper6_helper_8004064C(MenuPrim *pGlue, int xpos, int ypos, int color, int idx);
void menu_radio_codec_helper_helper14_helper6_800407A4(MenuPrim *pGlue, int xpos, int ypos, int flags);
void menu_radio_codec_helper_helper14_helper4_800408BC(MenuPrim *pGlue, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
void menu_radio_codec_helper_helper15_80040B8C(MenuPrim *pGlue);
void menu_radio_codec_helper_helper14_80040DC4(MenuWork *work, int param_2);
void init_radio_message_board_80040F74(MenuWork *work);
void menu_radio_codec_helper__helper13_800410E4(MenuWork *work, char *string);
void sub_80041118(MenuWork *work);
int draw_radio_message(MenuWork *work, u_long *ot);
void sub_8004124C(MenuWork *work);
int menu_radio_codec_helper_helper12_80041280(MenuWork *work, u_long *ot, GV_PAD *pPad);
void draw_radio_wait_mark(MenuWork *work, u_long *ot);
void menu_radio_init(MenuWork *work);
void menu_radio_kill(MenuWork *work);
// void MENU_RadioCall(int param_1, int param_2, int param_3);
void MENU_SetLoad(int procNameHashed, char *param_2, short param_3);
// void MENU_ResetCall(void);
// void MENU_SetRadioCallbackProc(int proc_id);
void menu_number_init(MenuWork *work);
void menu_number_kill(MenuWork *work);
// void _menu_number_draw(MenuPrim *ot, TextConfig *pSettings, int number);
// void _menu_number_draw_string(MenuPrim *pGlue, TextConfig *pTextConfig, const char *str);
void menu_number_draw_magazine(MenuWork *work, u_long *ot, int xoff, int yoff, int pMagSize, int pAmmo, int pSubCnt2);
int menu_number_draw(MenuWork *work, u_long *ot, int xpos, int ypos, int number, int flags);
int menu_number_draw_number2(MenuWork *work, int xpos, int ypos, int current, int total);
int menu_number_draw_string(MenuWork *work, u_long *ot, int xpos, int ypos, const char *str, int flags);
void menu_set_string2(void);
// void _menu_number_draw_string2(MenuPrim *pGlue, TextConfig *pTextConfig, const char *str);
// void menu_restore_nouse(void);
// void menu_init_nouse(void);
void menu_draw_nouse(MenuPrim *pGlue, int offset_x, int offset_y);
void menu_draw_frozen(MenuPrim *pGlue, int offset_x, int offset_y);
void menu_draw_triangle(MenuPrim *pGlue, Menu_Triangle *pTriangle);

// from game/jimctrl.c
void *menu_radio_codec_helper_helper17_80038678(void);

#endif // __MGS_MENU_RADIO_H__
