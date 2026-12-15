#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

typedef struct
{
    int   index; /* poly index */
    short x0, y0;
    short x1, y1;
} BrfPolyRect;

typedef struct
{
    short type;
    short flag;
    short x0, y0;
    short x1, y1;
    int   tex_id;
} BrfLayout;

typedef struct
{
    short time;
    short scene;
} BrfKeyframe;

typedef struct
{
    int         len;
    const char *text;
} BrfText;

/* Pan/zoom state of one of the three zoomable views */
typedef struct
{
    int x;
    int y;
    int scale;
} BrfView;

typedef struct _Work
{
    GV_ACT     actor;                     /* 0x000 */
    DG_PRIM   *f4_prim;                   /* 0x020: f4_polys */
    DG_PRIM   *prim_24;                   /* 0x024: two POLY_FT4 written in place */
    DG_PRIM   *main_prim;                 /* 0x028: polys */
    DG_PRIM   *small_prim;                /* 0x02C: small_polys */
    DG_PRIM   *sub_prim;                  /* 0x030: sub_polys */
    POLY_FT4   small_polys[15];           /* 0x034 */
    POLY_FT4   polys[840];                /* 0x28C */
    POLY_FT4   sub_polys[200];            /* 0x85CC */
    POLY_FT4  *poly_buf;                  /* 0xA50C */
    POLY_F4    f4_polys[5];               /* 0xA510 */
    int        index;                     /* 0xA588: briefing index (selected item) */
    char       pad_A58C[0x4];             /* 0xA58C */
    /* per-poly visibility flags (shifted into the poly tag before drawing) */
    u_char     f4_flags[5];               /* 0xA590 */
    u_char     prim_24_flags[2];          /* 0xA595 */
    u_char     poly_flags[840];           /* 0xA597 */
    u_char     sub_flags[200];            /* 0xA8DF */
    u_char     small_flags[15];           /* 0xA9A7 */
    u_char     glyph_flags[840];          /* 0xA9B6: 1 if the text poly shows a glyph (not a space) */
    char       pad_ACFE[0x2];             /* 0xACFE */
    GV_PAD    *pad;                       /* 0xAD00 */
    int        map;                       /* 0xAD04 */
    DG_TEX    *textures;                  /* 0xAD08 */
    int       *tex_ids;                   /* 0xAD0C */
    int        n_textures;                /* 0xAD10 */
    int        n_images;                  /* 0xAD14 */
    int       *image_ids;                 /* 0xAD18 */
    DG_IMAGE **images;                    /* 0xAD1C */
    int        scene;                     /* 0xAD20 */
    int        field_AD24;                /* 0xAD24 */
    int        time;                      /* 0xAD28 */
    int        field_AD2C;                /* 0xAD2C */
    int        field_AD30;                /* 0xAD30: per-scene animation counter */
    int        field_AD34;                /* 0xAD34: per-scene animation counter */
    int        field_AD38;                /* 0xAD38 */
    int        field_AD3C;                /* 0xAD3C */
    int        field_AD40;                /* 0xAD40 */
    int        mouth;                     /* 0xAD44: last lip-sync state */
    int        mouth_changed;             /* 0xAD48 */
    char       pad_AD4C[0x4];             /* 0xAD4C */
    int        key_index;                 /* 0xAD50 */
    int        key_time;                  /* 0xAD54 */
    int        key_scene;                 /* 0xAD58 */
    int        scene_changed;             /* 0xAD5C */
    int        lipsync;                   /* 0xAD60: jimctrl_helper_80037F68() result */
    char       pad_AD64[0x8];             /* 0xAD64 */
    int        lipsync2;                  /* 0xAD6C */
    int        mouth2;                    /* 0xAD70 */
    int        field_AD74;                /* 0xAD74 */
    BrfView    view[3];                   /* 0xAD78 */
    int        move_dir;                  /* 0xAD9C: 0 right, 1 left, 2 up, 3 down */
    int        move_state;                /* 0xADA0 */
    int        view_mode;                 /* 0xADA4 */
    int        zoom_dir;                  /* 0xADA8: 4 triangle (scale up), 5 square (scale down) */
    int        zoom_state;                /* 0xADAC */
    int        zoom_count;                /* 0xADB0 */
    char       pad_ADB4[0x4];             /* 0xADB4 */
    int        field_ADB8;                /* 0xADB8: polys are drawn from poly_buf while < 5 */
    int        field_ADBC;                /* 0xADBC */
    int        field_ADC0;                /* 0xADC0 */
    char       no_skip;                   /* 0xADC4 */
    char       pad_ADC5[0x3];             /* 0xADC5 */
} Work;

#define BRF_SET_UV(poly, tex)                                                       \
    {                                                                               \
        int offx, offx2, offx3;                                                     \
        int offy, offy2;                                                            \
                                                                                    \
        offx = (tex)->off_x;                                                        \
        offx2 = offx + (tex)->w;                                                    \
        offy = (tex)->off_y;                                                        \
        offx3 = offx2 + 1;                                                          \
        offy2 = offy + (tex)->h + 1;                                                \
                                                                                    \
        setUV4((poly), offx, offy, offx3, offy, offx, offy2, offx3, offy2);        \
        (poly)->tpage = (tex)->tpage;                                               \
        (poly)->clut = (tex)->clut;                                                 \
    }

void brf_800CCBD4();
void brf_800CB23C();
void brf_800CAE84();
void brf_800CB5F4();
void brf_800D1BDC();
void brf_800CC5E4();
void brf_800CF4E0();
void brf_800CF5A8();
DG_TEX *brf_800CABF4();

const char brf_dword_800E13BC[28] = "      GROUP, AS AN ADVISOR.";
const char brf_dword_800E13D8[28] = "      ABOLITION PROPOSAL";
const char brf_dword_800E13F4[24] = "      NUCLEAR WEAPON";
const char brf_dword_800E140C[24] = "      NATIONALLY HOSTED";
const char brf_dword_800E1424[20] = "      WORLD'S FIRST";
const char brf_dword_800E1438[24] = "      COMMITTEE, THE";
const char brf_dword_800E1450[28] = "1996  ATTENDS THE CANBERRA";
const char brf_dword_800E146C[20] = "      MAGAZINES.";
const char brf_dword_800E1480[20] = "      INFORMATION";
const char brf_dword_800E1494[20] = "      AND US NAVAL";
const char brf_dword_800E14A8[28] = "      INFORMATION MAGAZINES";
const char brf_dword_800E14C4[28] = "      WRITES FOR ASSORTED";
const char brf_dword_800E14E0[16] = "      ANALYST.";
const char brf_dword_800E14F0[28] = "      TO BECOME A FREELANCE";
const char brf_dword_800E150C[24] = "1995  LEAVES THE BUREAU";
const char brf_dword_800E1524[16] = "      AGENCY).";
const char brf_dword_800E1534[28] = "      (DEFENSE INTELLIGENCE";
const char brf_dword_800E1550[20] = "1992  JOINS THE DIA";
const char brf_dword_800E1564[28] = "      SHE MOVES TO THE US.";
const char brf_dword_800E1580[28] = "      CLEANUP AT CHERNOBYL,";
const char brf_dword_800E159C[28] = "      PARTICIPATED IN THE";
const char brf_dword_800E15B8[20] = "      PARENTS,WHO";
const char brf_dword_800E15CC[24] = "1990  AFTER LOSING HER";
const char brf_dword_800E15E4[20] = "      CHERNOBYL).";
const char brf_dword_800E15F8[28] = "      3 KILOMETERS NORTH OF";
const char brf_dword_800E1614[28] = "      IN PRYPIAT  (A CITY ";
const char brf_dword_800E1630[28] = "      POWER PLANT DISASTER";
const char brf_dword_800E164C[24] = "      CHERNOBYL NUCLEAR";
const char brf_dword_800E1664[28] = "      RADIATION FROM THE";
const char brf_dword_800E1680[28] = "      WERE SHOWERED BY THE";
const char brf_dword_800E169C[28] = "1986  SHE AND HER FAMILY";
const char brf_dword_800E16B8[24] = "1970s BORN IN UKRAINE.";
const char brf_dword_800E16D0[8] = "PROFILE";
const char brf_dword_800E16D8[16] = "HEIGHT: 166 CM";
const char brf_dword_800E16E8[24] = "NATIONALITY: UKRAINIAN";
const char brf_dword_800E1700[8] = "AGE: 30";
const char brf_dword_800E1708[12] = "SEX: FEMALE";
const char brf_dword_800E1714[28] = "NAME: NASTASHA ROMANENKO";
const char brf_dword_800E1730[12] = "ROMANENKO";
const char brf_dword_800E173C[12] = "NASTASHA";
const char brf_dword_800E1748[28] = "THOSE OF THE OPPOSITE SEX.";
const char brf_dword_800E1764[24] = "NOT TO BE ATTRACTED TO";
const char brf_dword_800E177C[28] = "HAS RECEIVED PSYCHOTHERAPY";
const char brf_dword_800E1798[20] = "COMBAT TRAINING.";
const char brf_dword_800E17AC[24] = "THROUGH VR SIMULATION";
const char brf_dword_800E17C4[28] = "EXPERIENCE, BUT HAS GONE";
const char brf_dword_800E17E0[24] = "SHE HAS NO REAL COMBAT";
const char brf_dword_800E17F8[20] = "     AS A NOVICE.";
const char brf_dword_800E180C[28] = "2005 JOINS THIS EXERCISE ";
const char brf_dword_800E1828[16] = "HEIGHT: 175 CM";
const char brf_dword_800E1838[20] = "NATIONALITY: USA";
const char brf_dword_800E184C[8] = "AGE: 18";
const char brf_dword_800E1854[24] = "NAME: MERYL SILVERBURGH";
const char brf_dword_800E186C[12] = "SILVERBURGH";
const char brf_dword_800E1878[8] = "MERYL";
const char brf_dword_800E1880[16] = "AT PRESIDENT";
const char brf_dword_800E1890[8] = "DARPA";
const char brf_dword_800E1898[16] = "OFFICE CHIEF";
const char brf_dword_800E18A8[12] = "BIG BOSS";
const char brf_dword_800E18B4[8] = "OCELOT";
const char brf_dword_800E18BC[12] = "REVOLVER";
const char brf_dword_800E18C8[16] = "VULCAN RAVEN";
const char brf_dword_800E18D8[8] = "OCTOPUS";
const char brf_dword_800E18E0[8] = "DECOY";
const char brf_dword_800E18E8[12] = "SNIPER WOLF";
const char brf_dword_800E18F4[8] = "MANTIS";
const char brf_dword_800E18FC[8] = "PSYCHO";
const char brf_dword_800E1904[12] = "A NATIVE.";
const char brf_dword_800E1910[20] = "SPEAKS ARABIC LIKE";
const char brf_dword_800E1924[20] = "FRENCH, MALAY, ETC.";
const char brf_dword_800E1938[28] = "SUCH AS ENGLISH, SPANISH,";
const char brf_dword_800E1954[24] = "FLUENT IN 7 LANGUAGES";
const char brf_dword_800E196C[20] = "HAS AN IQ OF 180.";
const char brf_dword_800E1980[20] = "      FOX-HOUND.";
const char brf_dword_800E1994[24] = "      LEADER OF THE NEW";
const char brf_dword_800E19AC[24] = "      BECOMES BATTLE";
const char brf_dword_800E19C4[28] = "2000  JOINS FOX-HOUND and";
const char brf_dword_800E19E0[16] = "      COUNTRY.";
const char brf_dword_800E19F0[24] = "      RETURNS TO HIS";
const char brf_dword_800E1A08[24] = "      GOVERNMENT AND";
const char brf_dword_800E1A20[24] = "1994  RESCUED BY THE US";
const char brf_dword_800E1A38[16] = "      A MIA.   ";
const char brf_dword_800E1A48[28] = "      IRAQ AND WAS DECLARED";
const char brf_dword_800E1A64[28] = "      HE BECOMES A POW OF";
const char brf_dword_800E1A80[28] = "      DURING THE MISSION";
const char brf_dword_800E1A9C[20] = "      THE GULF WAR.";
const char brf_dword_800E1AB0[28] = "      MISSILE LANCHERS IN";
const char brf_dword_800E1ACC[28] = "      THE MOBILE SCUD     ";
const char brf_dword_800E1AE8[28] = "      FORCE SAS TO DESTROY";
const char brf_dword_800E1B04[24] = "      BRITISH SPECIAL";
const char brf_dword_800E1B1C[20] = "1990  WORKS FOR THE";
const char brf_dword_800E1B30[20] = "      UPON BIRTH.";
const char brf_dword_800E1B44[24] = "      MOVED TO ENGLAND";
const char brf_dword_800E1B5C[24] = "1970s BORN IN THE US.";
const char brf_dword_800E1B74[16] = "HEIGHT: 183 CM";
const char brf_dword_800E1B84[28] = "NATIONALITY: BRITISH(USA)";
const char brf_dword_800E1BA0[12] = "AGE: 30s";
const char brf_dword_800E1BAC[12] = "SEX: MALE";
const char brf_dword_800E1BB8[16] = "NAME: UNKNOWN";
const char brf_dword_800E1BC8[24] = "CODE NAME: LIQUID SNAKE";
const char brf_dword_800E1BE0[16] = "LIQUID SNAKE";

void brf_800CF984();
void brf_800D00C4();
void brf_800D02F4();
void brf_800D26E4();
void brf_800D3220();
void brf_800D41A4();
void brf_800D4664();
void brf_800D4A34();
void brf_800D52F0();
void brf_800D5780();
void brf_800D5ED0();
void brf_800D674C();
void brf_800D69A8();
void brf_800D70A4();
void brf_800D8060();
void brf_800D93F4();
void brf_800DBA7C();
void brf_800DCFB4();
void brf_800DD648();

/* number of b_graph polys in use per briefing index */
short brf_poly_counts[20] = {
    11, 5, 15, 835, 4, 291, 9, 40, 10, 9, 20, 10, 10, 9, 74, 684, 37, 12, 1, 0,
};

/* per-scene update function of each briefing (called from brf_800DDC40) */
void (*brf_scene_funcs[19])() = {
    brf_800CF984,
    brf_800D00C4,
    brf_800D02F4,
    brf_800D26E4,
    brf_800D3220,
    brf_800D41A4,
    brf_800D4664,
    brf_800D4A34,
    brf_800D52F0,
    brf_800D5780,
    brf_800D5ED0,
    brf_800D674C,
    brf_800D69A8,
    brf_800D70A4,
    brf_800D8060,
    brf_800D93F4,
    brf_800DBA7C,
    brf_800DCFB4,
    brf_800DD648,
};

/* polygon rectangles {poly index, x0, y0, x1, y1} scaled by brf_800CDAEC */
BrfPolyRect brf_800C357C[2] = {
    {0, -127, -104, 127, 0},
    {1, -127, 0, 127, 88},
};
BrfPolyRect brf_800C3594[2] = {
    {4, -127, -104, 127, 0},
    {5, -127, 0, 127, 88},
};
BrfPolyRect brf_800C35AC[2] = {
    {2, -167, 21, -55, 88},
    {3, 83, -104, 143, 88},
};
BrfPolyRect brf_800C35C4[2] = {
    {6, -127, -104, 127, 0},
    {7, -127, 0, 127, 88},
};
BrfPolyRect brf_800C35DC[2] = {
    {8, -127, -104, 127, 0},
    {9, -127, 0, 127, 88},
};
BrfPolyRect brf_800C35F4[2] = {
    {0, -127, -104, 127, 0},
    {1, -127, 0, 127, 88},
};
BrfPolyRect brf_800C360C[11] = {
    {2, -45, -104, 55, 88},
    {3, -45, -104, 55, 88},
    {4, -73, -148, 13, -56},
    {5, -73, -148, 13, -56},
    {6, -51, -104, 23, -51},
    {7, -51, -104, 23, -51},
    {8, -127, -104, -45, -19},
    {9, -129, -106, -67, -13},
    {10, -127, -8, 127, 88},
    {13, -112, -82, -26, 10},
    {14, -112, -82, -26, 10},
};
BrfPolyRect brf_800C3690[2] = {
    {11, -167, 21, -55, 88},
    {12, 83, -104, 143, 88},
};
BrfPolyRect brf_800C36A8[2] = {
    {0, -127, -104, 127, 0},
    {1, -127, 0, 127, 88},
};
BrfPolyRect brf_800C36C0[9] = {
    {2, -45, -104, 55, 88},
    {3, -45, -104, 55, 88},
    {4, -73, -148, 13, -56},
    {5, -73, -148, 13, -56},
    {6, -112, -82, -26, 10},
    {7, -112, -82, -26, 10},
    {8, -51, -104, 23, -51},
    {9, -51, -104, 23, -51},
    {12, -127, -8, 127, 88},
};
BrfPolyRect brf_800C372C[2] = {
    {10, -167, 21, -55, 88},
    {11, 83, -104, 143, 88},
};
BrfPolyRect brf_800C3744[3] = {
    {8, -127, -104, 127, 88},
    {9, -127, -104, 127, 88},
    {10, -127, -104, 127, 88},
};
BrfPolyRect brf_800C3768[4] = {
    {0, -127, -104, 127, 88},
    {2, -167, 21, -55, 88},
    {3, 83, -104, 143, 88},
    {4, -127, -104, 127, 88},
};
BrfPolyRect brf_800C3798[1] = {
    {1, -127, -104, 127, 88},
};
BrfPolyRect brf_800C37A4[4] = {
    {0, -127, -104, 127, 0},
    {1, -127, 0, 127, 88},
    {2, -127, -104, 127, 0},
    {3, -127, 0, 127, 88},
};
BrfPolyRect brf_800C37D4[6] = {
    {0, -167, 21, -55, 88},
    {1, 83, -104, 143, 88},
    {2, -127, -104, 127, 0},
    {3, -127, -104, 127, 0},
    {4, -127, 0, 127, 88},
    {8, -127, 0, 127, 88},
};
BrfPolyRect brf_800C381C[7] = {
    {0, -127, -104, 127, 0},
    {1, -127, 0, 127, 88},
    {4, -127, -104, 127, 0},
    {5, -167, 21, -55, 88},
    {6, 83, -104, 143, 88},
    {38, -127, -104, 127, 0},
    {39, -127, 0, 127, 88},
};
BrfPolyRect brf_800C3870[2] = {
    {6, -127, -104, 127, 0},
    {7, -127, 0, 127, 88},
};
BrfPolyRect brf_800C3888[2] = {
    {8, -127, -104, 127, 0},
    {9, -127, 0, 127, 88},
};
BrfPolyRect brf_800C38A0[6] = {
    {3, -127, -104, 127, 0},
    {4, -127, -104, 127, 0},
    {5, -127, 0, 127, 88},
    {6, -167, 21, -55, 88},
    {7, 83, -104, 143, 88},
    {8, -127, -104, 127, 88},
};
BrfPolyRect brf_800C38E8[3] = {
    {7, -127, -104, 127, 0},
    {8, -127, -104, 127, 0},
    {9, -127, 0, 127, 88},
};
BrfPolyRect brf_800C390C[6] = {
    {0, -127, -104, 127, 0},
    {1, -127, 0, 127, 88},
    {2, -167, 21, -55, 88},
    {3, 83, -104, 143, 88},
    {4, -127, -104, 127, 0},
    {5, -127, 0, 127, 88},
};
BrfPolyRect brf_800C3954[3] = {
    {0, -127, -104, 127, 0},
    {1, -127, 0, 127, 88},
    {2, -127, -104, 127, 0},
};
BrfPolyRect brf_800C3978[5] = {
    {3, -127, -104, 127, 0},
    {4, -127, 0, 127, 88},
    {5, -127, -104, 127, 0},
    {6, -127, -104, 127, 0},
    {7, -127, 0, 127, 88},
};
BrfPolyRect brf_800C39B4[2] = {
    {0, -127, -104, 127, 0},
    {1, -127, 0, 127, 88},
};
BrfPolyRect brf_800C39CC[2] = {
    {4, -127, -104, 127, 0},
    {5, -127, -104, 127, 0},
};
BrfPolyRect brf_800C39E4[10] = {
    {0, -167, 21, -55, 88},
    {1, 83, -104, 83, 88},
    {2, -127, -104, 127, 0},
    {3, -127, -104, 127, 0},
    {4, -127, -104, 127, 0},
    {5, -127, -104, 127, 0},
    {6, -127, -104, 127, 0},
    {30, -127, 0, 127, 88},
    {31, -127, 0, 127, 88},
    {32, -127, 0, 127, 88},
};
BrfPolyRect brf_800C3A5C[5] = {
    {12, -127, -104, 127, 0},
    {13, -127, -104, 127, 0},
    {14, -127, -104, 127, 0},
    {15, -127, 0, 127, 88},
    {29, -127, -104, 127, 0},
};
BrfPolyRect brf_800C3A98[8] = {
    {0, -167, 21, -55, 88},
    {1, 83, -104, 143, 88},
    {2, -127, -104, 127, 0},
    {3, -127, 0, 127, 88},
    {4, -127, -104, 127, 0},
    {5, -127, -104, 127, 0},
    {6, -127, -104, 127, 0},
    {7, -127, 0, 127, 88},
};
BrfPolyRect brf_800C3AF8[2] = {
    {8, -127, -104, 127, 0},
    {9, -127, 0, 127, 88},
};
BrfPolyRect brf_800C3B10[8] = {
    {0, -167, 21, -55, 88},
    {1, 83, -104, 143, 88},
    {2, -127, -104, 127, 0},
    {3, -127, 0, 127, 88},
    {4, -127, -104, 127, 0},
    {6, -127, -104, 127, 0},
    {7, -127, 0, 127, 88},
    {11, -127, -104, 127, 0},
};

/* poly layouts {type, flag, x0, y0, x1, y1, texture id} per briefing index (brf_800DECF8) */
BrfLayout brf_800C3B70[11] = {
    {1, 0, -127, -104, 127, 88, 0x5CEA},
    {1, 0, -20, -45, 10, -27, 0x8927},
    {1, 1, -127, -104, 127, 88, 0x5AEA},
    {1, 0, -35, -54, 53, -8, 0xFF8A},
    {1, 0, -76, 1, 28, 88, 0x7927},
    {1, 1, -127, -104, 127, 88, 0xEE31},
    {1, 1, -127, -104, 127, 88, 0xBB03},
    {2, 1, -127, -104, 127, 88, 0x0000},
    {2, 1, -127, -104, 127, 88, 0x0000},
    {2, 1, -127, -104, 127, 88, 0x0000},
    {2, 0, -127, -104, 127, 88, 0x0000},
};
BrfLayout brf_800C3C20[5] = {
    {1, 1, -127, -104, 127, 88, 0x11FE},
    {1, 1, -127, -104, 127, 88, 0x58EE},
    {1, 1, -167, 21, -55, 88, 0x1C99},
    {3, 1, 83, -104, 143, 88, 0x667A},
    {1, 1, -127, -104, 127, 88, 0x11FE},
};
BrfLayout brf_800C3C70[15] = {
    {1, 1, -127, -104, 127, 0, 0xC5B8},
    {1, 1, -127, 0, 127, 88, 0xC5A7},
    {1, 1, -45, -104, 55, 88, 0xB2B4},
    {1, 1, -45, -104, 55, 88, 0x4FAB},
    {1, 1, -73, -148, 13, -56, 0x4F31},
    {1, 1, -73, -148, 13, -56, 0x4F32},
    {1, 1, -51, -104, 23, -51, 0x5AB2},
    {1, 1, -51, -104, 23, -51, 0x5AB3},
    {1, 1, -127, -104, -45, -19, 0xA155},
    {1, 1, -129, -106, -67, -13, 0xE1CA},
    {1, 1, -127, -8, 127, 88, 0xE9C9},
    {1, 1, -167, 21, -55, 88, 0x1C99},
    {3, 1, 83, -104, 143, 88, 0x667A},
    {1, 1, -112, -82, -26, 10, 0x4F31},
    {1, 1, -112, -82, -26, 10, 0x4F32},
};
BrfLayout brf_800C3D60[16] = {
    {1, 1, -127, -104, 127, 0, 0xC5B8},
    {1, 1, -127, 0, 127, 88, 0xC5A7},
    {1, 1, -45, -104, 55, 88, 0xA6B1},
    {1, 1, -45, -104, 55, 88, 0x24AA},
    {1, 1, -73, -148, 13, -56, 0x4F31},
    {1, 1, -73, -148, 13, -56, 0x4F32},
    {1, 1, -112, -82, -26, 10, 0x4F31},
    {1, 1, -112, -82, -26, 10, 0x4F32},
    {1, 1, -51, -104, 23, -51, 0x5AB2},
    {1, 1, -51, -104, 23, -51, 0x5AB3},
    {1, 1, -167, 21, -55, 88, 0x1C99},
    {3, 1, 83, -104, 143, 88, 0x667A},
    {1, 1, -127, -8, 127, 88, 0xE9C9},
    {1, 1, 18, -99, 112, 70, 0x6711},
    {1, 1, 18, -99, 112, 70, 0x61A6},
    {4, 0, 0, 0, 0, 0, 0x0000},
};
BrfLayout brf_800C3E60[4] = {
    {1, 1, -127, -104, 127, 88, 0xC9EA},
    {1, 0, -35, -54, 53, -8, 0xFF8A},
    {1, 0, -76, 1, 28, 88, 0x7927},
    {1, 1, -127, -120, 127, 105, 0x4F34},
};
BrfLayout brf_800C3EA0[7] = {
    {1, 1, -127, -104, 127, 0, 0xC0F4},
    {1, 1, -127, 0, 127, 88, 0xACDB},
    {1, 1, -127, -104, 127, 0, 0x2E8D},
    {1, 1, -127, 0, 127, 88, 0x2E7C},
    {1, 1, -112, -99, -18, 70, 0x4F1A},
    {1, 1, -112, -99, -18, 70, 0x61A6},
    {5, 0, 0, 0, 0, 0, 0x0000},
};
BrfLayout brf_800C3F10[9] = {
    {1, 1, -167, 21, -55, 88, 0x1C99},
    {3, 1, 83, -104, 143, 88, 0x667A},
    {1, 1, -127, -104, 127, 0, 0xC5B8},
    {1, 1, -127, -104, 127, 0, 0xA5C0},
    {1, 1, -127, 0, 127, 88, 0x98FF},
    {1, 1, -127, -104, 127, 0, 0xACEE},
    {1, 1, -127, 0, 127, 88, 0xB5B7},
    {1, 1, -127, -104, 127, 0, 0xF760},
    {1, 1, -127, 0, 127, 88, 0xC5A7},
};
BrfLayout brf_800C3FA0[10] = {
    {1, 1, -127, -104, 127, 0, 0x049D},
    {1, 1, -127, 0, 127, 88, 0x1471},
    {1, 1, -112, -99, -18, 70, 0xF1A7},
    {1, 1, 18, -99, 112, 70, 0x4F5D},
    {1, 1, -127, -104, 127, 0, 0x7A1B},
    {1, 1, -167, 21, -55, 88, 0x1C99},
    {3, 1, 83, -104, 143, 88, 0x667A},
    {1, 1, -112, -99, -18, 70, 0x61A6},
    {1, 1, 18, -99, 112, 70, 0x61A6},
    {6, 0, 0, 0, 0, 0, 0x0000},
};
BrfLayout brf_800C4040[10] = {
    {1, 1, -127, -104, 127, 0, 0xC5B8},
    {1, 1, -127, 0, 127, 88, 0xC5A7},
    {1, 1, -167, 21, -55, 88, 0x1C99},
    {3, 1, 83, -104, 143, 88, 0x667A},
    {1, 1, -127, -104, 127, 0, 0x049D},
    {1, 1, -127, 0, 127, 88, 0x1471},
    {1, 1, -127, -104, 127, 0, 0xC0F4},
    {1, 1, -127, 0, 127, 88, 0xACDB},
    {1, 1, -127, -104, 127, 0, 0xACEE},
    {1, 1, -127, 0, 127, 88, 0xB5B7},
};
BrfLayout brf_800C40E0[9] = {
    {1, 0, -127, -104, 127, 88, 0x5AEA},
    {1, 0, -35, -54, 53, -8, 0xFF8A},
    {1, 0, -76, 1, 28, 88, 0x7927},
    {1, 1, -127, -104, 127, 0, 0x049D},
    {1, 1, -127, -104, 127, 0, 0x7A1B},
    {1, 1, -127, 0, 127, 88, 0x1471},
    {1, 1, -167, 21, -55, 88, 0x1C99},
    {3, 1, 83, -104, 143, 88, 0x667A},
    {1, 0, -127, -104, 127, 88, 0x58EE},
};
BrfLayout brf_800C4170[13] = {
    {1, 1, -127, -104, 127, 88, 0xC9EA},
    {1, 1, -35, -54, 53, -8, 0x4601},
    {1, 1, -76, 1, 28, 88, 0x7927},
    {1, 1, -127, -104, 127, 88, 0x5E99},
    {1, 1, -127, -104, 127, 88, 0xF2BA},
    {1, 1, -43, -51, 47, -3, 0xD445},
    {1, 1, -82, 1, 28, 88, 0x8D8F},
    {1, 1, -127, -104, 127, 0, 0xF760},
    {2, 1, -127, -104, 127, 0, 0x0000},
    {1, 1, -127, 0, 127, 88, 0xB5B7},
    {1, 1, 18, -99, 112, 70, 0x1A9A},
    {1, 1, 18, -99, 112, 70, 0x61A6},
    {7, 0, 0, 0, 0, 0, 0x0000},
};
BrfLayout brf_800C4240[10] = {
    {1, 1, -127, -104, 127, 0, 0xC5B8},
    {1, 1, -127, 0, 127, 88, 0xC5A7},
    {1, 1, -167, 21, -55, 88, 0x1C99},
    {3, 1, 83, -104, 143, 88, 0x667A},
    {1, 1, -127, -104, 127, 0, 0x049D},
    {1, 1, -127, 0, 127, 88, 0x1471},
    {1, 1, -127, -104, 127, 0, 0xC0F4},
    {1, 1, -127, 0, 127, 88, 0xACDB},
    {1, 1, -127, -104, 127, 0, 0xACEE},
    {1, 1, -127, 0, 127, 88, 0xB5B7},
};
BrfLayout brf_800C42E0[10] = {
    {1, 1, -127, -104, 127, 88, 0xC9EA},
    {1, 1, -35, -54, 53, -8, 0xFF8A},
    {1, 1, -76, 1, 28, 88, 0x7927},
    {1, 1, -127, -104, 127, 88, 0x5E99},
    {1, 1, -127, -104, 127, 88, 0xF2BA},
    {1, 1, -43, -51, 47, -3, 0x285B},
    {1, 1, -82, 1, 28, 88, 0x8D8F},
    {1, 1, -127, -104, 127, 0, 0xACEE},
    {1, 1, -127, 0, 127, 88, 0xB5B7},
    {1, 1, -127, -104, 127, 0, 0xF760},
};
BrfLayout brf_800C4380[9] = {
    {1, 1, -127, -104, 127, 0, 0xACEE},
    {1, 1, -127, 0, 127, 88, 0xB5B7},
    {1, 1, -127, -104, 127, 0, 0xF760},
    {1, 1, -127, -104, 127, 0, 0x049D},
    {1, 1, -127, 0, 127, 88, 0x1471},
    {1, 1, -127, -104, 127, 0, 0x5E03},
    {2, 1, -127, -104, 127, 0, 0x0000},
    {1, 1, -127, 0, 127, 88, 0xC5A7},
    {1, 1, -127, -300, 127, 200, 0x4F34},
};
BrfLayout brf_800C4410[14] = {
    {1, 1, -127, -104, 127, 0, 0xC0F4},
    {1, 1, -127, 0, 127, 88, 0xACDB},
    {1, 0, -127, -104, 127, 88, 0x48D6},
    {1, 1, 0, 0, 0, 0, 0x630C},
    {1, 1, 0, 0, 0, 0, 0x61A6},
    {1, 1, 0, 0, 0, 0, 0x99B7},
    {1, 1, 0, 0, 0, 0, 0x61A6},
    {1, 1, 0, 0, 0, 0, 0xF096},
    {1, 1, 0, 0, 0, 0, 0x61A6},
    {1, 1, 0, 0, 0, 0, 0x7787},
    {1, 1, 0, 0, 0, 0, 0x61A6},
    {1, 1, 0, 0, 0, 0, 0x6B43},
    {1, 1, 0, 0, 0, 0, 0x61A6},
    {8, 0, 0, 0, 0, 0, 0x0000},
};
BrfLayout brf_800C44F0[13] = {
    {1, 1, -127, -104, 127, 88, 0xC9EA},
    {1, 1, -35, -54, 53, -8, 0xFF8A},
    {1, 1, -76, 1, 28, 88, 0x7927},
    {2, 1, -127, -104, 127, 88, 0x0000},
    {1, 1, -127, -104, 127, 0, 0xC5B8},
    {1, 1, -127, -104, 127, 0, 0x049D},
    {1, 1, -127, -104, 127, 88, 0x0554},
    {1, 1, -127, -104, 127, 88, 0x0553},
    {1, 1, -112, -99, -18, 70, 0x918D},
    {1, 1, -112, -99, -18, 70, 0x61A6},
    {1, 1, 18, 27, 54, 70, 0x2FA0},
    {1, 1, 76, 27, 112, 70, 0x2FA1},
    {9, 0, 0, 0, 0, 0, 0x0000},
};
BrfLayout brf_800C45C0[37] = {
    {1, 1, -167, 21, -55, 88, 0x1C99},
    {3, 1, 83, -104, 143, 88, 0x667A},
    {1, 1, -127, -104, 127, 0, 0xC5B8},
    {1, 1, -127, -104, 127, 0, 0x65DA},
    {1, 1, -127, -104, 127, 0, 0xF9BC},
    {1, 1, -127, -104, 127, 0, 0x3DBD},
    {1, 1, -127, -104, 127, 0, 0x049D},
    {2, 1, -127, -104, 127, 88, 0x0000},
    {1, 1, -127, -104, 127, 0, 0x43B2},
    {2, 0, -127, -104, 127, 88, 0x0000},
    {1, 0, -76, 1, 28, 88, 0x7927},
    {1, 0, -35, -54, 53, -8, 0xFF8A},
    {2, 1, -127, -104, 127, 0, 0x0000},
    {2, 1, -127, -104, 127, 0, 0x0000},
    {2, 1, -127, -104, 127, 0, 0x0000},
    {2, 1, -127, 0, 127, 88, 0x0000},
    {2, 0, -127, -104, 127, 88, 0x0000},
    {1, 1, -117, -83, -77, -31, 0x4BDE},
    {1, 1, 0, -4, 8, 4, 0x245F},
    {1, 1, 16, -73, 88, -66, 0xDAFE},
    {1, 0, -14, -47, 58, -40, 0x8A1D},
    {1, 0, 42, -91, 58, -75, 0x4B5F},
    {1, 1, -75, -69, -31, -60, 0x4B5E},
    {1, 1, -117, -83, -77, -74, 0x4B5D},
    {1, 1, 88, -13, 96, -5, 0x6792},
    {1, 0, -121, -100, -21, -66, 0x500E},
    {1, 0, -121, -100, -21, -66, 0x500D},
    {1, 0, -121, -100, -21, -66, 0x500C},
    {2, 0, -127, -104, 127, 88, 0x0000},
    {2, 1, -127, -104, 127, 88, 0x0000},
    {1, 1, -127, 0, 127, 88, 0xC5A7},
    {1, 1, -127, 0, 127, 88, 0x65C9},
    {1, 1, -127, 0, 127, 88, 0xF9AB},
    {1, 1, 0, 0, 0, 0, 0x4BC7},
    {1, 1, 0, 0, 0, 0, 0x4BC8},
    {1, 1, 0, 0, 0, 0, 0x4BC9},
    {1, 1, 0, 0, 0, 0, 0x4BCA},
};
BrfLayout brf_800C4810[12] = {
    {1, 1, -167, 21, -55, 88, 0x1C99},
    {3, 1, 83, -104, 143, 88, 0x667A},
    {1, 1, -127, -104, 127, 0, 0xC5B8},
    {1, 1, -127, 0, 127, 88, 0xC5A7},
    {1, 1, -127, -104, 127, 0, 0xF9BC},
    {1, 1, -127, -104, 127, 0, 0x3DBD},
    {1, 1, -127, -104, 127, 0, 0x049D},
    {1, 1, -127, 0, 127, 88, 0x1471},
    {1, 1, -127, -104, 127, 0, 0xC0F4},
    {1, 1, -127, 0, 127, 88, 0xACDB},
    {2, 1, -127, -104, 127, 88, 0x0000},
    {1, 1, -127, -104, 127, 0, 0xD502},
};
BrfLayout brf_800C48D0[1] = {
    {1, 1, 0, 0, 0, 0, 0x630C},
};

BrfLayout *brf_layouts[19] = {
    brf_800C3B70,
    brf_800C3C20,
    brf_800C3C70,
    brf_800C3D60,
    brf_800C3E60,
    brf_800C3EA0,
    brf_800C3F10,
    brf_800C3FA0,
    brf_800C4040,
    brf_800C40E0,
    brf_800C4170,
    brf_800C4240,
    brf_800C42E0,
    brf_800C4380,
    brf_800C4410,
    brf_800C44F0,
    brf_800C45C0,
    brf_800C4810,
    brf_800C48D0,
};

/* scene timeline {time, scene} per briefing index (brf_800DD6DC) */
BrfKeyframe brf_800C492C[12] = {
    {0, 0}, {50, 1}, {906, 2}, {1270, 3}, {1295, 4}, {1727, 5},
    {1732, 6}, {1742, 7}, {1862, 8}, {1893, 9}, {1910, 10}, {2482, 11},
};
BrfKeyframe brf_800C495C[3] = {
    {0, 0}, {50, 1}, {611, 2},
};
BrfKeyframe brf_800C4968[23] = {
    {0, 0}, {50, 1}, {164, 2}, {190, 3}, {244, 4}, {260, 5},
    {490, 6}, {513, 7}, {522, 8}, {538, 9}, {554, 10}, {1138, 11},
    {1154, 12}, {1170, 13}, {1186, 14}, {1250, 15}, {1266, 16}, {1330, 17},
    {1346, 18}, {1604, 19}, {1620, 20}, {1636, 21}, {2255, 22},
};
BrfKeyframe brf_800C49C4[11] = {
    {0, 0}, {50, 1}, {230, 2}, {246, 3}, {262, 4}, {278, 5},
    {312, 6}, {328, 7}, {392, 8}, {408, 9}, {1336, 15},
};
BrfKeyframe brf_800C49F0[13] = {
    {0, 0}, {50, 1}, {90, 2}, {130, 3}, {170, 4}, {181, 5},
    {279, 6}, {320, 7}, {600, 8}, {730, 9}, {1018, 10}, {1058, 11},
    {1185, 12},
};
BrfKeyframe brf_800C4A24[8] = {
    {0, 0}, {50, 1}, {410, 2}, {442, 3}, {1180, 4}, {1212, 5},
    {2360, 6}, {2445, 7},
};
BrfKeyframe brf_800C4A44[6] = {
    {0, 0}, {50, 1}, {294, 2}, {310, 3}, {860, 4}, {2223, 5},
};
BrfKeyframe brf_800C4A5C[13] = {
    {0, 0}, {50, 1}, {110, 2}, {115, 3}, {147, 4}, {164, 5},
    {179, 6}, {191, 7}, {508, 8}, {540, 9}, {860, 10}, {876, 11},
    {1149, 12},
};
BrfKeyframe brf_800C4A90[4] = {
    {0, 0}, {50, 1}, {1090, 2}, {1973, 3},
};
BrfKeyframe brf_800C4AA0[13] = {
    {0, 0}, {50, 1}, {201, 2}, {236, 3}, {1017, 4}, {1628, 5},
    {2026, 6}, {2282, 7}, {2553, 8}, {2568, 9}, {2684, 10}, {2699, 11},
    {2959, 12},
};
BrfKeyframe brf_800C4AD4[18] = {
    {0, 0}, {50, 1}, {175, 2}, {195, 3}, {215, 4}, {240, 5},
    {295, 6}, {327, 7}, {335, 8}, {680, 9}, {696, 10}, {986, 11},
    {1018, 12}, {1320, 13}, {1780, 14}, {1796, 15}, {2060, 16}, {2321, 17},
};
BrfKeyframe brf_800C4B1C[3] = {
    {0, 0}, {50, 1}, {860, 2},
};
BrfKeyframe brf_800C4B28[20] = {
    {0, 0}, {50, 1}, {643, 2}, {658, 3}, {696, 4}, {717, 5},
    {733, 6}, {778, 7}, {788, 8}, {804, 9}, {1927, 10}, {1942, 11},
    {1958, 12}, {2228, 13}, {2244, 14}, {2260, 15}, {2545, 16}, {2575, 17},
    {2591, 18}, {2812, 19},
};
BrfKeyframe brf_800C4B78[10] = {
    {0, 0}, {50, 1}, {215, 2}, {231, 3}, {1160, 4}, {1365, 5},
    {1381, 6}, {1865, 7}, {1881, 8}, {2266, 9},
};
BrfKeyframe brf_800C4BA0[6] = {
    {0, 0}, {50, 1}, {590, 2}, {1465, 3}, {1701, 4}, {1905, 5},
};
BrfKeyframe brf_800C4BB8[21] = {
    {0, 0}, {50, 1}, {235, 2}, {300, 3}, {337, 4}, {1577, 5},
    {1627, 6}, {1951, 7}, {1963, 8}, {1983, 9}, {2005, 10}, {2015, 11},
    {2041, 12}, {2050, 13}, {2066, 14}, {2137, 15}, {2153, 16}, {2359, 17},
    {2624, 18}, {2640, 19}, {3082, 20},
};
BrfKeyframe brf_800C4C0C[25] = {
    {0, 0}, {50, 1}, {280, 2}, {297, 3}, {314, 4}, {430, 5},
    {910, 6}, {1005, 7}, {1071, 8}, {1300, 9}, {1366, 10}, {1382, 11},
    {1390, 12}, {1453, 13}, {1469, 14}, {1916, 15}, {1946, 16}, {2007, 17},
    {2037, 18}, {2163, 19}, {2220, 20}, {2275, 21}, {3333, 22}, {3438, 23},
    {4763, 24},
};
BrfKeyframe brf_800C4C70[13] = {
    {0, 0}, {50, 1}, {286, 2}, {302, 3}, {318, 4}, {1143, 5},
    {2205, 6}, {2284, 7}, {2755, 8}, {2915, 9}, {2985, 10}, {3025, 11},
    {3318, 12},
};
BrfKeyframe brf_800C4CA4[3] = {
    {0, 0}, {50, 1}, {515, 2},
};

BrfKeyframe *brf_timelines[19] = {
    brf_800C492C,
    brf_800C495C,
    brf_800C4968,
    brf_800C49C4,
    brf_800C49F0,
    brf_800C4A24,
    brf_800C4A44,
    brf_800C4A5C,
    brf_800C4A90,
    brf_800C4AA0,
    brf_800C4AD4,
    brf_800C4B1C,
    brf_800C4B28,
    brf_800C4B78,
    brf_800C4BA0,
    brf_800C4BB8,
    brf_800C4C0C,
    brf_800C4C70,
    brf_800C4CA4,
};

/* profile text lines {length, text} (brf_800DECF8) */
BrfText brf_800C4CFC[40] = {
    {8, brf_dword_800E173C},
    {9, brf_dword_800E1730},
    {24, brf_dword_800E1714},
    {11, brf_dword_800E1708},
    {7, brf_dword_800E1700},
    {22, brf_dword_800E16E8},
    {14, brf_dword_800E16D8},
    {7, brf_dword_800E16D0},
    {22, brf_dword_800E16B8},
    {24, brf_dword_800E169C},
    {26, brf_dword_800E1680},
    {24, brf_dword_800E1664},
    {23, brf_dword_800E164C},
    {26, brf_dword_800E1630},
    {26, brf_dword_800E1614},
    {27, brf_dword_800E15F8},
    {17, brf_dword_800E15E4},
    {22, brf_dword_800E15CC},
    {17, brf_dword_800E15B8},
    {25, brf_dword_800E159C},
    {27, brf_dword_800E1580},
    {26, brf_dword_800E1564},
    {19, brf_dword_800E1550},
    {27, brf_dword_800E1534},
    {14, brf_dword_800E1524},
    {23, brf_dword_800E150C},
    {27, brf_dword_800E14F0},
    {14, brf_dword_800E14E0},
    {25, brf_dword_800E14C4},
    {27, brf_dword_800E14A8},
    {18, brf_dword_800E1494},
    {17, brf_dword_800E1480},
    {16, brf_dword_800E146C},
    {26, brf_dword_800E1450},
    {20, brf_dword_800E1438},
    {19, brf_dword_800E1424},
    {23, brf_dword_800E140C},
    {20, brf_dword_800E13F4},
    {24, brf_dword_800E13D8},
    {27, brf_dword_800E13BC},
};
BrfText brf_800C4E3C[16] = {
    {5, brf_dword_800E1878},
    {11, brf_dword_800E186C},
    {23, brf_dword_800E1854},
    {11, brf_dword_800E1708},
    {7, brf_dword_800E184C},
    {16, brf_dword_800E1838},
    {14, brf_dword_800E1828},
    {24, brf_dword_800E180C},
    {17, brf_dword_800E17F8},
    {22, brf_dword_800E17E0},
    {24, brf_dword_800E17C4},
    {21, brf_dword_800E17AC},
    {16, brf_dword_800E1798},
    {26, brf_dword_800E177C},
    {22, brf_dword_800E1764},
    {26, brf_dword_800E1748},
};
BrfText brf_800C4EBC[3] = {
    {12, brf_dword_800E1898},
    {5, brf_dword_800E1890},
    {12, brf_dword_800E1880},
};
BrfText brf_800C4ED4[1] = {
    {8, brf_dword_800E18A8},
};
BrfText brf_800C4EDC[8] = {
    {6, brf_dword_800E18FC},
    {6, brf_dword_800E18F4},
    {11, brf_dword_800E18E8},
    {5, brf_dword_800E18E0},
    {7, brf_dword_800E18D8},
    {12, brf_dword_800E18C8},
    {8, brf_dword_800E18BC},
    {6, brf_dword_800E18B4},
};
BrfText brf_800C4F1C[35] = {
    {12, brf_dword_800E1BE0},
    {23, brf_dword_800E1BC8},
    {13, brf_dword_800E1BB8},
    {9, brf_dword_800E1BAC},
    {8, brf_dword_800E1BA0},
    {25, brf_dword_800E1B84},
    {14, brf_dword_800E1B74},
    {7, brf_dword_800E16D0},
    {21, brf_dword_800E1B5C},
    {22, brf_dword_800E1B44},
    {17, brf_dword_800E1B30},
    {19, brf_dword_800E1B1C},
    {21, brf_dword_800E1B04},
    {26, brf_dword_800E1AE8},
    {26, brf_dword_800E1ACC},
    {25, brf_dword_800E1AB0},
    {19, brf_dword_800E1A9C},
    {24, brf_dword_800E1A80},
    {25, brf_dword_800E1A64},
    {27, brf_dword_800E1A48},
    {15, brf_dword_800E1A38},
    {23, brf_dword_800E1A20},
    {20, brf_dword_800E1A08},
    {20, brf_dword_800E19F0},
    {14, brf_dword_800E19E0},
    {25, brf_dword_800E19C4},
    {20, brf_dword_800E19AC},
    {23, brf_dword_800E1994},
    {16, brf_dword_800E1980},
    {17, brf_dword_800E196C},
    {21, brf_dword_800E1954},
    {25, brf_dword_800E1938},
    {19, brf_dword_800E1924},
    {18, brf_dword_800E1910},
    {9, brf_dword_800E1904},
};

/* lip-sync mouth texture ids per mouth state (brf_800CAD24) */
u_short brf_mouth_tex_ids[12][4] = {
    {0x11FE, 0xD74D, 0x1C22, 0x11FE},
    {0xA6B1, 0x73F3, 0xB8C7, 0xA6B1},
    {0xA5C0, 0x60BB, 0xB1CE, 0xA5C0},
    {0x5E03, 0x767D, 0xC790, 0x5E03},
    {0x049D, 0x43B2, 0x94C5, 0x049D},
    {0xACDB, 0xC0E3, 0x11F7, 0xACDB},
    {0x8D8F, 0x632A, 0xA7FE, 0x8D8F},
    {0x7927, 0x2287, 0x675B, 0x7927},
    {0xACEE, 0xD0F4, 0x2208, 0xACEE},
    {0xF760, 0x6348, 0xB45B, 0xF760},
    {0x8927, 0x2307, 0x67DB, 0x8927},
    {0x016F, 0xD398, 0x24AC, 0x016F},
};

u_short *brf_mouth_textures[12] = {
    brf_mouth_tex_ids[0], brf_mouth_tex_ids[1], brf_mouth_tex_ids[2], brf_mouth_tex_ids[3],
    brf_mouth_tex_ids[4], brf_mouth_tex_ids[5], brf_mouth_tex_ids[6], brf_mouth_tex_ids[7],
    brf_mouth_tex_ids[8], brf_mouth_tex_ids[9], brf_mouth_tex_ids[10], brf_mouth_tex_ids[11],
};

/* blink texture ids (brf_800CBA84) */
u_short brf_blink_tex_ids[3][4] = {
    {0xACEC, 0x1208, 0xC0F4, 0x0000},
    {0x19A3, 0x8AD5, 0x4601, 0x0000},
    {0x19A3, 0x445F, 0xFF8A, 0x0000},
};

u_short *brf_blink_textures[3] = {brf_blink_tex_ids[0], brf_blink_tex_ids[1], brf_blink_tex_ids[2]};

/* texture ids for brf_800CBC04 / brf_800CBCB0 */
u_short brf_800C50E8[6] = {0x445F, 0x19A3, 0x19A3, 0xC43B, 0x4601, 0x0000};
u_short brf_800C50F4[6] = {0x8AD5, 0x19A3, 0x19A3, 0x445F, 0xFF8A, 0x0000};

/* 2D offset paths (used by brf_800DA700) */
DVECTOR brf_800C5100[48] = {
    {79, -4}, {75, -3}, {75, -3}, {75, -4}, {74, -4}, {72, -4},
    {63, -5}, {51, -9}, {40, -12}, {38, -13}, {34, -16}, {32, -18},
    {31, -21}, {30, -22}, {30, -25}, {30, -26}, {30, -27}, {30, -27},
    {31, -30}, {32, -30}, {34, -32}, {39, -34}, {42, -35}, {46, -36},
    {55, -40}, {59, -43}, {63, -47}, {64, -51}, {65, -53}, {66, -55},
    {66, -57}, {66, -58}, {65, -60}, {65, -60}, {65, -60}, {64, -60},
    {63, -60}, {63, -61}, {63, -61}, {63, -61}, {63, -61}, {63, -61},
    {63, -61}, {63, -61}, {63, -61}, {63, -61}, {63, -61}, {63, -61},
};
DVECTOR brf_800C51C0[12] = {
    {-10, 23}, {-10, 23}, {-10, 23}, {-15, 24}, {-23, 24}, {-35, 25},
    {-38, 25}, {-38, 25}, {-40, 25}, {-42, 25}, {-45, 24}, {-46, 24},
};
DVECTOR brf_800C51F0[16] = {
    {-47, 24}, {-48, 24}, {-50, 21}, {-54, 18}, {-57, 9}, {-58, 6},
    {-55, 2}, {-53, -3}, {-48, -12}, {-45, -17}, {-32, -28}, {-26, -35},
    {-22, -38}, {-20, -40}, {-20, -40}, {-19, -40},
};

extern const char brf_dword_800E1DC4[];
extern const char brf_dword_800E1DD4[];
extern const char brf_dword_800E1DE4[];
extern const char brf_dword_800E1DF0[];

DG_TEX *brf_800CABF4(work, id)
Work *work;
int id;
{
    int i;
    int found = 0;
    for (i = 0; i < work->n_textures; i++)
    {
        if (work->tex_ids[i] == id)
        {
            return &work->textures[i];
        }
    }
    if (!found)
    {
        printf("ERROR! Cannot Find Texture id = %d\n", id);
    }
    return 0;
}
void brf_800CAC7C(Work *work, int id)
{
    int i;
    int found = 0;
    DG_IMAGE *result = 0;
    for (i = 0; i < work->n_images; i++)
    {
        if (work->image_ids[i] == id)
        {
            result = work->images[i];
            found = 1;
        }
    }
    if (found)
    {
        LoadImage(&result[0].dim, (u_long *)result[0].data);
        LoadImage(&result[1].dim, (u_long *)result[1].data);
    }
    else
    {
        printf("ERROR! Cannot Find Texture id = %d\n", id);
    }
}
int jimctrl_helper_80037F68();

void brf_800CAD24(Work *work, POLY_FT4 *dest, int a2, int a3, int a4)
{
    DG_TEX *g;
    int u, uw, v, vh;

    work->mouth_changed = a2;
    g = brf_800CABF4(work, brf_mouth_textures[a4][a3]);
    u = g->off_x;
    uw = u + g->w + 1;
    v = g->off_y;
    vh = v + g->h + 1;

    dest->u0 = u;
    dest->v0 = v;
    dest->u1 = uw;
    dest->v1 = v;
    dest->u2 = u;
    dest->v2 = vh;
    dest->u3 = uw;
    dest->v3 = vh;
    dest->tpage = g->tpage;
    dest->clut = g->clut;
}

void brf_800CADD4(Work *work, void *a1, int a2)
{
    int v0 = jimctrl_helper_80037F68(GV_StrCode("スネーク"));
    int s0 = v0 & 0xFF;

    work->lipsync = v0;
    if (work->mouth != s0)
    {
        brf_800CAD24(work, a1, 0, s0, a2);
    }
    else if (work->mouth_changed != 0)
    {
        brf_800CAD24(work, a1, 1, s0, a2);
    }
    work->mouth = s0;
}
extern const char brf_dword_800E1C20[];
extern const char brf_dword_800E1C30[];
extern const char brf_dword_800E1C40[];
extern const char brf_dword_800E1C50[];
extern const char brf_dword_800E1C60[];
extern const char brf_dword_800E1C70[];
extern const char brf_dword_800E1C80[];

void brf_800CAE84(Work *work, int a, int b)
{
    POLY_FT4 *base = work->polys;
    DG_TEX *tex;
    int n, c;

    n = work->field_AD38;
    if (n < 32)
    {
        n *= 4;
        c = 128 - n;
        base[a].r0 = c;
        base[a].g0 = c;
        base[a].b0 = c;
        base[b].r0 = n;
        base[b].g0 = n;
        base[b].b0 = n;
        work->field_AD38++;
    }
    else if (n == 32)
    {
        switch (work->field_AD74)
        {
        case 1:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C20));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[a].v0 = v;
            base[a].v1 = v;
            v = v + h;
            v++;
            base[a].u0 = u;
            base[a].u1 = w;
            base[a].u2 = u;
            base[a].v2 = v;
            base[a].u3 = w;
            base[a].v3 = v;
            base[a].tpage = tex->tpage;
            base[a].clut = tex->clut;
            break;
        }
        case 2:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C30));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[a].v0 = v;
            base[a].v1 = v;
            v = v + h;
            v++;
            base[a].u0 = u;
            base[a].u1 = w;
            base[a].u2 = u;
            base[a].v2 = v;
            base[a].u3 = w;
            base[a].v3 = v;
            base[a].tpage = tex->tpage;
            base[a].clut = tex->clut;
            break;
        }
        }
        n = 128;
        base[a].r0 = 0;
        base[a].g0 = 0;
        base[a].b0 = 0;
        base[b].r0 = n;
        base[b].g0 = n;
        base[b].b0 = n;
        work->field_AD38++;
    }
    else if (n < 64)
    {
        n = (n - 32) * 4;
        c = 128 - n;
        base[a].r0 = n;
        base[a].g0 = n;
        base[a].b0 = n;
        base[b].r0 = c;
        base[b].g0 = c;
        base[b].b0 = c;
        work->field_AD38++;
    }
    else if (n == 64)
    {
        switch (work->field_AD74)
        {
        case 1:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C40));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[b].v0 = v;
            base[b].v1 = v;
            v = v + h;
            v++;
            base[b].u0 = u;
            base[b].u1 = w;
            base[b].u2 = u;
            base[b].v2 = v;
            base[b].u3 = w;
            base[b].v3 = v;
            base[b].tpage = tex->tpage;
            base[b].clut = tex->clut;
            work->field_AD74 = 2;
            break;
        }
        case 2:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C50));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[b].v0 = v;
            base[b].v1 = v;
            v = v + h;
            v++;
            base[b].u0 = u;
            base[b].u1 = w;
            base[b].u2 = u;
            base[b].v2 = v;
            base[b].u3 = w;
            base[b].v3 = v;
            base[b].tpage = tex->tpage;
            base[b].clut = tex->clut;
            work->field_AD74 = 1;
            break;
        }
        }
        n = 128;
        work->field_AD38 = 0;
        base[a].r0 = n;
        base[a].g0 = n;
        base[a].b0 = n;
        base[b].r0 = 0;
        base[b].g0 = 0;
        base[b].b0 = 0;
    }
}
void brf_800CB23C(Work *work, int a, int b)
{
    POLY_FT4 *base = work->polys;
    DG_TEX *tex;
    int n, c;

    n = work->field_AD38;
    if (n < 32)
    {
        n *= 4;
        c = 128 - n;
        base[a].r0 = c;
        base[a].g0 = c;
        base[a].b0 = c;
        base[b].r0 = n;
        base[b].g0 = n;
        base[b].b0 = n;
        work->field_AD38++;
    }
    else if (n == 32)
    {
        switch (work->field_AD74)
        {
        case 1:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C20));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[a].v0 = v;
            base[a].v1 = v;
            v = v + h;
            v++;
            base[a].u0 = u;
            base[a].u1 = w;
            base[a].u2 = u;
            base[a].v2 = v;
            base[a].u3 = w;
            base[a].v3 = v;
            base[a].tpage = tex->tpage;
            base[a].clut = tex->clut;
            break;
        }
        case 2:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C30));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[a].v0 = v;
            base[a].v1 = v;
            v = v + h;
            v++;
            base[a].u0 = u;
            base[a].u1 = w;
            base[a].u2 = u;
            base[a].v2 = v;
            base[a].u3 = w;
            base[a].v3 = v;
            base[a].tpage = tex->tpage;
            base[a].clut = tex->clut;
            break;
        }
        }
        n = 128;
        base[a].r0 = 0;
        base[a].g0 = 0;
        base[a].b0 = 0;
        base[b].r0 = n;
        base[b].g0 = n;
        base[b].b0 = n;
        work->field_AD38++;
    }
    else if (n < 64)
    {
        n = (n - 32) * 4;
        c = 128 - n;
        base[a].r0 = n;
        base[a].g0 = n;
        base[a].b0 = n;
        base[b].r0 = c;
        base[b].g0 = c;
        base[b].b0 = c;
        work->field_AD38++;
    }
    else if (n == 64)
    {
        switch (work->field_AD74)
        {
        case 1:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C40));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[b].v0 = v;
            base[b].v1 = v;
            v = v + h;
            v++;
            base[b].u0 = u;
            base[b].u1 = w;
            base[b].u2 = u;
            base[b].v2 = v;
            base[b].u3 = w;
            base[b].v3 = v;
            base[b].tpage = tex->tpage;
            base[b].clut = tex->clut;
            work->field_AD74 = 2;
            break;
        }
        case 2:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C50));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[b].v0 = v;
            base[b].v1 = v;
            v = v + h;
            v++;
            base[b].u0 = u;
            base[b].u1 = w;
            base[b].u2 = u;
            base[b].v2 = v;
            base[b].u3 = w;
            base[b].v3 = v;
            base[b].tpage = tex->tpage;
            base[b].clut = tex->clut;
            work->field_AD74 = 1;
            break;
        }
        }
        n = 128;
        work->field_AD38 = 0;
        base[a].r0 = n;
        base[a].g0 = n;
        base[a].b0 = n;
        base[b].r0 = 0;
        base[b].g0 = 0;
        base[b].b0 = 0;
    }
}
void brf_800CB5F4(Work *work, int a, int b)
{
    POLY_FT4 *base = work->polys;
    DG_TEX *tex;
    int n, c;

    n = work->field_AD38;
    if (n < 32)
    {
        n *= 4;
        c = 128 - n;
        base[a].r0 = c;
        base[a].g0 = c;
        base[a].b0 = c;
        base[b].r0 = n;
        base[b].g0 = n;
        base[b].b0 = n;
        work->field_AD38++;
    }
    else if (n == 32)
    {
        switch (work->field_AD74)
        {
        case 1:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C60));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[a].v0 = v;
            base[a].v1 = v;
            v = v + h;
            v++;
            base[a].u0 = u;
            base[a].u1 = w;
            base[a].u2 = u;
            base[a].v2 = v;
            base[a].u3 = w;
            base[a].v3 = v;
            base[a].tpage = tex->tpage;
            base[a].clut = tex->clut;
            break;
        }
        case 2:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C70));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[a].v0 = v;
            base[a].v1 = v;
            v = v + h;
            v++;
            base[a].u0 = u;
            base[a].u1 = w;
            base[a].u2 = u;
            base[a].v2 = v;
            base[a].u3 = w;
            base[a].v3 = v;
            base[a].tpage = tex->tpage;
            base[a].clut = tex->clut;
            break;
        }
        case 3:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C80));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[a].v0 = v;
            base[a].v1 = v;
            v = v + h;
            v++;
            base[a].u0 = u;
            base[a].u1 = w;
            base[a].u2 = u;
            base[a].v2 = v;
            base[a].u3 = w;
            base[a].v3 = v;
            base[a].tpage = tex->tpage;
            base[a].clut = tex->clut;
            break;
        }
        }
        n = 128;
        base[a].r0 = 0;
        base[a].g0 = 0;
        base[a].b0 = 0;
        base[b].r0 = n;
        base[b].g0 = n;
        base[b].b0 = n;
        work->field_AD38++;
    }
    else if (n < 64)
    {
        n = (n - 32) * 4;
        c = 128 - n;
        base[a].r0 = n;
        base[a].g0 = n;
        base[a].b0 = n;
        base[b].r0 = c;
        base[b].g0 = c;
        base[b].b0 = c;
        work->field_AD38++;
    }
    else if (n == 64)
    {
        switch (work->field_AD74)
        {
        case 1:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C80));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[b].v0 = v;
            base[b].v1 = v;
            v = v + h;
            v++;
            base[b].u0 = u;
            base[b].u1 = w;
            base[b].u2 = u;
            base[b].v2 = v;
            base[b].u3 = w;
            base[b].v3 = v;
            base[b].tpage = tex->tpage;
            base[b].clut = tex->clut;
            work->field_AD74 = 2;
            break;
        }
        case 2:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C60));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[b].v0 = v;
            base[b].v1 = v;
            v = v + h;
            v++;
            base[b].u0 = u;
            base[b].u1 = w;
            base[b].u2 = u;
            base[b].v2 = v;
            base[b].u3 = w;
            base[b].v3 = v;
            base[b].tpage = tex->tpage;
            base[b].clut = tex->clut;
            work->field_AD74 = 3;
            break;
        }
        case 3:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C70));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[b].v0 = v;
            base[b].v1 = v;
            v = v + h;
            v++;
            base[b].u0 = u;
            base[b].u1 = w;
            base[b].u2 = u;
            base[b].v2 = v;
            base[b].u3 = w;
            base[b].v3 = v;
            base[b].tpage = tex->tpage;
            base[b].clut = tex->clut;
            work->field_AD74 = 3;
            break;
        }
        }
        n = 128;
        work->field_AD38 = 0;
        base[a].r0 = n;
        base[a].g0 = n;
        base[a].b0 = n;
        base[b].r0 = 0;
        base[b].g0 = 0;
        base[b].b0 = 0;
    }
}

void brf_800CBA84(Work *work, POLY_FT4 *dest, int idx)
{
    DG_TEX *g = brf_800CABF4(work, brf_blink_textures[idx][(work->field_AD40 - 1) / 2]);
    int u = g->off_x;
    int uw = u + g->w + 1;
    int v = g->off_y;
    int vh = v + g->h + 1;

    dest->u0 = u;
    dest->v0 = v;
    dest->u1 = uw;
    dest->v1 = v;
    dest->u2 = u;
    dest->v2 = vh;
    dest->u3 = uw;
    dest->v3 = vh;
    dest->tpage = g->tpage;
    dest->clut = g->clut;

    work->field_AD40++;
    if (work->field_AD40 >= 7)
    {
        work->field_AD40 = 0;
    }
}

const char brf_dword_800E1C20[16] = "a_fog_normal_3";
const char brf_dword_800E1C30[16] = "a_fog_normal_1";
const char brf_dword_800E1C40[16] = "a_fog_normal_4";
const char brf_dword_800E1C50[16] = "a_fog_normal_2";
const char brf_dword_800E1C60[16] = "a_fog_haku_3";
const char brf_dword_800E1C70[16] = "a_fog_haku_2";
const char brf_dword_800E1C80[16] = "a_fog_haku_1";

void brf_800CBB68(Work *work, void *a1, int a2)
{
    if (work->lipsync >> 8)
    {
        if (work->field_AD40)
        {
            printf("MePati Renzoku\n");
        }
        else
        {
            work->field_AD40 = 1;
        }
    }
    if (work->field_AD40)
    {
        brf_800CBA84(work, a1, a2);
    }
}

void brf_800CBC04(Work *work, POLY_FT4 *dest, int idx)
{
    u_short *tbl = brf_800C50E8;
    DG_TEX *g = brf_800CABF4(work, tbl[idx / 3]);
    int u = g->off_x;
    int uw = u + g->w + 1;
    int v = g->off_y;
    int vh = v + g->h + 1;

    dest->u0 = u;
    dest->v0 = v;
    dest->u1 = uw;
    dest->v1 = v;
    dest->u2 = u;
    dest->v2 = vh;
    dest->u3 = uw;
    dest->v3 = vh;
    dest->tpage = g->tpage;
    dest->clut = g->clut;
}
void brf_800CBCB0(Work *work, POLY_FT4 *dest, int idx)
{
    u_short *tbl = brf_800C50F4;
    DG_TEX *g = brf_800CABF4(work, tbl[idx / 3]);
    int u = g->off_x;
    int uw = u + g->w + 1;
    int v = g->off_y;
    int vh = v + g->h + 1;

    dest->u0 = u;
    dest->v0 = v;
    dest->u1 = uw;
    dest->v1 = v;
    dest->u2 = u;
    dest->v2 = vh;
    dest->u3 = uw;
    dest->v3 = vh;
    dest->tpage = g->tpage;
    dest->clut = g->clut;
}

void brf_800CBD5C(Work *work, void *a1)
{
    if (work->field_AD34 % 3 == 2)
    {
        brf_800CBC04(work, a1, work->field_AD34);
    }
    work->field_AD34++;
}
void brf_800CBDC8(Work *work, void *a1)
{
    if (work->field_AD34 % 3 == 2)
    {
        brf_800CBCB0(work, a1, work->field_AD34);
    }
    work->field_AD34++;
}

void brf_800CBE34(Work *work, POLY_FT4 *dest)
{
    DG_TEX *g;

    switch (work->field_AD30 % 128)
    {
    case 0:
    case 6:
    case 12:
    case 18:
    case 24:
        g = brf_800CABF4(work, GV_StrCode("b_face_open_u"));
        BRF_SET_UV(dest, g);
        break;
    case 3:
    case 9:
    case 15:
    case 21:
        g = brf_800CABF4(work, GV_StrCode("b_face_angry_piku"));
        BRF_SET_UV(dest, g);
        break;
    }

    work->field_AD30++;
}

void brf_800CBF48(Work *work, POLY_FT4 *dest)
{
    DG_TEX *g;

    switch (work->field_AD30)
    {
    case 0:
        g = brf_800CABF4(work, GV_StrCode("b_eye_open"));
        BRF_SET_UV(dest, g);
        break;
    case 4:
        g = brf_800CABF4(work, GV_StrCode("b_eye_half"));
        BRF_SET_UV(dest, g);
        break;
    case 7:
        g = brf_800CABF4(work, GV_StrCode("b_eye_close"));
        BRF_SET_UV(dest, g);
        break;
    case 10:
        g = brf_800CABF4(work, GV_StrCode("b_eye_down"));
        BRF_SET_UV(dest, g);
        break;
    }

    work->field_AD30++;
}

void brf_800CC070(Work *work, int idx)
{
    POLY_FT4 *p = &work->small_polys[2];
    DG_TEX *tex = DG_GetTexture(GV_StrCode("abc"));
    int w1 = tex->w + 1;
    int ul = tex->off_x + w1 * idx / 3;
    int ur = tex->off_x + w1 * (idx + 1) / 3;
    int vt = tex->off_y;
    int h1 = tex->h + 1;
    int vb = tex->off_y + h1;

    p->u0 = ul;
    p->v0 = vt;
    p->u1 = ur;
    p->v1 = vt;
    p->u2 = ul;
    p->v2 = vb;
    p->u3 = ur;
    p->v3 = vb;
    p->tpage = tex->tpage;
    p->clut = tex->clut;
}
void brf_800CC150(Work *work)
{
    int i;

    work->prim_24_flags[0] = 0;
    work->small_flags[0] = 0;

    for (i = 1; i < 15; i++)
    {
        work->small_flags[i] = 2;
    }
}
void brf_800CC070();

void brf_800CC190(Work *work)
{
    int i;

    work->scene_changed = 0;
    work->field_AD2C = 0;
    work->mouth = 0;
    work->mouth_changed = 0;
    work->field_ADB8 = 0;
    work->field_ADBC = 0;

    for (i = 1; i < 15; i++)
    {
        work->small_flags[i] = 2;
    }

    brf_800CC070(work, 0);
    GM_SeSet2(0, 0x3F, 0xC1);

    {
        short *tbl = brf_poly_counts;
        for (i = 0; i < tbl[work->index]; i++)
        {
            work->poly_flags[i] = 0;
        }
    }

    work->field_ADC0 = GV_RandU(8) + 8;
}

void brf_800CC28C(Work *work)
{
    int i;

    work->scene_changed = 0;
    work->field_AD40 = 0;
    work->mouth = 0;
    work->mouth_changed = 0;
    work->field_ADB8 = 0;
    work->field_ADBC = 0;

    for (i = 1; i < 15; i++)
    {
        work->small_flags[i] = 2;
    }

    brf_800CC070(work, 1);
    GM_SeSet2(0, 0x3F, 0xC1);

    {
        short *tbl = brf_poly_counts;
        for (i = 0; i < tbl[work->index]; i++)
        {
            work->poly_flags[i] = 0;
        }
    }

    work->field_ADC0 = GV_RandU(8) + 8;
}

void brf_800CC388(Work *work)
{
    int i;

    work->scene_changed = 0;
    work->mouth = 0;
    work->mouth_changed = 0;
    work->field_ADB8 = 0;
    work->field_ADBC = 0;

    for (i = 1; i < 15; i++)
    {
        work->small_flags[i] = 2;
    }

    brf_800CC070(work, 2);
    GM_SeSet2(0, 0x3F, 0xC1);

    {
        short *tbl = brf_poly_counts;
        for (i = 0; i < tbl[work->index]; i++)
        {
            work->poly_flags[i] = 0;
        }
    }

    work->field_ADC0 = GV_RandU(8) + 8;
}

void brf_800CC480(Work *work)
{
    int i;

    work->scene_changed = 0;
    work->field_ADB8 = 0;
    work->field_ADBC = 0;

    for (i = 1; i < 15; i++)
    {
        work->small_flags[i] = 0;
    }

    GM_SeSet2(0, 0x3F, 0xC1);

    {
        short *tbl = brf_poly_counts;
        for (i = 0; i < tbl[work->index]; i++)
        {
            work->poly_flags[i] = 0;
        }
    }

    work->field_ADC0 = GV_RandU(8) + 8;
}

void brf_800CC560(Work *work)
{
    int i;

    work->scene_changed = 0;

    for (i = 0; i < brf_poly_counts[work->index]; i++)
    {
        work->poly_flags[i] = 0;
    }
}
int brf_800CC5CC(int a)
{
    if (a < 0 || a > 9)
    {
        a = 0;
    }

    return a;
}
extern const char brf_dword_800E1D5C[];

void brf_800CC5E4(Work *work, POLY_FT4 *poly, POLY_FT4 *other)
{
    POLY_FT4 *base = work->small_polys;
    DG_TEX *tex;
    int x, y, width;
    int xmin, xmax, ymin, ymax;
    int x0, x1, y0, y1, w0, w1;

    tex = DG_GetTexture(GV_StrCode(brf_dword_800E1D5C));
    xmax = poly->x1;
    ymax = poly->y2;
    xmin = poly->x0;
    ymin = poly->y0;
    if (xmax < other->x1)
    {
        xmax = other->x1;
    }
    if (ymax < other->y2)
    {
        ymax = other->y2;
    }
    if (other->x0 < xmin)
    {
        xmin = other->x0;
    }
    if (other->y0 < ymin)
    {
        ymin = other->y0;
    }
    x = (xmax + xmin + 300) / 10;
    y = (ymax + ymin + 250) / 10;
    width = (xmax - xmin) / 10;
    x0 = x / 10;
    x1 = x % 10;
    y0 = y / 10;
    y1 = y % 10;
    w0 = width / 10;
    w1 = width % 10;
    x0 = brf_800CC5CC(x0);
    x1 = brf_800CC5CC(x1);
    y0 = brf_800CC5CC(y0);
    y1 = brf_800CC5CC(y1);
    w0 = brf_800CC5CC(w0);
    w1 = brf_800CC5CC(w1);

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * x0 / 10;
        right = u + w * (x0 + 1) / 10;
        base[5].u0 = left;
        base[5].v0 = v;
        base[5].u1 = right;
        base[5].v1 = v;
        base[5].u2 = left;
        base[5].v2 = v + h;
        base[5].u3 = right;
        base[5].v3 = v + h;
        base[5].tpage = tex->tpage;
        base[5].clut = tex->clut;
    }

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * x1 / 10;
        right = u + w * (x1 + 1) / 10;
        base[6].u0 = left;
        base[6].v0 = v;
        base[6].u1 = right;
        base[6].v1 = v;
        base[6].u2 = left;
        base[6].v2 = v + h;
        base[6].u3 = right;
        base[6].v3 = v + h;
        base[6].tpage = tex->tpage;
        base[6].clut = tex->clut;
    }

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * y0 / 10;
        right = u + w * (y0 + 1) / 10;
        base[9].u0 = left;
        base[9].v0 = v;
        base[9].u1 = right;
        base[9].v1 = v;
        base[9].u2 = left;
        base[9].v2 = v + h;
        base[9].u3 = right;
        base[9].v3 = v + h;
        base[9].tpage = tex->tpage;
        base[9].clut = tex->clut;
    }

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * y1 / 10;
        right = u + w * (y1 + 1) / 10;
        base[10].u0 = left;
        base[10].v0 = v;
        base[10].u1 = right;
        base[10].v1 = v;
        base[10].u2 = left;
        base[10].v2 = v + h;
        base[10].u3 = right;
        base[10].v3 = v + h;
        base[10].tpage = tex->tpage;
        base[10].clut = tex->clut;
    }

    {
        int u, v, w, left, right;
        unsigned int h;
        w = tex->w + 1;
        u = tex->off_x;
        v = tex->off_y;
        h = tex->h + 1;
        left = u + w * w0 / 10;
        right = u + w * (w0 + 1) / 10;
        base[13].u0 = left;
        base[13].v0 = v;
        base[13].u1 = right;
        base[13].v1 = v;
        base[13].u2 = left;
        base[13].v2 = v + h;
        base[13].u3 = right;
        base[13].v3 = v + h;
        base[13].tpage = tex->tpage;
        base[13].clut = tex->clut;
    }

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * w1 / 10;
        right = u + w * (w1 + 1) / 10;
        base[14].u0 = left;
        base[14].v0 = v;
        base[14].u1 = right;
        base[14].v1 = v;
        base[14].u2 = left;
        base[14].v2 = v + h;
        base[14].u3 = right;
        base[14].v3 = v + h;
        base[14].tpage = tex->tpage;
        base[14].clut = tex->clut;
    }
}
void brf_800CCBD4(Work *work, POLY_FT4 *poly)
{
    POLY_FT4 *base = work->small_polys;
    DG_TEX *tex;
    int x, y, width;
    int x0, x1, y0, y1, w0, w1;

    tex = DG_GetTexture(GV_StrCode(brf_dword_800E1D5C));
    x = (poly->x1 + poly->x0 + 300) / 10;
    y = (poly->y2 + poly->y0 + 250) / 10;
    width = (poly->x1 - poly->x0) / 10;
    x0 = x / 10;
    x1 = x % 10;
    y0 = y / 10;
    y1 = y % 10;
    w0 = width / 10;
    w1 = width % 10;
    x0 = brf_800CC5CC(x0);
    x1 = brf_800CC5CC(x1);
    y0 = brf_800CC5CC(y0);
    y1 = brf_800CC5CC(y1);
    w0 = brf_800CC5CC(w0);
    w1 = brf_800CC5CC(w1);

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * x0 / 10;
        right = u + w * (x0 + 1) / 10;
        base[5].u0 = left;
        base[5].v0 = v;
        base[5].u1 = right;
        base[5].v1 = v;
        base[5].u2 = left;
        base[5].v2 = v + h;
        base[5].u3 = right;
        base[5].v3 = v + h;
        base[5].tpage = tex->tpage;
        base[5].clut = tex->clut;
    }

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * x1 / 10;
        right = u + w * (x1 + 1) / 10;
        base[6].u0 = left;
        base[6].v0 = v;
        base[6].u1 = right;
        base[6].v1 = v;
        base[6].u2 = left;
        base[6].v2 = v + h;
        base[6].u3 = right;
        base[6].v3 = v + h;
        base[6].tpage = tex->tpage;
        base[6].clut = tex->clut;
    }

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * y0 / 10;
        right = u + w * (y0 + 1) / 10;
        base[9].u0 = left;
        base[9].v0 = v;
        base[9].u1 = right;
        base[9].v1 = v;
        base[9].u2 = left;
        base[9].v2 = v + h;
        base[9].u3 = right;
        base[9].v3 = v + h;
        base[9].tpage = tex->tpage;
        base[9].clut = tex->clut;
    }

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * y1 / 10;
        right = u + w * (y1 + 1) / 10;
        base[10].u0 = left;
        base[10].v0 = v;
        base[10].u1 = right;
        base[10].v1 = v;
        base[10].u2 = left;
        base[10].v2 = v + h;
        base[10].u3 = right;
        base[10].v3 = v + h;
        base[10].tpage = tex->tpage;
        base[10].clut = tex->clut;
    }

    {
        int u, v, w, left, right;
        unsigned int h;
        w = tex->w + 1;
        u = tex->off_x;
        v = tex->off_y;
        h = tex->h + 1;
        left = u + w * w0 / 10;
        right = u + w * (w0 + 1) / 10;
        base[13].u0 = left;
        base[13].v0 = v;
        base[13].u1 = right;
        base[13].v1 = v;
        base[13].u2 = left;
        base[13].v2 = v + h;
        base[13].u3 = right;
        base[13].v3 = v + h;
        base[13].tpage = tex->tpage;
        base[13].clut = tex->clut;
    }

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * w1 / 10;
        right = u + w * (w1 + 1) / 10;
        base[14].u0 = left;
        base[14].v0 = v;
        base[14].u1 = right;
        base[14].v1 = v;
        base[14].u2 = left;
        base[14].v2 = v + h;
        base[14].u3 = right;
        base[14].v3 = v + h;
        base[14].tpage = tex->tpage;
        base[14].clut = tex->clut;
    }
}
void brf_800CD164(Work *work)
{
    int x0, x1, y0, y1;
    int r, g, b;
    int i;
    int dx, dy;
    int count;
    int tick = work->field_ADB8;

    switch (work->field_ADBC)
    {
    case 0:
        if (tick < 5)
        {
            work->poly_buf = (POLY_FT4 *)(PACK_ADDR0 + 50 * 1024);
            for (i = 0; i < brf_poly_counts[work->index]; i++)
            {
                work->poly_buf[i] = work->polys[i];
                x0 = work->poly_buf[i].x0;
                x1 = work->poly_buf[i].x3;
                y0 = work->poly_buf[i].y0;
                y1 = work->poly_buf[i].y3;
                r = work->poly_buf[i].r0;
                g = work->poly_buf[i].g0;
                b = work->poly_buf[i].b0;
                if (tick < 3)
                {
                    x0 = x0 * (22 - tick) / 20;
                    x1 = x1 * (22 - tick) / 20;
                    y0 += work->field_ADC0 * tick;
                    y1 += work->field_ADC0 * tick;
                }
                r = r * (tick + 4) / 8;
                g = g * (tick + 4) / 8;
                b = b * (tick + 4) / 8;
                setXY4(&work->poly_buf[i], x0, y0, x1, y0, x0, y1, x1, y1);
                setRGB0(&work->poly_buf[i], r, g, b);
            }
        }
        if (tick < 7)
        {
            if (tick < 5)
            {
                for (i = 0; i < 200; i++)
                {
                    x0 = GV_RandU(256) - 128;
                    x1 = x0 + GV_RandU(16);
                    y0 = GV_RandU(256) - 128;
                    y1 = y0 + 1;
                    r = GV_RandU(16) + 8;
                    setXY4(&work->sub_polys[i], x0, y0, x1, y0, x0, y1, x1, y1);
                    setRGB0(&work->sub_polys[i], r, r, r);
                    work->sub_flags[i] = 3;
                }
            }
            else
            {
                count = (7 - tick) * 200 / 3;
                for (i = 0; i < count; i++)
                {
                    x0 = GV_RandU(256) - 128;
                    x1 = x0 + GV_RandU(16);
                    y0 = GV_RandU(256) - 128;
                    y1 = y0 + 1;
                    r = GV_RandU(16) + 8;
                    setXY4(&work->sub_polys[i], x0, y0, x1, y0, x0, y1, x1, y1);
                    setRGB0(&work->sub_polys[i], r, r, r);
                    work->sub_flags[i] = 3;
                }
            }
        }
        break;
    case 1:
        if (tick <= 0)
        {
            dx = 0;
            dy = 0;
            while (dx == 0)
            {
                dx = GV_RandU(4) - 2;
            }
            while (dy == 0)
            {
                dy = GV_RandU(4) - 2;
            }
            for (i = 0; i < brf_poly_counts[work->index]; i++)
            {
                work->poly_buf[i] = work->polys[i];
                x0 = work->poly_buf[i].x0;
                x1 = work->poly_buf[i].x3;
                y0 = work->poly_buf[i].y0;
                y1 = work->poly_buf[i].y3;
                x0 += dx;
                x1 += dx;
                y0 += dy;
                y1 += dy;
                setXY4(&work->poly_buf[i], x0, y0, x1, y0, x0, y1, x1, y1);
            }
        }
        break;
    }
    work->field_ADB8++;
}
int brf_800CD734(unsigned char c)
{
    int idx;

    if ((unsigned char)(c - '0') < 10)
    {
        idx = c;
        idx -= '0';
    }
    else if (c == ':')
    {
        idx = 10;
    }
    else if (c == '.')
    {
        idx = 11;
    }
    else if (c == ',')
    {
        idx = 12;
    }
    else if (c == '(')
    {
        idx = 13;
    }
    else if (c == ')')
    {
        idx = 14;
    }
    else if (c == '\'')
    {
        idx = 15;
    }
    else if (c == '-')
    {
        idx = 16;
    }
    else if (c == ' ')
    {
        idx = 26;
    }
    else
    {
        idx = c - 'A';
    }

    return idx;
}

const char brf_dword_800E1D5C[8] = "0123";

DG_TEX *brf_800CD7DC(Work *work, unsigned char c)
{
    if ((unsigned char)(c - '0') < 11 || c == '.' || c == ',' || c == '(' || c == ')' || c == '\'' || c == '-')
    {
        return brf_800CABF4(work, GV_StrCode("0123s"));
    }
    return brf_800CABF4(work, GV_StrCode("abc"));
}
void brf_800CD870(Work *work, int idx)
{
    POLY_FT4 *base = work->polys;

    base[idx].y0 -= 12;
    base[idx].y1 -= 12;
    base[idx].y2 -= 12;
    base[idx].y3 -= 12;
}
void brf_800CD8B8(Work *work, int a1, int a2, int a3)
{
    POLY_FT4 *base = work->polys;
    int v = work->field_AD30;

    if (a1 >= v)
    {
        int q = v * 128 / a1;
        int c = 128 - q;

        setRGB0(&base[a2], c, c, c);
        setRGB0(&base[a3], q, q, q);
    }

    work->field_AD30++;
}
void brf_800CD958(Work *work, int a1, int a2, int a3)
{
    int n = work->field_AD30;
    if (n < 0x11)
    {
        POLY_FT4 *base = work->polys;
        int c3 = n * 8;
        int c1 = base[a1].r0 * (0x10 - n) / 16;
        int c2 = base[a2].r0 * (0x10 - n) / 16;
        setRGB0(&base[a1], c1, c1, c1);
        setRGB0(&base[a2], c2, c2, c2);
        setRGB0(&base[a3], c3, c3, c3);
    }
}
void brf_800CDA10(Work *work, int a1, int a2)
{
    POLY_FT4 *base = work->polys;
    int v = work->field_AD30;

    if (v < 17)
    {
        int c1 = base[a1].r0 * (16 - v) / 16;
        int c2 = base[a2].r0 * (16 - v) / 16;

        setRGB0(&base[a1], c1, c1, c1);
        setRGB0(&base[a2], c2, c2, c2);
    }
}
void brf_800CDAA8(Work *work, int idx)
{
    int v = work->field_AD30;
    POLY_FT4 *base = work->polys;

    if (v < 0x11)
    {
        v <<= 3;
        setRGB0(&base[idx], v, v, v);
    }
}
void brf_800CDAEC(POLY_FT4 *base, int n, BrfPolyRect *tbl, int x, int y, int m, int d)
{
    int i;

    for (i = 0; i < n; i++)
    {
        int xl, yt, xr, yb;
        int idx;

        xl = tbl[i].x0;
        xl = (xl + x) * m / d;
        yt = tbl[i].y0;
        yt = (yt + y) * m / d;
        xr = tbl[i].x1;
        xr = (xr + x) * m / d;
        yb = tbl[i].y1;
        yb = (yb + y) * m / d;
        idx = tbl[i].index;

        xl -= x;
        base[idx].x0 = xl;
        base[idx].x2 = xl;
        yt -= y;
        base[idx].y0 = yt;
        base[idx].y1 = yt;
        xr -= x;
        base[idx].x1 = xr;
        base[idx].x3 = xr;
        yb -= y;
        base[idx].y2 = yb;
        base[idx].y3 = yb;
    }
}
void brf_800CDC8C(Work *work, POLY_FT4 *poly)
{
    int n = work->field_AD2C;
    int mul = n * 2 + 5;
    int dx = n * 2 + 3;
    int rx0 = poly->x0 * mul / dx;
    int rx1 = poly->x1 * mul / dx;
    int my = 3 - n;
    int dy = my + 1;
    int ry0 = poly->y0 * my / dy;
    int ry2 = poly->y2 * my / dy;

    poly->x0 = rx0;
    poly->x2 = rx0;
    poly->x1 = rx1;
    poly->x3 = rx1;
    poly->y0 = ry0;
    poly->y1 = ry0;
    poly->y2 = ry2;
    poly->y3 = ry2;
}

void brf_800CDDD4(Work *work, int code, int idx)
{
    POLY_FT4 *base = work->polys;
    int       v;
    int       s;

    v = jimctrl_helper_80037F68(code);
    work->lipsync2 = v;
    s = v & 0xFF;
    if (work->mouth2 != s)
    {
        work->mouth_changed = 1;
        switch (s)
        {
        case 1:
            base[idx].y0 += 2;
            base[idx].y1 += 2;
            base[idx].y2 += 2;
            base[idx].y3 += 2;
            break;
        case 2:
            base[idx].y0 -= 2;
            base[idx].y1 -= 2;
            base[idx].y2 -= 2;
            base[idx].y3 -= 2;
            break;
        case 0:
            break;
        }
    }
    else if (work->mouth_changed != 0)
    {
        work->mouth_changed = 0;
        switch (s)
        {
        case 1:
            base[idx].y0 += 2;
            base[idx].y1 += 2;
            base[idx].y2 += 2;
            base[idx].y3 += 2;
            break;
        case 2:
            base[idx].y0 -= 2;
            base[idx].y1 -= 2;
            base[idx].y2 -= 2;
            base[idx].y3 -= 2;
            break;
        case 0:
            break;
        }
    }
    work->mouth2 = s;
}
void brf_800CDF34(Work *work)
{
    switch (work->view_mode)
    {
    case 1:
    case 4:
        work->view_mode = 2;
        brf_800CC28C(work);
        GM_SeSet2(0, 0x3f, 0xb0);
        break;
    case 2:
    case 5:
        work->view_mode = 3;
        brf_800CC388(work);
        GM_SeSet2(0, 0x3f, 0xb0);
        break;
    case 3:
    case 6:
        work->view_mode = 1;
        brf_800CC190(work);
        GM_SeSet2(0, 0x3f, 0xb0);
        break;
    }
}
void brf_800CDAEC();

void brf_800CDFE4(Work *work)
{
    POLY_FT4 *base = work->polys;
    int x, scale, y, denom;

    switch (work->view_mode)
    {
    case 1:
    case 4:
        denom = 200;
        x = work->view[0].x;
        y = work->view[0].y;
        scale = work->view[0].scale;
        brf_800CDAEC(base, 2, brf_800C357C, x, y, scale, denom);
        brf_800CDAEC(base, 2, brf_800C3594, x * 12 / 10, y, scale, denom);
        brf_800CDAEC(base, 2, brf_800C35AC, x * 14 / 10, y, scale, denom);
        if (work->zoom_count & 3)
        {
            GM_SeSet2(0, 0x30, 0x24);
        }
        break;
    case 2:
    case 5:
        denom = 200;
        x = work->view[1].x;
        y = work->view[1].y;
        scale = work->view[1].scale;
        brf_800CDAEC(base, 2, brf_800C35C4, x, y, scale, denom);
        if (work->zoom_count & 3)
        {
            GM_SeSet2(0, 0x30, 0x24);
        }
        break;
    case 3:
    case 6:
        denom = 200;
        x = work->view[2].x;
        y = work->view[2].y;
        scale = work->view[2].scale;
        brf_800CDAEC(base, 2, brf_800C35DC, x, y, scale, denom);
        if (work->zoom_count & 3)
        {
            GM_SeSet2(0, 0x30, 0x24);
        }
        break;
    }
}

void brf_800CE1C4(Work *work)
{
    POLY_FT4 *base = work->polys;
    int x = work->view[0].x;
    int y = work->view[0].y;
    int m = work->view[0].scale;

    brf_800CDAEC(base, 2, brf_800C35F4, x, y, m, 0xc8);
    brf_800CDAEC(base, 0xb, brf_800C360C, x * 12 / 10, y, m, 0xc8);
    brf_800CDAEC(base, 2, brf_800C3690, x * 15 / 10, y, m, 0xc8);
    if (work->zoom_count & 3)
    {
        GM_SeSet2(0, 0x30, 0x24);
    }
}

void brf_800CE2F8(Work *work)
{
    POLY_FT4 *base = work->polys;
    int x = work->view[0].x;
    int y = work->view[0].y;
    int m = work->view[0].scale;

    brf_800CDAEC(base, 2, brf_800C36A8, x, y, m, 0xc8);
    brf_800CDAEC(base, 9, brf_800C36C0, x * 12 / 10, y, m, 0xc8);
    brf_800CDAEC(base, 2, brf_800C372C, x * 15 / 10, y, m, 0xc8);
    if (work->zoom_count && (work->zoom_count & 3))
    {
        GM_SeSet2(0, 0x30, 0x24);
    }
}
void brf_800CE430(work)
Work *work;
{
    unsigned short status = work->pad->status;

    if (work->move_state == 1 || work->move_state == 2)
    {
        switch (work->move_dir)
        {
        case 0:
            if (status & PAD_R) work->move_state++;
            else { work->move_state--; work->field_ADB8 = 0; work->field_ADBC = 1; }
            break;
        case 1:
            if (status & PAD_L) work->move_state++;
            else { work->move_state--; work->field_ADB8 = 0; work->field_ADBC = 1; }
            break;
        case 2:
            if (status & PAD_U) work->move_state++;
            else { work->move_state--; work->field_ADB8 = 0; work->field_ADBC = 1; }
            break;
        case 3:
            if (status & PAD_D) work->move_state++;
            else { work->move_state--; work->field_ADB8 = 0; work->field_ADBC = 1; }
            break;
        }
    }
    else if (work->move_state == 3)
    {
        switch (work->move_dir)
        {
        case 0:
            if (!(status & PAD_R)) { work->move_state = 2; work->field_ADB8 = 0; work->field_ADBC = 1; }
            break;
        case 1:
            if (!(status & PAD_L)) { work->move_state = 2; work->field_ADB8 = 0; work->field_ADBC = 1; }
            break;
        case 2:
            if (!(status & PAD_U)) { work->move_state--; work->field_ADB8 = 0; work->field_ADBC = 1; }
            break;
        case 3:
            if (!(status & PAD_D)) { work->move_state--; work->field_ADB8 = 0; work->field_ADBC = 1; }
            break;
        }
    }

    if (work->zoom_state == 1 || work->zoom_state == 2)
    {
        switch (work->zoom_dir)
        {
        case 4:
            if (status & PAD_X) { work->zoom_state++; work->zoom_count++; return; }
            work->zoom_state--; work->zoom_count = 0; work->field_ADB8 = 0; work->field_ADBC = 1;
            break;
        case 5:
            if (status & PAD_Y) { work->zoom_state++; work->zoom_count++; return; }
            work->zoom_state--; work->zoom_count = 0; work->field_ADB8 = 0; work->field_ADBC = 1;
            break;
        }
    }
    else if (work->zoom_state == 3)
    {
        switch (work->zoom_dir)
        {
        case 4:
            if (status & PAD_X) return;
            work->zoom_state = 2; work->zoom_count = 0; work->field_ADB8 = 0; work->field_ADBC = 1;
            break;
        case 5:
            if (status & PAD_Y) return;
            work->zoom_state = 2; work->zoom_count = 0; work->field_ADB8 = 0; work->field_ADBC = 1;
            break;
        }
    }
}
void brf_800CE648(work, idx, mode, delta)
Work *work;
int idx;
int mode;
int delta;
{
    if (work->polys[idx].x0 < -127)
    {
        switch (mode)
        {
        case 1:
            work->view[0].x += delta;
            break;
        case 2:
            work->view[1].x += delta;
            break;
        case 3:
            work->view[2].x += delta;
            break;
        }
    }
}

void brf_800CE6F0(work, idx, mode, delta)
Work *work;
int idx;
int mode;
int delta;
{
    if (work->polys[idx].x1 >= 0x80)
    {
        switch (mode)
        {
        case 1:
            work->view[0].x -= delta;
            break;
        case 2:
            work->view[1].x -= delta;
            break;
        case 3:
            work->view[2].x -= delta;
            break;
        }
    }
}

void brf_800CE798(work, a1, a2, a3)
Work *work;
int a1;
int a2;
int a3;
{
    POLY_FT4 *base = work->polys;
    if (base[a1 + 1].y2 < 0x59)
    {
        return;
    }
    switch (a2)
    {
    case 1:
        work->view[0].y -= a3;
        break;
    case 2:
        work->view[1].y -= a3;
        break;
    case 3:
        work->view[2].y -= a3;
        break;
    }
}

void brf_800CE840(work, idx, mode, delta)
Work *work;
int idx;
int mode;
int delta;
{
    if (work->polys[idx].y0 < -104)
    {
        switch (mode)
        {
        case 1:
            work->view[0].y += delta;
            break;
        case 2:
            work->view[1].y += delta;
            break;
        case 3:
            work->view[2].y += delta;
            break;
        }
    }
}
void brf_800CE8E8(work, which, amount)
Work *work;
int which;
int amount;
{
    switch (which)
    {
    case 1:
        if (work->view[0].scale < 391)
        {
            work->view[0].scale += amount;
        }
        else if (work->zoom_count)
        {
            work->zoom_count = 0;
        }
        break;
    case 2:
        if (work->view[1].scale < 391)
        {
            work->view[1].scale += amount;
        }
        else if (work->zoom_count)
        {
            work->zoom_count = 0;
        }
        break;
    case 3:
        if (work->view[2].scale < 391)
        {
            work->view[2].scale += amount;
        }
        else if (work->zoom_count)
        {
            work->zoom_count = 0;
        }
        break;
    }
}

void brf_800CE9A0(work, which, amount)
Work *work;
int which;
int amount;
{
    switch (which)
    {
    case 1:
        if (work->view[0].scale >= 202)
        {
            work->view[0].scale -= amount;
        }
        else if (work->zoom_count)
        {
            work->zoom_count = 0;
        }
        break;
    case 2:
        if (work->view[1].scale >= 202)
        {
            work->view[1].scale -= amount;
        }
        else if (work->zoom_count)
        {
            work->zoom_count = 0;
        }
        break;
    case 3:
        if (work->view[2].scale >= 202)
        {
            work->view[2].scale -= amount;
        }
        else if (work->zoom_count)
        {
            work->zoom_count = 0;
        }
        break;
    }
}

void brf_800CE798();

void brf_800CEA58(Work *work, int a1, int a2, int a3)
{
    switch (work->move_dir)
    {
    case 1:
        brf_800CE648(work);
        break;
    case 0:
        brf_800CE6F0(work);
        break;
    case 2:
        brf_800CE840(work);
        break;
    case 3:
        brf_800CE798(work);
        break;
    }
}
void brf_800CE2F8(Work *work);

void brf_800CEAF4(work)
Work *work;
{
    switch (work->zoom_dir)
    {
    case 4:
        brf_800CE8E8(work);
        break;
    case 5:
        brf_800CE9A0(work);
        break;
    }
}
void brf_800CE430();

void brf_800CEB4C(Work *work, int a1, int a2)
{
    brf_800CE430(work, a2);

    switch (work->zoom_state)
    {
    case 0:
        break;
    case 1:
        brf_800CEAF4(work, a2, 1);
        break;
    case 2:
        brf_800CEAF4(work, a2, 2);
        break;
    default:
        brf_800CEAF4(work, a2, 3);
        break;
    }

    switch (work->move_state)
    {
    case 0:
        break;
    case 1:
        brf_800CEA58(work, a1, a2, 1);
        break;
    case 2:
        brf_800CEA58(work, a1, a2, 2);
        break;
    default:
        brf_800CEA58(work, a1, a2, 3);
        break;
    }
}

void brf_800CEC68(Work *work)
{
    switch (work->view_mode)
    {
    case 1:
    case 4:
        brf_800CEB4C(work, 0, 1);
        break;
    case 2:
    case 5:
        brf_800CEB4C(work, 6, 2);
        break;
    case 3:
    case 6:
        brf_800CEB4C(work, 8, 3);
        break;
    }
}
const char brf_dword_800E1DB4[16] = "a_up_close_u";
const char brf_dword_800E1DC4[16] = "b_face_close_u";
const char brf_dword_800E1DD4[16] = "b_face_close_d";
const char brf_dword_800E1DE4[12] = "c_face_d";
const char brf_dword_800E1DF0[20] = "c_face_open_u";

void brf_800CDFE4(Work *work);

void brf_800CECE4(Work *work)
{
    POLY_FT4 *base = work->polys;
    unsigned short press = work->pad->press;
    DG_TEX *tex;

    if (press & 0x2000)
    {
        work->move_dir = 0;
        work->move_state = 1;
    }
    else if (press & 0x8000)
    {
        work->move_dir = 1;
        work->move_state = 1;
    }
    else if (press & 0x1000)
    {
        work->move_dir = 2;
        work->move_state = 1;
    }
    else if (press & 0x4000)
    {
        work->move_dir = 3;
        work->move_state = 1;
    }
    if (press & 0x10)
    {
        work->zoom_dir = 4;
        work->zoom_state = 1;
    }
    else if (press & 0x80)
    {
        work->zoom_dir = 5;
        work->zoom_state = 1;
    }
    if (press & 0x20)
    {
        brf_800CDF34(work);
    }
    if (work->move_state != 0 || work->zoom_state != 0)
    {
        brf_800CEC68(work);
    }
    brf_800CDFE4(work);
    switch (work->view_mode)
    {
    case 1:
        work->poly_flags[0] = 12;
        work->poly_flags[1] = 12;
        work->poly_flags[2] = 8;
        work->poly_flags[3] = 8;
        work->poly_flags[4] = 10;
        work->poly_flags[5] = 10;
        work->poly_flags[6] = 0;
        work->poly_flags[7] = 0;
        work->poly_flags[8] = 0;
        work->poly_flags[9] = 0;
        work->view_mode = 4;
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1DB4));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[4].v0 = v;
            base[4].v1 = v;
            v = v + h;
            v++;
            base[4].u0 = u;
            base[4].u1 = w;
            base[4].u2 = u;
            base[4].v2 = v;
            base[4].u3 = w;
            base[4].v3 = v;
            base[4].tpage = tex->tpage;
            base[4].clut = tex->clut;
        }
        brf_800CC5E4(work, &base[0], &base[1]);
        brf_800CADD4(work, &base[4], 4);
        break;
    case 2:
        work->poly_flags[0] = 0;
        work->poly_flags[1] = 0;
        work->poly_flags[2] = 0;
        work->poly_flags[3] = 0;
        work->poly_flags[4] = 0;
        work->poly_flags[5] = 0;
        work->poly_flags[6] = 10;
        work->poly_flags[7] = 10;
        work->poly_flags[8] = 0;
        work->poly_flags[9] = 0;
        work->view_mode = 5;
        brf_800CAC7C(work, GV_StrCode(brf_dword_800E1DC4));
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode("b_face_open_u"));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[6].v0 = v;
            base[6].v1 = v;
            v = v + h;
            v++;
            base[6].u0 = u;
            base[6].u1 = w;
            base[6].u2 = u;
            base[6].v2 = v;
            base[6].u3 = w;
            base[6].v3 = v;
            base[6].tpage = tex->tpage;
            base[6].clut = tex->clut;
        }
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1DD4));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[7].v0 = v;
            base[7].v1 = v;
            v = v + h;
            v++;
            base[7].u0 = u;
            base[7].u1 = w;
            base[7].u2 = u;
            base[7].v2 = v;
            base[7].u3 = w;
            base[7].v3 = v;
            base[7].tpage = tex->tpage;
            base[7].clut = tex->clut;
        }
        brf_800CC5E4(work, &base[6], &base[7]);
        brf_800CADD4(work, &base[7], 5);
        brf_800CBB68(work, &base[6], 0);
        break;
    case 3:
        work->poly_flags[0] = 0;
        work->poly_flags[1] = 0;
        work->poly_flags[2] = 0;
        work->poly_flags[3] = 0;
        work->poly_flags[4] = 0;
        work->poly_flags[5] = 0;
        work->poly_flags[6] = 0;
        work->poly_flags[7] = 0;
        work->poly_flags[8] = 10;
        work->poly_flags[9] = 10;
        work->view_mode = 6;
        brf_800CAC7C(work, GV_StrCode(brf_dword_800E1DE4));
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1DF0));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[8].v0 = v;
            base[8].v1 = v;
            v = v + h;
            v++;
            base[8].u0 = u;
            base[8].u1 = w;
            base[8].u2 = u;
            base[8].v2 = v;
            base[8].u3 = w;
            base[8].v3 = v;
            base[8].tpage = tex->tpage;
            base[8].clut = tex->clut;
        }
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1DE4));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[9].v0 = v;
            base[9].v1 = v;
            v = v + h;
            v++;
            base[9].u0 = u;
            base[9].u1 = w;
            base[9].u2 = u;
            base[9].v2 = v;
            base[9].u3 = w;
            base[9].v3 = v;
            base[9].tpage = tex->tpage;
            base[9].clut = tex->clut;
        }
        brf_800CC5E4(work, &base[8], &base[9]);
        brf_800CADD4(work, &base[8], 8);
        break;
    case 4:
        brf_800CC5E4(work, &base[0], &base[1]);
        brf_800CADD4(work, &base[4], 4);
        break;
    case 5:
        brf_800CC5E4(work, &base[6], &base[7]);
        brf_800CADD4(work, &base[7], 5);
        brf_800CBB68(work, &base[6], 0);
        break;
    case 6:
        brf_800CC5E4(work, &base[8], &base[9]);
        brf_800CADD4(work, &base[8], 8);
        break;
    }
}
void brf_800CE1C4(Work *work);

void brf_800CF22C(Work *work, int a1)
{
    unsigned short press = work->pad->press;

    if (press & PAD_R)
    {
        work->move_dir = 0;
        work->move_state = 1;
    }
    else if (press & PAD_L)
    {
        work->move_dir = 1;
        work->move_state = 1;
    }
    else if (press & PAD_U)
    {
        work->move_dir = 2;
        work->move_state = 1;
    }
    else if (press & PAD_D)
    {
        work->move_dir = 3;
        work->move_state = 1;
    }

    if (press & PAD_X)
    {
        work->zoom_dir = 4;
        work->zoom_state = 1;
    }
    else if (press & PAD_Y)
    {
        work->zoom_dir = 5;
        work->zoom_state = 1;
    }

    if (work->move_state != 0 || work->zoom_state != 0)
    {
        brf_800CEB4C(work, 0, 1);
    }

    if (a1 == 2)
    {
        brf_800CE1C4(work);
    }
    else if (a1 == 3)
    {
        brf_800CE2F8(work);
    }
}

void brf_800CF354(Work *work, int a1)
{
    if (work->pad->press != 0)
    {
        work->view_mode = 1;
        brf_800CF22C(work, a1);
    }
}
void brf_800CC190(Work *work);
void brf_800CC388(Work *work);
void brf_800CECE4(Work *work);

void brf_800CF394(Work *work, int a1)
{
    unsigned short press = work->pad->press;

    if (a1)
    {
        if (press & PAD_A)
        {
            work->view_mode = 1;
            brf_800CC190(work);
            GM_SeSet2(0, 0x3F, 0xB0);
        }
        else if (press & 0xFFFF)
        {
            work->view_mode = 3;
            brf_800CECE4(work);
        }
    }
    else
    {
        if (press & PAD_A)
        {
            work->view_mode = 3;
            brf_800CC388(work);
            GM_SeSet2(0, 0x3F, 0xB0);
        }
        else if (press & 0xFFFF)
        {
            work->view_mode = 2;
            brf_800CECE4(work);
        }
    }
}
void brf_800CC28C(Work *work);

void brf_800CF430(Work *work)
{
    unsigned short press = work->pad->press;

    if (press & PAD_A)
    {
        work->view_mode = 2;
        brf_800CC28C(work);
        GM_SeSet2(0, 0x3F, 0xB0);
    }
    else if (press & 0xFFFF)
    {
        work->view_mode = 1;
        brf_800CECE4(work);
    }
}
void brf_800CDAEC();

void brf_800CF4A0(Work *work, int a, int b, int c, int d, int e, void *f)
{
    brf_800CDAEC(work->polys, e, f, a, b, d, c);
}
void brf_800CF4E0(Work *work, int flag, int lim, int x, int y, int spd, int n, BrfPolyRect *rects)
{
    POLY_FT4 *base;
    int       m;

    base = work->polys;
    if (flag)
    {
        if (work->field_AD38 < lim)
        {
            m = work->field_AD38 + spd;
            brf_800CDAEC(base, n, rects, x, y, m, spd);
        }
        else if (work->field_AD38 == lim)
        {
            work->field_ADB8 = 0;
            work->field_ADBC = 1;
        }
    }
    else
    {
        m = work->field_AD38 + spd;
        brf_800CDAEC(base, n, rects, x, y, m, spd);
    }
    work->field_AD38++;
}
const char brf_dword_800E1E1C[8] = "stop";
const char brf_dword_800E1E24[8] = "eject";

void brf_800CF5A8(Work *work)
{
    POLY_FT4 *poly;
    DG_TEX   *tex;
    int       i;
    int       c;
    int       t;
    int       r, g, b;
    POLY_F4  *fade;

    if (work->scene_changed)
    {
        work->scene_changed = 0;
        work->field_AD2C = 0;
        GM_SetSound(SNG_FOUTS_S, 0);
        GM_SeSet2(0, 63, 192);
        work->field_ADB8 = 0;
        work->field_ADBC = 0;
        work->no_skip = 1;
    }
    poly = work->polys;
    if (work->field_AD2C < 3)
    {
        for (i = 0; i < brf_poly_counts[work->index]; i++)
        {
            if (work->poly_flags[i])
            {
                brf_800CDC8C(work, poly);
            }
            poly++;
        }
    }
    else if (work->field_AD2C == 3)
    {
        poly = work->small_polys;
        work->f4_flags[4] = 14;
        {
            short u;
            int   w, v, h;
            tex = DG_GetTexture(GV_StrCode(brf_dword_800E1E1C));
            u = tex->off_x;
            w = u + tex->w;
            v = tex->off_y;
            h = tex->h;
            w++;
            poly[0].v0 = v;
            poly[0].v1 = v;
            v = v + h;
            v++;
            poly[0].u0 = u;
            poly[0].u1 = w;
            poly[0].u2 = u;
            poly[0].v2 = v;
            poly[0].u3 = w;
            poly[0].v3 = v;
            poly[0].tpage = tex->tpage;
            poly[0].clut = tex->clut;
        }
        work->small_flags[0] = 2;
        for (i = 1; i < 15; i++)
        {
            work->small_flags[i] = 0;
        }
        for (i = 0; i < brf_poly_counts[work->index]; i++)
        {
            work->poly_flags[i] = 0;
        }
    }
    else if (work->field_AD2C < 33)
    {
    }
    else if (work->field_AD2C == 33)
    {
        poly = work->small_polys;
        {
            short u;
            int   w, v, h;
            tex = DG_GetTexture(GV_StrCode(brf_dword_800E1E24));
            u = tex->off_x;
            w = u + tex->w;
            v = tex->off_y;
            h = tex->h;
            w++;
            poly[0].v0 = v;
            poly[0].v1 = v;
            v = v + h;
            v++;
            poly[0].u0 = u;
            poly[0].u1 = w;
            poly[0].u2 = u;
            poly[0].v2 = v;
            poly[0].u3 = w;
            poly[0].v3 = v;
            poly[0].tpage = tex->tpage;
            poly[0].clut = tex->clut;
        }
    }
    else if (work->field_AD2C < 64)
    {
    }
    else if (work->field_AD2C < 96)
    {
        c = 128 - (work->field_AD2C - 63) * 4;
        poly = work->small_polys;
        setRGB0(poly, c, c, c);
        fade = work->f4_polys;
        fade += 4;
        t = work->field_AD2C - 63;
        r = 59 - t * 59 / 32;
        g = 46 - t * 46 / 32;
        b = 52 - t * 52 / 32;
        setRGB0(fade, r, g, b);
        poly = (POLY_FT4 *)work->prim_24->packs[GV_Clock];
        c = 64 - (work->field_AD2C - 63) * 2;
        poly++;
        setRGB0(poly, c, c, c);
    }
    work->field_AD2C++;
    if (work->field_AD2C < 34)
    {
        work->field_ADB8 = 0;
    }
}

void brf_800CF984(Work *work)
{
    POLY_FT4 *base = work->polys;
    DG_TEX *g;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed != 0)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC388(work);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 8;
        }
        brf_800CCBD4(work, &base[0]);
        brf_800CADD4(work, &base[1], 10);
        break;
    case 2:
        if (work->scene_changed != 0)
        {
            brf_800CC28C(work);
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 8;
            work->poly_flags[4] = 8;
        }
        brf_800CCBD4(work, &base[2]);
        brf_800CADD4(work, &base[4], 7);
        brf_800CBB68(work, &base[3], 2);
        break;
    case 3:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            g = brf_800CABF4(work, GV_StrCode("b_eye_angry"));
            BRF_SET_UV(&base[3], g);
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 8;
            work->poly_flags[4] = 8;
        }
        brf_800CCBD4(work, &base[2]);
        brf_800CADD4(work, &base[4], 7);
        break;
    case 4:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            g = brf_800CABF4(work, GV_StrCode("b_eye_open"));
            BRF_SET_UV(&base[3], g);
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 8;
            work->poly_flags[4] = 8;
        }
        brf_800CCBD4(work, &base[2]);
        brf_800CADD4(work, &base[4], 7);
        brf_800CBB68(work, &base[3], 2);
        break;
    case 5:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode("b_face_left"));
            g = brf_800CABF4(work, GV_StrCode("b_face_left"));
            BRF_SET_UV(&base[7], g);
            work->field_AD30 = 0;
            work->poly_flags[2] = 10;
            work->poly_flags[5] = 10;
        }
        brf_800CCBD4(work, &base[2]);
        brf_800CD8B8(work, 4, 2, 5);
        break;
    case 6:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode("a_up_left"));
            g = brf_800CABF4(work, GV_StrCode("a_up_left"));
            BRF_SET_UV(&base[8], g);
            work->field_AD30 = 0;
            work->poly_flags[5] = 10;
            work->poly_flags[6] = 10;
        }
        brf_800CCBD4(work, &base[5]);
        brf_800CD8B8(work, 8, 5, 6);
        break;
    case 7:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode("a_back"));
            g = brf_800CABF4(work, GV_StrCode("a_back"));
            BRF_SET_UV(&base[10], g);
            work->field_AD30 = 0;
            work->poly_flags[6] = 10;
            work->poly_flags[7] = 10;
        }
        brf_800CCBD4(work, &base[6]);
        brf_800CD8B8(work, 4, 6, 7);
        break;
    case 8:
        if (work->scene_changed != 0)
        {
            brf_800CC190(work);
            brf_800CAC7C(work, GV_StrCode("a_up_close"));
            g = brf_800CABF4(work, GV_StrCode("a_up_close"));
            BRF_SET_UV(&base[9], g);
            brf_800CF4A0(work, 0, 0x5F, 0x64, 0xC8, 3, brf_800C3744);
            work->poly_flags[8] = 10;
            work->poly_flags[10] = 12;
        }
        brf_800CCBD4(work, &base[8]);
        break;
    case 9:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            brf_800CAC7C(work, GV_StrCode("a_up_half"));
            work->poly_flags[8] = 10;
            work->poly_flags[9] = 10;
            work->poly_flags[10] = 12;
        }
        brf_800CCBD4(work, &base[8]);
        brf_800CD8B8(work, 16, 8, 9);
        break;
    case 10:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode("a_up_open"));
            work->poly_flags[9] = 10;
            work->poly_flags[10] = 12;
        }
        brf_800CCBD4(work, &base[9]);
        brf_800CADD4(work, &base[9], 0);
        break;
    case -1:
    case 11:
        brf_800CF5A8(work);
        break;
    }
}

void brf_800D00C4(Work *work)
{
    POLY_FT4 *base = work->polys;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed != 0)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC190(work);
            brf_800CF4A0(work, 0, 0x5A, 0x1C2, 0x44C, 4, brf_800C3768);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 12;
            work->field_AD38 = 0;
            work->field_AD30 = 0;
            work->poly_flags[2] = 8;
            work->poly_flags[3] = 8;
        }
        brf_800CF4E0(work, 0, 0, 0, 0x5A, 0x1C2, 1, brf_800C3798);
        brf_800CCBD4(work, &base[1]);
        brf_800CADD4(work, &base[0], 0);
        brf_800CADD4(work, &base[4], 0);
        break;
    case 2:
    case -1:
        brf_800CF5A8(work);
        break;
    case 0:
        break;
    }
}
void brf_800D0234(Work *work)
{
    if (work->field_AD34 < 0xF0)
    {
        brf_800CE6F0(work, 0, 1, 1);
    }
    else if (work->field_AD34 == 0xF0)
    {
        work->field_ADB8 = 0;
        work->field_ADBC = 1;
    }
    else if (work->field_AD34 >= 0x2BC)
    {
        if (work->field_AD34 < 0x348)
        {
            brf_800CE648(work, 0, 1, 1);
        }
        else if (work->field_AD34 == 0x348)
        {
            work->field_ADB8 = 0;
            work->field_ADBC = 1;
        }
    }
    brf_800CE1C4(work);
    work->field_AD34++;
}
void brf_800D02F4(Work *work)
{
    POLY_FT4 *base = work->polys;
    DG_TEX *tex;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed)
        {
            brf_800CC150(work);
            brf_800CC190(work);
            GM_StreamPlayStart();
            work->field_AD34 = 0;
            work->field_AD38 = 0;
            work->view_mode = 0;
            work->move_dir = 0;
            work->move_state = 0;
            work->zoom_dir = 0;
            work->zoom_state = 0;
            work->field_AD74 = 1;
            work->view[0].x = 120;
            work->view[0].y = 100;
            work->view[0].scale = 350;
            brf_800CE1C4(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[5] = 9;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
        }
        brf_800CAE84(work, 4, 5);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 2:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[5] = 9;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 3:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_AD74 = 1;
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[5] = 9;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
        }
        brf_800CAE84(work, 4, 5);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 4:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            tex = brf_800CABF4(work, GV_StrCode("a_smoke_haku"));
            BRF_SET_UV(&base[2], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[5] = 9;
            work->poly_flags[6] = 9;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
        }
        brf_800CD8B8(work, 16, 3, 2);
        brf_800CD958(work, 4, 5, 6);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 5:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_AD74 = 1;
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[6] = 9;
            work->poly_flags[7] = 9;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
        }
        brf_800CB5F4(work, 6, 7);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 6:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            tex = brf_800CABF4(work, GV_StrCode("a_smoke_up"));
            BRF_SET_UV(&base[3], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[6] = 9;
            work->poly_flags[7] = 9;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CD958(work, 6, 7, 4);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 7:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_AD74 = 1;
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[5] = 9;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
        }
        brf_800CAE84(work, 4, 5);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 8:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            tex = brf_800CABF4(work, GV_StrCode("a_smoke_half"));
            BRF_SET_UV(&base[2], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[5] = 9;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
        }
        brf_800CD8B8(work, 16, 3, 2);
        brf_800CDA10(work, 4, 5);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 9:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            tex = brf_800CABF4(work, GV_StrCode("a_smoke_down_close"));
            BRF_SET_UV(&base[3], tex);
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C30));
            BRF_SET_UV(&base[13], tex);
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C50));
            BRF_SET_UV(&base[14], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
            work->poly_flags[13] = 9;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CDAA8(work, 13);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 10:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_AD74 = 1;
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
            work->poly_flags[13] = 9;
            work->poly_flags[14] = 9;
        }
        brf_800CB23C(work, 13, 14);
        brf_800CADD4(work, &base[3], 1);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 11:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            tex = brf_800CABF4(work, GV_StrCode("a_smoke_half"));
            BRF_SET_UV(&base[2], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
            work->poly_flags[13] = 9;
            work->poly_flags[14] = 9;
        }
        brf_800CD8B8(work, 16, 3, 2);
        brf_800CDA10(work, 13, 14);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 12:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            tex = brf_800CABF4(work, GV_StrCode("a_smoke_haku"));
            BRF_SET_UV(&base[3], tex);
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C30));
            BRF_SET_UV(&base[4], tex);
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C50));
            BRF_SET_UV(&base[5], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 13:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            tex = brf_800CABF4(work, GV_StrCode("a_smoke_up"));
            BRF_SET_UV(&base[2], tex);
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C30));
            BRF_SET_UV(&base[4], tex);
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C50));
            BRF_SET_UV(&base[5], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
        }
        brf_800CD8B8(work, 16, 3, 2);
        brf_800CDAA8(work, 4);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 14:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_AD74 = 1;
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[5] = 9;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
        }
        brf_800CAE84(work, 4, 5);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 15:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            tex = brf_800CABF4(work, GV_StrCode("a_smoke_suu"));
            BRF_SET_UV(&base[3], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[5] = 9;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 16:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_AD74 = 1;
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[5] = 9;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
        }
        brf_800CAE84(work, 4, 5);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 17:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            tex = brf_800CABF4(work, GV_StrCode("a_smoke_haku"));
            BRF_SET_UV(&base[2], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[5] = 9;
            work->poly_flags[6] = 9;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
        }
        brf_800CD8B8(work, 16, 3, 2);
        brf_800CD958(work, 4, 5, 6);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 18:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_AD74 = 1;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C80));
            BRF_SET_UV(&base[6], tex);
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C70));
            BRF_SET_UV(&base[7], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[6] = 9;
            work->poly_flags[7] = 9;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
        }
        brf_800CB5F4(work, 6, 7);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 19:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            tex = brf_800CABF4(work, GV_StrCode("a_smoke_half"));
            BRF_SET_UV(&base[3], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[5] = 9;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CDA10(work, 4, 5);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 20:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            tex = brf_800CABF4(work, GV_StrCode("a_smoke_down_close"));
            BRF_SET_UV(&base[2], tex);
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C30));
            BRF_SET_UV(&base[13], tex);
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C50));
            BRF_SET_UV(&base[14], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
            work->poly_flags[13] = 9;
        }
        brf_800CD8B8(work, 16, 3, 2);
        brf_800CDAA8(work, 13);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 21:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_AD74 = 1;
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[10] = 11;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 8;
            work->poly_flags[13] = 9;
            work->poly_flags[14] = 9;
        }
        brf_800CB23C(work, 13, 14);
        brf_800CADD4(work, &base[2], 1);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->view_mode)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case -1:
    case 22:
        brf_800CF5A8(work);
        break;
    case 0:
        break;
    }
}
void brf_800D1764(Work *work)
{
    if (work->field_AD34 < 0xBE)
    {
        brf_800CE8E8(work, 1, 1);
    }
    else if (work->field_AD34 == 0xBE)
    {
        work->field_ADB8 = 0;
        work->field_ADBC = 1;
    }
    brf_800CE2F8(work);
    work->field_AD34++;
}
void brf_800D17E8(Work *work, int idx1, int idx2)
{
    POLY_FT4 *base = work->polys;
    int v = work->field_AD3C << 2;

    setRGB0(&base[idx1], v, v, v);
    setRGB0(&base[idx2], v, v, v);
}
void brf_800D1838(Work *work)
{
    int n = work->field_AD3C - 0x20;
    int i;

    for (i = 0; i < n; i++)
    {
        work->poly_flags[i + 0xF] = 2;
        if (work->glyph_flags[i + 0xF] != 0)
        {
            GM_SeSet2(0, 0x30, 0xB6);
        }
    }
}
void brf_800D18D8(Work *work, int a1, int a2, int a3)
{
    int diff = work->field_AD3C - a1;
    int i;

    for (i = 0; i < 0x334; i++)
    {
        work->poly_flags[i + 0xF] = 0;
    }

    for (i = 0; i < 0x11; i++)
    {
        work->poly_flags[i + 0xF] = 2;
    }

    for (i = a2; i < a3; i++)
    {
        work->poly_flags[i] = 2;
    }

    for (i = 0; i < diff; i++)
    {
        work->poly_flags[i + a3] = 2;
        if (work->glyph_flags[i + a3] != 0)
        {
            GM_SeSet2(0, 0x30, 0xB6);
        }
    }
}
void brf_800D1A04(Work *work, int a1, int a2)
{
    int i;

    for (i = 0; i < 0x335; i++)
    {
        work->poly_flags[i + 0xF] = 0;
    }

    for (i = 0; i < 0x11; i++)
    {
        work->poly_flags[i + 0xF] = 2;
    }

    for (i = a1; i < a2; i++)
    {
        work->poly_flags[i] = 2;
        brf_800CD870(work, i);
    }
}
void brf_800D1AD8(Work *work)
{
    int v = work->field_AD3C;
    int i;

    if (v < 0x3E9)
    {
        return;
    }

    if (v < 0x409)
    {
        POLY_FT4 *base = work->polys;
        int c = 0x80 - ((v - 0x3E8) << 2);

        for (i = 0; i < 0x335; i++)
        {
            work->poly_flags[i + 0xF] = 0;
        }

        for (i = 0xD; i < 0x20; i++)
        {
            work->poly_flags[i] = 2;
            setRGB0(&base[i], c, c, c);
        }

        for (i = 0x2E6; i < 0x344; i++)
        {
            work->poly_flags[i] = 2;
            setRGB0(&base[i], c, c, c);
        }
    }
    else
    {
        for (i = 0; i < 0x335; i++)
        {
            work->poly_flags[i + 0xF] = 0;
        }
    }
}
void brf_800D1BDC(Work *work)
{
    int frame = work->field_AD3C;
    int i;

    if (frame < 33)
    {
        if (frame == 1)
        {
            GM_SeSet2(0, 63, 188);
        }
        brf_800D17E8(work, 13, 14);
    }
    else if (frame < 50)
    {
        brf_800D1838(work);
    }
    else if (frame < 53)
    {
        for (i = 0; i < 17; i++)
        {
            work->poly_flags[i + 15] = 2;
        }
    }
    else if (frame < 77)
    {
        brf_800D18D8(work, 54, 32, 32);
    }
    else if (frame == 79)
    {
        brf_800D1A04(work, 32, 56);
    }
    else if (frame < 91)
    {
        brf_800D18D8(work, 79, 32, 56);
    }
    else if (frame == 93)
    {
        brf_800D1A04(work, 32, 67);
    }
    else if (frame < 101)
    {
        brf_800D18D8(work, 93, 32, 67);
    }
    else if (frame == 103)
    {
        brf_800D1A04(work, 32, 74);
    }
    else if (frame < 126)
    {
        brf_800D18D8(work, 103, 32, 74);
    }
    else if (frame == 128)
    {
        brf_800D1A04(work, 32, 96);
    }
    else if (frame < 143)
    {
        brf_800D18D8(work, 128, 32, 96);
    }
    else if (frame == 145)
    {
        brf_800D1A04(work, 32, 110);
    }
    else if (frame == 148)
    {
        brf_800D1A04(work, 56, 110);
    }
    else if (frame < 156)
    {
        brf_800D18D8(work, 148, 56, 110);
    }
    else if (frame == 158)
    {
        brf_800D1A04(work, 67, 117);
    }
    else if (frame < 181)
    {
        brf_800D18D8(work, 158, 67, 117);
    }
    else if (frame == 183)
    {
        brf_800D1A04(work, 74, 139);
    }
    else if (frame < 208)
    {
        brf_800D18D8(work, 183, 74, 139);
    }
    else if (frame == 210)
    {
        brf_800D1A04(work, 96, 163);
    }
    else if (frame < 237)
    {
        brf_800D18D8(work, 210, 96, 163);
    }
    else if (frame == 239)
    {
        brf_800D1A04(work, 110, 189);
    }
    else if (frame < 264)
    {
        brf_800D18D8(work, 239, 110, 189);
    }
    else if (frame == 266)
    {
        brf_800D1A04(work, 110, 213);
    }
    else if (frame < 290)
    {
        brf_800D18D8(work, 266, 110, 213);
    }
    else if (frame == 292)
    {
        brf_800D1A04(work, 117, 236);
    }
    else if (frame < 319)
    {
        brf_800D18D8(work, 292, 117, 236);
    }
    else if (frame == 321)
    {
        brf_800D1A04(work, 139, 262);
    }
    else if (frame < 348)
    {
        brf_800D18D8(work, 321, 139, 262);
    }
    else if (frame == 350)
    {
        brf_800D1A04(work, 163, 288);
    }
    else if (frame < 378)
    {
        brf_800D18D8(work, 350, 163, 288);
    }
    else if (frame == 380)
    {
        brf_800D1A04(work, 189, 315);
    }
    else if (frame < 398)
    {
        brf_800D18D8(work, 380, 189, 315);
    }
    else if (frame == 400)
    {
        brf_800D1A04(work, 213, 332);
    }
    else if (frame < 423)
    {
        brf_800D18D8(work, 400, 213, 332);
    }
    else if (frame == 425)
    {
        brf_800D1A04(work, 236, 354);
    }
    else if (frame < 443)
    {
        brf_800D18D8(work, 425, 236, 354);
    }
    else if (frame == 445)
    {
        brf_800D1A04(work, 262, 371);
    }
    else if (frame < 471)
    {
        brf_800D18D8(work, 445, 262, 371);
    }
    else if (frame == 473)
    {
        brf_800D1A04(work, 288, 396);
    }
    else if (frame < 501)
    {
        brf_800D18D8(work, 473, 288, 396);
    }
    else if (frame == 503)
    {
        brf_800D1A04(work, 315, 423);
    }
    else if (frame < 530)
    {
        brf_800D18D8(work, 503, 315, 423);
    }
    else if (frame == 532)
    {
        brf_800D1A04(work, 332, 449);
    }
    else if (frame < 552)
    {
        brf_800D18D8(work, 532, 332, 449);
    }
    else if (frame == 554)
    {
        brf_800D1A04(work, 354, 468);
    }
    else if (frame < 582)
    {
        brf_800D18D8(work, 554, 354, 468);
    }
    else if (frame == 584)
    {
        brf_800D1A04(work, 371, 495);
    }
    else if (frame < 599)
    {
        brf_800D18D8(work, 584, 371, 495);
    }
    else if (frame == 601)
    {
        brf_800D1A04(work, 396, 509);
    }
    else if (frame < 625)
    {
        brf_800D18D8(work, 601, 396, 509);
    }
    else if (frame == 627)
    {
        brf_800D1A04(work, 423, 532);
    }
    else if (frame < 655)
    {
        brf_800D18D8(work, 627, 423, 532);
    }
    else if (frame == 657)
    {
        brf_800D1A04(work, 449, 560);
    }
    else if (frame < 672)
    {
        brf_800D18D8(work, 657, 449, 559);
    }
    else if (frame == 674)
    {
        brf_800D1A04(work, 468, 573);
    }
    else if (frame < 700)
    {
        brf_800D18D8(work, 674, 468, 573);
    }
    else if (frame == 702)
    {
        brf_800D1A04(work, 495, 598);
    }
    else if (frame < 730)
    {
        brf_800D18D8(work, 702, 495, 598);
    }
    else if (frame == 732)
    {
        brf_800D1A04(work, 509, 625);
    }
    else if (frame < 751)
    {
        brf_800D18D8(work, 732, 509, 625);
    }
    else if (frame == 753)
    {
        brf_800D1A04(work, 532, 643);
    }
    else if (frame < 771)
    {
        brf_800D18D8(work, 753, 532, 643);
    }
    else if (frame == 773)
    {
        brf_800D1A04(work, 559, 660);
    }
    else if (frame < 790)
    {
        brf_800D18D8(work, 773, 559, 660);
    }
    else if (frame == 792)
    {
        brf_800D1A04(work, 573, 676);
    }
    else if (frame < 819)
    {
        brf_800D18D8(work, 792, 573, 676);
    }
    else if (frame == 821)
    {
        brf_800D1A04(work, 598, 702);
    }
    else if (frame < 842)
    {
        brf_800D18D8(work, 821, 598, 702);
    }
    else if (frame == 844)
    {
        brf_800D1A04(work, 625, 722);
    }
    else if (frame < 864)
    {
        brf_800D18D8(work, 844, 625, 722);
    }
    else if (frame == 866)
    {
        brf_800D1A04(work, 643, 741);
    }
    else if (frame < 890)
    {
        brf_800D18D8(work, 866, 643, 741);
    }
    else if (frame == 892)
    {
        brf_800D1A04(work, 660, 764);
    }
    else if (frame < 913)
    {
        brf_800D18D8(work, 892, 660, 764);
    }
    else if (frame == 915)
    {
        brf_800D1A04(work, 676, 784);
    }
    else if (frame < 940)
    {
        brf_800D18D8(work, 915, 676, 784);
    }
    else if (frame == 942)
    {
        brf_800D1A04(work, 702, 808);
    }
    else if (frame < 970)
    {
        brf_800D18D8(work, 942, 702, 808);
    }
    else if (frame == 972)
    {
        brf_800D1A04(work, 722, 835);
    }
    else
    {
        brf_800D1AD8(work);
    }
    work->field_AD3C++;
}

void brf_800D26E4(Work *work)
{
    POLY_FT4 *base = work->polys;
    DG_TEX *g;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed != 0)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC190(work);
            work->view[0].x = -0x50;
            work->view[0].y = 0x64;
            work->field_AD38 = 0;
            work->field_AD34 = 0;
            work->view_mode = 0;
            work->move_dir = 0;
            work->move_state = 0;
            work->view[0].scale = 0xC8;
            brf_800CE2F8(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[6] = 9;
            work->poly_flags[7] = 9;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 11;
        }
        brf_800CADD4(work, &base[2], 1);
        brf_800CB23C(work, 6, 7);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (work->view_mode == 0)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case 2:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[6] = 9;
            work->poly_flags[7] = 9;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
            work->field_AD30 = 0;
            work->poly_flags[12] = 11;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CDA10(work, 6, 7);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (work->view_mode == 0)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case 3:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            g = brf_800CABF4(work, GV_StrCode("a_smoke_haku"));
            BRF_SET_UV(&base[2], g);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 11;
        }
        brf_800CD8B8(work, 16, 3, 2);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (work->view_mode == 0)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case 4:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            g = brf_800CABF4(work, GV_StrCode("a_smoke_up"));
            BRF_SET_UV(&base[3], g);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 11;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CDAA8(work, 4);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (work->view_mode == 0)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case 5:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[5] = 9;
            work->field_AD3C = 0;
            work->field_AD38 = 0;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 11;
            work->poly_flags[13] = 8;
            work->poly_flags[14] = 8;
        }
        brf_800CAE84(work, 4, 5);
        brf_800D1BDC(work);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (work->view_mode == 0)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case 6:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            g = brf_800CABF4(work, GV_StrCode("a_smoke_suu"));
            BRF_SET_UV(&base[2], g);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[5] = 9;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 11;
            work->poly_flags[13] = 8;
            work->poly_flags[14] = 8;
        }
        brf_800CD8B8(work, 16, 3, 2);
        brf_800CAE84(work, 4, 5);
        brf_800D1BDC(work);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (work->view_mode == 0)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case 7:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[5] = 9;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 11;
            work->poly_flags[13] = 8;
            work->poly_flags[14] = 8;
        }
        brf_800CAE84(work, 4, 5);
        brf_800D1BDC(work);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (work->view_mode == 0)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case 8:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            g = brf_800CABF4(work, GV_StrCode("a_smoke_haku"));
            BRF_SET_UV(&base[3], g);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 9;
            work->poly_flags[5] = 9;
            work->poly_flags[8] = 9;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 11;
            work->poly_flags[13] = 8;
            work->poly_flags[14] = 8;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CD958(work, 4, 5, 8);
        brf_800D1BDC(work);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (work->view_mode == 0)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case 9:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[8] = 9;
            work->poly_flags[9] = 9;
            work->field_AD38 = 0;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 11;
            work->poly_flags[13] = 8;
            work->poly_flags[14] = 8;
        }
        brf_800CB5F4(work, 8, 9);
        brf_800D1BDC(work);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (work->view_mode == 0)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case -1:
    case 15:
        brf_800CF5A8(work);
        break;
    }
}
void brf_800D2E70(Work *work)
{
    POLY_FT4 *base = work->polys;
    int x = 0x7F - work->field_AD34 * 3;

    base[3].y0 = -0x96;
    base[3].y1 = -0x96;
    base[3].y2 = 0x69;
    base[3].y3 = 0x69;
    base[3].x0 = x;
    base[3].x1 = x + 0xFE;
    base[3].x2 = x;
    base[3].x3 = x + 0xFE;
    work->field_AD34++;
}

void brf_800D2ED0(Work *work)
{
    POLY_FT4 *base = work->polys;
    int       t = work->field_AD38;
    DG_TEX   *g;

    if (t < 3)
    {
        base[3].x0 -= 3;
        base[3].x1 -= 3;
        base[3].x2 -= 3;
        base[3].x3 -= 3;
    }
    else if (t < 6)
    {
        base[3].x0 -= 2;
        base[3].x1 -= 2;
        base[3].x2 -= 2;
        base[3].x3 -= 2;
    }
    else if (t < 9)
    {
        base[3].x0 -= 1;
        base[3].x1 -= 1;
        base[3].x2 -= 1;
        base[3].x3 -= 1;
    }
    else if (t >= 12)
    {
        base[3].x0 += 3;
        base[3].x1 += 3;
        base[3].x2 += 3;
        base[3].x3 += 3;
    }

    if (work->field_AD38 == 0x12)
    {
        g = brf_800CABF4(work, GV_StrCode("b_eye_r_tyoi"));
        {
            int u = g->off_x;
            int uw = u + g->w + 1;
            int v = g->off_y;
            int vh = v + g->h + 1;

            base[1].u0 = u;
            base[1].v0 = v;
            base[1].u1 = uw;
            base[1].v1 = v;
            base[1].u2 = u;
            base[1].v2 = vh;
            base[1].u3 = uw;
            base[1].v3 = vh;
            base[1].tpage = g->tpage;
            base[1].clut = g->clut;
        }
    }
    else if (work->field_AD38 == 0x18)
    {
        g = brf_800CABF4(work, GV_StrCode("b_eye_open"));
        {
            int u = g->off_x;
            int uw = u + g->w + 1;
            int v = g->off_y;
            int vh = v + g->h + 1;

            base[1].u0 = u;
            base[1].v0 = v;
            base[1].u1 = uw;
            base[1].v1 = v;
            base[1].u2 = u;
            base[1].v2 = vh;
            base[1].u3 = uw;
            base[1].v3 = vh;
            base[1].tpage = g->tpage;
            base[1].clut = g->clut;
        }
    }

    work->field_AD38++;
}
void brf_800D30A0(Work *work)
{
    switch (work->time)
    {
    case 0x40:
        GM_SeSet2(0x1F, 0x30, 0xB4);
        break;
    case 0x60:
        GM_SeSet2(0x1F, 0x3F, 0xB5);
        break;
    case 0x80:
        GM_SeSet2(0x19, 0x3F, 0xB4);
        break;
    case 0xA0:
        GM_SeSet2(0x10, 0x3F, 0xB5);
        break;
    case 0xB4:
        GM_SeSet2(0xA, 0x3F, 0xB4);
        break;
    case 0x118:
        GM_SeSet2(0xA, 0x3F, 0xB5);
        break;
    case 0x140:
        GM_SeSet2(0xFA, 0x3F, 0xB4);
        break;
    case 0x258:
        GM_SeSet2(0xFA, 0x3F, 0xBF);
        break;
    case 0x278:
        GM_SeSet2(0xA, 0x3F, 0xB4);
        break;
    case 0x298:
        GM_SeSet2(0x14, 0x3F, 0xB5);
        break;
    case 0x2B8:
        GM_SeSet2(0x1E, 0x3F, 0xB4);
        break;
    case 0x2D8:
        GM_SeSet2(0x1F, 0x30, 0xB5);
        break;
    }
}
void brf_800D3220(Work *work)
{
    POLY_FT4 *base = work->polys;
    DG_TEX *g;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed != 0)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC28C(work);
            g = brf_800CABF4(work, GV_StrCode("b_eye_l_tyou"));
            BRF_SET_UV(&base[1], g);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 2:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            g = brf_800CABF4(work, GV_StrCode("b_eye_l_tyoi"));
            BRF_SET_UV(&base[1], g);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 3:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            g = brf_800CABF4(work, GV_StrCode("b_eye_open"));
            BRF_SET_UV(&base[1], g);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 4:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            g = brf_800CABF4(work, GV_StrCode("b_eye_r_tyoi"));
            BRF_SET_UV(&base[1], g);
            setRGB0(&base[3], 0x80, 0xC0, 0xC0);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
            work->field_AD34 = 0;
            work->poly_flags[3] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800D2E70(work);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 5:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CDDD4(work, GV_StrCode("キャンベル"), 3);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 6:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            g = brf_800CABF4(work, GV_StrCode("b_eye_r_tyou"));
            BRF_SET_UV(&base[1], g);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800D2E70(work);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 7:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
            work->field_AD38 = 0;
            work->poly_flags[3] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CDDD4(work, GV_StrCode("キャンベル"), 3);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 8:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
            work->field_AD38 = 0;
            work->poly_flags[3] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800D2ED0(work);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 9:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 10:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            g = brf_800CABF4(work, GV_StrCode("b_eye_angry"));
            BRF_SET_UV(&base[1], g);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CCBD4(work, &base[0]);
        break;
    case 11:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            g = brf_800CABF4(work, GV_StrCode("b_eye_open"));
            BRF_SET_UV(&base[1], g);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case -1:
    case 12:
        brf_800CF5A8(work);
        break;
    }
}
void brf_800D39F0(Work *work, POLY_FT4 *a1, POLY_FT4 *a2)
{
    int v = work->field_AD30 << 2;

    setRGB0(a1, v, v, v);
    setRGB0(a2, v, v, v);
    work->field_AD30++;
}
void brf_800D3A30(Work *work)
{
    POLY_FT4 *base = work->polys;
    int c = 0x80 - (work->field_AD30 << 2);
    int i;

    setRGB0(&base[4], c, c, c);
    setRGB0(&base[5], c, c, c);
    for (i = 6; i < 22; i++)
    {
        work->poly_flags[i] = 2;
        setRGB0(&base[i], c, c, c);
    }
    for (i = 180; i < 291; i++)
    {
        work->poly_flags[i] = 2;
        setRGB0(&base[i], c, c, c);
    }
    work->field_AD30++;
}
void brf_800D3AF0(Work *work)
{
    int n = work->field_AD3C;
    int i;

    for (i = 0; i < n; i++)
    {
        work->poly_flags[i + 6] = 2;
        if (work->glyph_flags[i + 6] != 0)
        {
            GM_SeSet2(0, 0x30, 0xB6);
        }
    }
}
void brf_800D3B8C(Work *work, int a1, int a2, int a3)
{
    int diff = work->field_AD3C - a1;
    int i;

    for (i = 0; i < 0x11D; i++)
    {
        work->poly_flags[i + 6] = 0;
    }

    for (i = 0; i < 0x10; i++)
    {
        work->poly_flags[i + 6] = 2;
    }

    for (i = a2; i < a3; i++)
    {
        work->poly_flags[i] = 2;
    }

    for (i = 0; i < diff; i++)
    {
        work->poly_flags[i + a3] = 2;
        if (work->glyph_flags[i + a3] != 0)
        {
            GM_SeSet2(0, 0x30, 0xB6);
        }
    }
}
void brf_800D3CB8(Work *work, int a1, int a2)
{
    int i;

    for (i = 0; i < 0x11D; i++)
    {
        work->poly_flags[i + 6] = 0;
    }

    for (i = 0; i < 0x10; i++)
    {
        work->poly_flags[i + 6] = 2;
    }

    for (i = a1; i < a2; i++)
    {
        work->poly_flags[i] = 2;
        brf_800CD870(work, i);
    }
}
void brf_800D3D8C(Work *work)
{
    int i;
    int n = work->field_AD3C;

    if (n < 0x11)
    {
        brf_800D3AF0(work);
    }
    else if (n < 0x14)
    {
        for (i = 0; i < 16; i++)
        {
            work->poly_flags[i + 6] = 2;
        }
    }
    else if (n < 0x2B)
    {
        brf_800D3B8C(work, 0x13, 0x16, 0x16);
    }
    else if (n == 0x2D)
    {
        brf_800D3CB8(work, 0x16, 0x2D);
    }
    else if (n < 0x39)
    {
        brf_800D3B8C(work, 0x2D, 0x16, 0x2D);
    }
    else if (n == 0x3B)
    {
        brf_800D3CB8(work, 0x16, 0x38);
    }
    else if (n < 0x43)
    {
        brf_800D3B8C(work, 0x3B, 0x16, 0x38);
    }
    else if (n == 0x45)
    {
        brf_800D3CB8(work, 0x16, 0x3F);
    }
    else if (n < 0x56)
    {
        brf_800D3B8C(work, 0x45, 0x16, 0x3F);
    }
    else if (n == 0x58)
    {
        brf_800D3CB8(work, 0x16, 0x4F);
    }
    else if (n < 0x67)
    {
        brf_800D3B8C(work, 0x58, 0x16, 0x4F);
    }
    else if (n == 0x69)
    {
        brf_800D3CB8(work, 0x16, 0x5D);
    }
    else if (n == 0x6C)
    {
        brf_800D3CB8(work, 0x2D, 0x5D);
    }
    else if (n < 0x85)
    {
        brf_800D3B8C(work, 0x6C, 0x2D, 0x5D);
    }
    else if (n == 0x87)
    {
        brf_800D3CB8(work, 0x38, 0x75);
    }
    else if (n < 0x99)
    {
        brf_800D3B8C(work, 0x87, 0x38, 0x75);
    }
    else if (n == 0x9B)
    {
        brf_800D3CB8(work, 0x3F, 0x86);
    }
    else if (n == 0x9E)
    {
        brf_800D3CB8(work, 0x4F, 0x86);
    }
    else if (n < 0xB5)
    {
        brf_800D3B8C(work, 0x9E, 0x4F, 0x86);
    }
    else if (n == 0xB7)
    {
        brf_800D3CB8(work, 0x5D, 0x9C);
    }
    else if (n < 0xD0)
    {
        brf_800D3B8C(work, 0xB7, 0x5D, 0x9C);
    }
    else if (n == 0xD2)
    {
        brf_800D3CB8(work, 0x5D, 0xB4);
    }
    else if (n < 0xE8)
    {
        brf_800D3B8C(work, 0xD2, 0x5D, 0xB4);
    }
    else if (n == 0xEA)
    {
        brf_800D3CB8(work, 0x75, 0xC9);
    }
    else if (n < 0xFB)
    {
        brf_800D3B8C(work, 0xEA, 0x75, 0xC9);
    }
    else if (n == 0xFD)
    {
        brf_800D3CB8(work, 0x86, 0xD9);
    }
    else if (n < 0x118)
    {
        brf_800D3B8C(work, 0xFD, 0x86, 0xD9);
    }
    else if (n == 0x11A)
    {
        brf_800D3CB8(work, 0x86, 0xF3);
    }
    else if (n < 0x131)
    {
        brf_800D3B8C(work, 0x11A, 0x86, 0xF3);
    }
    else if (n == 0x133)
    {
        brf_800D3CB8(work, 0x9C, 0x109);
    }
    else if (n < 0x14E)
    {
        brf_800D3B8C(work, 0x133, 0x9C, 0x109);
    }
    else if (n == 0x150)
    {
        brf_800D3CB8(work, 0xB4, 0x123);
    }
    work->field_AD3C++;
}
void brf_800D3D8C(Work *work);

void brf_800D41A4(Work *work)
{
    POLY_FT4 *base = work->polys;
    int i;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed != 0)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC28C(work);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 10;
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBB68(work, &base[0], 0);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case 2:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 10;
            work->poly_flags[4] = 8;
            work->field_AD30 = 0;
            work->poly_flags[5] = 9;
            GM_SeSet2(0, 0x3F, 0xBC);
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBB68(work, &base[0], 0);
        brf_800D39F0(work, &base[4], &base[5]);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case 3:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 10;
            work->poly_flags[4] = 8;
            work->field_AD34 = 0;
            work->field_AD3C = 0;
            work->poly_flags[5] = 9;
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBB68(work, &base[0], 0);
        brf_800D3D8C(work);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case 4:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 10;
            work->poly_flags[4] = 8;
            work->field_AD30 = 0;
            work->field_AD38 = 0;
            work->poly_flags[5] = 9;
            for (i = 6; i < 22; i++)
            {
                work->poly_flags[i] = 7;
            }
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBB68(work, &base[0], 0);
        brf_800D3A30(work);
        brf_800CF4E0(work, 1, 0x140, -0x1E, -0x1E, 0x1F4, 4, brf_800C37A4);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case 5:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 10;
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBB68(work, &base[0], 0);
        brf_800CF4E0(work, 1, 0x140, -0x1E, -0x1E, 0x1F4, 4, brf_800C37A4);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case 6:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 10;
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBB68(work, &base[0], 0);
        brf_800CF4E0(work, 1, 0x140, -0x1E, -0x1E, 0x1F4, 4, brf_800C37A4);
        brf_800CD8B8(work, 16, 0, 2);
        brf_800CD8B8(work, 16, 1, 3);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case -1:
    case 7:
        brf_800CF5A8(work);
        break;
    }
}

void brf_800D45C4(Work *work)
{
    if (work->field_AD38 < 0x1f4)
    {
        int mul = 0x2ee - work->field_AD38;
        brf_800CDAEC(work->polys, 6, brf_800C37D4, 0, 0x5a, mul, 0xfa);
    }
    else if (work->field_AD38 == 0x1f4)
    {
        work->field_ADB8 = 0;
        work->field_ADBC = 1;
    }
    work->field_AD38++;
}
const char brf_dword_800E2048[4] = "";

void brf_800D4664(Work *work)
{
    POLY_FT4 *base = work->polys;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed != 0)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC388(work);
            work->poly_flags[5] = 10;
            work->poly_flags[6] = 10;
        }
        brf_800CADD4(work, &base[5], 8);
        brf_800CC5E4(work, &base[5], &base[6]);
        break;
    case 2:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->poly_flags[5] = 10;
            work->poly_flags[6] = 10;
            work->poly_flags[7] = 10;
        }
        brf_800CD8B8(work, 16, 5, 7);
        brf_800CC5E4(work, &base[5], &base[6]);
        break;
    case 3:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->poly_flags[6] = 10;
            work->poly_flags[7] = 10;
        }
        brf_800CADD4(work, &base[7], 9);
        brf_800CC5E4(work, &base[6], &base[7]);
        break;
    case 4:
        if (work->scene_changed != 0)
        {
            brf_800CC190(work);
            work->poly_flags[0] = 8;
            work->poly_flags[1] = 8;
            work->field_AD38 = 0;
            work->poly_flags[2] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 10;
            work->poly_flags[8] = 12;
        }
        brf_800CADD4(work, &base[3], 2);
        brf_800D45C4(work);
        brf_800CC5E4(work, &base[2], &base[8]);
        break;
    case -1:
    case 5:
        brf_800CF5A8(work);
        break;
    }
}
void brf_800D486C(Work *work, POLY_FT4 *a1, POLY_FT4 *a2)
{
    int v = work->field_AD30 << 2;

    setRGB0(a1, v, v, v);
    setRGB0(a2, v, v, v);
    work->field_AD30++;
}
void brf_800D48AC(Work *work)
{
    POLY_FT4 *base = work->polys;
    int c = 0x80 - (work->field_AD30 << 2);
    int i;

    setRGB0(&base[2], c, c, c);
    setRGB0(&base[3], c, c, c);
    setRGB0(&base[7], c, c, c);
    setRGB0(&base[8], c, c, c);
    for (i = 9; i < 38; i++)
    {
        setRGB0(&base[i], c, c, c);
    }
    work->field_AD30++;
}
void brf_800D493C(Work *work)
{
    work->poly_flags[work->field_AD34 + 9] = 2;
    if (work->glyph_flags[work->field_AD34 + 9] != 0)
    {
        GM_SeSet2(0, 0x30, 0xB6);
    }
    work->field_AD34++;
}
void brf_800D49B8(Work *work)
{
    work->poly_flags[work->field_AD34 + 0x1A] = 2;
    if (work->glyph_flags[work->field_AD34 + 0x1A] != 0)
    {
        GM_SeSet2(0, 0x30, 0xB6);
    }
    work->field_AD34++;
}

const char brf_dword_800E2068[4] = "";

void brf_800D4A34(Work *work)
{
    POLY_FT4 *base = work->polys;
    int i;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed != 0)
        {
            brf_800CC150(work);
            brf_800CC190(work);
            GM_StreamPlayStart();
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[5] = 7;
            work->poly_flags[6] = 7;
            work->field_AD38 = 0;
            work->poly_flags[38] = 14;
            work->poly_flags[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 0x5F, 0x17C, 7, brf_800C381C);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 2:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[5] = 7;
            work->poly_flags[6] = 7;
            work->poly_flags[38] = 14;
            work->poly_flags[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 0x5F, 0x17C, 7, brf_800C381C);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 3:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[3] = 8;
            work->poly_flags[5] = 7;
            work->poly_flags[6] = 7;
            work->poly_flags[8] = 10;
            work->field_AD30 = 0;
            work->poly_flags[38] = 14;
            work->poly_flags[39] = 14;
            GM_SeSet2(0, 0x3F, 0xBC);
        }
        brf_800CF4E0(work, 0, 0, 0, 0x5F, 0x17C, 7, brf_800C381C);
        brf_800D486C(work, &base[3], &base[8]);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 4:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 8;
            work->poly_flags[3] = 8;
            work->poly_flags[5] = 7;
            work->poly_flags[6] = 7;
            work->poly_flags[7] = 10;
            work->poly_flags[8] = 10;
            work->field_AD30 = 0;
            work->field_AD34 = 0;
            work->poly_flags[38] = 14;
            work->poly_flags[39] = 14;
            GM_SeSet2(0, 0x3F, 0xBC);
        }
        brf_800CF4E0(work, 0, 0, 0, 0x5F, 0x17C, 7, brf_800C381C);
        brf_800D486C(work, &base[2], &base[7]);
        brf_800D493C(work);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 5:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 8;
            work->poly_flags[3] = 8;
            work->poly_flags[5] = 7;
            work->poly_flags[6] = 7;
            work->poly_flags[7] = 10;
            work->poly_flags[8] = 10;
            for (i = 9; i < 26; i++)
            {
                work->poly_flags[i] = 2;
            }
            work->poly_flags[38] = 14;
            work->poly_flags[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 0x5F, 0x17C, 7, brf_800C381C);
        brf_800D486C(work, &base[2], &base[7]);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 6:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 8;
            work->poly_flags[3] = 8;
            work->poly_flags[5] = 7;
            work->poly_flags[6] = 7;
            work->field_AD34 = 0;
            work->poly_flags[7] = 10;
            work->poly_flags[8] = 10;
            for (i = 9; i < 26; i++)
            {
                work->poly_flags[i] = 2;
            }
            work->poly_flags[38] = 14;
            work->poly_flags[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 0x5F, 0x17C, 7, brf_800C381C);
        brf_800D49B8(work);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 7:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 8;
            work->poly_flags[3] = 8;
            work->poly_flags[5] = 7;
            work->poly_flags[6] = 7;
            work->field_AD34 = 0;
            work->poly_flags[7] = 10;
            work->poly_flags[8] = 10;
            for (i = 9; i < 38; i++)
            {
                work->poly_flags[i] = 2;
            }
            work->poly_flags[38] = 14;
            work->poly_flags[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 0x5F, 0x17C, 7, brf_800C381C);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 8:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 8;
            work->poly_flags[3] = 8;
            work->poly_flags[5] = 7;
            work->poly_flags[6] = 7;
            work->field_AD30 = 0;
            work->poly_flags[7] = 10;
            work->poly_flags[8] = 10;
            for (i = 9; i < 38; i++)
            {
                work->poly_flags[i] = 2;
            }
            work->poly_flags[38] = 14;
            work->poly_flags[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 0x5F, 0x17C, 7, brf_800C381C);
        brf_800D48AC(work);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 9:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[5] = 7;
            work->poly_flags[6] = 7;
            work->poly_flags[38] = 14;
            work->poly_flags[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 0x5F, 0x17C, 7, brf_800C381C);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 10:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 10;
            work->poly_flags[4] = 10;
            work->poly_flags[5] = 7;
            work->poly_flags[6] = 7;
            work->field_AD30 = 0;
            work->poly_flags[38] = 14;
            work->poly_flags[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 0x5F, 0x17C, 7, brf_800C381C);
        brf_800CD8B8(work, 16, 0, 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 11:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[1] = 10;
            work->poly_flags[4] = 10;
            work->poly_flags[5] = 7;
            work->poly_flags[6] = 7;
            work->poly_flags[38] = 14;
            work->poly_flags[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 0x5F, 0x17C, 7, brf_800C381C);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case -1:
    case 12:
        brf_800CF5A8(work);
        break;
    }
}

void brf_800D52F0(Work *work)
{
    POLY_FT4 *base = work->polys;
    DG_TEX *g;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed != 0)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC388(work);
            work->view[0].y = 0x1E;
            work->view[1].y = 0x1E;
            work->view[1].scale = 0xF0;
            work->view[2].y = 0x1E;
            work->view[0].scale = 0xF0;
            work->view[2].scale = 0xF0;
            work->view_mode = 0;
            work->move_dir = 0;
            work->move_state = 0;
            work->view[0].x = 0;
            work->view[1].x = 0;
            work->view[2].x = 0;
            brf_800CF4A0(work, work->view[1].x, work->view[1].y, 0xC8, work->view[1].scale, 2, brf_800C3870);
            brf_800CF4A0(work, work->view[2].x, work->view[2].y, 0xC8, work->view[2].scale, 2, brf_800C3888);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E1DE4));
            g = brf_800CABF4(work, GV_StrCode(brf_dword_800E1DF0));
            BRF_SET_UV(&base[8], g);
            g = brf_800CABF4(work, GV_StrCode(brf_dword_800E1DE4));
            BRF_SET_UV(&base[9], g);
            work->poly_flags[8] = 10;
            work->poly_flags[9] = 10;
        }
        if (work->view_mode == 0)
        {
            brf_800CF394(work, 1);
            brf_800CADD4(work, &base[8], 8);
            brf_800CC5E4(work, &base[8], &base[9]);
        }
        else
        {
            brf_800CECE4(work);
        }
        break;
    case 2:
        if (work->scene_changed != 0)
        {
            if (work->view_mode == 0)
            {
                brf_800CC28C(work);
                work->view[1].y = 0x1E;
                work->view[1].x = 0;
                work->view[1].scale = 0x118;
                brf_800CAC7C(work, GV_StrCode(brf_dword_800E1DC4));
                g = brf_800CABF4(work, GV_StrCode("b_face_open_u"));
                BRF_SET_UV(&base[6], g);
                g = brf_800CABF4(work, GV_StrCode(brf_dword_800E1DD4));
                BRF_SET_UV(&base[7], g);
                brf_800CF4A0(work, work->view[1].x, work->view[1].y, 0xC8, work->view[1].scale, 2, brf_800C3870);
                brf_800CF4A0(work, work->view[2].x, work->view[2].y, 0xC8, work->view[2].scale, 2, brf_800C3888);
                work->poly_flags[6] = 10;
                work->poly_flags[7] = 10;
            }
        }
        if (work->view_mode == 0)
        {
            brf_800CF394(work, 0);
            brf_800CADD4(work, &base[7], 5);
            brf_800CBB68(work, &base[6], 0);
            brf_800CC5E4(work, &base[6], &base[7]);
        }
        else
        {
            brf_800CECE4(work);
        }
        break;
    case -1:
    case 3:
        brf_800CF5A8(work);
        break;
    case 0:
        break;
    }
}


const char brf_dword_800E20B8[4] = "";

void brf_800D5780(Work *work)
{
    POLY_FT4 *base = work->polys;
    DG_TEX *g;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed != 0)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC28C(work);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case 2:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            g = brf_800CABF4(work, GV_StrCode("b_eye_angry"));
            BRF_SET_UV(&base[1], g);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CCBD4(work, &base[0]);
        break;
    case 3:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            g = brf_800CABF4(work, GV_StrCode("b_eye_open"));
            BRF_SET_UV(&base[1], g);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case 4:
        if (work->scene_changed != 0)
        {
            brf_800CC190(work);
            brf_800CF4A0(work, 0, 0x50, 0x64, 0xA0, 6, brf_800C38A0);
            work->poly_flags[3] = 10;
            work->poly_flags[5] = 10;
            work->poly_flags[6] = 8;
            work->poly_flags[7] = 8;
            work->poly_flags[8] = 12;
        }
        brf_800CADD4(work, &base[3], 4);
        brf_800CCBD4(work, &base[8]);
        break;
    case 5:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 10;
            work->poly_flags[5] = 10;
            work->poly_flags[6] = 8;
            work->poly_flags[7] = 8;
            work->field_AD30 = 0;
            work->poly_flags[8] = 12;
        }
        brf_800CD8B8(work, 16, 3, 4);
        brf_800CCBD4(work, &base[8]);
        break;
    case 6:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 10;
            work->poly_flags[5] = 10;
            work->poly_flags[6] = 8;
            work->poly_flags[7] = 8;
            work->field_AD30 = 0;
            work->poly_flags[8] = 12;
        }
        brf_800CD8B8(work, 16, 4, 3);
        brf_800CCBD4(work, &base[8]);
        break;
    case 7:
        if (work->scene_changed != 0)
        {
            brf_800CC28C(work);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 1);
        brf_800CCBD4(work, &base[0]);
        break;
    case 8:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->field_AD34 = 0;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CBDC8(work, &base[1]);
        brf_800CCBD4(work, &base[0]);
        break;
    case 9:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case 10:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->field_AD34 = 0;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CBD5C(work, &base[1]);
        brf_800CCBD4(work, &base[0]);
        break;
    case 11:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->field_AD34 = 0;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CBB68(work, &base[1], 1);
        brf_800CCBD4(work, &base[0]);
        break;
    case -1:
    case 12:
        brf_800CF5A8(work);
        break;
    }
}
void brf_800D5CC4(Work *work)
{
    POLY_FT4 *base = work->polys;
    int v = work->field_AD30;

    if (v < 0x11)
    {
        int c;
        v <<= 3;
        c = 0x80 - v;
        setRGB0(&base[0], c, c, c);
        setRGB0(&base[1], c, c, c);
        setRGB0(&base[2], c, c, c);
        setRGB0(&base[3], v, v, v);
    }
    work->field_AD30++;
}
void brf_800D5D30(Work *work)
{
    POLY_FT4 *base = work->polys;
    int v = work->field_AD30;

    if (v < 0x11)
    {
        int c;
        v <<= 3;
        c = 0x80 - v;
        setRGB0(&base[3], c, c, c);
        setRGB0(&base[4], v, v, v);
        setRGB0(&base[5], v, v, v);
        setRGB0(&base[6], v, v, v);
    }
    work->field_AD30++;
}
void brf_800D5D9C(Work *work, POLY_FT4 *a1, POLY_FT4 *a2)
{
    int v = work->field_AD30 << 2;

    setRGB0(a1, v, v, v);
    setRGB0(a2, v, v, v);
    work->field_AD30++;
}
void brf_800D5DDC(Work *work)
{
    POLY_FT4 *base = work->polys;
    int c = 0x80 - (work->field_AD30 << 2);
    int i;

    setRGB0(&base[10], c, c, c);
    setRGB0(&base[11], c, c, c);
    for (i = 12; i < 20; i++)
    {
        setRGB0(&base[i], c, c, c);
    }
    work->field_AD30++;
}
void brf_800D5E54(Work *work)
{
    work->poly_flags[work->field_AD34 + 0xC] = 2;
    if (work->glyph_flags[work->field_AD34 + 0xC] != 0)
    {
        GM_SeSet2(0, 0x30, 0xB6);
    }
    work->field_AD34++;
}

void brf_800D5ED0(Work *work)
{
    POLY_FT4 *base = work->polys;
    DG_TEX *g;
    int i;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed != 0)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC28C(work);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 1);
        brf_800CCBD4(work, &base[0]);
        break;
    case 2:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->field_AD30 = 0;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
            work->poly_flags[3] = 8;
        }
        brf_800D5CC4(work);
        brf_800CCBD4(work, &base[0]);
        break;
    case 3:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 10;
            work->field_AD30 = 0;
            work->poly_flags[5] = 8;
            work->poly_flags[6] = 8;
        }
        brf_800D5D30(work);
        brf_800CCBD4(work, &base[3]);
        break;
    case 4:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[4] = 10;
            work->poly_flags[5] = 8;
            work->poly_flags[6] = 8;
        }
        brf_800CADD4(work, &base[6], 6);
        brf_800CCBD4(work, &base[4]);
        break;
    case 5:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            g = brf_800CABF4(work, GV_StrCode("b_mar_eye_open"));
            BRF_SET_UV(&base[5], g);
            work->poly_flags[4] = 10;
            work->poly_flags[5] = 8;
            work->poly_flags[6] = 8;
        }
        brf_800CADD4(work, &base[6], 6);
        brf_800CCBD4(work, &base[4]);
        break;
    case 6:
        if (work->scene_changed != 0)
        {
            brf_800CC388(work);
            work->poly_flags[7] = 12;
            work->poly_flags[9] = 12;
            work->poly_flags[10] = 8;
            work->field_AD38 = 0;
            work->poly_flags[11] = 10;
            GM_SeSet2(0, 0x3F, 0xBC);
        }
        brf_800D5D9C(work, &base[10], &base[11]);
        brf_800CADD4(work, &base[7], 9);
        brf_800CF4E0(work, 1, 0x258, 0, 0x55, 0x190, 3, brf_800C38E8);
        brf_800CC5E4(work, &base[7], &base[9]);
        break;
    case 7:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode("c_face_half_u"));
            brf_800CAC7C(work, GV_StrCode("c_face_close_u"));
            g = brf_800CABF4(work, GV_StrCode("c_face_close_u"));
            BRF_SET_UV(&base[8], g);
            work->poly_flags[7] = 12;
            work->poly_flags[9] = 12;
            work->poly_flags[10] = 8;
            work->field_AD34 = 0;
            work->poly_flags[11] = 10;
        }
        brf_800D5E54(work);
        brf_800CADD4(work, &base[7], 9);
        brf_800CF4E0(work, 1, 0x258, 0, 0x55, 0x190, 3, brf_800C38E8);
        brf_800CC5E4(work, &base[7], &base[9]);
        break;
    case 8:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E1DF0));
            work->poly_flags[7] = 12;
            work->poly_flags[9] = 12;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 10;
            for (i = 12; i < 20; i++)
            {
                work->poly_flags[i] = 2;
            }
        }
        brf_800CADD4(work, &base[7], 9);
        brf_800CF4E0(work, 1, 0x258, 0, 0x55, 0x190, 3, brf_800C38E8);
        brf_800CC5E4(work, &base[7], &base[9]);
        break;
    case 9:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[7] = 12;
            work->poly_flags[8] = 12;
            work->poly_flags[9] = 12;
            work->poly_flags[10] = 8;
            work->field_AD30 = 0;
            work->poly_flags[11] = 10;
            for (i = 12; i < 20; i++)
            {
                work->poly_flags[i] = 2;
            }
        }
        brf_800CD8B8(work, 16, 7, 8);
        brf_800CF4E0(work, 1, 0x258, 0, 0x55, 0x190, 3, brf_800C38E8);
        brf_800CC5E4(work, &base[7], &base[9]);
        break;
    case 10:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[8] = 12;
            work->poly_flags[9] = 12;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 10;
            for (i = 12; i < 20; i++)
            {
                work->poly_flags[i] = 2;
            }
        }
        brf_800CADD4(work, &base[8], 8);
        brf_800CF4E0(work, 1, 0x258, 0, 0x55, 0x190, 3, brf_800C38E8);
        brf_800CC5E4(work, &base[8], &base[9]);
        break;
    case 11:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[8] = 12;
            work->poly_flags[9] = 12;
            work->poly_flags[10] = 8;
            work->field_AD30 = 0;
            work->poly_flags[11] = 10;
            for (i = 12; i < 20; i++)
            {
                work->poly_flags[i] = 2;
            }
        }
        brf_800CADD4(work, &base[8], 8);
        brf_800D5DDC(work);
        brf_800CF4E0(work, 1, 0x258, 0, 0x55, 0x190, 3, brf_800C38E8);
        brf_800CC5E4(work, &base[8], &base[9]);
        break;
    case 12:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[8] = 12;
            work->poly_flags[9] = 12;
        }
        brf_800CADD4(work, &base[8], 8);
        brf_800CF4E0(work, 1, 0x258, 0, 0x55, 0x190, 3, brf_800C38E8);
        brf_800CC5E4(work, &base[8], &base[9]);
        break;
    case 13:
        if (work->scene_changed != 0)
        {
            brf_800CC28C(work);
            setRGB0(&base[0], 0x80, 0x80, 0x80);
            setRGB0(&base[1], 0x80, 0x80, 0x80);
            setRGB0(&base[2], 0x80, 0x80, 0x80);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 1);
        brf_800CCBD4(work, &base[0]);
        break;
    case 14:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->field_AD34 = 0;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBDC8(work, &base[1]);
        brf_800CCBD4(work, &base[0]);
        break;
    case 15:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case 16:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->field_AD30 = 0;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CBF48(work, &base[1]);
        brf_800CADD4(work, &base[2], 7);
        brf_800CCBD4(work, &base[0]);
        break;
    case -1:
    case 17:
        brf_800CF5A8(work);
        break;
    }
}

void brf_800D674C(Work *work)
{
    POLY_FT4 *base = work->polys;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed != 0)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC190(work);
            work->view_mode = 0;
            work->move_dir = 0;
            work->move_state = 0;
            work->view[0].x = 0;
            work->view[0].y = 0x1E;
            work->view[0].scale = 0xF0;
            work->view[1].x = 0;
            work->view[1].y = 0x1E;
            work->view[1].scale = 0xF0;
            work->view[2].x = 0;
            work->view[2].y = 0x1E;
            work->view[2].scale = 0xF0;
            brf_800CF4A0(work, 0, 0x1E, 0xC8, 0xF0, 6, brf_800C390C);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 12;
            work->poly_flags[2] = 8;
            work->poly_flags[3] = 8;
            work->poly_flags[4] = 10;
            work->poly_flags[5] = 10;
        }
        if (work->view_mode == 0)
        {
            brf_800CF430(work);
            brf_800CADD4(work, &base[4], 4);
            brf_800CC5E4(work, &base[0], &base[1]);
        }
        else
        {
            brf_800CECE4(work);
        }
        break;
    case 2:
    case -1:
        brf_800CF5A8(work);
        break;
    case 0:
        break;
    }
}
void brf_800D68D0(Work *work)
{
    POLY_FT4 *base = work->polys;
    int v = work->field_AD30;

    if (v < 0x11)
    {
        int c;
        v <<= 3;
        c = 0x80 - v;
        setRGB0(&base[0], c, c, c);
        setRGB0(&base[1], c, c, c);
        setRGB0(&base[2], c, c, c);
        setRGB0(&base[3], v, v, v);
    }
    work->field_AD30++;
}
void brf_800D693C(Work *work)
{
    POLY_FT4 *base = work->polys;
    int v, w;

    if (work->field_AD30 < 0x11)
    {
        v = work->field_AD30 * 8;
        w = 0x80 - v;
        setRGB0(&base[3], w, w, w);
        setRGB0(&base[4], v, v, v);
        setRGB0(&base[5], v, v, v);
        setRGB0(&base[6], v, v, v);
    }
    work->field_AD30++;
}
const char brf_dword_800E2170[4] = "";

void brf_800D69A8(Work *work)
{
    POLY_FT4 *base = work->polys;
    DG_TEX *g;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed != 0)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC28C(work);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case 2:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->field_AD34 = 0;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CBD5C(work, &base[1]);
        brf_800CCBD4(work, &base[0]);
        break;
    case 3:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 1);
        brf_800CCBD4(work, &base[0]);
        break;
    case 5:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 10;
            work->field_AD30 = 0;
            work->poly_flags[5] = 8;
            work->poly_flags[6] = 8;
        }
        brf_800D693C(work);
        brf_800CCBD4(work, &base[4]);
        break;
    case 7:
        if (work->scene_changed != 0)
        {
            brf_800CC388(work);
            work->poly_flags[8] = 10;
            work->poly_flags[9] = 10;
        }
        brf_800CC5E4(work, &base[7], &base[8]);
        break;
    case 8:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->poly_flags[7] = 10;
            work->poly_flags[8] = 10;
            work->poly_flags[9] = 10;
        }
        brf_800CD8B8(work, 16, 9, 7);
        brf_800CC5E4(work, &base[7], &base[8]);
        break;
    case 10:
        if (work->scene_changed != 0)
        {
            brf_800CC28C(work);
            g = brf_800CABF4(work, GV_StrCode("b_eye_open"));
            BRF_SET_UV(&base[1], g);
            setRGB0(&base[0], 0x80, 0x80, 0x80);
            setRGB0(&base[1], 0x80, 0x80, 0x80);
            setRGB0(&base[2], 0x80, 0x80, 0x80);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case 11:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->field_AD34 = 0;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CBD5C(work, &base[1]);
        brf_800CCBD4(work, &base[0]);
        break;
    case 12:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 1);
        brf_800CCBD4(work, &base[0]);
        break;
    case 4:
    case 13:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 10;
            work->field_AD30 = 0;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 8;
            work->poly_flags[3] = 8;
        }
        brf_800D68D0(work);
        brf_800CCBD4(work, &base[0]);
        break;
    case 14:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 10;
            work->field_AD30 = 0;
            work->poly_flags[5] = 8;
            work->poly_flags[6] = 8;
        }
        brf_800D693C(work);
        brf_800CCBD4(work, &base[4]);
        break;
    case 6:
    case 15:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[4] = 10;
            work->poly_flags[5] = 8;
            work->poly_flags[6] = 8;
        }
        brf_800CADD4(work, &base[6], 6);
        brf_800CCBD4(work, &base[4]);
        break;
    case 16:
        if (work->scene_changed != 0)
        {
            brf_800CC388(work);
            setRGB0(&base[9], 0x80, 0x80, 0x80);
            work->poly_flags[8] = 10;
            work->poly_flags[9] = 10;
        }
        brf_800CC5E4(work, &base[8], &base[9]);
        break;
    case 17:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->poly_flags[7] = 10;
            work->poly_flags[8] = 10;
            work->poly_flags[9] = 10;
        }
        brf_800CD8B8(work, 16, 9, 7);
        brf_800CC5E4(work, &base[8], &base[9]);
        break;
    case 9:
    case 18:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[7] = 10;
            work->poly_flags[8] = 10;
        }
        brf_800CADD4(work, &base[7], 8);
        brf_800CC5E4(work, &base[7], &base[8]);
        break;
    case -1:
    case 19:
        brf_800CF5A8(work);
        break;
    }
}
void brf_800D6F98(Work *work)
{
    POLY_FT4 *base = work->polys;
    int xl, xr;
    int t;

    if (work->field_AD34 < 0xC9)
    {
        t = work->field_AD34 * 3;
        xr = t - 0x28a;
        xl = t - 0x388;
    }
    else
    {
        xr = -0x32;
        xl = -0x130;
    }
    base[8].y0 = -0x96;
    base[8].y1 = -0x96;
    base[8].y2 = 0x69;
    base[8].y3 = 0x69;
    base[8].x0 = xl;
    base[8].x1 = xr;
    base[8].x2 = xl;
    base[8].x3 = xr;
    switch (work->field_AD34)
    {
    case 0x88:
        GM_SeSet2(0xe0, 0x30, 0xb1);
        break;
    case 0xA8:
        GM_SeSet2(0xe0, 0x3f, 0xb2);
        break;
    case 0xC8:
        GM_SeSet2(0xeb, 0x3f, 0xb1);
        break;
    }
    work->field_AD34++;
}

void brf_800D70A4(Work *work)
{
    POLY_FT4 *base = work->polys;
    DG_TEX *g;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed != 0)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC388(work);
            brf_800CF4A0(work, 0x32, 0x5A, 0x12C, 0x1C2, 3, brf_800C3954);
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
        }
        brf_800CADD4(work, &base[2], 9);
        brf_800CC5E4(work, &base[1], &base[2]);
        break;
    case 2:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
        }
        brf_800CD8B8(work, 16, 2, 0);
        brf_800CC5E4(work, &base[1], &base[2]);
        break;
    case 3:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode("a_back_u"));
            g = brf_800CABF4(work, GV_StrCode("a_back_u"));
            BRF_SET_UV(&base[6], g);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 10;
        }
        brf_800CADD4(work, &base[0], 8);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case 4:
        if (work->scene_changed != 0)
        {
            brf_800CC190(work);
            brf_800CF4A0(work, 0x28, 0x5A, 0x12C, 0x2EE, 5, brf_800C3978);
            work->field_AD34 = 0;
            brf_800CAC7C(work, GV_StrCode("a_naomi"));
            g = brf_800CABF4(work, GV_StrCode("a_naomi"));
            BRF_SET_UV(&base[8], g);
            setRGB0(&base[8], 0x80, 0xC0, 0xC0);
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 10;
            work->poly_flags[6] = 12;
            work->poly_flags[7] = 12;
            work->poly_flags[8] = 8;
        }
        brf_800CADD4(work, &base[3], 4);
        brf_800CC5E4(work, &base[6], &base[7]);
        brf_800D6F98(work);
        break;
    case 5:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 10;
            work->poly_flags[5] = 10;
            work->poly_flags[6] = 12;
            work->poly_flags[7] = 12;
            work->field_AD30 = 0;
            work->poly_flags[8] = 8;
        }
        brf_800CD8B8(work, 16, 3, 5);
        brf_800CC5E4(work, &base[6], &base[7]);
        break;
    case 6:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[4] = 10;
            work->poly_flags[5] = 10;
            work->poly_flags[6] = 12;
            work->poly_flags[7] = 12;
            work->poly_flags[8] = 8;
        }
        brf_800CADD4(work, &base[5], 3);
        brf_800CC5E4(work, &base[6], &base[7]);
        brf_800CDDD4(work, GV_StrCode("ナオミ"), 8);
        break;
    case 7:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 10;
            work->poly_flags[5] = 10;
            work->poly_flags[6] = 12;
            work->poly_flags[7] = 12;
            work->field_AD30 = 0;
            work->poly_flags[8] = 8;
        }
        brf_800CD8B8(work, 16, 5, 3);
        brf_800CC5E4(work, &base[6], &base[7]);
        break;
    case 8:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 10;
            work->poly_flags[6] = 12;
            work->poly_flags[7] = 12;
            work->poly_flags[8] = 8;
        }
        brf_800CADD4(work, &base[3], 4);
        brf_800CC5E4(work, &base[6], &base[7]);
        break;
    case -1:
    case 9:
        brf_800CF5A8(work);
        break;
    }
}
void brf_800D75F0(Work *work)
{
    POLY_FT4 *base = work->polys;
    int       first_tick, tick, delta, top, right, bottom, i, left, color;

    /* Each stage observes the counter again after earlier sound calls. */
    first_tick = work->field_AD30;
    if (first_tick == 710)
    {
        work->poly_flags[3] = 9;
        work->poly_flags[4] = 10;
        GM_SeSet2(0, 63, 187);
    }
    else if (first_tick < 744)
    {
        int kx0, ky0, kx1, ky1;
        delta = first_tick - 710;
        kx0 = -72;
        left = kx0 * delta / 33 + (-40);
        ky0 = -19;
        top = ky0 * delta / 33 + (-80);
        kx1 = 22;
        right = kx1 * delta / 33 + (-40);
        ky1 = 150;
        bottom = ky1 * delta / 33 + (-80);
        base[3].x0 = left;
        base[3].y0 = top;
        base[3].x1 = right;
        base[3].y1 = top;
        base[3].x2 = left;
        base[3].y2 = bottom;
        base[3].x3 = right;
        base[3].y3 = bottom;
        base[4].x0 = left;
        base[4].y0 = top;
        base[4].x1 = right;
        base[4].y1 = top;
        base[4].x2 = left;
        base[4].y2 = bottom;
        base[4].x3 = right;
        base[4].y3 = bottom;
    }
    else if (first_tick < 756)
    {
        work->poly_flags[first_tick - 731] = 8;
        if (work->glyph_flags[first_tick - 731])
            GM_SeSet2(0, 48, 182);
    }
    else if (first_tick < 793)
    {
    }
    else if (first_tick < 826)
    {
        color = (first_tick - 793) << 2;
        color = 128 - color;
        setRGB0(&base[3], color, color, color);
        setRGB0(&base[4], color, color, color);
        for (i = 0; i < 12; i++)
            setRGB0(&base[i + 13], color, color, color);
    }
    tick = work->field_AD30;
    if (tick == 830)
    {
        work->poly_flags[5] = 9;
        work->poly_flags[6] = 10;
        for (i = 0; i < 12; i++)
            work->poly_flags[i + 13] = 0;
        GM_SeSet2(0, 63, 187);
    }
    else if (tick < 864)
    {
        int kx0, ky0, kx1, ky1;
        delta = tick - 830;
        kx0 = -106;
        left = kx0 * delta / 33 + (70);
        ky0 = -49;
        top = ky0 * delta / 33 + (-50);
        kx1 = -12;
        right = kx1 * delta / 33 + (70);
        ky1 = 120;
        bottom = ky1 * delta / 33 + (-50);
        base[5].x0 = left;
        base[5].y0 = top;
        base[5].x1 = right;
        base[5].y1 = top;
        base[5].x2 = left;
        base[5].y2 = bottom;
        base[5].x3 = right;
        base[5].y3 = bottom;
        base[6].x0 = left;
        base[6].y0 = top;
        base[6].x1 = right;
        base[6].y1 = top;
        base[6].x2 = left;
        base[6].y2 = bottom;
        base[6].x3 = right;
        base[6].y3 = bottom;
    }
    else if (tick < 875)
    {
        work->poly_flags[tick - 839] = 8;
        if (work->glyph_flags[tick - 839])
            GM_SeSet2(0, 48, 182);
    }
    else if (tick < 913)
    {
    }
    else if (tick < 946)
    {
        color = (tick - 913) << 2;
        color = 128 - color;
        setRGB0(&base[5], color, color, color);
        setRGB0(&base[6], color, color, color);
        for (i = 0; i < 11; i++)
            setRGB0(&base[i + 25], color, color, color);
    }
    tick = work->field_AD30;
    if (tick == 950)
    {
        work->poly_flags[7] = 9;
        work->poly_flags[8] = 10;
        for (i = 0; i < 11; i++)
            work->poly_flags[i + 25] = 0;
        GM_SeSet2(0, 63, 187);
    }
    else if (tick < 984)
    {
        int kx0, ky0, kx1, ky1;
        delta = tick - 950;
        kx0 = -64;
        left = kx0 * delta / 33 + (90);
        ky0 = -49;
        top = ky0 * delta / 33 + (-50);
        kx1 = 30;
        right = kx1 * delta / 33 + (90);
        ky1 = 120;
        bottom = ky1 * delta / 33 + (-50);
        base[7].x0 = left;
        base[7].y0 = top;
        base[7].x1 = right;
        base[7].y1 = top;
        base[7].x2 = left;
        base[7].y2 = bottom;
        base[7].x3 = right;
        base[7].y3 = bottom;
        base[8].x0 = left;
        base[8].y0 = top;
        base[8].x1 = right;
        base[8].y1 = top;
        base[8].x2 = left;
        base[8].y2 = bottom;
        base[8].x3 = right;
        base[8].y3 = bottom;
    }
    else if (tick < 996)
    {
        work->poly_flags[tick - 948] = 8;
        if (work->glyph_flags[tick - 948])
            GM_SeSet2(0, 48, 182);
    }
    else if (tick < 1033)
    {
    }
    else if (tick < 1066)
    {
        color = (tick - 1033) << 2;
        color = 128 - color;
        setRGB0(&base[7], color, color, color);
        setRGB0(&base[8], color, color, color);
        for (i = 0; i < 12; i++)
            setRGB0(&base[i + 36], color, color, color);
    }
    tick = work->field_AD30;
    if (tick == 1070)
    {
        work->poly_flags[9] = 9;
        work->poly_flags[10] = 10;
        for (i = 0; i < 12; i++)
            work->poly_flags[i + 36] = 0;
        GM_SeSet2(0, 63, 187);
    }
    else if (tick < 1104)
    {
        int kx0, ky0, kx1, ky1;
        delta = tick - 1070;
        kx0 = -40;
        left = kx0 * delta / 33 + (20);
        ky0 = -9;
        top = ky0 * delta / 33 + (-90);
        kx1 = 54;
        right = kx1 * delta / 33 + (20);
        ky1 = 160;
        bottom = ky1 * delta / 33 + (-90);
        base[9].x0 = left;
        base[9].y0 = top;
        base[9].x1 = right;
        base[9].y1 = top;
        base[9].x2 = left;
        base[9].y2 = bottom;
        base[9].x3 = right;
        base[9].y3 = bottom;
        base[10].x0 = left;
        base[10].y0 = top;
        base[10].x1 = right;
        base[10].y1 = top;
        base[10].x2 = left;
        base[10].y2 = bottom;
        base[10].x3 = right;
        base[10].y3 = bottom;
    }
    else if (tick < 1116)
    {
        work->poly_flags[tick - 1056] = 8;
        if (work->glyph_flags[tick - 1056])
            GM_SeSet2(0, 48, 182);
    }
    else if (tick < 1153)
    {
    }
    else if (tick < 1186)
    {
        color = (tick - 1153) << 2;
        color = 128 - color;
        setRGB0(&base[9], color, color, color);
        setRGB0(&base[10], color, color, color);
        for (i = 0; i < 12; i++)
            setRGB0(&base[i + 48], color, color, color);
    }
    tick = work->field_AD30;
    if (tick == 1190)
    {
        work->poly_flags[11] = 9;
        work->poly_flags[12] = 10;
        for (i = 0; i < 12; i++)
            work->poly_flags[i + 48] = 0;
        GM_SeSet2(0, 63, 187);
    }
    else if (tick < 1224)
    {
        int kx0, ky0, kx1, ky1;
        delta = tick - 1190;
        kx0 = -22;
        left = kx0 * delta / 33 + (-90);
        ky0 = -49;
        top = ky0 * delta / 33 + (-50);
        kx1 = 72;
        right = kx1 * delta / 33 + (-90);
        ky1 = 120;
        bottom = ky1 * delta / 33 + (-50);
        base[11].x0 = left;
        base[11].y0 = top;
        base[11].x1 = right;
        base[11].y1 = top;
        base[11].x2 = left;
        base[11].y2 = bottom;
        base[11].x3 = right;
        base[11].y3 = bottom;
        base[12].x0 = left;
        base[12].y0 = top;
        base[12].x1 = right;
        base[12].y1 = top;
        base[12].x2 = left;
        base[12].y2 = bottom;
        base[12].x3 = right;
        base[12].y3 = bottom;
    }
    else if (tick < 1238)
    {
        work->poly_flags[tick - 1164] = 8;
        if (work->glyph_flags[tick - 1164])
            GM_SeSet2(0, 48, 182);
    }
    else if (tick < 1343)
    {
    }
    else if (tick < 1376)
    {
        color = (tick - 1343) << 2;
        color = 128 - color;
        setRGB0(&base[11], color, color, color);
        setRGB0(&base[12], color, color, color);
        for (i = 0; i < 14; i++)
            setRGB0(&base[i + 60], color, color, color);
    }
    else
    {
        for (i = 0; i < 14; i++)
            work->poly_flags[i + 60] = 0;
    }
    work->field_AD30++;
}
void brf_800D75F0(Work *work);

const char brf_dword_800E2210[4] = "";

void brf_800D8060(Work *work)
{
    POLY_FT4 *base = work->polys;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed != 0)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC28C(work);
            brf_800CF4A0(work, 0, 0, 0xFA, 0x190, 2, brf_800C39B4);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 10;
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBB68(work, &base[0], 0);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case 2:
        if (work->scene_changed != 0)
        {
            brf_800CC480(work);
            work->field_AD30 = 0x23F;
            work->field_AD38 = 0;
            work->poly_flags[2] = 12;
        }
        brf_800D75F0(work);
        break;
    case 3:
        if (work->scene_changed != 0)
        {
            brf_800CC28C(work);
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 10;
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBB68(work, &base[0], 0);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case 4:
        if (work->scene_changed != 0)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->poly_flags[0] = 10;
            work->poly_flags[1] = 10;
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBE34(work, &base[0]);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case -1:
    case 5:
        brf_800CF5A8(work);
        break;
    }
}
void brf_800D8274(Work *work)
{
    int v = work->field_AD3C;
    POLY_FT4 *base = work->polys;

    if (v < 0x258)
    {
        if ((v & 3) == 0)
        {
            base[4].x0--;
            base[4].x1--;
            base[4].x2--;
            base[4].x3--;
        }
        if (work->field_AD3C % 3 == 0)
        {
            base[5].x0--;
            base[5].x1--;
            base[5].x2--;
            base[5].x3--;
        }
    }
    else if (v == 0x258)
    {
        work->field_ADB8 = 0;
        work->field_ADBC = 1;
    }
    else if (v < 0x320)
    {
    }
    else if (v < 0x578)
    {
        if ((v & 3) == 0)
        {
            base[4].x0++;
            base[4].x1++;
            base[4].x2++;
            base[4].x3++;
        }
        if (work->field_AD3C % 3 == 0)
        {
            base[5].x0++;
            base[5].x1++;
            base[5].x2++;
            base[5].x3++;
        }
    }
    else if (v == 0x578)
    {
        work->field_ADB8 = 0;
        work->field_ADBC = 1;
    }
    else if (v == 0x640)
    {
        work->field_AD3C = 0;
    }

    work->field_AD3C++;
}
void brf_800D8420(Work *work)
{
    POLY_FT4 *base = work->polys;
    int v = work->field_AD38;

    if (v < 0x21)
    {
        int c = v << 2;
        setRGB0(&base[8], c, c, c);
        setRGB0(&base[9], c, c, c);
        setRGB0(&base[10], c, c, c);
        setRGB0(&base[11], c, c, c);
        setRGB0(&base[12], c, c, c);
        setRGB0(&base[13], c, c, c);
    }
    work->field_AD38++;
}
void brf_800D849C(Work *work)
{
    POLY_FT4 *base = work->polys;
    int v = work->field_AD38;

    if (v < 0x21)
    {
        int c = 0x80 - (v << 2);
        int i;
        for (i = 8; i < 14; i++)
        {
            setRGB0(&base[i], c, c, c);
        }
        for (i = 16; i < 28; i++)
        {
            setRGB0(&base[i], c, c, c);
            work->poly_flags[i] = 2;
        }
    }
    work->field_AD38++;
}
void brf_800D853C(Work *work)
{
    POLY_FT4 *base = work->polys;
    int v = work->field_AD30;

    if (v < 0x11)
    {
        int c;
        v <<= 3;
        c = 0x80 - v;
        setRGB0(&base[0], c, c, c);
        setRGB0(&base[1], c, c, c);
        setRGB0(&base[2], c, c, c);
        setRGB0(&base[3], v, v, v);
    }
    work->field_AD30++;
}
void brf_800D85A8(Work *work)
{
    POLY_FT4 *base = work->polys;
    int v = work->field_AD30;

    if (v < 0x11)
    {
        int v8 = v << 3;
        int c = 0x80 - v8;
        setRGB0(&base[0], v8, v8, v8);
        setRGB0(&base[1], v8, v8, v8);
        setRGB0(&base[2], v8, v8, v8);
        setRGB0(&base[3], c, c, c);
    }
    work->field_AD30++;
}
void brf_800D8614(Work *work)
{
    POLY_FT4 *base = work->polys;
    int v = work->field_AD30;

    if (v < 0xD)
    {
        int q = (v << 7) / 12;
        int c = 0x80 - q;
        setRGB0(&base[14], c, c, c);
        setRGB0(&base[15], c, c, c);
        setRGB0(&base[7], q, q, q);
    }
    work->field_AD30++;
}
void brf_800D8690(Work *work)
{
    int n = work->field_AD38;
    int i;

    for (i = 0; i < n; i++)
    {
        work->poly_flags[i + 0x10] = 2;
        if (work->glyph_flags[i + 0x10] != 0)
        {
            GM_SeSet2(0, 0x30, 0xB6);
        }
    }
}
void brf_800D872C(Work *work, int a1, int a2, int a3)
{
    int diff = work->field_AD38 - a1;
    int i;

    for (i = 0; i < 0x29C; i++)
    {
        work->poly_flags[i + 0x10] = 0;
    }

    for (i = 0; i < 0xC; i++)
    {
        work->poly_flags[i + 0x10] = 2;
    }

    for (i = a2; i < a3; i++)
    {
        work->poly_flags[i] = 2;
    }

    for (i = 0; i < diff; i++)
    {
        work->poly_flags[i + a3] = 2;
        if (work->glyph_flags[i + a3] != 0)
        {
            GM_SeSet2(0, 0x30, 0xB6);
        }
    }
}
void brf_800D8858(Work *work, int a1, int a2)
{
    int i;

    for (i = 0; i < 0x29C; i++)
    {
        work->poly_flags[i + 0x10] = 0;
    }

    for (i = 0; i < 0xC; i++)
    {
        work->poly_flags[i + 0x10] = 2;
    }

    for (i = a1; i < a2; i++)
    {
        work->poly_flags[i] = 2;
        brf_800CD870(work, i);
    }
}
void brf_800D892C(Work *work)
{
    POLY_FT4 *base = work->polys;
    int i;

    for (i = 0; i < 0x29C; i++)
    {
        work->poly_flags[i + 0x10] = 0;
    }

    for (i = 0; i < 0xC; i++)
    {
        work->poly_flags[i + 0x10] = 2;
    }

    if (work->field_AD38 < 0x385)
    {
        for (i = 0x250; i < 0x2AC; i++)
        {
            work->poly_flags[i] = 2;
        }
    }
    else if (work->field_AD38 < 0x3A5)
    {
        int c = 0x80 - ((work->field_AD38 - 0x384) << 2);

        for (i = 0x250; i < 0x2AC; i++)
        {
            setRGB0(&base[i], c, c, c);
            work->poly_flags[i] = 2;
        }
    }
}
void brf_800D8A24(Work *work)
{
    int frame = work->field_AD38;
    int i;

    if (frame < 13)
    {
        brf_800D8690(work);
    }
    else if (frame < 16)
    {
        for (i = 0; i < 12; i++)
        {
            work->poly_flags[i + 16] = 2;
        }
    }
    else if (frame < 39)
    {
        brf_800D872C(work, 15, 28, 28);
    }
    else if (frame == 41)
    {
        brf_800D8858(work, 28, 51);
    }
    else if (frame < 55)
    {
        brf_800D872C(work, 41, 28, 51);
    }
    else if (frame == 57)
    {
        brf_800D8858(work, 28, 64);
    }
    else if (frame < 67)
    {
        brf_800D872C(work, 57, 28, 64);
    }
    else if (frame == 69)
    {
        brf_800D8858(work, 28, 73);
    }
    else if (frame < 78)
    {
        brf_800D872C(work, 69, 28, 73);
    }
    else if (frame == 80)
    {
        brf_800D8858(work, 28, 81);
    }
    else if (frame < 106)
    {
        brf_800D872C(work, 80, 28, 81);
    }
    else if (frame == 108)
    {
        brf_800D8858(work, 28, 106);
    }
    else if (frame < 123)
    {
        brf_800D872C(work, 108, 28, 106);
    }
    else if (frame == 125)
    {
        brf_800D8858(work, 51, 120);
    }
    else if (frame == 128)
    {
        brf_800D8858(work, 64, 120);
    }
    else if (frame < 136)
    {
        brf_800D872C(work, 128, 64, 120);
    }
    else if (frame == 138)
    {
        brf_800D8858(work, 73, 127);
    }
    else if (frame < 160)
    {
        brf_800D872C(work, 138, 73, 127);
    }
    else if (frame == 162)
    {
        brf_800D8858(work, 81, 148);
    }
    else if (frame < 185)
    {
        brf_800D872C(work, 162, 81, 148);
    }
    else if (frame == 187)
    {
        brf_800D8858(work, 106, 170);
    }
    else if (frame < 205)
    {
        brf_800D872C(work, 187, 106, 170);
    }
    else if (frame == 207)
    {
        brf_800D8858(work, 120, 187);
    }
    else if (frame < 227)
    {
        brf_800D872C(work, 207, 120, 187);
    }
    else if (frame == 229)
    {
        brf_800D8858(work, 120, 206);
    }
    else if (frame < 251)
    {
        brf_800D872C(work, 229, 120, 206);
    }
    else if (frame == 253)
    {
        brf_800D8858(work, 127, 227);
    }
    else if (frame < 280)
    {
        brf_800D872C(work, 253, 127, 227);
    }
    else if (frame == 282)
    {
        brf_800D8858(work, 148, 253);
    }
    else if (frame < 309)
    {
        brf_800D872C(work, 282, 148, 253);
    }
    else if (frame == 311)
    {
        brf_800D8858(work, 170, 279);
    }
    else if (frame < 337)
    {
        brf_800D872C(work, 311, 170, 279);
    }
    else if (frame == 339)
    {
        brf_800D8858(work, 187, 304);
    }
    else if (frame < 359)
    {
        brf_800D872C(work, 339, 187, 304);
    }
    else if (frame == 361)
    {
        brf_800D8858(work, 206, 323);
    }
    else if (frame < 386)
    {
        brf_800D872C(work, 361, 206, 323);
    }
    else if (frame == 388)
    {
        brf_800D8858(work, 227, 347);
    }
    else if (frame < 414)
    {
        brf_800D872C(work, 388, 227, 347);
    }
    else if (frame == 416)
    {
        brf_800D8858(work, 253, 372);
    }
    else if (frame < 444)
    {
        brf_800D872C(work, 416, 253, 372);
    }
    else if (frame == 446)
    {
        brf_800D8858(work, 279, 399);
    }
    else if (frame < 462)
    {
        brf_800D872C(work, 446, 279, 399);
    }
    else if (frame == 464)
    {
        brf_800D8858(work, 304, 414);
    }
    else if (frame < 488)
    {
        brf_800D872C(work, 464, 304, 414);
    }
    else if (frame == 490)
    {
        brf_800D8858(work, 323, 437);
    }
    else if (frame < 511)
    {
        brf_800D872C(work, 490, 323, 437);
    }
    else if (frame == 513)
    {
        brf_800D8858(work, 347, 457);
    }
    else if (frame < 534)
    {
        brf_800D872C(work, 513, 347, 457);
    }
    else if (frame == 536)
    {
        brf_800D8858(work, 372, 477);
    }
    else if (frame < 551)
    {
        brf_800D872C(work, 536, 372, 477);
    }
    else if (frame == 553)
    {
        brf_800D8858(work, 399, 491);
    }
    else if (frame < 579)
    {
        brf_800D872C(work, 553, 399, 491);
    }
    else if (frame == 581)
    {
        brf_800D8858(work, 414, 516);
    }
    else if (frame < 602)
    {
        brf_800D872C(work, 581, 414, 516);
    }
    else if (frame == 604)
    {
        brf_800D8858(work, 437, 536);
    }
    else if (frame < 628)
    {
        brf_800D872C(work, 604, 437, 536);
    }
    else if (frame == 630)
    {
        brf_800D8858(work, 457, 559);
    }
    else if (frame < 647)
    {
        brf_800D872C(work, 630, 457, 559);
    }
    else if (frame == 649)
    {
        brf_800D8858(work, 477, 575);
    }
    else if (frame == 652)
    {
        brf_800D8858(work, 491, 575);
    }
    else if (frame < 670)
    {
        brf_800D872C(work, 652, 491, 575);
    }
    else if (frame == 672)
    {
        brf_800D8858(work, 516, 592);
    }
    else if (frame < 694)
    {
        brf_800D872C(work, 672, 516, 592);
    }
    else if (frame == 696)
    {
        brf_800D8858(work, 536, 613);
    }
    else if (frame < 722)
    {
        brf_800D872C(work, 696, 536, 613);
    }
    else if (frame == 724)
    {
        brf_800D8858(work, 559, 638);
    }
    else if (frame < 744)
    {
        brf_800D872C(work, 724, 559, 638);
    }
    else if (frame == 746)
    {
        brf_800D8858(work, 575, 657);
    }
    else if (frame < 765)
    {
        brf_800D872C(work, 746, 575, 657);
    }
    else if (frame == 767)
    {
        brf_800D8858(work, 575, 675);
    }
    else if (frame < 777)
    {
        brf_800D872C(work, 767, 575, 675);
    }
    else if (frame == 779)
    {
        brf_800D8858(work, 592, 684);
    }
    else
    {
        brf_800D892C(work);
    }
    work->field_AD38++;
}
void brf_800D93F4(Work *work)
{
    POLY_FT4 *base = work->polys;
    DG_TEX *tex;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC28C(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case 2:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            tex = brf_800CABF4(work, GV_StrCode("b_eye_angry"));
            BRF_SET_UV(&base[1], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case 3:
        if (work->scene_changed)
        {
            brf_800CC190(work);
            brf_800CF4A0(work, 90, 90, 450, 1100, 2, brf_800C39CC);
            work->field_AD3C = 0;
            work->field_AD38 = 0;
            work->poly_flags[4] = 12;
            work->poly_flags[5] = 10;
            work->poly_flags[8] = 9;
            work->poly_flags[9] = 9;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 9;
            work->poly_flags[13] = 9;
            GM_SeSet2(0, 63, 188);
        }
        brf_800CADD4(work, &base[5], 4);
        brf_800D8274(work);
        brf_800D8420(work);
        brf_800CCBD4(work, &base[4]);
        break;
    case 4:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->poly_flags[4] = 12;
            work->poly_flags[5] = 10;
            work->poly_flags[8] = 9;
            work->poly_flags[9] = 9;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 9;
            work->poly_flags[13] = 9;
        }
        brf_800CADD4(work, &base[5], 4);
        brf_800D8274(work);
        brf_800D8A24(work);
        brf_800CCBD4(work, &base[4]);
        break;
    case 5:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->poly_flags[4] = 12;
            work->poly_flags[5] = 10;
            work->poly_flags[8] = 9;
            work->poly_flags[9] = 9;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
            work->poly_flags[12] = 9;
            work->poly_flags[13] = 9;
        }
        brf_800CADD4(work, &base[5], 4);
        brf_800D8274(work);
        brf_800D849C(work);
        brf_800CCBD4(work, &base[4]);
        break;
    case 6:
        if (work->scene_changed)
        {
            brf_800CC388(work);
            brf_800CAC7C(work, GV_StrCode("c_face_half_u"));
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E1DF0));
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1DF0));
            BRF_SET_UV(&base[14], tex);
            work->poly_flags[14] = 10;
            work->poly_flags[15] = 10;
        }
        brf_800CADD4(work, &base[14], 8);
        brf_800CC5E4(work, &base[14], &base[15]);
        break;
    case 7:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->poly_flags[7] = 10;
            work->poly_flags[14] = 10;
            work->poly_flags[15] = 10;
        }
        brf_800D8614(work);
        brf_800CCBD4(work, &base[7]);
        break;
    case 8:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->poly_flags[6] = 10;
            work->poly_flags[7] = 10;
        }
        brf_800CD8B8(work, 10, 7, 6);
        brf_800CCBD4(work, &base[6]);
        break;
    case 9:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            brf_800CAC7C(work, GV_StrCode("c_photo_4"));
            tex = brf_800CABF4(work, GV_StrCode("c_photo_4"));
            BRF_SET_UV(&base[7], tex);
            GM_SeSet2(0, 48, 179);
            work->poly_flags[6] = 10;
            work->poly_flags[7] = 10;
        }
        brf_800CD8B8(work, 16, 6, 7);
        brf_800CCBD4(work, &base[6]);
        break;
    case 10:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            brf_800CAC7C(work, GV_StrCode("c_photo_5"));
            tex = brf_800CABF4(work, GV_StrCode("c_photo_5"));
            BRF_SET_UV(&base[6], tex);
            work->poly_flags[6] = 10;
            work->poly_flags[7] = 10;
        }
        brf_800CD8B8(work, 10, 7, 6);
        brf_800CCBD4(work, &base[6]);
        break;
    case 11:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            brf_800CAC7C(work, GV_StrCode("c_photo_6"));
            tex = brf_800CABF4(work, GV_StrCode("c_photo_6"));
            BRF_SET_UV(&base[7], tex);
            work->poly_flags[6] = 10;
            work->poly_flags[7] = 10;
        }
        brf_800CD8B8(work, 12, 6, 7);
        brf_800CCBD4(work, &base[6]);
        break;
    case 12:
        if (work->scene_changed)
        {
            brf_800CC28C(work);
            tex = brf_800CABF4(work, GV_StrCode("b_eye_down"));
            BRF_SET_UV(&base[1], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
        }
        brf_800CCBD4(work, &base[0]);
        break;
    case 13:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            brf_800CAC7C(work, GV_StrCode("b_face_wo"));
            tex = brf_800CABF4(work, GV_StrCode("b_face_wo"));
            BRF_SET_UV(&base[3], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 9;
        }
        brf_800D853C(work);
        brf_800CCBD4(work, &base[0]);
        break;
    case 14:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->poly_flags[3] = 9;
        }
        brf_800CCBD4(work, &base[3]);
        break;
    case 15:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            tex = brf_800CABF4(work, GV_StrCode("b_eye_down"));
            BRF_SET_UV(&base[1], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
            work->poly_flags[3] = 9;
        }
        brf_800D85A8(work);
        brf_800CCBD4(work, &base[0]);
        break;
    case 16:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CCBD4(work, &base[0]);
        break;
    case 17:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            tex = brf_800CABF4(work, GV_StrCode("b_eye_angry"));
            BRF_SET_UV(&base[1], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CCBD4(work, &base[0]);
        break;
    case 18:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD34 = 0;
            tex = brf_800CABF4(work, GV_StrCode("b_eye_open"));
            BRF_SET_UV(&base[1], tex);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBD5C(work, &base[1]);
        brf_800CCBD4(work, &base[0]);
        break;
    case 19:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 12;
            work->poly_flags[1] = 10;
            work->poly_flags[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 1);
        brf_800CCBD4(work, &base[0]);
        break;
    case -1:
    case 20:
        brf_800CF5A8(work);
        break;
    case 0:
        break;
    }
}
int brf_800DA04C(Work *work, int a1, int a2, int a3, int a4)
{
    POLY_FT4    *base;
    int          bright;
    int          dark;

    base = work->polys;

    switch (work->field_AD24)
    {
    case 0:
        bright = work->field_AD2C * 4;
        dark = 0x80 - bright;
        setRGB0(&base[a2], dark, dark, dark);
        setRGB0(&base[a4], dark, dark, dark);
        setRGB0(&base[a1], bright, bright, bright);
        setRGB0(&base[a3], bright, bright, bright);
        if (work->field_AD2C == 0x20)
        {
            work->field_AD24 = 1;
            work->field_AD2C = 0;
        }
        break;
    case 1:
        if (work->field_AD2C & 1)
        {
            setRGB0(&base[a2], 0, 0, 0);
            setRGB0(&base[a4], 0, 0, 0);
            setRGB0(&base[a1], 0x80, 0x80, 0x80);
            setRGB0(&base[a3], 0x80, 0x80, 0x80);
        }
        else
        {
            setRGB0(&base[a2], 0, 0, 0);
            setRGB0(&base[a4], 0, 0, 0);
            setRGB0(&base[a1], 0x78, 0x78, 0x78);
            setRGB0(&base[a3], 0x78, 0x78, 0x78);
        }
        if (work->field_AD2C == 0x30)
        {
            work->field_AD24 = 2;
            work->field_AD2C = 0;
        }
        break;
    case 2:
        bright = work->field_AD2C * 4;
        dark = 0x80 - bright;
        setRGB0(&base[a2], bright, bright, bright);
        setRGB0(&base[a4], bright, bright, bright);
        setRGB0(&base[a1], dark, dark, dark);
        setRGB0(&base[a3], dark, dark, dark);
        if (work->field_AD2C == 0x20)
        {
            work->field_AD24 = 3;
            work->field_AD2C = 0;
        }
        break;
    case 3:
        if (work->field_AD2C & 1)
        {
            setRGB0(&base[a2], 0x80, 0x80, 0x80);
            setRGB0(&base[a4], 0x80, 0x80, 0x80);
        }
        else
        {
            setRGB0(&base[a2], 0x78, 0x78, 0x78);
            setRGB0(&base[a4], 0x78, 0x78, 0x78);
        }
        setRGB0(&base[a1], 0, 0, 0);
        setRGB0(&base[a3], 0, 0, 0);
        if (work->field_AD2C == 0x30)
        {
            work->field_AD24 = 0;
            work->field_AD2C = 0;
        }
        break;
    }

    return ++work->field_AD2C;
}
void brf_800DA3A8(Work *work, POLY_FT4 *poly)
{
    int xl, xr, yt, yb;
    if (work->field_AD34 < 0x21)
    {
        int t = -(work->field_AD34 * 12);
        xl = t + 0x7f;
        yt = -0x11c;
        xr = t + 0x27b;
        yb = 0x64;
    }
    else if (work->field_AD34 < 0x31)
    {
        xl = -0x101;
        yt = -0x11c;
        xr = 0xfb;
        yb = 0x64;
    }
    else
    {
        int t = -((work->field_AD34 - 0x10) * 12);
        xl = t + 0x7f;
        yt = -0x11c;
        xr = t + 0x27b;
        yb = 0x64;
    }
    poly->x1 = xr;
    poly->x3 = xr;
    poly->x0 = xl;
    poly->y0 = yt;
    poly->y1 = yt;
    poly->x2 = xl;
    poly->y2 = yb;
    poly->y3 = yb;
    switch (work->field_AD34)
    {
    case 0x10:
        GM_SeSet2(0x19, 0x3f, 0xb4);
        break;
    case 0x20:
        GM_SeSet2(0, 0x3f, 0xb5);
        break;
    case 0x30:
        break;
    case 0x40:
        GM_SeSet2(0, 0x3f, 0xb4);
        break;
    case 0x50:
        GM_SeSet2(0xe6, 0x3f, 0xb5);
        break;
    }
    work->field_AD34++;
}
void brf_800DA4E8(Work *work, POLY_FT4 *poly)
{
    int xl, xr, yt, yb;
    int i, f;

    f = work->field_AD34;

    if (f < 0x30)
    {
        int t = -(f * 12);
        xl = t + 0x7f;
        yt = -0x11c;
        xr = t + 0x27b;
        yb = 0x64;
    }
    else if (f < 0x3D)
    {
        xl = -0x1b5;
        for (i = 0; i < work->field_AD34 - 0x30; i++)
        {
            int t = xl - 12;
            xl = t + i;
        }
        yt = -0x11c;
        xr = xl + 0x1fc;
        yb = 0x64;
    }
    else
    {
        xl = -0x203;
        yt = -0x11c;
        xr = -7;
        yb = 0x64;
    }
    poly->x1 = xr;
    poly->x3 = xr;
    poly->x0 = xl;
    poly->y0 = yt;
    poly->y1 = yt;
    poly->x2 = xl;
    poly->y2 = yb;
    poly->y3 = yb;
    switch (work->field_AD34)
    {
    case 0xC:
        GM_SeSet2(0x19, 0x3f, 0xb1);
        break;
    case 0x18:
        GM_SeSet2(0, 0x3f, 0xb2);
        break;
    case 0x24:
        GM_SeSet2(0xeb, 0x3f, 0xb1);
        break;
    }
    work->field_AD34++;
}
void brf_800DA638(Work *work, POLY_FT4 *poly)
{
    if (work->field_AD34 % 4 == 0)
    {
        poly->y0 += 12;
        poly->y1 += 12;
    }
    else if (work->field_AD34 % 4 == 1)
    {
        poly->y0 -= 12;
        poly->y1 -= 12;
    }
    else if (work->field_AD34 % 4 == 2)
    {
        poly->y0 -= 12;
        poly->y1 -= 12;
    }
    else if (work->field_AD34 % 4 == 3)
    {
        poly->y0 += 12;
        poly->y1 += 12;
    }
    work->field_AD34++;
}
void brf_800DA6E4(Work *work, POLY_FT4 *poly)
{
    poly->y0 += 12;
    poly->y1 += 12;
}
void brf_800DA700(Work *work)
{
    POLY_FT4 *base;
    DG_TEX   *tex;
    int       frame;
    int       x, y;

    frame = work->field_AD30;
    base = work->polys;
    if (frame < 31)
    {
    }
    else if (frame < 34)
    {
        y = (frame - 30) * 14 / 3 - 83;
        setXYWH(&base[23], -117, y, 40, 9);
        if (frame == 33)
            GM_SeSet2(0, 63, 105);
    }
    else if (frame < 43)
    {
    }
    else if (frame < 46)
    {
        y = (frame - 42) * 14 / 3 - 69;
        setXYWH(&base[23], -117, y, 40, 9);
        if (frame == 45)
            GM_SeSet2(0, 63, 105);
    }
    else if (frame < 49)
    {
    }
    else if (frame < 52)
    {
        y = (frame - 48) * 14 / 3 - 55;
        setXYWH(&base[23], -117, y, 40, 9);
        if (frame == 51)
            GM_SeSet2(0, 63, 105);
    }
    else if (frame < 72)
    {
    }
    else if (frame < 75)
    {
        y = -41 - (frame - 71) * 14 / 3;
        setXYWH(&base[23], -117, y, 40, 9);
        if (frame == 74)
            GM_SeSet2(0, 63, 105);
    }
    else if (frame < 78)
    {
    }
    else if (frame < 81)
    {
        y = -55 - (frame - 77) * 14 / 3;
        setXYWH(&base[23], -117, y, 40, 9);
    }
    else if (frame < 87)
    {
        if (frame == 83)
            GM_SeSet2(0, 63, 105);
    }
    else if (frame < 98)
    {
        if (frame == 87)
            GM_SeSet2(0, 63, 32);
        work->poly_flags[20] = 7;
        work->poly_flags[23] = 0;
        y = (frame - 86) * 50 / 11;
        setXYWH(&base[20], -75, -70, 42, y);
    }
    else if (frame < 104)
        work->poly_flags[22] = 6;
    else if (frame < 107)
    {
        y = (frame - 103) * 10 / 3 - 69;
        setXYWH(&base[22], -75, y, 42, 9);
        if (frame == 106)
            GM_SeSet2(0, 63, 105);
    }
    else if (frame < 109)
    {
    }
    else if (frame < 112)
    {
        y = (frame - 108) * 10 / 3 - 59;
        setXYWH(&base[22], -75, y, 42, 9);
        if (frame == 111)
            GM_SeSet2(0, 63, 105);
    }
    else if (frame < 121)
    {
    }
    else if (frame < 124)
    {
        y = (frame - 120) * 10 / 3 - 49;
        setXYWH(&base[22], -75, y, 42, 9);
        if (frame == 123)
            GM_SeSet2(0, 63, 105);
    }
    else if (frame < 132)
    {
    }
    else if (frame < 147)
    {
        if (!(frame & 1))
            work->poly_flags[22] = 0;
        else
            work->poly_flags[22] = 6;
        if (frame == 132)
            GM_SeSet2(0, 63, 105);
    }
    else if (frame < 152)
    {
        if (frame == 147)
        {
            work->poly_flags[18] = 9;
            work->poly_flags[20] = 0;
            work->poly_flags[22] = 0;
            work->poly_flags[33] = 12;
            work->poly_flags[34] = 12;
            work->poly_flags[35] = 12;
            work->poly_flags[36] = 12;
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, 0x4BC7);
                u = tex->off_x;
                uw = u + tex->w;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[33].u0 = u;
                base[33].v0 = v;
                base[33].u1 = uw;
                base[33].v1 = v;
                base[33].u2 = u;
                base[33].v2 = vh;
                base[33].u3 = uw;
                base[33].v3 = vh;
                base[33].tpage = tex->tpage;
                base[33].clut = tex->clut;
            }
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, 0x4BC8);
                u = tex->off_x;
                uw = u + tex->w;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[34].u0 = u;
                base[34].v0 = v;
                base[34].u1 = uw;
                base[34].v1 = v;
                base[34].u2 = u;
                base[34].v2 = vh;
                base[34].u3 = uw;
                base[34].v3 = vh;
                base[34].tpage = tex->tpage;
                base[34].clut = tex->clut;
            }
            {
                short u;
                int   w, v, h;
                tex = brf_800CABF4(work, 0x4BC9);
                u = tex->off_x;
                w = u + tex->w;
                v = tex->off_y;
                h = tex->h;
                w++;
                base[35].v0 = v;
                base[35].v1 = v;
                v = v + h;
                base[35].u0 = u;
                base[35].u1 = w;
                base[35].u2 = u;
                base[35].v2 = v;
                base[35].u3 = w;
                base[35].v3 = v;
                base[35].tpage = tex->tpage;
                base[35].clut = tex->clut;
            }
            {
                short u;
                int   w, v, h;
                tex = brf_800CABF4(work, 0x4BCA);
                x = base[18].x0;
                y = base[18].y0;
                u = tex->off_x;
                w = u + tex->w;
                v = tex->off_y;
                h = tex->h;
                w++;
                base[36].v0 = v;
                base[36].v1 = v;
                v = v + h;
                base[36].u0 = u;
                base[36].u1 = w;
                base[36].u2 = u;
                base[36].v2 = v;
                base[36].u3 = w;
                base[36].v3 = v;
                base[36].tpage = tex->tpage;
                base[36].clut = tex->clut;
            }
            setXYWH(&base[33], -160, y + 4, x + 160, 1);
            setXYWH(&base[34], x + 8, y + 4, 160 - (x + 8), 1);
            setXYWH(&base[35], x + 4, -112, 4, y + 112);
            setXYWH(&base[36], x + 4, y + 8, 4, 112 - (y + 8));
        }
    }
    else if (frame < 181)
    {
        x = (frame - 151) * 46 / 29;
        y = -4 - (frame - 151) * 83 / 29;
        setXYWH(&base[18], x, y, 8, 8);
        x = base[18].x0;
        y = base[18].y0;
        setXYWH(&base[33], -160, y + 4, x + 160, 1);
        setXYWH(&base[34], x + 8, y + 4, 160 - (x + 8), 1);
        setXYWH(&base[35], x + 4, -112, 4, y + 112);
        setXYWH(&base[36], x + 4, y + 8, 4, 112 - (y + 8));
    }
    else if (frame < 201)
    {
    }
    else if (frame < 208)
    {
        if (!(frame & 1))
            work->poly_flags[21] = 0;
        else
            work->poly_flags[21] = 10;
        if (frame == 201)
            GM_SeSet2(0, 63, 189);
    }
    else if (frame < 209)
    {
        work->poly_flags[18] = 0;
        work->poly_flags[21] = 0;
    }
    else if (frame < 220)
    {
        work->poly_flags[27] = 11;
        x = (frame - 208) * 124 / 11;
        y = (frame - 208) * 94 / 11;
        setXY4(&base[27], 47 - x / 2, -86, 47 + x / 2, -86, 47 - x / 2, -86 + y, 47 + x / 2, -86 + y);
        if (frame == 209)
            GM_SeSet2(0, 63, 187);
        if (frame == 218)
            work->poly_flags[24] = 5;
    }
    else if (frame < 228)
    {
        work->poly_flags[19] = 10;
        y = (frame - 218) * 3;
        setXYWH(&base[19], -15, 8, 124, y);
    }
    else if (frame < 452)
    {
    }
    else if (frame < 461)
    {
        y = 27 - (frame - 451) * 3;
        setXYWH(&base[19], -15, 8, 124, y);
    }
    else if (frame < 508)
        work->poly_flags[19] = 0;
    else if (frame < 511)
    {
        x = (frame - 507) * 3;
        setXYWH(&base[24], 88 - x, -13, 8, 8);
    }
    else if (frame < 515)
    {
        y = (frame - 510) * 9 / 4;
        setXYWH(&base[24], 79, y - 13, 8, 8);
        if (frame == 514)
            GM_SeSet2(0, 63, 189);
    }
    else if (frame < 518)
    {
    }
    else if (frame < 522)
    {
        work->poly_flags[20] = 7;
        x = (frame - 517) * 11;
        y = (frame - 517) * 50 / 4;
        setXYWH(&base[20], 87 - x, -5, x, y);
        if (frame == 518)
            GM_SeSet2(0, 63, 32);
    }
    else if (frame < 525)
    {
    }
    else if (frame < 530)
    {
        if (frame == 525)
        {
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, 0x6792);
                u = tex->off_x;
                uw = u + tex->w;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[24].u0 = u;
                base[24].v0 = v;
                base[24].u1 = uw;
                base[24].v1 = v;
                base[24].u2 = u;
                base[24].v2 = vh;
                base[24].u3 = uw;
                base[24].v3 = vh;
                base[24].tpage = tex->tpage;
                base[24].clut = tex->clut;
            }
        }
        x = (frame - 524) * 34 / 5 + 8;
        setXYWH(&base[24], 87 - x, -4, x, 8);
    }
    else if (frame < 533)
    {
        y = (frame - 529) * 10 / 3;
        setXYWH(&base[24], 45, y - 4, 42, 8);
        if (frame == 532)
            GM_SeSet2(0, 63, 105);
    }
    else if (frame < 535)
    {
    }
    else if (frame < 538)
    {
        y = (frame - 534) * 10 / 3;
        setXYWH(&base[24], 45, y + 6, 42, 8);
        if (frame == 537)
            GM_SeSet2(0, 63, 105);
    }
    else if (frame < 540)
    {
    }
    else if (frame < 543)
    {
        y = (frame - 539) * 10 / 3;
        setXYWH(&base[24], 45, y + 16, 42, 8);
        if (frame == 542)
            GM_SeSet2(0, 63, 105);
    }
    else if (frame < 555)
    {
    }
    else if (frame < 566)
    {
        if (!(frame & 1))
            work->poly_flags[24] = 5;
        else
            work->poly_flags[24] = 0;
        if (frame == 555)
            GM_SeSet2(0, 63, 105);
    }
    else if (frame == 566)
    {
        work->poly_flags[24] = 5;
        {
            short u;
            int   w, v, h;
            tex = brf_800CABF4(work, 0x6792);
            u = tex->off_x;
            w = u + tex->w;
            v = tex->off_y;
            h = tex->h;
            w++;
            base[24].v0 = v;
            base[24].v1 = v;
            v = v + h;
            v++;
            base[24].u0 = u;
            base[24].u1 = w;
            base[24].u2 = u;
            base[24].v2 = v;
            base[24].u3 = w;
            base[24].v3 = v;
            base[24].tpage = tex->tpage;
            base[24].clut = tex->clut;
        }
        setXYWH(&base[24], 79, -4, 8, 8);
    }
    else if (frame < 571)
    {
        x = 44 - (frame - 566) * 11;
        y = 50 - (frame - 566) * 50 / 4;
        setXYWH(&base[20], 87 - x, -5, x, y);
    }
    else if (frame < 579)
        work->poly_flags[20] = 0;
    else if (frame < 626)
    {
        DVECTOR *position;
        int      index;
        position = brf_800C5100;
        index = frame - 579;
        x = position[index].vx;
        y = position[index].vy;
        setXYWH(&base[24], x, y, 8, 8);
    }
    else if (frame < 638)
    {
        if (!(frame & 1))
            work->poly_flags[24] = 0;
        else
            work->poly_flags[24] = 5;
        if (frame == 626)
            GM_SeSet2(0, 63, 189);
    }
    else if (frame < 655)
    {
        work->poly_flags[24] = 0;
        work->poly_flags[26] = 10;
        x = (frame - 637) * 124 / 17;
        y = (frame - 637) * 94 / 17;
        setXYWH(&base[26], 15 - x, -55, x, y);
        if (frame == 638)
            GM_SeSet2(0, 63, 187);
    }
    else if (frame < 683)
    {
        work->poly_flags[24] = 5;
        setXYWH(&base[24], -6, 19, 8, 8);
    }
    else if (frame < 695)
    {
        DVECTOR *position;
        int      index;
        position = brf_800C51C0;
        index = frame - 683;
        x = position[index].vx;
        y = position[index].vy;
        setXYWH(&base[24], x, y, 8, 8);
    }
    else if (frame < 714)
    {
    }
    else if (frame < 730)
    {
        DVECTOR *position;
        int      index;
        position = brf_800C51F0;
        index = frame - 714;
        x = position[index].vx;
        y = position[index].vy;
        setXYWH(&base[24], x, y, 8, 8);
    }
    else if (frame < 740)
    {
    }
    else if (frame < 753)
    {
        if (!(frame & 1))
            work->poly_flags[24] = 0;
        else
            work->poly_flags[24] = 5;
        if (frame == 740)
            GM_SeSet2(0, 63, 189);
    }
    else if (frame < 761)
    {
    }
    else if (frame < 780)
    {
        work->poly_flags[25] = 9;
        x = (frame - 760) * 124 / 19;
        y = (frame - 760) * 94 / 19;
        setXYWH(&base[25], -5, -35, x, y);
        if (frame == 761)
            GM_SeSet2(0, 63, 187);
    }
    work->field_AD30++;
}
void brf_800DBA7C(Work *work)
{
    POLY_FT4 *base;
    POLY_FT4 *poly;
    DG_TEX *tex;

    base = work->polys;
    switch (work->scene)
    {
    case 1:
        if (work->scene_changed)
        {
            brf_800CC150(work);
            GM_StreamPlayStart();
            brf_800CC190(work);
            work->field_AD24 = 0;
            work->field_AD38 = 0;
            brf_800CF4A0(work, 0, 95, 250, 500, 10, brf_800C39E4);
            work->poly_flags[2] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 10;
        }
        brf_800DA04C(work, 3, 4, 31, 32);
        brf_800CC5E4(work, &base[2], &base[30]);
        break;
    case 2:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->poly_flags[2] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[5] = 10;
            work->field_AD30 = 0;
            setRGB0(&base[3], 128, 128, 128);
            setRGB0(&base[5], 0, 0, 0);
            setRGB0(&base[31], 128, 128, 128);
        }
        brf_800CD8B8(work, 16, 3, 5);
        brf_800CC5E4(work, &base[2], &base[30]);
        break;
    case 3:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->poly_flags[2] = 12;
            work->poly_flags[5] = 10;
            work->poly_flags[6] = 10;
            work->field_AD30 = 0;
            setRGB0(&base[5], 128, 128, 128);
            setRGB0(&base[6], 0, 0, 0);
            setRGB0(&base[31], 128, 128, 128);
        }
        brf_800CD8B8(work, 16, 5, 6);
        brf_800CC5E4(work, &base[2], &base[30]);
        break;
    case 4:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode("a_naomi"));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode("a_naomi"));
                u = tex->off_x;
                uw = u + tex->w;
                v = tex->off_y;
                vh = v + tex->h;
                base[7].u0 = u;
                base[7].v0 = v;
                base[7].u1 = uw;
                base[7].v1 = v;
                base[7].u2 = u;
                base[7].v2 = vh;
                base[7].u3 = uw;
                base[7].v3 = vh;
                base[7].tpage = tex->tpage;
                base[7].clut = tex->clut;
            }
            setRGB0(&base[7], 128, 192, 192);
            work->poly_flags[2] = 12;
            work->poly_flags[6] = 10;
            work->poly_flags[30] = 12;
            setRGB0(&base[6], 128, 128, 128);
        }
        brf_800CADD4(work, &base[6], 4);
        brf_800CC5E4(work, &base[2], &base[30]);
        break;
    case 6:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode("b_face"));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode("b_face"));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[9].u0 = u;
                base[9].v0 = v;
                base[9].u1 = uw;
                base[9].v1 = v;
                base[9].u2 = u;
                base[9].v2 = vh;
                base[9].u3 = uw;
                base[9].v3 = vh;
                base[9].tpage = tex->tpage;
                base[9].clut = tex->clut;
            }
            work->poly_flags[6] = 10;
            work->field_AD34 = 0;
            work->poly_flags[2] = 12;
            work->poly_flags[7] = 7;
            work->poly_flags[30] = 12;
        }
        brf_800CADD4(work, &base[6], 4);
        brf_800DA3A8(work, &base[7]);
        brf_800CC5E4(work, &base[2], &base[30]);
        break;
    case 5:
    case 7:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->poly_flags[2] = 12;
            work->poly_flags[6] = 10;
            work->poly_flags[30] = 12;
        }
        brf_800CADD4(work, &base[6], 4);
        brf_800CC5E4(work, &base[2], &base[30]);
        break;
    case 8:
        if (work->scene_changed)
        {
            brf_800CC28C(work);
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode("b_eye_angry"));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[11].u0 = u;
                base[11].v0 = v;
                base[11].u1 = uw;
                base[11].v1 = v;
                base[11].u2 = u;
                base[11].v2 = vh;
                base[11].u3 = uw;
                base[11].v3 = vh;
                base[11].tpage = tex->tpage;
                base[11].clut = tex->clut;
            }
            work->poly_flags[9] = 10;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CCBD4(work, &base[9]);
        break;
    case 9:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode("b_eye_open"));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[11].u0 = u;
                base[11].v0 = v;
                base[11].u1 = uw;
                base[11].v1 = v;
                base[11].u2 = u;
                base[11].v2 = vh;
                base[11].u3 = uw;
                base[11].v3 = vh;
                base[11].tpage = tex->tpage;
                base[11].clut = tex->clut;
            }
            work->field_AD34 = 0;
            brf_800CAC7C(work, GV_StrCode("c_inj_u"));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode("c_inj_u"));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[12].u0 = u;
                base[12].v0 = v;
                base[12].u1 = uw;
                base[12].v1 = v;
                base[12].u2 = u;
                base[12].v2 = vh;
                base[12].u3 = uw;
                base[12].v3 = vh;
                base[12].tpage = tex->tpage;
                base[12].clut = tex->clut;
            }
            brf_800CAC7C(work, GV_StrCode("c_inj_d"));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode("c_inj_d"));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[15].u0 = u;
                base[15].v0 = v;
                base[15].u1 = uw;
                base[15].v1 = v;
                base[15].u2 = u;
                base[15].v2 = vh;
                base[15].u3 = uw;
                base[15].v3 = vh;
                base[15].tpage = tex->tpage;
                base[15].clut = tex->clut;
            }
            work->poly_flags[7] = 7;
            work->poly_flags[9] = 10;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CBB68(work, &base[11], 2);
        brf_800DA4E8(work, &base[7]);
        brf_800CCBD4(work, &base[9]);
        break;
    case 10:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD34 = 0;
            brf_800CAC7C(work, GV_StrCode("c_inj_naomi_open_u"));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode("c_inj_naomi_open_u"));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[13].u0 = u;
                base[13].v0 = v;
                base[13].u1 = uw;
                base[13].v1 = v;
                base[13].u2 = u;
                base[13].v2 = vh;
                base[13].u3 = uw;
                base[13].v3 = vh;
                base[13].tpage = tex->tpage;
                base[13].clut = tex->clut;
            }
            work->poly_flags[7] = 7;
            work->poly_flags[9] = 10;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CBB68(work, &base[11], 2);
        brf_800DA638(work, &base[7]);
        brf_800CCBD4(work, &base[9]);
        break;
    case 11:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode("c_inj_naomi_on_u"));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode("c_inj_naomi_on_u"));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[14].u0 = u;
                base[14].v0 = v;
                base[14].u1 = uw;
                base[14].v1 = v;
                base[14].u2 = u;
                base[14].v2 = vh;
                base[14].u3 = uw;
                base[14].v3 = vh;
                base[14].tpage = tex->tpage;
                base[14].clut = tex->clut;
            }
            work->poly_flags[7] = 7;
            work->poly_flags[9] = 10;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
            GM_SeSet2(0, 63, 186);
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CBB68(work, &base[11], 2);
        brf_800DA6E4(work, &base[7]);
        brf_800CCBD4(work, &base[9]);
        break;
    case 12:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode("c_inj_naomi_half_u"));
            work->poly_flags[7] = 7;
            work->poly_flags[9] = 10;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CBB68(work, &base[11], 2);
        brf_800CCBD4(work, &base[9]);
        break;
    case 13:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD34 = 0;
            brf_800CAC7C(work, GV_StrCode("c_inj_naomi_close_u"));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode("b_eye_open"));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[11].u0 = u;
                base[11].v0 = v;
                base[11].u1 = uw;
                base[11].v1 = v;
                base[11].u2 = u;
                base[11].v2 = vh;
                base[11].u3 = uw;
                base[11].v3 = vh;
                base[11].tpage = tex->tpage;
                base[11].clut = tex->clut;
            }
            work->poly_flags[7] = 7;
            work->poly_flags[9] = 10;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CBD5C(work, &base[11]);
        brf_800CCBD4(work, &base[9]);
        break;
    case 14:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->poly_flags[7] = 7;
            work->poly_flags[9] = 10;
            work->field_AD34 = 0;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CBB68(work, &base[11], 1);
        brf_800CCBD4(work, &base[9]);
        brf_800CDDD4(work, GV_StrCode("ナオミ"), 7);
        break;
    case 15:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode("b_eye_r_down"));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[11].u0 = u;
                base[11].v0 = v;
                base[11].u1 = uw;
                base[11].v1 = v;
                base[11].u2 = u;
                base[11].v2 = vh;
                base[11].u3 = uw;
                base[11].v3 = vh;
                base[11].tpage = tex->tpage;
                base[11].clut = tex->clut;
            }
            work->poly_flags[7] = 7;
            work->poly_flags[9] = 10;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CCBD4(work, &base[9]);
        break;
    case 16:
        if (work->scene_changed)
        {
            brf_800CC388(work);
            brf_800CF4A0(work, 80, 50, 10, 16, 5, brf_800C3A5C);
            work->poly_flags[12] = 10;
            work->poly_flags[15] = 10;
        }
        brf_800CC5E4(work, &base[12], &base[15]);
        break;
    case 17:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->poly_flags[12] = 10;
            work->poly_flags[13] = 10;
            work->poly_flags[15] = 10;
        }
        brf_800CD8B8(work, 16, 12, 13);
        brf_800CC5E4(work, &base[12], &base[15]);
        break;
    case 18:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode("c_inj_on_u"));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode("c_inj_on_u"));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[29].u0 = u;
                base[29].v0 = v;
                base[29].u1 = uw;
                base[29].v1 = v;
                base[29].u2 = u;
                base[29].v2 = vh;
                base[29].u3 = uw;
                base[29].v3 = vh;
                base[29].tpage = tex->tpage;
                base[29].clut = tex->clut;
            }
            work->poly_flags[13] = 10;
            work->poly_flags[15] = 8;
        }
        poly = &base[13];
        brf_800CADD4(work, poly, 11);
        brf_800CC5E4(work, poly, &base[15]);
        break;
    case 19:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->poly_flags[13] = 10;
            work->poly_flags[14] = 10;
            work->poly_flags[15] = 10;
        }
        brf_800CD8B8(work, 16, 13, 14);
        brf_800CC5E4(work, &base[13], &base[15]);
        break;
    case 20:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode("map"));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode("map"));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[16].u0 = u;
                base[16].v0 = v;
                base[16].u1 = uw;
                base[16].v1 = v;
                base[16].u2 = u;
                base[16].v2 = vh;
                base[16].u3 = uw;
                base[16].v3 = vh;
                base[16].tpage = tex->tpage;
                base[16].clut = tex->clut;
            }
            work->field_AD30 = 0;
            work->poly_flags[14] = 10;
            work->poly_flags[15] = 10;
            work->poly_flags[29] = 10;
        }
        brf_800CD8B8(work, 16, 14, 29);
        brf_800CC5E4(work, &base[14], &base[15]);
        break;
    case 21:
        if (work->scene_changed)
        {
            brf_800CC480(work);
            work->poly_flags[16] = 14;
            work->poly_flags[17] = 8;
            work->field_AD30 = 0;
            work->poly_flags[23] = 6;
        }
        brf_800DA700(work);
        break;
    case 22:
        if (work->scene_changed)
        {
            brf_800CC28C(work);
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode("b_eye_angry"));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[11].u0 = u;
                base[11].v0 = v;
                base[11].u1 = uw;
                base[11].v1 = v;
                base[11].u2 = u;
                base[11].v2 = vh;
                base[11].u3 = uw;
                base[11].v3 = vh;
                base[11].tpage = tex->tpage;
                base[11].clut = tex->clut;
            }
            work->poly_flags[9] = 10;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CCBD4(work, &base[9]);
        break;
    case 23:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode("b_eye_open"));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[11].u0 = u;
                base[11].v0 = v;
                base[11].u1 = uw;
                base[11].v1 = v;
                base[11].u2 = u;
                base[11].v2 = vh;
                base[11].u3 = uw;
                base[11].v3 = vh;
                base[11].tpage = tex->tpage;
                base[11].clut = tex->clut;
            }
            work->poly_flags[9] = 10;
            work->poly_flags[10] = 8;
            work->poly_flags[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CBB68(work, &base[11], 2);
        brf_800CCBD4(work, &base[9]);
        break;
    case -1:
    case 24:
        brf_800CF5A8(work);
        break;
    }
}
void brf_800DCAA8(Work *work)
{
    if (work->field_AD34 % 3 == 0)
    {
        POLY_FT4 *base = work->polys;
        int i;
        for (i = 0; i < 8; i++)
        {
            base[i].y0++;
            base[i].y1++;
            base[i].y2++;
            base[i].y3++;
        }
    }
    work->field_AD34++;
}
void brf_800DCB44(Work *work, POLY_FT4 *poly)
{
    int xl, xr;
    int t;

    if (work->field_AD34 < 0xB)
    {
        t = -(work->field_AD34 * 8);
        xl = t + 0x7f;
        xr = t + 0x27b;
        poly->y0 = -0x11c;
        poly->y1 = -0x11c;
        poly->x0 = xl;
        poly->x1 = xr;
        poly->x2 = xl;
        poly->y2 = 0x64;
        poly->x3 = xr;
        poly->y3 = 0x64;
    }
    else if (work->field_AD34 >= 0x3B)
    {
        if (work->field_AD34 < 0x91)
        {
            t = -((work->field_AD34 - 0x30) * 8);
            xl = t + 0x7f;
            xr = t + 0x27b;
            poly->y0 = -0x11c;
            poly->y1 = -0x11c;
            poly->x0 = xl;
            poly->x1 = xr;
            poly->x2 = xl;
            poly->y2 = 0x64;
            poly->x3 = xr;
            poly->y3 = 0x64;
        }
        else if (work->field_AD34 >= 0xF1)
        {
            if (work->field_AD34 < 0x121)
            {
                t = (work->field_AD34 - 0xF0) * 8;
                xr = t - 0x7f;
                xl = t - 0x27b;
                poly->y0 = -0x11c;
                poly->y1 = -0x11c;
                poly->x0 = xl;
                poly->x1 = xr;
                poly->x2 = xl;
                poly->y2 = 0x64;
                poly->x3 = xr;
                poly->y3 = 0x64;
            }
            else if (work->field_AD34 >= 0x151)
            {
                if (work->field_AD34 < 0x181)
                {
                    t = (work->field_AD34 - 0x120) * 8;
                    xr = t - 0x7f;
                    xl = t - 0x27b;
                    poly->y0 = -0x11c;
                    poly->y1 = -0x11c;
                    poly->x0 = xl;
                    poly->x1 = xr;
                    poly->x2 = xl;
                    poly->y2 = 0x64;
                    poly->x3 = xr;
                    poly->y3 = 0x64;
                }
            }
        }
    }
    switch (work->field_AD34)
    {
    case 0xA:
        GM_SeSet2(0x1f, 0x3f, 0xb4);
        break;
    case 0x3A:
        GM_SeSet2(0x1f, 0x3f, 0xb5);
        break;
    case 0x58:
        GM_SeSet2(0xa, 0x3f, 0xb4);
        break;
    case 0x76:
        GM_SeSet2(0xf5, 0x3f, 0xb5);
        break;
    case 0x90:
        GM_SeSet2(0xe0, 0x3f, 0xb4);
        break;
    case 0xF0:
        GM_SeSet2(0xe0, 0x3f, 0xbf);
        break;
    case 0x108:
        GM_SeSet2(0xf5, 0x3f, 0xb4);
        break;
    case 0x120:
        GM_SeSet2(0, 0x3f, 0xb5);
        break;
    case 0x150:
        GM_SeSet2(0, 0x3f, 0xbf);
        break;
    case 0x168:
        GM_SeSet2(0xa, 0x3f, 0xb5);
        break;
    case 0x180:
        GM_SeSet2(0x1f, 0x3f, 0xb4);
        break;
    }
    work->field_AD34++;
}
void brf_800DCD70(Work *work, POLY_FT4 *poly)
{
    int c;
    int k;
    int x0, x1;

    c = work->field_AD34;
    if (c < 0x47)
    {
        k = -(c * 8);
        x0 = k + 0x7F;
        x1 = k + 0x27B;
        setXY4(poly, x0, -0x11C, x1, -0x11C, x0, 0x64, x1, 0x64);
    }
    else if (c >= 0x81)
    {
        if (c < 0xA1)
        {
            k = -((c - 0x3A) * 8);
            x0 = k + 0x7F;
            x1 = k + 0x27B;
            setXY4(poly, x0, -0x11C, x1, -0x11C, x0, 0x64, x1, 0x64);
        }
    }

    switch (work->field_AD34)
    {
    case 0x00:
        GM_SeSet2(0x1F, 0x3F, 0xB4);
        break;
    case 0x19:
        GM_SeSet2(0x0A, 0x3F, 0xB5);
        break;
    case 0x32:
        GM_SeSet2(0xF5, 0x3F, 0xB4);
        break;
    case 0x46:
        GM_SeSet2(0xE6, 0x3F, 0xB5);
        break;
    case 0x80:
        GM_SeSet2(0xE6, 0x3F, 0xB4);
        break;
    case 0xA0:
        GM_SeSet2(0xE0, 0x3F, 0xB5);
        break;
    }
    work->field_AD34++;
}
void brf_800DCED4(Work *work, POLY_FT4 *poly)
{
    int xl, xr;
    int t;

    if (work->field_AD34 >= 0x29)
    {
        if (work->field_AD34 < 0x3D)
        {
            t = (work->field_AD34 - 0x28) * 8;
            xl = t - 0x27b;
            xr = t - 0x7f;
            setXY4(poly, xl, -0x11c, xr, -0x11c, xl, 0x64, xr, 0x64);
        }
    }
    switch (work->field_AD34)
    {
    case 0x28:
        GM_SeSet2(0xe0, 0x3f, 0xb4);
        break;
    case 0x3C:
        GM_SeSet2(0xeb, 0x3f, 0xb5);
        break;
    }
    work->field_AD34++;
}
void brf_800DCFB4(Work *work)
{
    POLY_FT4 *base = work->polys;
    DG_TEX *tex;

    switch (work->scene)
    {
    case 1:
        if (work->scene_changed)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC190(work);
            work->field_AD34 = 0;
            brf_800CF4A0(work, -50, -20, 250, 400, 8, brf_800C3A98);
            work->poly_flags[0] = 8;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 10;
            work->poly_flags[7] = 10;
        }
        brf_800DCAA8(work);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case 2:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_ADBC = 1;
            work->field_AD30 = 0;
            work->field_ADB8 = 0;
            work->poly_flags[0] = 8;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[4] = 10;
            work->poly_flags[5] = 10;
            work->poly_flags[7] = 10;
        }
        brf_800CD8B8(work, 16, 4, 5);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case 3:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->poly_flags[0] = 8;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[5] = 10;
            work->poly_flags[6] = 10;
            work->poly_flags[7] = 10;
        }
        brf_800CD8B8(work, 16, 5, 6);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case 4:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 8;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[6] = 10;
            work->poly_flags[7] = 10;
        }
        brf_800CADD4(work, &base[6], 4);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case 5:
        if (work->scene_changed)
        {
            brf_800CC28C(work);
            work->field_AD38 = 0;
            brf_800CAC7C(work, GV_StrCode("b_face_angry_piku"));
            work->poly_flags[8] = 10;
            work->poly_flags[9] = 10;
        }
        brf_800CF4E0(work, 1, 500, 0, -10, 600, 2, brf_800C3AF8);
        brf_800CADD4(work, &base[9], 5);
        brf_800CBB68(work, &base[8], 0);
        brf_800CC5E4(work, &base[8], &base[9]);
        break;
    case 6:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->poly_flags[8] = 10;
            work->poly_flags[9] = 10;
        }
        brf_800CF4E0(work, 1, 500, 0, -10, 600, 2, brf_800C3AF8);
        brf_800CADD4(work, &base[9], 5);
        brf_800CBE34(work, &base[8]);
        brf_800CC5E4(work, &base[8], &base[9]);
        break;
    case 7:
        if (work->scene_changed)
        {
            brf_800CC190(work);
            brf_800CF4A0(work, 20, 90, 210, 400, 8, brf_800C3B10);
            brf_800CAC7C(work, GV_StrCode("a_naomi"));
            tex = brf_800CABF4(work, GV_StrCode("a_naomi"));
            {
                unsigned short u, width;
                int v, height;
                u = tex->off_x;
                width = u + tex->w;
                v = tex->off_y;
                height = v + tex->h;
                base[10].v0 = v;
                base[10].v1 = v;
                v = height;
                base[10].u0 = u;
                base[10].u1 = width;
                base[10].u2 = u;
                base[10].v2 = v;
                base[10].u3 = width;
                base[10].v3 = v;
                base[10].tpage = tex->tpage;
                base[10].clut = tex->clut;
            }
            setRGB0(&base[10], 128, 192, 192);
            work->field_AD34 = 0;
            work->poly_flags[0] = 8;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[6] = 10;
            work->poly_flags[7] = 10;
            work->poly_flags[10] = 9;
        }
        brf_800CADD4(work, &base[6], 4);
        brf_800DCB44(work, &base[10]);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case 8:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 8;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[6] = 10;
            work->poly_flags[7] = 10;
            work->field_AD34 = 0;
            work->poly_flags[10] = 9;
        }
        brf_800CADD4(work, &base[6], 4);
        brf_800DCD70(work, &base[10]);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case 9:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 8;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[6] = 10;
            work->poly_flags[7] = 10;
            work->field_AD34 = 0;
            work->poly_flags[10] = 9;
        }
        brf_800CADD4(work, &base[6], 4);
        brf_800DCED4(work, &base[10]);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case 10:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->poly_flags[0] = 8;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[6] = 10;
            work->poly_flags[7] = 10;
            work->poly_flags[10] = 9;
        }
        brf_800CADD4(work, &base[6], 4);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case 11:
        if (work->scene_changed)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->poly_flags[0] = 8;
            work->poly_flags[1] = 8;
            work->poly_flags[2] = 12;
            work->poly_flags[3] = 10;
            work->poly_flags[6] = 10;
            work->poly_flags[7] = 10;
            work->poly_flags[10] = 9;
            work->poly_flags[11] = 10;
        }
        brf_800CD8B8(work, 16, 6, 11);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case -1:
    case 12:
        brf_800CF5A8(work);
        break;
    }
}
void brf_800DD648(Work *work)
{
    switch (work->scene)
    {
    case 0:
        break;
    case 1:
        if (work->scene_changed != 0)
        {
            GM_StreamPlayStart();
            work->scene_changed = 0;
        }
        break;
    case 2:
    case -1:
        work->prim_24_flags[0] = 0;
        brf_800CF5A8(work);
        break;
    }
}

void brf_800DD6DC(Work *work)
{
    work->time++;
    if (work->time != work->key_time)
    {
        return;
    }
    if (work->scene == -1)
    {
        return;
    }

    work->scene_changed = 1;
    work->scene = work->key_scene;
    work->key_time = brf_timelines[work->index][work->key_index].time;
    work->key_scene = brf_timelines[work->index][work->key_index].scene;
    work->key_index++;
}
void brf_800DD77C(Work *work)
{
    int press = work->pad->press;

    if (work->no_skip != 1 && (press & PAD_B) && work->time >= 0x33)
    {
        work->scene = -1;
        work->scene_changed = 1;
    }
}
void brf_800DD7C8(POLY_FT4 *p, int scale)
{
    p->r0 = p->r0 * scale / 128;
    p->g0 = p->g0 * scale / 128;
    p->b0 = p->b0 * scale / 128;
}
void brf_800DD830(Work *work)
{
    int       i;
    POLY_FT4 *src;
    POLY_FT4 *dst;
    POLY_F4  *src4;
    POLY_F4  *dst4;
    int       k;
    int       v;

    src = work->prim_24->packs[GV_Clock];
    for (i = 0; i < 2; i++)
    {
        SSTOREL(work->prim_24_flags[i] << 8, src);
        src++;
    }

    src = work->sub_polys;
    dst = work->sub_prim->packs[GV_Clock];
    for (i = 0; i < 200; i++)
    {
        *dst = *src;
        SSTOREL(work->sub_flags[i] << 8, src);
        work->sub_flags[i] = 0;
        src++;
        dst++;
    }

    dst = work->main_prim->packs[GV_Clock];
    if (work->field_ADB8 < 5)
    {
        work->poly_buf = (POLY_FT4 *)(PACK_ADDR0 + 50 * 1024);
        src = (POLY_FT4 *)(PACK_ADDR0 + 50 * 1024);
    }
    else
    {
        src = work->polys;
    }
    for (i = 0; i < brf_poly_counts[work->index]; i++)
    {
        *dst = *src;
        k = work->time % 16;
        if (k >= 9)
        {
            k = 16 - k;
        }
        v = k * 2;
        brf_800DD7C8(dst, 128 - v);
        SSTOREL(work->poly_flags[i] << 8, dst);
        src++;
        dst++;
    }

    src4 = work->f4_polys;
    dst4 = work->f4_prim->packs[GV_Clock];
    for (i = 0; i < 5; i++)
    {
        *dst4 = *src4;
        SSTOREL(work->f4_flags[i] << 8, dst4);
        src4++;
        dst4++;
    }

    src = work->small_polys;
    dst = work->small_prim->packs[GV_Clock];
    for (i = 0; i < 15; i++)
    {
        *dst = *src;
        SSTOREL(work->small_flags[i] << 8, dst);
        src++;
        dst++;
    }
}


void brf_800DDBC8(Work *work)
{
    int i;

    for (i = 0; i < work->n_images; i++)
    {
        GV_Free(work->images[i]);
    }
    printf("Memory for Texture Free Finish!\n");
}

void brf_800DDC40(Work *work)
{
    void (**func)(Work *);

    brf_800DD6DC(work);
    brf_800DD77C(work);
    brf_800DD830(work);
    func = &brf_scene_funcs[work->index];
    (*func)(work);
    brf_800CD164(work);
}

void brf_800DDCA8(Work *work)
{
    GM_FreePrim(work->main_prim);
    GM_FreePrim(work->small_prim);
    GM_FreePrim(work->f4_prim);
    GM_FreePrim(work->prim_24);
    GM_FreePrim(work->sub_prim);
    brf_800DDBC8(work);
}
void brf_800DDCA8(Work *work); // Die

void brf_800DDD78(Work *work, POLY_FT4 *poly, int x0, int y0, int x1, int y2, int abe)
{
    setPolyFT4(poly);
    setRGB0(poly, 0x80, 0x80, 0x80);
    poly->x0 = x0;
    poly->y0 = y0;
    poly->y1 = y0;
    poly->x2 = x0;
    poly->x1 = x1;
    poly->y2 = y2;
    poly->x3 = x1;
    poly->y3 = y2;
    SetSemiTrans(poly, abe);
}
void brf_800DDDE8(Work *work, POLY_FT4 *poly, int x0, int y0, int x1, int y2, int abe)
{
    setPolyFT4(poly);
    setRGB0(poly, 0xFF, 0xD0, 0xD0);
    poly->x0 = x0;
    poly->y0 = y0;
    poly->y1 = y0;
    poly->x2 = x0;
    poly->x1 = x1;
    poly->y2 = y2;
    poly->x3 = x1;
    poly->y3 = y2;
    SetSemiTrans(poly, abe);
}
void brf_800DDE5C(Work *work, int tex_id, POLY_FT4 *poly, int x0, int y0, int x1, int y2, int abe, int orient, int use_dg)
{
    DG_TEX *tex;

    brf_800DDD78(work, poly, x0, y0, x1, y2, abe);
    if (!use_dg)
    {
        tex = brf_800CABF4(work, tex_id);
    }
    else
    {
        tex = DG_GetTexture(tex_id);
    }

    switch (orient)
    {
    case 0:
        {
            int u = tex->off_x, w = tex->w, v = tex->off_y, h = tex->h;
            poly->u0 = u;
            poly->v0 = v;
            poly->u1 = u + w + 1;
            poly->v1 = v;
            poly->u2 = u;
            poly->v2 = v + h + 1;
            poly->u3 = u + w + 1;
            poly->v3 = v + h + 1;
        }
        break;
    case 1:
        {
            int u = tex->off_x, w = tex->w, v = tex->off_y, h = tex->h;
            poly->u0 = u;
            poly->v0 = v;
            poly->u1 = u + w + 1;
            poly->v1 = v;
            poly->u2 = u;
            poly->v2 = v + h;
            poly->u3 = u + w + 1;
            poly->v3 = v + h;
        }
        break;
    case 2:
        {
            int u = tex->off_x, w = tex->w, v = tex->off_y, h = tex->h;
            poly->u0 = u;
            poly->v0 = v;
            poly->u1 = u + w;
            poly->v1 = v;
            poly->u2 = u;
            poly->v2 = v + h + 1;
            poly->u3 = u + w;
            poly->v3 = v + h + 1;
        }
        break;
    default:
        return;
    }

    poly->tpage = tex->tpage;
    poly->clut = tex->clut;
}
void brf_800DE004(Work *work, int tex_id, POLY_FT4 *poly, int x0, int y0, int x1, int y2, int abe, int div)
{
    DG_TEX *tex;
    int     u, v, w, h;
    int     unused[2];

    (void)unused;
    brf_800DDD78(work, poly, x0, y0, x1, y2, abe);
    tex = DG_GetTexture(tex_id);
    w = (tex->w + 1) / div;
    v = u = tex->off_y;
    h = tex->h + 1;
    u = tex->off_x;
    poly->v0 = v;
    poly->v1 = v;
    poly->v2 = v + h;
    poly->v3 = v + h;
    poly->u0 = u;
    poly->u2 = u;
    poly->u1 = u + w;
    poly->u3 = u + w;
    poly->tpage = tex->tpage;
    poly->clut = tex->clut;
}
void brf_800DE0F4(Work *work, unsigned char c, POLY_FT4 *poly, int x0, int y0, int x1, int y2, int abe, int slot)
{
    DG_TEX *tex;
    int     idx;
    int     u, v, w, h;
    int     u0, u1;

    idx = brf_800CD734(c);
    tex = brf_800CD7DC(work, c);
    if (c == ' ')
    {
        work->glyph_flags[slot] = 0;
    }
    else
    {
        work->glyph_flags[slot] = 1;
    }
    brf_800DDDE8(work, poly, x0, y0, x1, y2, abe);
    w = tex->w + 1;
    v = tex->off_y;
    h = tex->h + 1;
    u = tex->off_x;
    poly->v0 = v;
    poly->v1 = v;
    poly->v2 = v + h;
    poly->v3 = v + h;
    u0 = u + w * idx / 27;
    u1 = u + w * (idx + 1) / 27;
    poly->u0 = u0;
    poly->u1 = u1;
    poly->u2 = u0;
    poly->u3 = u1;
    poly->tpage = tex->tpage;
    poly->clut = tex->clut;
}
void brf_800DE270(Work *work, POLY_F4 *poly, int x0, int y0, int x1, int y2, int abe, int gray)
{
    setPolyF4(poly);
    poly->x0 = x0;
    poly->y0 = y0;
    poly->y1 = y0;
    poly->x2 = x0;
    setRGB0(poly, gray, gray, gray);
    poly->x1 = x1;
    poly->y2 = y2;
    poly->x3 = x1;
    poly->y3 = y2;
    SetSemiTrans(poly, abe);
}
const char brf_dword_800E2408[12] = "colorbar";
const char brf_dword_800E2414[12] = "scanline";
const char brf_dword_800E2420[8] = "play";
const char brf_dword_800E2428[8] = "camera";
const char brf_dword_800E2430[4] = "x";
const char brf_dword_800E2434[4] = "dot";
const char brf_dword_800E2438[4] = "y";
const char brf_dword_800E243C[4] = "z";
const char brf_dword_800E2440[8] = "b_line1";
const char brf_dword_800E2448[12] = "a_back_d";
const char brf_dword_800E2454[16] = "b_face_angry_u";
const char brf_dword_800E2464[24] = "liquid_simon_waku";

void brf_800DE2E0(Work *work)
{
    int i;
    int j;
    int no;
    POLY_FT4 *p0, *p1, *poly;
    POLY_F4 *flat;

    no = work->index;
    work->prim_24 = GM_MakePrim(0x812, 2, 0, 0);
    work->small_prim = GM_MakePrim(0x812, 15, 0, 0);
    work->f4_prim = GM_MakePrim(0x80E, 5, 0, 0);
    work->main_prim = GM_MakePrim(0x812, brf_poly_counts[no], 0, 0);
    work->sub_prim = GM_MakePrim(0x812, 200, 0, 0);
    p0 = (POLY_FT4 *)work->prim_24->packs[0];
    p1 = (POLY_FT4 *)work->prim_24->packs[1];
    j = 0;
    brf_800DDE5C(work, GV_StrCode(brf_dword_800E2408), p0, -127, -104, 127, 88, 0, 1, 1);
    p0++;
    brf_800DDE5C(work, GV_StrCode(brf_dword_800E2408), p1, -127, -104, 127, 88, 0, 1, 1);
    setRGB0(p1, 120, 120, 120);
    p1++;
    work->prim_24_flags[j++] = 6;
    brf_800DDE5C(work, GV_StrCode(brf_dword_800E2414), p0, -160, -104, 160, 88, 1, 2, 1);
    setRGB0(p0, 64, 64, 64);
    brf_800DDE5C(work, GV_StrCode(brf_dword_800E2414), p1, -160, -104, 160, 88, 1, 2, 1);
    setRGB0(p1, 48, 48, 48);
    work->prim_24_flags[j] = 4;
    flat = work->f4_polys;
    i = 0;
    brf_800DE270(work, flat, -160, -112, -127, 112, 0, 0);
    flat++;
    work->f4_flags[i++] = 4;
    brf_800DE270(work, flat, 127, -112, 160, 112, 0, 0);
    flat++;
    work->f4_flags[i++] = 4;
    brf_800DE270(work, flat, -127, 73, 127, 112, 0, 0);
    flat++;
    work->f4_flags[i++] = 4;
    brf_800DE270(work, flat, -127, -112, 127, -104, 0, 0);
    flat++;
    work->f4_flags[i++] = 4;
    brf_800DE270(work, flat, -160, -112, 160, 112, 0, 0);
    setRGB0(flat, 59, 46, 52);
    work->f4_flags[i] = 0;
    i = 0;
    poly = &work->small_polys[i];
    brf_800DDE5C(work, GV_StrCode(brf_dword_800E2420), poly, -140, -80, -104, -70, 1, 0, 1);
    setRGB0(poly, 255, 208, 208);
    work->small_flags[i++] = 2;
    poly = &work->small_polys[i];
    brf_800DDE5C(work, GV_StrCode(brf_dword_800E2428), poly, -150, -80, -94, -69, 1, 0, 1);
    setRGB0(poly, 255, 208, 208);
    work->small_flags[i++] = 0;
    poly = &work->small_polys[i];
    brf_800DE004(work, GV_StrCode("abc"), poly, -94, -80, -86, -69, 1, 3);
    setRGB0(poly, 255, 208, 208);
    work->small_flags[i++] = 0;
    poly = &work->small_polys[i];
    brf_800DDE5C(work, GV_StrCode(brf_dword_800E2430), poly, -150, -65, -142, -54, 1, 0, 1);
    setRGB0(poly, 255, 208, 208);
    work->small_flags[i++] = 0;
    poly = &work->small_polys[i];
    brf_800DDE5C(work, GV_StrCode(brf_dword_800E2434), poly, -142, -65, -134, -54, 1, 0, 1);
    setRGB0(poly, 255, 208, 208);
    work->small_flags[i++] = 0;
    poly = &work->small_polys[i];
    brf_800DE004(work, GV_StrCode(brf_dword_800E1D5C), poly, -134, -65, -126, -54, 1, 10);
    setRGB0(poly, 255, 208, 208);
    work->small_flags[i++] = 0;
    poly = &work->small_polys[i];
    brf_800DE004(work, GV_StrCode(brf_dword_800E1D5C), poly, -126, -65, -118, -54, 1, 10);
    setRGB0(poly, 255, 208, 208);
    work->small_flags[i++] = 0;
    poly = &work->small_polys[i];
    brf_800DDE5C(work, GV_StrCode(brf_dword_800E2438), poly, -113, -65, -105, -54, 1, 0, 1);
    setRGB0(poly, 255, 208, 208);
    work->small_flags[i++] = 0;
    poly = &work->small_polys[i];
    brf_800DDE5C(work, GV_StrCode(brf_dword_800E2434), poly, -105, -65, -97, -54, 1, 0, 1);
    setRGB0(poly, 255, 208, 208);
    work->small_flags[i++] = 0;
    poly = &work->small_polys[i];
    brf_800DE004(work, GV_StrCode(brf_dword_800E1D5C), poly, -97, -65, -89, -54, 1, 10);
    setRGB0(poly, 255, 208, 208);
    poly++;
    work->small_flags[i++] = 0;
    brf_800DE004(work, GV_StrCode(brf_dword_800E1D5C), poly, -89, -65, -81, -54, 1, 10);
    setRGB0(poly, 255, 208, 208);
    work->small_flags[i++] = 0;
    poly = &work->small_polys[i];
    brf_800DDE5C(work, GV_StrCode(brf_dword_800E243C), poly, -76, -65, -68, -54, 1, 0, 1);
    setRGB0(poly, 255, 208, 208);
    work->small_flags[i++] = 0;
    poly = &work->small_polys[i];
    brf_800DDE5C(work, GV_StrCode(brf_dword_800E2434), poly, -68, -65, -60, -54, 1, 0, 1);
    setRGB0(poly, 255, 208, 208);
    work->small_flags[i++] = 0;
    poly = &work->small_polys[i];
    brf_800DE004(work, GV_StrCode(brf_dword_800E1D5C), poly, -60, -65, -52, -54, 1, 10);
    setRGB0(poly, 255, 208, 208);
    work->small_flags[i++] = 0;
    poly = &work->small_polys[i];
    brf_800DE004(work, GV_StrCode(brf_dword_800E1D5C), poly, -52, -65, -44, -54, 1, 10);
    setRGB0(poly, 255, 208, 208);
    work->small_flags[i++] = 0;
    poly = work->sub_polys;
    for (i = 0; i < 200; i++)
    {
        brf_800DDE5C(work, GV_StrCode(brf_dword_800E2440), poly, i - 160, i, i, i + 1, 1, 1, 1);
        poly++;
        work->sub_flags[i] = 0;
    }
}
void brf_800DECF8(Work *work, int page)
{
    POLY_FT4 *poly;
    BrfLayout *desc;
    int idx, i, len, row, k;
    int type, x0, y0, x1, y2, abe, tex;

    poly = work->polys;
    for (idx = 0; idx < brf_poly_counts[page]; idx++)
    {
        desc = &brf_layouts[page][idx];
        type = desc->type;
        x0 = desc->x0;
        y0 = desc->y0;
        x1 = desc->x1;
        y2 = desc->y1;
        abe = desc->flag;
        tex = desc->tex_id;
        switch (type)
        {
        case 1:
            brf_800DDE5C(work, tex, poly, x0, y0, x1, y2, abe, 0, 0);
            break;
        case 2:
            brf_800DDD78(work, poly, x0, y0, x1, y2, abe);
            break;
        case 3:
            brf_800DDE5C(work, tex, poly, x0, y0, x1, y2, abe, 1, 0);
            break;
        case 4:
            row = 0;
            len = brf_800C4CFC[row].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4CFC[row].text[i], poly,
                    i * 8 + 33, 40, (i + 1) * 8 + 33, 51, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            row++;
            len = brf_800C4CFC[row].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4CFC[row].text[i], poly,
                    i * 8 + 29, 54, (i + 1) * 8 + 29, 65, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            row++;
            for (k = 0; k < 38; k++, row++)
            {
                len = brf_800C4CFC[row].len;
                for (i = 0; i < len; i++)
                {
                    brf_800DE0F4(work, brf_800C4CFC[row].text[i], poly,
                        i * 8 - 150, 20, (i + 1) * 8 - 150, 31, 1, idx);
                    poly++;
                    work->poly_flags[idx] = 0;
                    idx++;
                }
            }
            break;
        case 5:
            row = 0;
            len = brf_800C4E3C[row].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4E3C[row].text[i], poly,
                    i * 8 - 85, 40, (i + 1) * 8 - 85, 51, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            row++;
            len = brf_800C4E3C[row].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4E3C[row].text[i], poly,
                    i * 8 - 109, 54, (i + 1) * 8 - 109, 65, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            row++;
            for (k = 0; k < 14; k++, row++)
            {
                len = brf_800C4E3C[row].len;
                for (i = 0; i < len; i++)
                {
                    brf_800DE0F4(work, brf_800C4E3C[row].text[i], poly,
                        i * 8 - 56, 20, (i + 1) * 8 - 56, 31, 1, idx);
                    poly++;
                    work->poly_flags[idx] = 0;
                    idx++;
                }
            }
            break;
        case 6:
            len = brf_800C4EBC[0].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4EBC[0].text[i], poly,
                    i * 8 + 17, 40, (i + 1) * 8 + 17, 51, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            len = brf_800C4EBC[1].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4EBC[1].text[i], poly,
                    i * 8 + 45, 54, (i + 1) * 8 + 45, 65, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            len = brf_800C4EBC[2].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4EBC[2].text[i], poly,
                    i * 8 - 113, 40, (i + 1) * 8 - 113, 51, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            tex = GV_StrCode("a_back_u");
            brf_800DDE5C(work, tex, poly, -127, -104, 127, 0, 0, 0, 0);
            poly++;
            work->poly_flags[idx] = 0;
            idx++;
            tex = GV_StrCode(brf_dword_800E2448);
            brf_800DDE5C(work, tex, poly, -127, -104, 127, 0, 0, 0, 0);
            work->poly_flags[idx] = 0;
            break;
        case 7:
            row = 0;
            len = brf_800C4ED4[row].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4ED4[row].text[i], poly,
                    i * 8 + 33, 55, (i + 1) * 8 + 33, 66, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            break;
        case 8:
            row = 0;
            len = brf_800C4EDC[row].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4EDC[row].text[i], poly,
                    i * 8 - 89, 34, (i + 1) * 8 - 89, 45, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            row++;
            len = brf_800C4EDC[row].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4EDC[row].text[i], poly,
                    i * 8 - 89, 49, (i + 1) * 8 - 89, 60, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            row++;
            len = brf_800C4EDC[row].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4EDC[row].text[i], poly,
                    i * 8 - 33, 34, (i + 1) * 8 - 33, 45, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            row++;
            len = brf_800C4EDC[row].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4EDC[row].text[i], poly,
                    i * 8 + 53, 34, (i + 1) * 8 + 53, 45, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            row++;
            len = brf_800C4EDC[row].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4EDC[row].text[i], poly,
                    i * 8 + 45, 49, (i + 1) * 8 + 45, 60, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            row++;
            len = brf_800C4EDC[row].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4EDC[row].text[i], poly,
                    i * 8 - 21, 34, (i + 1) * 8 - 21, 45, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            row++;
            len = brf_800C4EDC[row].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4EDC[row].text[i], poly,
                    i * 8 - 97, 34, (i + 1) * 8 - 97, 45, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            row++;
            len = brf_800C4EDC[row].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4EDC[row].text[i], poly,
                    i * 8 - 89, 49, (i + 1) * 8 - 89, 60, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            tex = GV_StrCode(brf_dword_800E2454);
            brf_800DDE5C(work, tex, poly, -127, -104, 127, 0, 0, 0, 0);
            poly++;
            work->poly_flags[idx] = 0;
            idx++;
            break;
        case 9:
            tex = GV_StrCode(brf_dword_800E2464);
            brf_800DDE5C(work, tex, poly, 18, 27, 54, 70, 1, 0, 0);
            poly++;
            work->poly_flags[idx] = 0;
            idx++;
            tex = GV_StrCode(brf_dword_800E2464);
            brf_800DDE5C(work, tex, poly, 76, 27, 112, 70, 1, 0, 0);
            poly++;
            work->poly_flags[idx] = 0;
            idx++;
            tex = GV_StrCode(brf_dword_800E1DF0);
            brf_800DDE5C(work, tex, poly, -127, -104, 127, 0, 1, 0, 0);
            poly++;
            work->poly_flags[idx] = 0;
            idx++;
            tex = GV_StrCode(brf_dword_800E1DE4);
            brf_800DDE5C(work, tex, poly, -127, 0, 127, 88, 1, 0, 0);
            poly++;
            work->poly_flags[idx] = 0;
            idx++;
            row = 0;
            len = brf_800C4F1C[row].len;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_800C4F1C[row].text[i], poly,
                    i * 8 - 113, 54, (i + 1) * 8 - 113, 65, 1, idx);
                poly++;
                work->poly_flags[idx] = 0;
                idx++;
            }
            row++;
            for (k = 0; k < 34; k++, row++)
            {
                len = brf_800C4F1C[row].len;
                for (i = 0; i < len; i++)
                {
                    brf_800DE0F4(work, brf_800C4F1C[row].text[i], poly,
                        i * 8 - 60, 10, (i + 1) * 8 - 60, 21, 1, idx);
                    poly++;
                    work->poly_flags[idx] = 0;
                    idx++;
                }
            }
            break;
        }
        poly++;
        work->poly_flags[idx] = 0;
    }
    work->scene = brf_timelines[work->index][0].scene;
    work->key_time = brf_timelines[work->index][1].time;
    work->key_scene = brf_timelines[work->index][1].scene;
    work->key_index = 2;
}

void brf_800DE2E0(Work *work);
void brf_800DECF8(Work *work, int a1);

int brf_800DFCF8(Work *work, int map, int n_textures, int *tex_ids, DG_TEX *textures, int index, int arg6,
                 int n_images, int *image_ids, DG_IMAGE **images) // GetResources
{
    work->n_textures = n_textures;
    work->tex_ids = tex_ids;
    work->pad = &GV_PadData[2];
    work->map = map;
    work->time = 0;
    work->scene_changed = 0;
    work->zoom_count = 0;
    work->field_ADB8 = 100;
    work->no_skip = 0;
    GM_CurrentMap = map;
    work->index = index;
    work->textures = textures;
    work->n_images = n_images;
    work->image_ids = image_ids;
    work->images = images;
    brf_800DE2E0(work);
    brf_800DECF8(work, index);
    return 0;
}


void *NewBriefingGraph(int map, int n_textures, int *tex_ids, DG_TEX *textures, int index, int arg5, int n_images,
                       int *image_ids, DG_IMAGE **images)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_USER, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(work, brf_800DDC40, brf_800DDCA8, "b_graph.c");
        if (brf_800DFCF8(work, map, n_textures, tex_ids, textures, index, arg5, n_images, image_ids, images) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }
    return (void *)work;
}
