#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

typedef struct tagBLOODHZDACT
{
    GV_ACT   actor;             /* 0x000 */
    int      map;               /* 0x020 */
    DG_PRIM *prims[ 5 ];        /* 0x024 */
    SVECTOR  verts[ 20 ];       /* 0x038 */
} BLOODHZDACT, *PBLOODHZDACT, *LPBLOODHZDACT; /* 0x0D8 */

#define PACK0( lpAct ) \
    ( ( (POLY_FT4 *)( lpAct )->prims[ i ]->packs[ 0 ] ) + 0 )
#define PACK1( lpAct ) \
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
    GM_SetCurrentMap( lpAct->map );
}

void s17a_800D74D4( LPBLOODHZDACT lpAct )
{
    int i;

    for ( i = 0; i < 5; i++ )
    {
        GM_FreePrim( lpAct->prims[ i ] );
    }
}
