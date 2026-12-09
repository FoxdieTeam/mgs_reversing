#ifndef __MGS_OKAJIMA_RED_ALRT_H__
#define __MGS_OKAJIMA_RED_ALRT_H__

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

void *NewRedAlert(int name, int where, int argc, char **argv);
void *NewEnvironmentLight(int name, int length, SVECTOR *color1, SVECTOR *color2, int arg4, int arg5);
void NewEnvironmentLight2(void);

#endif // __MGS_OKAJIMA_RED_ALRT_H__
