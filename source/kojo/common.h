#ifndef _INC_COMMON
#define _INC_COMMON

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

/******************************************************************************
 * included
 */

#include <stddef.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "mgstype.h"
#include "libdg.h"      // for VECTOREX
#include "libhzd.h"

#include "define.h"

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

/* common.c */
extern void InitChain(void* lpAddress);
extern void NextChain(void* lpManeger, void* lpChain);
extern void DeleteChain(void* lpManeger, void* lpDelete);

#ifdef PAL
extern void GetHazard(
    HZD_SEG* lpSegment,
    HZD_FLR* lpFloor,
    MATRIX*  lpWorld,
    const SVECTOR* lpsvectBoundMin,
    const SVECTOR* lpsvectBoundMax);
#else
extern void GetHazard(
    HZD_SEG* lpSegment,
    HZD_FLR* lpFloor,
    MATRIX*  lpWorld,
    SVECTOR* lpsvectBoundMin,
    SVECTOR* lpsvectBoundMax);
#endif

extern void GetMatrix(
    SVECTOR* lpsvectPos,
    SVECTOR* lpsvectRot,
    MATRIX*  lpWorld);

#ifdef PAL
extern void CreateRay(
    LPRAY   lpRay,
    const VECTOR* lpvectFrom,
    const VECTOR* lpvectTo);
#else
extern void CreateRay(
    LPRAY   lpRay,
    VECTOR* lpvectFrom,
    VECTOR* lpvectTo);
#endif

#ifdef PAL
extern void CreateCullPlane(
    VECTOR* lpvectPlane,
    const VECTOR* lpvect1,
    const VECTOR* lpvect2,
    const VECTOR* lpvect3);
#else
extern void CreateCullPlane(
    VECTOR* lpvectPlane,
    VECTOR* lpvect1,
    VECTOR* lpvect2,
    VECTOR* lpvect3);
#endif

#ifdef PAL
extern VECTOR* PlaneTest(
    VECTOR* lpvectRes,
    const RAY* lpRay,
    const VECTOR* lpvectPlane);
#else
extern VECTOR* PlaneTest(
    VECTOR* lpvectRes,
    LPRAY   lpRay,
    VECTOR* lpvectPlane);
#endif

#ifdef PAL
extern void GetHazard2(
    HZD_SEG* lpSegment,
    HZD_FLR* lpFloor,
    MATRIX*  lpWorld,
    const SVECTOR* lpsvectBoundMin,
    const SVECTOR* lpsvectBoundMax);
#else
extern void GetHazard2(
    HZD_SEG* lpSegment,
    HZD_FLR* lpFloor,
    MATRIX*  lpWorld,
    SVECTOR* lpsvectBoundMin,
    SVECTOR* lpsvectBoundMax);
#endif

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif  /* _INC_COMMON */
