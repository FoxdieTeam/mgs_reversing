#ifndef __MGS_TAKABE_THING_H__
#define __MGS_TAKABE_THING_H__

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "libhzd.h"

/* GCL option utils */
extern int THING_Gcl_GetIntDefault( char param, int def );
extern int THING_Gcl_GetInt( char param );
extern u_short THING_Gcl_GetShortDefault( char param, u_short def );
extern u_short THING_Gcl_GetShort( char param );
extern void THING_Gcl_GetSVectorDefault( char param, short x, short y, short z, SVECTOR *vec );
extern void THING_Gcl_GetSVector( char param, SVECTOR *vec );

/* message utils */
extern int THING_Msg_CheckMessage( u_short name, int hash_count, u_short *hashes );
extern int THING_Msg_GetResult( void );
extern void THING_Msg_SendMessage( u_short address, u_short message );

/* hazard utils */
extern void THING_Hzd_800C45C4( HZD_SEG *seg, MATRIX *trans, SVECTOR *arg2, SVECTOR *arg3 );
extern void THING_Hzd_800C46D8( HZD_FLR *flr, SVECTOR *arg1, SVECTOR *arg2 );
// extern int THING_Hzd_800C4820( HZD_SEG *find, int count, HZD_SEG *segs );
// extern int THING_Hzd_800C4848( HZD_FLR *find, int count, HZD_FLR *flrs );
extern void THING_Hzd_800C4874( int n_segs, HZD_SEG *segs, int n_flrs, HZD_FLR *flrs );
extern void THING_Hzd_800C49AC( HZD_SEG *seg );

#endif // __MGS_TAKABE_THING_H__
