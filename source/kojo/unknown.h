#ifndef _INC_UNKNOWN
#define _INC_UNKNOWN

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

/******************************************************************************
 * included
 */

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "libdg/libdg.h"    // for VECTOREX

/******************************************************************************
 * definitions and typedefs and structures
 */

typedef struct tagRAY
{
    VECTOREX pos;
    VECTOREX dir;
} RAY, *PRAY, *LPRAY;

/******************************************************************************
 * prototypes
 */

/* unknown1.c */
void CreateRay(RAY *ray, VECTOR *from, VECTOR *to);
void CreateCullPlane(VECTOR *plane, VECTOR *a, VECTOR *b, VECTOR *c);
VECTOR *PlaneTest(VECTOR *res, RAY *ray, VECTOR *plane);

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif  /* _INC_UNKNOWN */
