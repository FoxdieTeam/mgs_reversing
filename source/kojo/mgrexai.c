/******************************************************************************
 * System   : METALGEAR^3 for PlayStation
 * Computer : PlayStation
 * OS       : PlayStation
 * Compiler : psyq
 * Module   : メタルギアREX
 */

/******************************************************************************
 * included
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "common.h"
#include "mgrex.h"

#include "takabe/util.h"

/******************************************************************************
 * definitions and typedefs and structures
 */

typedef struct
{
    u_short pitch;
    u_short yaw;
    u_short pad;
    u_short range;
} RADAR_ANG;

/******************************************************************************
 * locals
 */

static SVECTOR s17a_800C56D4 = {0, 0, 0};
static SVECTOR s17a_800C56DC = {0, 0, 0};

static SVECTOR s17a_800C56E4[] = {
    {16500, 0, 27000},
    {16500, 0, 18000},
    {16500, 0, 7500},
    {16500, 0, -1500},
    {16500, 0, -12000},
    {16500, 0, -21000},
    {9000, 0, -27000},
    {-9000, 0, -27000},
    {-16500, 0, -21000},
    {-16500, 0, -12000},
    {-16500, 0, -1500},
    {-16500, 0, 7500},
    {-16500, 0, 18000},
    {-16500, 0, 27000}
};

/******************************************************************************
 * functions
 */

static void SetSearchDirection( LPMGREXACT lpAct );
static void s17a_800E4A58( LPMGREXACT lpAct, SVECTOR *pos );
static int NearSpeedP( int from, int to, int speed );

/******************************************************************************
 * publics
 */

void s17a_800E3BA8( LPMGREXACT lpAct, int action )
{
    SVECTOR pos;
    int se_id;

    if ( action == 2 && lpAct->field_1980 != 2 && lpAct->nBehaveMode > 2 )
    {
        se_id = GV_RandU( 2 ) ? 128 : 129;
        DG_COPY_VEC( &pos, (VECTOR *)lpAct->objCockpit2.objs->objs[ 1 ].world.t );
        GM_SeSetMode( &pos, se_id, GM_SEMODE_BOMB );
    }

    lpAct->field_1980 = action;
    lpAct->field_1984 = 255;

    if ( lpAct->field_1988 != 0 && lpAct->field_1980 == 2 )
    {
        lpAct->field_1980 = 1;
        lpAct->field_1984 = 255;
    }
}

void s17a_800E3C7C( LPMGREXACT lpAct )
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

    if ( lpAct->field_1988 != 0 )
    {
        lpAct->field_1988--;
        lpAct->field_1980 = 1;
        lpAct->field_1984 = 255;
    }

    m = &lpAct->field_1A28->world;

    pos.vx = mat.t[ 0 ] = m->t[ 0 ];
    pos.vy = mat.t[ 1 ] = m->t[ 1 ];
    pos.vz = mat.t[ 2 ] = m->t[ 2 ];

    if ( lpAct->nBehaveMode < 3 )
    {
        RotMatrix_gte( &s17a_800C56D4, &mat );

        if ( GM_GameStatus & STATE_CHAFF )
        {
            lpAct->field_1988 = 1;
        }
    }
    else
    {
        RotMatrix_gte( &s17a_800C56DC, &mat );

        if ( GM_GameStatus & STATE_STUN )
        {
            lpAct->field_1988 = 0x5A;
        }
    }

    MulMatrix2( m, &mat );

    sx = mat.m[ 0 ][ 2 ];
    sy = mat.m[ 2 ][ 2 ];
    sz = mat.m[ 1 ][ 2 ];

    ang.yaw = ratan2( sx, sy );
    ang.pitch = ratan2( -sz, SquareRoot0( sx * sx + sy * sy ) );
    ang.range = 0x7530;

    if ( lpAct->field_1988 == 0 )
    {
        int yaw0;
        int pitch0;
        int dist0;

        Takabe_TransRelativityVector( &mat, &GM_PlayerControl->mov, &vec );

        vec.vx >>= 2;
        vec.vy >>= 2;
        vec.vz >>= 2;

        Square0( &vec, &sq );

        yaw0 = ratan2( vec.vx, vec.vz ) & 4095;
        pitch0 = ratan2( -vec.vy, SquareRoot0( sq.vx + sq.vz ) ) & 4095;
        dist0 = SquareRoot0( sq.vx + sq.vy + sq.vz ) * 4;

        if ( yaw0 >= 0x800 )
        {
            yaw0 -= 0x1000;
        }
        if ( pitch0 >= 0x800 )
        {
            pitch0 -= 0x1000;
        }

        lpAct->field_1A5C = 0;

        if ( abs( yaw0 ) < lpAct->field_05B0 / 2 &&
             abs( pitch0 ) < lpAct->field_05B4 / 2 &&
             dist0 < 0x7530 )
        {
            if ( MGRexOnlineHazardCheck( lpAct->control.map->hzd, &pos, &GM_PlayerControl->mov, 0xF, 2 ) == 0 )
            {
                lpAct->field_1A2C = GM_PlayerControl->mov;
                s17a_800E3BA8( lpAct, 2 );
                flag = 1;
            }
            else if ( lpAct->nBehaveMode < 3 )
            {
                int t1, t2, t3;

                HZD_GetOnlinePoint( &point );

                t1 = ( GM_PlayerControl->mov.vx - point.vx ) >> 2;
                t2 = ( GM_PlayerControl->mov.vy - point.vy ) >> 2;
                t3 = ( GM_PlayerControl->mov.vz - point.vz ) >> 2;

                if ( t1 * t1 + t2 * t2 + t3 * t3 <= 0x022550 )
                {
                    lpAct->field_1A2C = GM_PlayerControl->mov;
                    s17a_800E3BA8( lpAct, 2 );
                    flag = 1;
                    lpAct->field_1A5C = 1;
                }
            }
        }

        GM_ConfigControlAttribute( &lpAct->control2, 5 );
        GM_ConfigControlRadarparam( &lpAct->control2, ang.yaw, ang.range, lpAct->field_05B0, 0 );
        lpAct->control2.mov = pos;
        lpAct->control2.mov.vy = GM_PlayerControl->mov.vy;
    }
    else
    {
        GM_ConfigControlAttribute( &lpAct->control2, 1 );
        GM_ConfigControlRadarparam( &lpAct->control2, ang.yaw, 0x3E8, lpAct->field_05B0, 0 );
        lpAct->control2.mov = pos;
        lpAct->control2.mov.vy = GM_PlayerControl->mov.vy;
    }

    obj = &lpAct->objWaist.objs->objs[ 4 ];
    base_yaw = lpAct->field_1A3C;

    v1.vx = ( lpAct->field_1A2C.vx - obj->world.t[ 0 ] ) >> 2;
    v1.vy = ( lpAct->field_1A2C.vy - obj->world.t[ 1 ] ) >> 2;
    v1.vz = ( lpAct->field_1A2C.vz - obj->world.t[ 2 ] ) >> 2;

    Square0( &v1, &v2 );

    dist = SquareRoot0( v2.vx + v2.vz ) * 4;
    {
        int diff;

        diff = ratan2( v1.vx, v1.vz ) & 4095;
        base_yaw = diff - base_yaw;
        diff = base_yaw & 4095;
        if ( diff >= 0x800 )
        {
            diff -= 0x1000;
        }

        lpAct->field_1A38 = diff;
        lpAct->field_1A34 = dist;
    }

    switch ( lpAct->field_1980 )
    {
    case 0:
        if ( lpAct->field_1950 == 0 )
        {
            if ( ( lpAct->field_1A4C & 0xFF ) > 0x80 )
            {
                d = lpAct->field_1A3C + 0x12C;
            }
            else
            {
                d = lpAct->field_1A3C - 0x12C;
            }
            lpAct->svectSearchAngle.vy = GV_NearSpeed( lpAct->svectSearchAngle.vy, d, 5 );

            {
                int lx, ly, lz;

                lx = ( lpAct->field_1A2C.vx - pos.vx ) / 4;
                ly = ( lpAct->field_1A2C.vy - pos.vy ) / 4;
                lz = ( lpAct->field_1A2C.vz - pos.vz ) / 4;

                lpAct->svectSearchAngle.vx = ratan2( -ly, SquareRoot0( lx * lx + lz * lz ) );
            }
            lpAct->svectSearchAngle.vz = 0;

            if ( --lpAct->field_1A4C > 0 )
            {
                break;
            }

            if ( lpAct->field_1A50 == -1 )
            {
                s17a_800E4A58( lpAct, &lpAct->field_1A2C );
            }
            else
            {
                lpAct->field_1A50 += lpAct->field_1A54;

                if ( lpAct->field_1A50 < 0 )
                {
                    lpAct->field_1A50 = 0xD;
                }
                else if ( lpAct->field_1A50 >= 0xE )
                {
                    lpAct->field_1A50 = 0;
                }
            }

            lpAct->field_1A2C = s17a_800C56E4[ lpAct->field_1A50 ];
            lpAct->field_1A4C = 0x100;
        }
        else
        {
            lpAct->svectSearchAngle.vy = lpAct->field_1A3C;
        }
        break;

    case 1:
        if ( lpAct->field_1950 == 0 )
        {
            if ( ( lpAct->field_1A4C & 0xFF ) > 0x80 )
            {
                d = lpAct->field_1A3C + 0x12C;
            }
            else
            {
                d = lpAct->field_1A3C - 0x12C;
            }
            lpAct->svectSearchAngle.vy = GV_NearSpeed( lpAct->svectSearchAngle.vy, d, 5 );

            lpAct->svectSearchAngle.vx = 0x12C;

            if ( --lpAct->field_1A4C <= 0 )
            {
                lpAct->field_1A4C = 0xFF;
            }
        }
        else
        {
            lpAct->svectSearchAngle.vy = lpAct->field_1A3C;
        }

        if ( --lpAct->field_1984 < 0 )
        {
            lpAct->field_1980 = 0;
            lpAct->field_1984 = 0;
        }

        lpAct->field_1A50 = -1;
        break;

    case 2:
        dx = ( lpAct->field_1A2C.vx - pos.vx ) / 4;
        dy = ( lpAct->field_1A2C.vy - pos.vy ) / 4;
        dz = ( lpAct->field_1A2C.vz - pos.vz ) / 4;

        yaw = ratan2( dx, dz );
        lpAct->svectSearchAngle.vx = ratan2( -dy, SquareRoot0( dx * dx + dz * dz ) );
        lpAct->svectSearchAngle.vy = yaw;
        lpAct->svectSearchAngle.vz = 0;
        lpAct->control2.radar_atr |= 0x1000;
        lpAct->field_1A2C = GM_PlayerControl->mov;

        if ( flag == 0 )
        {
            lpAct->field_1984 = lpAct->field_1984 - 1;
        }

        if ( --lpAct->field_1984 >= 0 )
        {
            lpAct->field_1A50 = -1;
            break;
        }

        if ( lpAct->field_06FC != 2 )
        {
            lpAct->field_1A50 = -1;
            break;
        }

        s17a_800E3BA8( lpAct, 1 );
        lpAct->field_1A50 = -1;
        break;
    }

    SetSearchDirection( lpAct );
}

void s17a_800E44C0( LPMGREXACT lpAct )
{
    MATRIX  mat;
    SVECTOR pos;
    SVECTOR rot;
    VECTOR  vec;
    int     d;
    int     ang;

    if ( lpAct->field_0794.pad == 0 )
    {
        lpAct->field_1994.vx = NearSpeedP( lpAct->field_1994.vx, lpAct->field_0794.vx, 40 );
        lpAct->field_1994.vy = NearSpeedP( lpAct->field_1994.vy, lpAct->field_0794.vy, 40 );
        lpAct->field_1994.vz = NearSpeedP( lpAct->field_1994.vz, lpAct->field_0794.vz, 40 );
    }
    else
    {
        lpAct->field_1994 = lpAct->field_0794;
    }

    lpAct->waistRots[ 9 ] = lpAct->field_1994;
    lpAct->waistRots[ 9 ].vx -= 0xAA;

    if ( lpAct->nBehaveMode < 3 )
    {
        lpAct->waistRots[ 6 ] = lpAct->field_198C;
    }
    else
    {
        lpAct->objCockpit2.rots[ 1 ].vx = lpAct->field_198C.vx;
        lpAct->objCockpit2.rots[ 1 ].vy = lpAct->field_198C.vy;
    }

    lpAct->waistAdjust[ 2 ].vx = lpAct->field_199C.vx;
    lpAct->waistAdjust[ 2 ].vy = lpAct->field_199C.vy;

    if ( lpAct->nBehaveMode == 0 )
    {
        return;
    }

    DG_SetPos( &lpAct->objWaist.objs->objs[ 7 ].world );
    ReadRotMatrix( &mat );

    pos.vx = mat.t[ 0 ];
    pos.vy = mat.t[ 1 ];
    pos.vz = mat.t[ 2 ];

    rot = DG_ZeroVector;
    rot.vx = -4788;
    rot.vz = 13155;

    ApplyRotMatrix( &rot, &vec );

    vec.vx += pos.vx;
    vec.vy += pos.vy;
    vec.vz += pos.vz;

    d = s17a_800DE900( &pos, &vec, &rot, 14000 );
    ang = ratan2( SquareRoot0( 13155 * 13155 - d * d ), d );

// clang-format off
    lpAct->svectRailGunJointAngle.vx = NearSpeedP( lpAct->svectRailGunJointAngle.vx, -ang, 40 );
    lpAct->svectRailGunJointAngle.vy = NearSpeedP( lpAct->svectRailGunJointAngle.vy, -228, 5 );
    lpAct->svectRailGunJointAngle.vz = 0;
}

/******************************************************************************
 * statics
 */

/******************************************************************************
 * 索敵関連
 */
/* 索敵オブジェクトが索敵方向を向くように回転ベクトルをセットする */
static void SetSearchDirection( LPMGREXACT lpAct )
{
    MATRIX  root_mat, search_mat;
    VECTOR  vec;
    VECTOR  sq;
    MATRIX  ymat;

    /* 検索方向のマトリクスを生成 */
    RotMatrixZYX_gte( &lpAct->svectSearchAngle, &search_mat );

    /* 操作データの選択 */
    if ( lpAct->nBehaveMode <= 2 ){
        /* レドームの付け根のモデルのマトリクスを取得 */
        root_mat = lpAct->objWaist.objs->objs[5].world ;
    } else {
        /* コックピットのマトリクスを取得（リキッドの頭部を動かすため） */
        //root_mat = lpAct->objWaist.objs->objs[1].world ;
        root_mat = lpAct->objCockpit2.objs->objs[0].world ;
    }

    {/* 検索オブジェクトの相対マトリクスと関節回転角度を求める */
        int     x, y, z, rx, ry;
// clang-format on
        DG_TransposeMatrix( &root_mat, &root_mat );
        MulMatrix2( &root_mat, &search_mat );

        x = search_mat.m[ 0 ][ 2 ];
        y = search_mat.m[ 1 ][ 2 ];
        z = search_mat.m[ 2 ][ 2 ];

        ry = ratan2( x, z ) & 4095;
        rx = ratan2( -y, SquareRoot0( x * x + z * z ) ) & 4095;

        if ( rx >= 0x801 )
        {
            rx -= 0x1000;
        }
        if ( ry >= 0x801 )
        {
            ry -= 0x1000;
        }

        if ( ry < -0x12C )
        {
            ry = -0x12C;
        }
        else if ( ry > 0x12C )
        {
            ry = 0x12C;
        }

        if ( rx < -0x12C )
        {
            rx = -0x12C;
        }
        else if ( rx > 0x12C )
        {
            rx = 0x12C;
        }

        if ( lpAct->field_198C.vy != ry )
        {
            lpAct->field_1ACC |= 4;
        }

        lpAct->field_198C.vx = NearSpeedP( lpAct->field_198C.vx, rx, 30 );
        lpAct->field_198C.vy = NearSpeedP( lpAct->field_198C.vy, ry, 30 );
        lpAct->field_198C.vz = NearSpeedP( lpAct->field_198C.vz, 0, 30 );

        ymat = DG_ZeroMatrix;
        RotMatrixY( lpAct->field_1A3C, &ymat );

        ymat.t[ 0 ] = lpAct->objWaist.objs->objs[ 1 ].world.t[ 0 ];
        ymat.t[ 1 ] = lpAct->objWaist.objs->objs[ 1 ].world.t[ 1 ];
        ymat.t[ 2 ] = lpAct->objWaist.objs->objs[ 1 ].world.t[ 2 ];

        Takabe_TransRelativityVector( &ymat, &lpAct->field_1A2C, &vec );

        Square0( &vec, &sq );

        ry = ratan2( vec.vx, vec.vz ) & 4095;
        rx = ratan2( -vec.vy, SquareRoot0( sq.vx + sq.vz ) ) & 4095;

        if ( rx >= 0x801 )
        {
            rx -= 0x1000;
        }
        if ( ry >= 0x801 )
        {
            ry -= 0x1000;
        }

        if ( ry < -0x12C )
        {
            ry = -0x12C;
        }
        else if ( ry > 0x12C )
        {
            ry = 0x12C;
        }

        if ( rx < 0 )
        {
            rx = 0;
        }
        else if ( rx > 0x96 )
        {
            rx = 0x96;
        }

        lpAct->field_199C.vx = NearSpeedP( lpAct->field_199C.vx, rx, 30 );
        lpAct->field_199C.vy = NearSpeedP( lpAct->field_199C.vy, ry, 30 );
    }
}

static void s17a_800E4A58( LPMGREXACT lpAct, SVECTOR *pos )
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

    lpAct->field_1A50 = idx;

    r = GV_RandU( 2 ) & 1;
    dir = -1;
    if ( r )
    {
        dir = 1;
    }
    lpAct->field_1A54 = dir;
}

static int NearSpeedP( int from, int to, int speed )
{
    int diff, next;

    diff = 4095 & ( to - from );
    if ( diff >= 2048 ) diff -= 4096;
    to = from + diff;

    if ( from < to )
    {
        next = from + speed;
        if ( next >= to ) return to;
    }
    else
    {
        next = from - speed;
        if ( next <= to ) return to;
    }
    return next;
}
