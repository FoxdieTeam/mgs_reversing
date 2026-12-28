#ifndef __MGS_TAKABE_UTIL_H__
#define __MGS_TAKABE_UTIL_H__

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

extern void Takabe_MatrixToRotateXYZNegated( MATRIX *in, SVECTOR *out );
extern void Takabe_MatrixToRotateXYZ( MATRIX *in, SVECTOR *out );
extern int  Takabe_ClampVector( SVECTOR *from, VECTOR *to, SVECTOR *out, int len );
extern void Takabe_TransRelativityVector( MATRIX *mat, SVECTOR *in, VECTOR *out );

#endif // __MGS_TAKABE_UTIL_H__
