#include "zako.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "anime/animconv/anime.h"
#include "enemy/l_sight.h"  // for NewLSight
#include "okajima/bullet.h" // for NewBulletEnemy

extern void AN_Breath( MATRIX *world );

extern ZAKO10_COMMAND Zako10Command;

void ZAKO10_PutSound( Zako10Work *work );
void ZAKO10_PutBreath( Zako10Work *work );
void ZAKO10_PutLSight( Zako10Work *work );
void ZAKO10_PutBullet( Zako10Work *work );

static int UnsetPutChar( Zako10Work *work, void *func );

void *Zako10PutFuncList[4] =
{
    ZAKO10_PutSound,
    ZAKO10_PutBreath,
    ZAKO10_PutLSight,
    ZAKO10_PutBullet
};

SVECTOR Zako10BulletOffset = {5, -500, 80};

void ZAKO10_PutMark( Zako10Work *work, int mark )
{
    MATRIX *mat;
    if ( !( work->control.map->index & GM_PlayerMap ) )
    {
        return;
    }

    mat = &work->body.objs->objs[6].world;
    if( mark == 0 )
    {
        GM_SeSet( &work->control.mov, SE_EXCLAMATION );
    }

    if ( work->mark_time )
    {
        GV_DestroyActor( work->mark );
    }

    work->mark = AN_HeadMark( mat, mark ) ;
    work->mark_time = 30;
}

void ZAKO10_PutSound( Zako10Work* work )
{
    int a1, a3;
    int a2;
    int v1;

    a3 = work->unknown.last_set;
    a2 = work->m_ctrl.info1.frame;

    v1 = ( ( work->param.index % 4 ) * 2 ) + 0xA0;
    a1 = ( ( work->param.index % 4 ) * 2 ) + 0xA1;

    if( a3 == 1 )
    {
        if ( a2 == 22 )
        {
            GM_SeSet( &work->control.mov, a1 );
        }
        else if ( a2 == 11 )
        {
            GM_SeSet( &work->control.mov, v1 );
        }
    }
    else if ( a3 == 2 )
    {
        if ( a2 == 16 )
        {
            GM_SeSet( &work->control.mov, a1 );
        }
        else if ( a2 == 8 )
        {
            GM_SeSet( &work->control.mov, v1 );
        }
    }
}

void ZAKO10_PutBreath( Zako10Work *work )
{
    int frame;
    if ( Zako10Command.mode == TOP_COMM_ALERT )
    {
        return;
    }

    if ( !( work->control.map->index & GM_PlayerMap ) )
    {
        return;
    }

    if ( work->unknown.last_unset == 20 )
    {
        frame = work->m_ctrl.info2.frame;
        if ( frame == 31 )
        {
            AN_Breath( &work->body.objs->objs[6].world );
        }
    }
    else if ( work->unknown.last_unset == 22 )
    {
        frame = work->m_ctrl.info2.frame;
        if ( ( frame == 15 ) || ( frame == 35 ) || ( frame == 50 ) || ( frame == 60 ) ||
             ( frame == 70 ) || ( frame == 74 ) || ( frame == 78 ) )
        {
            AN_Breath( &work->body.objs->objs[6].world );
        }
    }
    else if ( work->unknown.last_unset == 19 )
    {
        frame = work->m_ctrl.info2.frame;
        if ( ( frame == 30  ) || ( frame == 40  ) || ( frame == 50 ) || ( frame == 60 ) ||
             ( frame == 70  ) || ( frame == 80  ) || ( frame == 90 ) || ( frame == 95 ) ||
             ( frame == 100 ) || ( frame == 105 ) )
        {
            AN_Breath( &work->body.objs->objs[6].world );
        }
    }
    else
    {
        if ( ( GV_Time % 64 ) == ( work->param.index * 16 ) )
        {
            AN_Breath( &work->body.objs->objs[6].world );
        }
    }
}

void ZAKO10_PutLSight( Zako10Work* work )
{
    if ( work->vision.field_B92 == 2 )
    {
        NewLSight( &GM_PlayerPosition, &work->control.mov, 0x00008F );
    }
}

void ZAKO10_PutBullet( Zako10Work *work )
{
    MATRIX* mat;
    SVECTOR svec;
    MATRIX local_mat;

    svec = DG_ZeroVector;
    svec.vx = GV_RandS( 16 );
    svec.vz = GV_RandU( 128 );
    mat = &work->body.objs->objs[4].world;

    DG_SetPos( mat );
    DG_MovePos( &Zako10BulletOffset );
    DG_RotatePos( &svec );
    ReadRotMatrix( &local_mat );

    if ( GV_Time & 3 )
    {
        NewBulletEnemy( &local_mat, ENEMY_SIDE, 1, 0, 1 );
    }
    else
    {
        NewBulletEnemy( &local_mat, ENEMY_SIDE, 1, 0, 0 );
    }

    GM_SeSetMode( &work->control.mov, SE_ENEMY_SHOT, GM_SEMODE_BOMB );
    AN_BulletSmoke( mat, 0 );
    AN_FamasFlash( &local_mat );
    UnsetPutChar( work, ZAKO10_PutBullet );
}

int ZAKO10_SetPutChar( Zako10Work *work, int idx )
{
    int i;

    for ( i = 0 ; i < 8 ; i++ )
    {
        if ( work->field_B00[ i ] == NULL )
        {
            work->field_B00[ i ] = Zako10PutFuncList[ idx ];
            return 1;
        }
    }

    return 0;
}

static int UnsetPutChar( Zako10Work *work, void *func )
{
    int i;

    for ( i = 0 ; i < 8 ; i++ )
    {
        if ( work->field_B00[ i ] == func )
        {
            work->field_B00[ i ] = 0;
            return 1;
        }
    }

    return 0;
}

void ZAKO10_ExecPutChar( Zako10Work* work )
{
    int i;

    for ( i = 0 ; i < 8 ; i++ )
    {
        if ( work->field_B00[i] )
        {
            ZAKO10PUTFUNC func = work->field_B00[i];
            func( work );
        }
    }
}
