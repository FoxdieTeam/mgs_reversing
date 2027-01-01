#ifndef _LIQUID_H_
#define _LIQUID_H_

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "mgstype.h"
#include "libgv.h"
#include "game.h"

struct _Work;
typedef void (*LiquidActionFunc)(struct _Work *, int);
typedef void (*LiquidThinkFunc)(struct _Work *);

typedef struct _Work
{
    GV_ACT           actor;
    CONTROL          control;
    OBJECT           body;
    OBJECT           weapon;
    MOTION_CONTROL   m_ctrl;
    MOTION_SEGMENT   m_segs1[17];
    MOTION_SEGMENT   m_segs2[17];
    SVECTOR          rots[16];
    SVECTOR          adjust[16];
    MATRIX           light[2];
    TARGET          *target;
    TARGET          *target2;
    TARGET           field_8C4;
    int              field_90C;
    int              field_910;
    int              field_914; /* climb area */
    int              field_918;
    int              pad_91C;
    SVECTOR          field_920;
    TARGET          *field_928;
    LiquidActionFunc field_92C;
    LiquidActionFunc field_930;
    int              field_934;
    int              field_938;
    int              field_93C; /* action index */
    int              field_940;
    int              field_944;
    int              field_948;
    HOMING          *hom;
    int              field_950;
    int              field_954;
    int              field_958;
    int              field_95C;
    int              field_960;
    int              field_964;
    int              field_968;
    int              field_96C;
    SVECTOR          field_970;
    int              field_978;
    int              field_97C;
    int              field_980;
    int              field_984;
    int              field_988;
    int              pad_98C;
    SVECTOR         *field_990;
    int              field_994;
    int              field_998;
    int              field_99C;
    int              field_9A0;
    int              field_9A4;
    int              field_9A8;
    int              field_9AC;
    int              field_9B0;
    int              pad_9B4;
    int              field_9B8;
    short            field_9BC;
    short            field_9BE;
    LiquidThinkFunc  field_9C0[8];
    int              field_9E0;
    int              field_9E4;
    int              field_9E8;
    int              sound[19];
    GV_ACT          *shadow;
    unsigned char    dmg_y[3];
    unsigned char    dmg_z[5];
    SVECTOR          field_A44;
} Work;

void  s18a_liquid_800C5200(int mode);
void  s18a_l_action_800CC2A0(Work *work);
int   s18a_l_think_800CC660(Work *work, int index);
int   s18a_l_think_800CC6A8(Work *work, LiquidThinkFunc func);
void  s18a_l_think_800CC7BC(Work *work);
void *NewLensFlare(MATRIX *world, int time);

#endif
