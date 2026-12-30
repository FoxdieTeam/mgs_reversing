#ifndef __MGS_BULLET_BAKUDAN_H__
#define __MGS_BULLET_BAKUDAN_H__

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "libgv.h"      // for GV_ACT, GV_PAD
#include "game.h"       // for CONTROL, OBJECT_NO_ROTS

// C4 bomb (armed)

typedef struct BakudanWork
{
    GV_ACT         actor;
    CONTROL        control;
    OBJECT_NO_ROTS kmd;
    MATRIX         light_mtx[2];
    MATRIX        *transform;              // transform matrix (assigned if the c4 is placed on a moving target)
    SVECTOR       *position;               // position (assigned if the c4 is placed on a moving target)
    int            detonator_btn_pressed;  // 1 if the detonator button is pressed, 0 otherwise
    int            detonator_frames_count; // number of actor actions to wait before detonate
    GV_PAD        *active_pad;             // pointer to the currently active gamepad
    int            c4_index;               // the index in the GM_C4Datas array
    int            map_index;              // the current map where the c4 is placed
} BakudanWork;

#define GM_C4_MAX 16
extern int GM_N_C4Bombs;
#ifndef __BULLET_BAKUDAN_C__
extern HITTABLE GM_C4Datas[GM_C4_MAX];
#endif

#ifndef __SNAKE18_HACK__
void *NewBakudan(MATRIX *world, SVECTOR *pos, int attached, int side, void *data);
#endif

#endif // __MGS_BULLET_BAKUDAN_H__
