#include "game.h"

/*---------------------------------------------------------------------------*/

#define BODY_DATA   GV_StrCode( "val_wep" )
#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_IRTEXTURE )

#define WEAPON_DATA GV_StrCode( "barrel" )
#define WEAPON_FLAG ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_IRTEXTURE )

#define MOTION_DATA GV_StrCode( "val_15a" )

#define BULLET_FLAG ( BULLET_FLASHHEAVY | BULLET_RECOILSPARK | BULLET_BLAST )
#define TARGET_FLAG ( TARGET_AVAIL | TARGET_POWER | TARGET_SEEK )

#define SEGMENT_ATR ( HZD_SEG_NO_NAVIGATE )

typedef struct {
    SVECTOR vertices[4];
    DG_PRIM *prim;
} SHADOW;

typedef struct _Work {
    GV_ACT         actor;
    int            map;
    CONTROL        control;
    OBJECT         body;
    OBJECT         weapon;
    MOTION_CONTROL m_ctrl;
    MOTION_SEGMENT m_segs[17];
    SVECTOR        target_pos;
    SVECTOR        rots[16];
    SVECTOR        adjust[16];
    MATRIX         light[2];
    TARGET        *target;
    TARGET        *push;
    int            gravity;
    int            action;

    char           pad674[0x10];
    int            field_684;
    int            field_688;
    int            field_68C;
    int            field_690;
    int            field_694;
    int            field_698;
    int            field_69C;
    int            field_6A0;
    int            field_6A4;
    int            life;
    int            field_6AC;
    int            field_6B0;
    int            field_6B4;
    int            field_6B8;
    int            field_6BC;
    int            field_6C0;

    SVECTOR        pos;
    SVECTOR        rot;
    SHADOW         shadow;
    DVECTOR        positions[4][4];
    short          cur_pos_x;
    short          cur_pos_y;
    short          next_pos_x;
    short          next_pos_y;
    int            cur_dir;
    int            directions[4];

    short          field_754;
    short          field_756;
    int            field_758;
    int            field_75C;

    char           pad760[4];

    int            field_764;
    int            next_dir;
    int            field_76C;
    int            field_770;
    int            field_774;
    int            field_778;
    int            field_77C;
    int            field_780;
    int            field_784;
    int            field_788;
    int            field_78C;
    int            field_790;
    int            field_794;
    int            field_798;
    int            field_79C;
    short          field_7A0;
    short          field_7A2;
    SVECTOR        field_7A4;
    SVECTOR        field_7AC;
    int            field_7B4;
    char           pad7B8[0x1C];
    int            stage;
    int            field_7D8;
    char           field_7DC[32][2]; // could be smaller
    int            field_81C;
    int            field_820;
    int            field_824;
    int            field_828;
    int            field_82C;
    int            field_830;
    int            field_834;
    int            field_838;
    int            field_83C;
    int            field_840;
    char           pad844[0x34];
    SVECTOR        field_878;
    char           pad880[0x50];
    int            field_8D0;
    int            field_8D4;
    int            field_8D8;
    int            field_8DC;
    int            field_8E0;
    int            field_8E4;
    int            field_8E8;
    int            field_8EC;
    int            field_8F0;
    MENU_BAR_CONF  lifebar;
    int            life_total;
    int            field_904;
    char           pad908[4];
    int            field_90C;
    SVECTOR        sound_pos;
    int            field_918;
    int            field_91C;
    int            field_920;
    int            field_924;
    HZD_SEG        segment;
    int            field_938;
    int            field_93C;
    int            field_940;
    int            field_944;
    int            field_948;
    int            field_94C;
    int            field_950;
} Work;

/*---------------------------------------------------------------------------*/

/* valcact.c */
void Valcan_800D9B3C(Work *work);
void Valcan_800D9B5C(Work *work);

/* think.c */
void Valcan_800DD03C(Work *work);
void Valcan_800DD578(Work *work);
