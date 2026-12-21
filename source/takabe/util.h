#ifndef __MGS_TAKABE_UTIL_H__
#define __MGS_TAKABE_UTIL_H__

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "libhzd.h"

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

void Takabe_MatrixToRotateXYZNegated( MATRIX *in, SVECTOR *out );
void Takabe_MatrixToRotateXYZ( MATRIX *in, SVECTOR *out );
int Takabe_ClampVector( SVECTOR *from, VECTOR *to, SVECTOR *out, int len );
void Takabe_TransRelativityVector( MATRIX *mat, SVECTOR *in, VECTOR *out );

#endif // __MGS_TAKABE_UTIL_H__
