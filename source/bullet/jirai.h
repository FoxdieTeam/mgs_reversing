#ifndef __MGS_BULLET_JIRAI_H__
#define __MGS_BULLET_JIRAI_H__

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "libgv.h"      // for GV_ACT
#include "libhzd.h"     // for HZD_FLR
#include "game.h"       // for CONTROL, OBJECT_NO_ROTS

// Claymore (armed)

typedef struct JiraiWork
{
    GV_ACT         actor;
    CONTROL        control;
    OBJECT_NO_ROTS body;
    MATRIX         light[2];
    TARGET        *target;
    SVECTOR        field_104_vec;
    short          field_10C;
    short          field_10E;
    int            field_110;
    int            field_114;
    int            field_118;
    int            field_11C;
    int            field_120;
    int            field_124;
    int            field_128;
    int            field_12C;
    int            field_130;
    long           field_134_gcl_arg;
    int            field_138_gcl;
    int            field_13C_idx;
    int            field_140;
    SVECTOR        field_144_vec;
    int            map;
    int            field_150;
#ifdef VRDISC
    int            field_154;
#endif
} JiraiWork;

#define GM_CLAYMORE_MAX 8
extern int GM_N_Claymores;
#ifndef __BULLET_JIRAI_C__
extern HITTABLE GM_ClayDatas[GM_CLAYMORE_MAX];
#endif

void *NewJirai(MATRIX *world, HZD_FLR *floor);
void *NewScenarioJirai(MATRIX *world, int map);

#endif // __MGS_BULLET_JIRAI_H__
