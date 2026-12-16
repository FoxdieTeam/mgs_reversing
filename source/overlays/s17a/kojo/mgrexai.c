/*---------------------------------------------------------------------------*/
/* Metal Gear REX hatch / gate actor -- mg_hatch.c tail block, stage s17a.
 *
 * Address range: 0x800E3BA8 .. 0x800E4B64 (the module itself ends at the SDK
 * tail 0x800E4B68).  Reconstructed from build/canonical_targets/s17a.bin
 * (image base 0x800C3208) and verified word for word with the PSYQ 4.4
 * toolchain (cpppsx -> cc1psx -O2 -G0 -> aspsx); link-time relocation fields
 * (jal targets, lui/addiu %hi/%lo pairs) compare by opcode + rs + rt only.
 */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libhzd/libhzd.h"
#include "game/game.h"

typedef struct tagMGREXACT
{
    /* 0x0000 */ GV_ACT   actor;
    /* 0x0020 */ CONTROL  control;
    /* 0x009C */ OBJECT   body[ 3 ];
    /* 0x0348 */ MATRIX   light;
    /* 0x0368 */ char     pad_0368[ 0x248 ];
    /* 0x05B0 */ int      field_05B0;
    /* 0x05B4 */ int      field_05B4;
    /* 0x05B8 */ char     pad_05B8[ 0x144 ];
    /* 0x06FC */ int      field_06FC;
    /* 0x0700 */ char     pad_0700[ 0x94 ];
    /* 0x0794 */ SVECTOR  field_0794;
    /* 0x079C */ char     pad_079C[ 0x440 ];
    /* 0x0BDC */ SVECTOR  field_0BDC;
    /* 0x0BE4 */ char     pad_0BE4[ 0x10 ];
    /* 0x0BF4 */ SVECTOR  field_0BF4;
    /* 0x0BFC */ char     pad_0BFC[ 0x10 ];
    /* 0x0C0C */ short    field_0C0C;
    /* 0x0C0E */ short    field_0C0E;
    /* 0x0C10 */ char     pad_0C10[ 0xB84 ];
    /* 0x1794 */ OBJECT   body3;
    /* 0x1878 */ char     pad_1878[ 0xD8 ];
    /* 0x1950 */ int      field_1950;
    /* 0x1954 */ char     pad_1954[ 0x18 ];
    /* 0x196C */ int      field_196C;
    /* 0x1970 */ char     pad_1970[ 0x10 ];
    /* 0x1980 */ int      field_1980;
    /* 0x1984 */ int      field_1984;
    /* 0x1988 */ int      field_1988;
    /* 0x198C */ SVECTOR  field_198C;
    /* 0x1994 */ SVECTOR  field_1994;
    /* 0x199C */ SVECTOR  field_199C;
    /* 0x19A4 */ short    field_19A4;
    /* 0x19A6 */ short    field_19A6;
    /* 0x19A8 */ short    field_19A8;
    /* 0x19AA */ short    pad_19AA;
    /* 0x19AC */ CONTROL  control4;
    /* 0x1A28 */ MATRIX  *field_1A28;
    /* 0x1A2C */ SVECTOR  field_1A2C;
    /* 0x1A34 */ int      field_1A34;
    /* 0x1A38 */ int      field_1A38;
    /* 0x1A3C */ int      field_1A3C;
    /* 0x1A40 */ int      field_1A40;
    /* 0x1A44 */ SVECTOR  field_1A44;
    /* 0x1A4C */ int      field_1A4C;
    /* 0x1A50 */ int      field_1A50;
    /* 0x1A54 */ int      field_1A54;
    /* 0x1A58 */ int      field_1A58;
    /* 0x1A5C */ int      field_1A5C;
    /* 0x1A60 */ char     pad_1A60[ 0x6C ];
    /* 0x1ACC */ int      field_1ACC;
} MGREXACT, *PMGREXACT, *LPMGREXACT;

/* Radar direction/distance pair passed to GM_ConfigControlRadarparam. */
typedef struct
{
    u_short pitch;
    u_short yaw;
    u_short pad;
    u_short range;
} RADAR_ANG;

typedef struct _MghSound
{
    char    pad_00[ 0xB8 ];
    u_short field_B8;
    u_short pad_BA;
    u_short field_BC;
    u_short pad_BE;
    u_short field_C0;
} MghSound;

SVECTOR s17a_800C56D4 = { 0, 0, 0, 0 };
SVECTOR s17a_800C56DC = { 0, 0, 0, 0 };
SVECTOR s17a_800C56E4[] = {
    { 16500, 0, 27000 }, { 16500, 0, 18000 }, { 16500, 0, 7500 },
    { 16500, 0, -1500 }, { 16500, 0, -12000 }, { 16500, 0, -21000 },
    { 9000, 0, -27000 }, { -9000, 0, -27000 },
    { -16500, 0, -21000 }, { -16500, 0, -12000 }, { -16500, 0, -1500 },
    { -16500, 0, 7500 }, { -16500, 0, 18000 }, { -16500, 0, 27000 },
};

void s17a_800E3BA8( LPMGREXACT work, int arg );
void s17a_800E3C7C( LPMGREXACT work );
void s17a_800E44C0( LPMGREXACT work );
void s17a_800E46F8( LPMGREXACT work );
void s17a_800E4A58( LPMGREXACT work, SVECTOR *pos );
int  s17a_800E4B0C( int now, int dest, int step );
int  s17a_800E2F68( HZD_HDL *hzd, SVECTOR *from, SVECTOR *to, int chk_flag, int seg_flag );
int  s17a_800DE900( SVECTOR *base, VECTOR *vec, SVECTOR *out, int len );
void s01a_800E2364( MATRIX *mat, SVECTOR *in, VECTOR *out );

/*---------------------------------------------------------------------------*/
void s17a_800E3BA8( LPMGREXACT work, int action )
{
    SVECTOR pos;
    int     se;
    int     act;

    if ( ( action == 2 ) && ( work->field_1980 != action ) &&
         ( work->field_196C >= 3 ) )
    {
        se = GV_RandU( 2 ) ? 0x80 : 0x81;
        pos.vx = ((MghSound *)work->body3.objs)->field_B8;
        pos.vy = ((MghSound *)work->body3.objs)->field_BC;
        pos.vz = ((MghSound *)work->body3.objs)->field_C0;
        GM_SeSetMode( &pos, se, 1 );
    }

    work->field_1980 = action;
    work->field_1984 = 0xFF;
    act = action;
    if ( work->field_1988 )
    {
        if ( work->field_1980 == 2 )
        {
            work->field_1980 = 1;
            work->field_1984 = 0xFF;
        }
    }
}

void s17a_800E3C7C( LPMGREXACT work )
{
    MATRIX   *m;
    DG_OBJ   *obj;
    MATRIX    mat;
    SVECTOR   pos;
    RADAR_ANG ang;
    VECTOR    sq;
    VECTOR    vec;
    SVECTOR   point;
    VECTOR    v1;
    VECTOR    v2;
    int       yaw;
    int       dist;
    int       d;
    int       sx;
    int       sy;
    int       sz;
    int       flag;
    int       base_yaw;
    int       dx;
    int       dy;
    int       dz;

    flag = 0;

    if ( work->field_1988 != 0 )
    {
        work->field_1988--;
        work->field_1980 = 1;
        work->field_1984 = 0xFF;
    }

    m = work->field_1A28;

    pos.vx = mat.t[ 0 ] = m->t[ 0 ];
    pos.vy = mat.t[ 1 ] = m->t[ 1 ];
    pos.vz = mat.t[ 2 ] = m->t[ 2 ];

    if ( work->field_196C < 3 )
    {
        RotMatrix_gte( &s17a_800C56D4, &mat );

        if ( GM_GameStatus & 1 )
        {
            work->field_1988 = 1;
        }
    }
    else
    {
        RotMatrix_gte( &s17a_800C56DC, &mat );

        if ( GM_GameStatus & 2 )
        {
            work->field_1988 = 0x5A;
        }
    }

    MulMatrix2( m, &mat );

    sx = mat.m[ 0 ][ 2 ];
    sy = mat.m[ 2 ][ 2 ];
    sz = mat.m[ 1 ][ 2 ];

    ang.yaw = ratan2( sx, sy );
    ang.pitch = ratan2( -sz, SquareRoot0( sx * sx + sy * sy ) );
    ang.range = 0x7530;

    if ( work->field_1988 == 0 )
    {
        int yaw0;
        int pitch0;
        int dist0;

        s01a_800E2364( &mat, &GM_PlayerControl->mov, &vec );

        vec.vx >>= 2;
        vec.vy >>= 2;
        vec.vz >>= 2;

        Square0( &vec, &sq );

        yaw0 = ratan2( vec.vx, vec.vz ) & 0xFFF;
        pitch0 = ratan2( -vec.vy, SquareRoot0( sq.vx + sq.vz ) ) & 0xFFF;
        dist0 = SquareRoot0( sq.vx + sq.vy + sq.vz ) * 4;

        if ( yaw0 >= 0x800 )
        {
            yaw0 -= 0x1000;
        }
        if ( pitch0 >= 0x800 )
        {
            pitch0 -= 0x1000;
        }

        work->field_1A5C = 0;

        if ( abs( yaw0 ) < work->field_05B0 / 2 &&
             abs( pitch0 ) < work->field_05B4 / 2 &&
             dist0 < 0x7530 )
        {
            if ( s17a_800E2F68( work->control.map->hzd, &pos, &GM_PlayerControl->mov, 0xF, 2 ) == 0 )
            {
                work->field_1A2C = GM_PlayerControl->mov;
                s17a_800E3BA8( work, 2 );
                flag = 1;
            }
            else if ( work->field_196C < 3 )
            {
                int t1, t2, t3;

                HZD_GetOnlinePoint( &point );

                t1 = ( GM_PlayerControl->mov.vx - point.vx ) >> 2;
                t2 = ( GM_PlayerControl->mov.vy - point.vy ) >> 2;
                t3 = ( GM_PlayerControl->mov.vz - point.vz ) >> 2;

                if ( t1 * t1 + t2 * t2 + t3 * t3 <= 0x022550 )
                {
                    work->field_1A2C = GM_PlayerControl->mov;
                    s17a_800E3BA8( work, 2 );
                    flag = 1;
                    work->field_1A5C = 1;
                }
            }
        }

        GM_ConfigControlAttribute( &work->control4, 5 );
        GM_ConfigControlRadarparam( &work->control4, ang.yaw, ang.range, (u_short)work->field_05B0, 0 );
        work->control4.mov = pos;
        work->control4.mov.vy = GM_PlayerControl->mov.vy;
    }
    else
    {
        GM_ConfigControlAttribute( &work->control4, 1 );
        GM_ConfigControlRadarparam( &work->control4, ang.yaw, 0x3E8, (u_short)work->field_05B0, 0 );
        work->control4.mov = pos;
        work->control4.mov.vy = GM_PlayerControl->mov.vy;
    }

    obj = &work->body[ 0 ].objs->objs[ 4 ];
    base_yaw = work->field_1A3C;

    v1.vx = ( work->field_1A2C.vx - obj->world.t[ 0 ] ) >> 2;
    v1.vy = ( work->field_1A2C.vy - obj->world.t[ 1 ] ) >> 2;
    v1.vz = ( work->field_1A2C.vz - obj->world.t[ 2 ] ) >> 2;

    Square0( &v1, &v2 );

    dist = SquareRoot0( v2.vx + v2.vz ) * 4;
    {
        int diff;

        diff = ratan2( v1.vx, v1.vz ) & 0xFFF;
        base_yaw = diff - base_yaw;
        diff = base_yaw & 0xFFF;
        if ( diff >= 0x800 )
        {
            diff -= 0x1000;
        }

        work->field_1A38 = diff;
        work->field_1A34 = dist;
    }

    switch ( work->field_1980 )
    {
    case 0:
        if ( work->field_1950 == 0 )
        {
            if ( ( work->field_1A4C & 0xFF ) > 0x80 )
            {
                d = work->field_1A3C + 0x12C;
            }
            else
            {
                d = work->field_1A3C - 0x12C;
            }
            work->field_1A44.vy = GV_NearSpeed( work->field_1A44.vy, d, 5 );

            {
                int lx, ly, lz;

                lx = ( work->field_1A2C.vx - pos.vx ) / 4;
                ly = ( work->field_1A2C.vy - pos.vy ) / 4;
                lz = ( work->field_1A2C.vz - pos.vz ) / 4;

                work->field_1A44.vx = ratan2( -ly, SquareRoot0( lx * lx + lz * lz ) );
            }
            work->field_1A44.vz = 0;

            if ( --work->field_1A4C > 0 )
            {
                break;
            }

            if ( work->field_1A50 == -1 )
            {
                s17a_800E4A58( work, &work->field_1A2C );
            }
            else
            {
                work->field_1A50 += work->field_1A54;

                if ( work->field_1A50 < 0 )
                {
                    work->field_1A50 = 0xD;
                }
                else if ( work->field_1A50 >= 0xE )
                {
                    work->field_1A50 = 0;
                }
            }

            work->field_1A2C = s17a_800C56E4[ work->field_1A50 ];
            work->field_1A4C = 0x100;
        }
        else
        {
            work->field_1A44.vy = *(u_short *)&work->field_1A3C;
        }
        break;

    case 1:
        if ( work->field_1950 == 0 )
        {
            if ( ( work->field_1A4C & 0xFF ) > 0x80 )
            {
                d = work->field_1A3C + 0x12C;
            }
            else
            {
                d = work->field_1A3C - 0x12C;
            }
            work->field_1A44.vy = GV_NearSpeed( work->field_1A44.vy, d, 5 );

            work->field_1A44.vx = 0x12C;

            if ( --work->field_1A4C <= 0 )
            {
                work->field_1A4C = 0xFF;
            }
        }
        else
        {
            work->field_1A44.vy = *(u_short *)&work->field_1A3C;
        }

        if ( --work->field_1984 < 0 )
        {
            work->field_1980 = 0;
            work->field_1984 = 0;
        }

        work->field_1A50 = -1;
        break;

    case 2:
        dx = ( work->field_1A2C.vx - pos.vx ) / 4;
        dy = ( work->field_1A2C.vy - pos.vy ) / 4;
        dz = ( work->field_1A2C.vz - pos.vz ) / 4;

        yaw = ratan2( dx, dz );
        work->field_1A44.vx = ratan2( -dy, SquareRoot0( dx * dx + dz * dz ) );
        work->field_1A44.vy = yaw;
        work->field_1A44.vz = 0;
        work->control4.radar_atr |= 0x1000;
        work->field_1A2C = GM_PlayerControl->mov;

        if ( flag == 0 )
        {
            work->field_1984 = work->field_1984 - 1;
        }

        if ( --work->field_1984 >= 0 )
        {
            work->field_1A50 = -1;
            break;
        }

        if ( work->field_06FC != 2 )
        {
            work->field_1A50 = -1;
            break;
        }

        s17a_800E3BA8( work, 1 );
        work->field_1A50 = -1;
        break;
    }

    s17a_800E46F8( work );
}

void s17a_800E44C0( LPMGREXACT work )
{
    MATRIX  mat;
    SVECTOR pos;
    SVECTOR rot;
    VECTOR  vec;
    int     d;
    int     ang;

    if ( work->field_0794.pad == 0 )
    {
        work->field_1994.vx = s17a_800E4B0C( work->field_1994.vx, work->field_0794.vx, 0x28 );
        work->field_1994.vy = s17a_800E4B0C( work->field_1994.vy, work->field_0794.vy, 0x28 );
        work->field_1994.vz = s17a_800E4B0C( work->field_1994.vz, work->field_0794.vz, 0x28 );
    }
    else
    {
        work->field_1994 = work->field_0794;
    }

    work->field_0BF4 = work->field_1994;
    work->field_0BF4.vx -= 0xAA;

    if ( work->field_196C < 3 )
    {
        work->field_0BDC = work->field_198C;
    }
    else
    {
        work->body3.rots[ 1 ].vx = work->field_198C.vx;
        work->body3.rots[ 1 ].vy = work->field_198C.vy;
    }

    work->field_0C0C = work->field_199C.vx;
    work->field_0C0E = work->field_199C.vy;

    if ( work->field_196C == 0 )
    {
        return;
    }

    DG_SetPos( &work->body[ 0 ].objs->objs[ 7 ].world );
    ReadRotMatrix( &mat );

    pos.vx = mat.t[ 0 ];
    pos.vy = mat.t[ 1 ];
    pos.vz = mat.t[ 2 ];

    rot = DG_ZeroVector;
    rot.vx = -0x12B4;
    rot.vz = 0x3363;

    ApplyRotMatrix( &rot, &vec );

    vec.vx += pos.vx;
    vec.vy += pos.vy;
    vec.vz += pos.vz;

    d = s17a_800DE900( &pos, &vec, &rot, 0x36B0 );
    ang = ratan2( SquareRoot0( 0x0A509849 - d * d ), d );

    work->field_19A4 = s17a_800E4B0C( work->field_19A4, -ang, 0x28 );
    work->field_19A6 = s17a_800E4B0C( work->field_19A6, -0xE4, 5 );
    work->field_19A8 = 0;
}

void s17a_800E46F8( LPMGREXACT work )
{
    MATRIX  mat;
    MATRIX  rot;
    VECTOR  vec;
    VECTOR  sq;
    MATRIX  ymat;
    int     yaw;
    int     pitch;
    int     sx;
    int     sy;
    int     sz;

    RotMatrixZYX_gte( &work->field_1A44, &rot );

    if ( work->field_196C < 3 )
    {
        mat = work->body[ 0 ].objs->objs[ 5 ].world;
    }
    else
    {
        mat = work->body3.objs->objs[ 0 ].world;
    }

    DG_TransposeMatrix( &mat, &mat );
    MulMatrix2( &mat, &rot );

    sx = rot.m[ 0 ][ 2 ];
    sy = rot.m[ 2 ][ 2 ];
    sz = rot.m[ 1 ][ 2 ];

    yaw = ratan2( sx, sy ) & 0xFFF;
    pitch = ratan2( -sz, SquareRoot0( sx * sx + sy * sy ) ) & 0xFFF;

    if ( pitch >= 0x801 )
    {
        pitch -= 0x1000;
    }
    if ( yaw >= 0x801 )
    {
        yaw -= 0x1000;
    }

    if ( yaw < -0x12C )
    {
        yaw = -0x12C;
    }
    else if ( yaw > 0x12C )
    {
        yaw = 0x12C;
    }

    if ( pitch < -0x12C )
    {
        pitch = -0x12C;
    }
    else if ( pitch > 0x12C )
    {
        pitch = 0x12C;
    }

    if ( work->field_198C.vy != yaw )
    {
        work->field_1ACC |= 4;
    }

    work->field_198C.vx = s17a_800E4B0C( work->field_198C.vx, pitch, 0x1E );
    work->field_198C.vy = s17a_800E4B0C( work->field_198C.vy, yaw, 0x1E );
    work->field_198C.vz = s17a_800E4B0C( work->field_198C.vz, 0, 0x1E );

    ymat = DG_ZeroMatrix;
    RotMatrixY( work->field_1A3C, &ymat );

    ymat.t[ 0 ] = work->body[ 0 ].objs->objs[ 1 ].world.t[ 0 ];
    ymat.t[ 1 ] = work->body[ 0 ].objs->objs[ 1 ].world.t[ 1 ];
    ymat.t[ 2 ] = work->body[ 0 ].objs->objs[ 1 ].world.t[ 2 ];

    s01a_800E2364( &ymat, &work->field_1A2C, &vec );

    Square0( &vec, &sq );

    yaw = ratan2( vec.vx, vec.vz ) & 0xFFF;
    pitch = ratan2( -vec.vy, SquareRoot0( sq.vx + sq.vz ) ) & 0xFFF;

    if ( pitch >= 0x801 )
    {
        pitch -= 0x1000;
    }
    if ( yaw >= 0x801 )
    {
        yaw -= 0x1000;
    }

    if ( yaw < -0x12C )
    {
        yaw = -0x12C;
    }
    else if ( yaw > 0x12C )
    {
        yaw = 0x12C;
    }

    if ( pitch < 0 )
    {
        pitch = 0;
    }
    else if ( pitch > 0x96 )
    {
        pitch = 0x96;
    }

    work->field_199C.vx = s17a_800E4B0C( work->field_199C.vx, pitch, 0x1E );
    work->field_199C.vy = s17a_800E4B0C( work->field_199C.vy, yaw, 0x1E );
}

void s17a_800E4A58( LPMGREXACT work, SVECTOR *pos )
{
    SVECTOR *tbl;
    int      idx;
    int      best;
    int      i;
    int      vx;
    int      vz;
    int      d;
    int      dist;
    int      dir;
    int      r;

    vx = pos->vx;
    vz = pos->vz;

    idx = 0;
    best = 0x7FFFFFFF;

    tbl = s17a_800C56E4;
    for ( i = 0; i < 0xE; i++, tbl++ )
    {
        d = ( vx - tbl->vx ) >> 2;
        dist = d * d;
        d = ( vz - tbl->vz ) >> 2;
        dist += d * d;

        if ( best >= dist )
        {
            best = dist;
            idx = i;
        }
    }

    work->field_1A50 = idx;

    r = GV_RandU( 2 ) & 1;
    dir = -1;
    if ( r )
    {
        dir = 1;
    }
    work->field_1A54 = dir;
}


int s17a_800E4B0C( int now, int dest, int step )
{
    int t;

    dest = ( dest - now ) & 0xFFF;
    if ( dest >= 0x800 )
    {
        dest -= 0x1000;
    }

    t = now + dest;
    if ( now < t )
    {
        now += step;
        if ( now >= t )
        {
            return t;
        }
    }
    else
    {
        now -= step;
        if ( now <= t )
        {
            return t;
        }
    }

    return now;
}
