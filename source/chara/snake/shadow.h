#ifndef __MGS_CHARA_SHADOW_H__
#define __MGS_CHARA_SHADOW_H__

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"       // for CONTROL, OBJECT

void *NewHumanShadow(CONTROL *root_ctrl, OBJECT *root_obj, SVECTOR units);
void *NewHumanShadow2(CONTROL *root_ctrl, OBJECT *root_obj, SVECTOR units, int **enabled);

#endif // __MGS_CHARA_SHADOW_H__
