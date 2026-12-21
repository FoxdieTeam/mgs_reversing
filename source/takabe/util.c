#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

void Takabe_MatrixToRotateXYZNegated( MATRIX *in, SVECTOR *out )
{
    short x, z;

    x = -in->m[ 0 ][ 1 ];
    z = -in->m[ 2 ][ 1 ];

    if ( x == 0 && z == 0 )
    {
        out->vy = 0;
    }
    else
    {
        out->vy = ratan2( x, z ) & 4095;
    }

    out->vx = ratan2( in->m[ 1 ][ 1 ], SquareRoot0( x * x + z * z ) ) & 4095;
    out->vz = 0;
}

void Takabe_MatrixToRotateXYZ( MATRIX *in, SVECTOR *out )
{
    short x, z;

    x = in->m[ 0 ][ 1 ];
    z = in->m[ 2 ][ 1 ];

    if ( x == 0 && z == 0 )
    {
        out->vy = 0;
    }
    else
    {
        out->vy = ratan2( x, z ) & 4095;
    }

    out->vx = ratan2( SquareRoot0( x * x + z * z ), in->m[ 1 ][ 1 ] );
    out->vz = 0;
}

int Takabe_ClampVector( SVECTOR *from, VECTOR *to, SVECTOR *out, int len )
{
    VECTOR vec, diff;
    int clamped, coord, clamp, mul;

    clamped = 0;
    vec = *to;

    coord = vec.vx;
    if ( coord < -32752 )
    {
        clamp = -32752;
        vec.vx = clamp;

        mul = ( vec.vx - from->vx ) >> 4;
        coord = ( coord - from->vx ) >> 4;
        vec.vy = ( vec.vy - from->vy ) * mul / coord + from->vy;
        vec.vz = ( vec.vz - from->vz ) * mul / coord + from->vz;

        clamped = 1;
    }
    else if ( coord > 32751 )
    {
        clamp = 32751;
        vec.vx = clamp;

        mul = ( vec.vx - from->vx ) >> 4;
        coord = ( coord - from->vx ) >> 4;
        vec.vy = ( vec.vy - from->vy ) * mul / coord + from->vy;
        vec.vz = ( vec.vz - from->vz ) * mul / coord + from->vz;

        clamped = 1;
    }

    coord = vec.vy;
    if ( coord < -32752 )
    {
        clamp = -32752;
        vec.vy = clamp;

        mul = ( vec.vy - from->vy ) >> 4;
        coord = ( coord - from->vy ) >> 4;
        vec.vx = ( vec.vx - from->vx ) * mul / coord + from->vx;
        vec.vz = ( vec.vz - from->vz ) * mul / coord + from->vz;

        clamped = 1;
    }
    else if ( coord > 32751 )
    {
        clamp = 32751;
        vec.vy = clamp;

        mul = ( vec.vy - from->vy ) >> 4;
        coord = ( coord - from->vy ) >> 4;
        vec.vx = ( vec.vx - from->vx ) * mul / coord + from->vx;
        vec.vz = ( vec.vz - from->vz ) * mul / coord + from->vz;

        clamped = 1;
    }

    coord = vec.vz;
    if ( coord < -32752 )
    {
        clamp = -32752;
        vec.vz = clamp;

        mul = ( vec.vz - from->vz ) >> 4;
        coord = ( coord - from->vz ) >> 4;
        vec.vy = ( vec.vy - from->vy ) * mul / coord + from->vy;
        vec.vx = ( vec.vx - from->vx ) * mul / coord + from->vx;

        clamped = 1;
    }
    else if ( coord > 32751 )
    {
        clamp = 32751;
        vec.vz = clamp;

        mul = ( vec.vz - from->vz ) >> 4;
        coord = ( coord - from->vz ) >> 4;
        vec.vy = ( vec.vy - from->vy ) * mul / coord + from->vy;
        vec.vx = ( vec.vx - from->vx ) * mul / coord + from->vx;

        clamped = 1;
    }

    if ( clamped == 1 || len == -1 )
    {
        diff.vx = ( vec.vx - from->vx ) >> 4;
        diff.vy = ( vec.vy - from->vy ) >> 4;
        diff.vz = ( vec.vz - from->vz ) >> 4;

        Square0( &diff, &diff );
        len = SquareRoot0( diff.vx + diff.vy + diff.vz ) * 16;
    }

    out->vx = vec.vx;
    out->vy = vec.vy;
    out->vz = vec.vz;
    return len;
}

void Takabe_TransRelativityVector( MATRIX *mat, SVECTOR *in, VECTOR *out )
{
    MATRIX tr;
    VECTOR vec;

    tr.m[ 0 ][ 0 ] = mat->m[ 0 ][ 0 ];
    tr.m[ 0 ][ 1 ] = mat->m[ 1 ][ 0 ];
    tr.m[ 0 ][ 2 ] = mat->m[ 2 ][ 0 ];
    tr.m[ 1 ][ 0 ] = mat->m[ 0 ][ 1 ];
    tr.m[ 1 ][ 1 ] = mat->m[ 1 ][ 1 ];
    tr.m[ 1 ][ 2 ] = mat->m[ 2 ][ 1 ];
    tr.m[ 2 ][ 0 ] = mat->m[ 0 ][ 2 ];
    tr.m[ 2 ][ 1 ] = mat->m[ 1 ][ 2 ];
    tr.m[ 2 ][ 2 ] = mat->m[ 2 ][ 2 ];

    vec.vx = in->vx - mat->t[ 0 ];
    vec.vy = in->vy - mat->t[ 1 ];
    vec.vz = in->vz - mat->t[ 2 ];

    ApplyMatrixLV( &tr, &vec, out );
}
