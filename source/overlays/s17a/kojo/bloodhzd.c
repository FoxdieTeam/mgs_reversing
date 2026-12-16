/*
 * s17a_800D6480.c
 *
 * MGS Integral - stage 17a (REX hangar / snowfield)
 *
 * This translation unit covers the retail .text range 0x800D6480..0x800D7534,
 * which is the concatenation of two kojo modules:
 *
 *   mgrexlzr.c  -0x800D6480..0x800D6A48  DEMO_METALGEARLASER (0x0020)
 *   bloodhzd.c  -0x800D6A4C..0x800D7534  DEMO_BLOODHAZARD    (0x0047)
 *
 * Verified against build/canonical_targets/s17a.bin (base 0x800C3208):
 *   800D6480 NewMetalGearLaser      1070 - 928 = 142 words
 *   800D6824 MgrexLzrAct_800D6824
 *   800D6A2C MgrexLzrDie_800D6A2C
 *   800D6A4C NewBloodHazard
 *   800D74C4 BloodHazardAct_800D74C4   (3 words)
 *   800D74D4 BloodHazardDie_800D74D4
 *
 * NOTE 1: the model definition used by the REX laser (s17a_800C365C) is
 * defined in s17a_800D6480.c.
 */

#include <string.h>
#include <stdlib.h>

#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

/* ------------------------------------------------------------------------- */
/*  Metal Gear REX laser (mgrexlzr.c)                                         */
/* ------------------------------------------------------------------------- */

typedef struct tagBLOODHZDACT
{
    GV_ACT   actor;             /* 0x000 */
    int      map;               /* 0x020 */
    DG_PRIM *prims[ 5 ];        /* 0x024 */
    SVECTOR  verts[ 20 ];       /* 0x038 */
} BLOODHZDACT, *PBLOODHZDACT, *LPBLOODHZDACT; /* 0x0D8 */

#define BLOODHZD_PACK0( lpAct ) \
    ( ( (POLY_FT4 *)( lpAct )->prims[ i ]->packs[ 0 ] ) + 0 )
#define BLOODHZD_PACK1( lpAct ) \
    ( ( (POLY_FT4 *)( lpAct )->prims[ i ]->packs[ 0 ] ) + 1 )

/* main exe helper: reads the matrix translation plus the "facing" angles */
extern void GetMatrix( SVECTOR *pos, SVECTOR *rot, MATRIX *mat );

void  s17a_800D6A4C( void );
void  s17a_800D74C4( LPBLOODHZDACT lpAct );
void  s17a_800D74D4( LPBLOODHZDACT lpAct );


const char s17a_aBloodhzd_800E5B38[] = "bloodhzd.c";
const char s17a_aChi01_800E5B44[]    = "chi_01";
const char s17a_aChi02_800E5B4C[]    = "chi_02";
const char s17a_aChi03_800E5B54[]    = "chi_03";
const char s17a_aChi04_800E5B5C[]    = "chi_04";
const char s17a_aChi05_800E5B64[]    = "chi_05";

#pragma INCLUDE_ASM("asm/overlays/s17a/s17a_800D6A4C.s")

void s17a_800D74C4( LPBLOODHZDACT lpAct )
{
    GM_CurrentMap = lpAct->map;
}

void s17a_800D74D4( LPBLOODHZDACT lpAct )
{
    DG_PRIM *prim;
    int      i;

    for ( i = 0; i < 5; i++ )
    {
        prim = lpAct->prims[ i ];
        if ( prim != NULL )
        {
            DG_DequeuePrim( prim );
            DG_FreePrim( prim );
        }
    }
}
