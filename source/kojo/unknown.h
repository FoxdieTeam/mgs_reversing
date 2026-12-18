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
#include "libdg.h"      // for VECTOREX
#include "libhzd.h"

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
void GetHazard(
    HZD_SEG* lpSegment,
    HZD_FLR* lpFloor,
    MATRIX*  lpWorld,
    SVECTOR* lpsvectBoundMin,
    SVECTOR* lpsvectBoundMax);

void GetMatrix(
    SVECTOR* lpsvectPos,
    SVECTOR* lpsvectRot,
    MATRIX*  lpWorld);

void CreateRay(
    LPRAY   lpRay,
    VECTOR* lpvectFrom,
    VECTOR* lpvectTo);

void CreateCullPlane(
    VECTOR* lpvectPlane,
    VECTOR* lpvect1,
    VECTOR* lpvect2,
    VECTOR* lpvect3);

VECTOR* PlaneTest(
    VECTOR* lpvectRes,
    LPRAY   lpRay,
    VECTOR* lpvectPlane);

/* unknown2.c */
void GetHazard2(
    HZD_SEG* lpSegment,
    HZD_FLR* lpFloor,
    MATRIX*  lpWorld,
    SVECTOR* lpsvectBoundMin,
    SVECTOR* lpsvectBoundMax);

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif  /* _INC_UNKNOWN */
