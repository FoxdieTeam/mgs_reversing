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
#include "libhzd/libhzd.h"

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
void GetHazard2(HZD_VEC *pOut, HZD_VEC *pOut2, MATRIX *pTransform, SVECTOR *pMin, SVECTOR *pMax);
void sub_8007EF34(SVECTOR *pOutVec1, SVECTOR *pOutVec2, MATRIX *pInMtx);

void CreateRay(RAY *ray, VECTOR *from, VECTOR *to);
void CreateCullPlane(VECTOR *plane, VECTOR *a, VECTOR *b, VECTOR *c);
VECTOR *PlaneTest(VECTOR *res, RAY *ray, VECTOR *plane);

/* unknown2.c */
void sub_8007F3F8(HZD_SEG *pIn, HZD_FLR *pOut, MATRIX *pTransform, SVECTOR *pMin, SVECTOR *pMax);

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif  /* _INC_UNKNOWN */
