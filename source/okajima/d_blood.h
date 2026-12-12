#ifndef __MGS_OKAJIMA_D_BLOOD_H__
#define __MGS_OKAJIMA_D_BLOOD_H__

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"       // for CONTROL, OBJECT

/* d_blood.c */
void *NewKetchap(CONTROL *root_ctrl, OBJECT *root_obj, int unit);

/* d_bloodr.c */
void *NewKetchap_r(int map);

/* d_bloods.c */
void *NewKetchap_s(SVECTOR *pos, int type, int size, int speed);

#endif // __MGS_OKAJIMA_D_BLOOD_H__
