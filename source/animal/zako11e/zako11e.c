#define __ZAKO_HACK__
#include "enemy/enemy.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"

#include "mts.h"                // for fprintf
#include "chara/snake/shadow.h" // for NewHumanShadow2
#include "enemy/glight.h"       // for NewGunLight
#include "equip/equip.h"        // for NewKogaku2

#ifdef __ZAKO_HACK__
// BUG: Should be void GM_ConfigControlRadarparam( CONTROL *, u_short, u_short, u_short, u_short );
extern void GM_ConfigControlRadarparam( CONTROL *ctrl, u_short dir, u_short dis, int range, u_short r );
#endif

/*---------------------------------------------------------------------------*/

extern ZAKO_COMMAND ZAKO11ECommand;
extern SVECTOR ZAKO11E_TARGET_SIZE;
extern SVECTOR ZAKO11E_TARGET_FORCE;
extern SVECTOR ZAKO11E_ATTACK_SIZE;
extern SVECTOR ZAKO11E_ATTACK_FORCE;
extern SVECTOR ZAKO11E_TOUCH_SIZE;
extern SVECTOR ZAKO11E_TOUCH_FORCE;
extern SVECTOR ZAKO11E_NO_POINT;
extern int ZAKO11E_EYE_LENGTH;
extern int ZAKO11E_GameFlag;

extern void s11e_zk11ecom_800D9A64( int );
extern int s11e_zk11ecom_800D9A20( ZakoWork *work );
extern int Zako11EPushMove_800D889C( ZakoWork *work );
extern int Zako11EActionMain_800D8830( ZakoWork *work );
extern void ZAKO11E_SetPutChar( ZakoWork *work, int put );

static int s11e_dword_800C35BC[] = {
    0x00000BB8, 0x00000FA0, 0x00001B58, 0x00001F40, 0x00001F40, 0x00001F40, 0x00001F40, 0x00001F40
};

static u_short s11e_dword_800C35DC[] = {
    0x012C, 0x000F, 0x001E, 0x003C, 0x005A, 0x0000, 0x7D01, 0x7530,
};

/*---------------------------------------------------------------------------*/

static void RootFlagCheck_800D34C8( ZakoWork *work )
{
    /* do nothing */
}

static void s11e_zako11e_800D34D0( DG_OBJS* objs, DG_DEF* def )
{
    int i;
    DG_OBJ *obj;
    DG_FreeObjsPacket( objs, 0 );
    DG_FreeObjsPacket( objs, 1 );

    objs->def = def;
    obj = objs->objs;
    for ( i = 0 ; i < 16 ; i++ )
    {
        obj->model   = &def->models[ i ];
        obj->n_packs =  def->models[ i ].n_faces;
        obj++;
    }
}

static void s11e_zako11e_800D354C( ZakoWork *work )
{
    if ( work->visible )
    {
        if ( work->param_low_poly == 1 )
        {
            if ( GM_GameStatus & STATE_CAM_CHANGE || GM_Camera.first_person )
            {
                if ( work->has_kmd != work->param_low_poly )
                {
                    work->has_kmd = work->param_low_poly;
                    s11e_zako11e_800D34D0( work->body.objs, work->def );
                }
            }
            else if ( work->has_kmd )
            {
                work->has_kmd = 0;
                s11e_zako11e_800D34D0( work->body.objs, work->kmd );
            }
        }
        DG_VisibleObjs( work->body.objs );
        DG_VisibleObjs( work->weapon.objs );
        work->shadow_enable[0] = 1;
        work->glight_enable[0] = 1;
    }
    else
    {
        DG_InvisibleObjs( work->body.objs );
        DG_InvisibleObjs( work->weapon.objs );
        work->shadow_enable[0] = 0;
        work->glight_enable[0] = 0;
    }
}

static void Act( ZakoWork *work )
{
    VECTOR   vec;
    TARGET  *trgt;
    CONTROL *ctrl;
    TARGET  *trgt2;

    ctrl = &( work->control ) ;
    if (GM_CheckMessage( &( work->actor ) , ctrl->name, HASH_KILL ) )
    {
        GV_DestroyActor( &( work->actor ) );
        return;
    }

    RootFlagCheck_800D34C8( work );
    if ( !work->faseout )
    {
        Zako11EPushMove_800D889C( work );
        GM_ActControl( ctrl );
        GM_ActObject2( &( work->body ) );
        GM_ActObject2( &( work->weapon ) );

        DG_GetLightMatrix2( &( ctrl->mov ), work->light );

        Zako11EActionMain_800D8830( work );
        trgt = work->target;
        GM_MoveTarget( trgt, &( ctrl->mov ) );

        GM_PushTarget( trgt );

        if ( trgt->class & TARGET_TOUCH )
        {
            trgt2 = &work->field_94C;
            if ( trgt2->class & TARGET_TOUCH )
            {
                if ( trgt2->damaged & TARGET_TOUCH )
                {
                    trgt2->damaged &= ~TARGET_TOUCH;
                }
                GM_MoveTarget( &( work->field_94C ), &( ctrl->mov ) );
                GM_TouchTarget( &( work->field_94C ) );
            }
        }

        vec.vx = vec.vy = vec.vz = work->scale;
        ScaleMatrix( &( work->body.objs->world ), &vec );
    }

    s11e_zako11e_800D354C( work );
    *work->glight_enable = 0;
    *work->shadow_enable = 0;

    if ( ZAKO11E_GameFlag == 0xF && ZAKO11ECommand.field_0x8C[work->field_B74].field_04 == 1 )
    {
         GV_DestroyActor( &( work->actor ) );
    }
}

static void InitTarget_800D3800( ZakoWork *work )
{
    TARGET *target;
    TARGET *target2;
    int life;
    int faint;

    target = work->target;
    life   = work->param_life;
    faint  = work->param_faint;

    GM_SetTarget( target, TARGET_FLAG, ENEMY_SIDE, &ZAKO11E_TARGET_SIZE );
    GM_SetPowerTarget( target, POWER_DECREASE, -1, life, faint, &ZAKO11E_TARGET_FORCE );
    GM_SetCaptureTarget( target, -1, faint, NULL, NULL);

    GM_SetC4Target( target, &( work->body.objs->objs[1].world ) );

    work->local_data = work->param_life;
    target2 = &work->field_904;
    GM_SetTarget( target2, TARGET_POWER, PLAYER_SIDE, &ZAKO11E_ATTACK_SIZE );
    GM_SetPowerTarget( target2, POWER_CONST | POWER_EXPLODE, 5, 0, 3, &ZAKO11E_ATTACK_FORCE );

    target2 = &work->field_94C;
    GM_SetTarget( target2, ( TARGET_TOUCH ), ENEMY_SIDE, &ZAKO11E_TOUCH_SIZE );
    GM_SetPowerTarget( target2, POWER_CONST | POWER_EXPLODE, 5, 0, 0, &ZAKO11E_TOUCH_FORCE );
}

static void s11e_zako11e_800D3934( ZakoWork* work )
{
    WatcherUnk *s;
    s = &work->unknown;

    GV_ZeroMemory(s, 0x24);
    s->field_00 = 0;
    s->field_1C = 0x1C2;
    s->field_1E = 1;

    work->action = 0;
    work->action2 = 0;
    work->time = 0;
    work->time2 = 0;
}

static int s11e_zako11e_800D3990( ZakoWork* work, int name, int where )
{
    int i;
    int has_kmd;
    char *opt, *opt2;
    CONTROL *ctrl;
    OBJECT  *body;
    OBJECT  *arm; //?
    SVECTOR  shadow;

    ctrl = &work->control;
    if ( GM_InitControl( ctrl, name, where ) < 0 ) return -1;

    opt = GCL_GetOption( 'p' );

    GM_ConfigControlString( ctrl, (char*)opt, (char*)GCL_GetOption( 'd' ) ) ;
    GM_ConfigControlAttribute( ctrl, 13 );
    GM_ConfigControlInterp( ctrl, 4 );

    ctrl->seg_flag = 2;

    GM_ConfigControlTrapCheck( ctrl );

    body  = &work->body;
    arm = &work->weapon;

    GM_InitObject( body, KMD_IPPANHEI, 0x32D, OAR_ENEMY ) ;
    GM_ConfigObjectJoint( body ) ;
    GM_ConfigMotionControl( body, &work->m_ctrl, OAR_ENEMY, work->m_segs1, work->m_segs2, ctrl, work->rots );
    GM_ConfigObjectLight( body, work->light );

    work->param_low_poly = 0;

    opt2 = GCL_GetOption( 'y' );
    if ( opt2 ) {
        work->param_low_poly = GCL_StrToInt( (char*)opt2 );
    }

    has_kmd = work->param_low_poly;
    if ( has_kmd == 1 )
    {
        work->def = body->objs->def;
        work->kmd = GV_GetCache( GV_CacheID( KMD_LOPRYHEI, 'k' ) );
        work->has_kmd = has_kmd;
    }


    work->kogaku_body = NewKogaku2( ctrl, body, 0 );
    work->hom = GM_SetHomingTarget( &body->objs->objs[6].world, ctrl );
    GM_InitObject( arm, KMD_FAMAS, 0x6D, 0 );
    GM_ConfigObjectLight( arm, work->light ) ;
    GM_ConfigObjectRoot( arm, body, 4 );
    work->kogaku_weapon = NewKogaku2( ctrl, arm, 0 );

    //did they just not remove this?
    for ( i = 0 ; i < 0 ; i++ )
    {
        work->field_B00[i] = 0;
    }
    shadow.vy  = 6;
    shadow.vz  = 12;
    shadow.pad = 15;
    shadow.vx  = 0;

    work->shadow = (void*)NewHumanShadow2( ctrl, body, shadow,  &work->shadow_enable ) ;
    work->glight = NewGunLight( &( body->objs->objs[4].world ), &work->glight_enable ) ;

    ZAKO11E_SetPutChar( work, 0 );
    s11e_zako11e_800D3934( work );

    return 0;
}

static void s11e_zako11e_800D3BD8( ZakoWork* work )
{
    s11e_zk11ecom_800D9A64( work->field_B74 );
    GM_FreeControl( &( work->control ) );
    GM_FreeObject( &( work->body ) );
    GM_FreeObject( &( work->weapon ) );
    GM_FreeTarget( work->target );
    GV_DestroyActor( work->glight );
    GV_DestroyActor( work->shadow );

    GM_ResetHomingTarget( work->hom );
    if ( work->kogaku_body )
    {
        GV_DestroyActorQuick( work->kogaku_body );
        work->kogaku_body = NULL;
    }
    if ( work->kogaku_weapon )
    {
        GV_DestroyActorQuick( work->kogaku_weapon );
        work->kogaku_weapon = NULL;
    }
}

static void Die( ZakoWork* work )
{
    s11e_zako11e_800D3BD8( work );
}

static int ReadNodes_800D3CA4( ZakoWork* work )
{
    int i;
    HZD_PAT *patrol;
    HZD_PTP *points;

    patrol = work->control.map->hzd->def->routes;
    patrol = &patrol[ work->param_root ];

    work->n_nodes = patrol->n_points;

    if ( work->n_nodes <= 0 ) return -1;

    points = patrol->points;
    for ( i = 0 ; i < work->n_nodes ; i++ )
    {
        work->nodes[i].vx = points->x;
        work->nodes[i].vy = points->y;
        work->nodes[i].vz = points->z;
        work->nodes[i].pad = points->command;
        points++;
    }
    return 0;
}

static int s11e_zako11e_800D3D40( char *opt, short* s )
{
    int i;
    unsigned char *res;

    for ( i = 0 ; ( res = GCL_NextStr() ) ; i++ )
    {
        *s = GCL_StrToInt( res );
         s++;
    }

    return i;
}

static int s11e_zako11e_800D3D98( char *opt, int* l )
{
    int i;
    unsigned char *res;

    for ( i = 0 ; ( res = GCL_NextStr() ) ; i++ )
    {
        *l = GCL_StrToInt( res );
         l++;
    }

    return i;
}

static int s11e_zako11e_800D3DF0( ZakoWork *work )
{
    int i;
    char *opt;
    int ret;

    for ( i = 0 ; i < 8 ; i++ )
    {
        work->field_BB0[i] = s11e_dword_800C35DC[i];
    }

    opt = GCL_GetOption( 't' );
    if ( opt )
    {
        ret = s11e_zako11e_800D3D98( opt, &work->field_BB0[1] );
        if ( ret > 4 )
        {
            printf( "Err Err Err  Set time Over\n" ) ;
            return -1;
        }
    }

    for ( i = 0 ; i < 4 ; i++ )
    {
        work->field_BD0[i] = i * 1024;
    }

    opt = GCL_GetOption( 'i' );

    if ( opt )
    {
        ret = s11e_zako11e_800D3D40( opt, work->field_BD0 );
        if ( ret > 4 )
        {
            printf( "Err Err Err  Set Dir Over\n" ) ;
            return -1;
        }
    }

    return 0;
}

static void GetResources( ZakoWork *work, int name, int where )
{
    int addr;
    char *opt;
    int i;

    s11e_zako11e_800D3990( work, name, where ) ;
    work->field_B74 = s11e_zk11ecom_800D9A20( work ) ;

    if ( work->field_B74  << 24 < 0  )
    {
       printf( "Err not enough work !!\n" ) ;
    }

    s11e_zako11e_800D3DF0( work ) ;

    //root
    work->param_root = 0;
    opt = GCL_GetOption( 'r' );
    if ( opt )
    {
        work->param_root = GCL_StrToInt( ( char* )opt );
    }

    //life
    work->param_life = 576;
    opt = GCL_GetOption( 'l' );
    if ( opt )
    {
        work->param_life = GCL_StrToInt( ( char* )opt );
    }

    //faint
    work->param_faint = 7;
    opt = GCL_GetOption( 'f' );
    if ( opt )
    {
        work->param_faint = GCL_StrToInt( ( char* )opt );
    }

    work->field_B84 = 64;
    opt = GCL_GetOption( 'z' );
    if ( opt )
    {
        work->field_B84 = GCL_StrToInt( ( char* )opt );
    }

    work->param_blood = 65;
    opt = GCL_GetOption( 'b' );
    if ( opt )
    {
        work->param_blood = GCL_StrToInt( ( char* )opt );
    }

    printf( " low[pory=%d\n", work->param_low_poly ) ;
    work->field_B7D = 0xFF;

    opt = GCL_GetOption('g');
    if ( opt )
    {
        work->field_B7D = GCL_StrToInt( ( char* )opt );
    }
    if ( work->param_blood == 'Z' )
    {
        work->field_B7D = 0;
    }

    work->field_BFC = s11e_dword_800C35BC[ work->field_B74 ];
    work->field_C00 = work->field_B74;
    work->field_B78 = 0xFF;

    opt = GCL_GetOption( 'n' );
    if ( opt )
    {
        work->field_B78 = GCL_StrToInt( ( char* )opt );
    }

    work->param_area = 'A';
    opt = GCL_GetOption( 'a' );
    if (opt != 0)
    {
        work->param_area = GCL_StrToInt( ( char* )opt );
    }

    if ( work->param_area == 'S' ) ZAKO11E_SetPutChar( work, PUTBREATH ) ; /* 白い息はく */
    work->scale = 4096 ;            /* スケール */

    if ( ( opt = GCL_GetOption( 's' ) ) != NULL ) work->scale += GCL_StrToInt( ( char* )opt );
    work->param_item = 1;

    //fprintf(0,"Life=%d Faint=%d Blood=%c Area=%c \n",
    //  work->param.life, work->param.faint, work->param.blood,work->param.area);

    opt = GCL_GetOption( 'o' );
    if ( opt )
    {
        work->field_C48 = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        work->field_C48 = -1;
    }


    if( ReadNodes_800D3CA4( work ) < 0 ) fprintf( 1, "watchar.c : action point Err\n" );

    /*
        当たりデータを初期化する
    */
    if( ( work->target =  GM_AllocTarget() ) != NULL ) InitTarget_800D3800( work ) ;

    /*
        思考ルーチン用データを初期化する
    */
    work->think1 = 0 ;
    work->think2 = 0 ;
    work->think3 = 0 ;
    work->think4 = 0 ;
    work->count3 = 0 ;
    work->l_count = 0 ;
    work->t_count = 0 ;
    work->mark_time = 0 ;
    work->next_node = 0 ;
    work->search_flag = 0 ;
    work->act_status = 0 ;
    work->target_pos = work->nodes[ 0 ] ;
    work->target_addr = HZD_GetAddress( work->control.map->hzd, &( work->target_pos ), -1 ) ;
    work->target_map  = GM_CurrentMap;
    work->alert_level = 0;
    work->visible = 1;
    work->vision.angle = 0x200;
    work->vision.facedir = 0;
    work->field_B94 = 0;
    work->pad.sound = 0;
    work->pad.time  = 0;
    work->vision.length = ZAKO11E_EYE_LENGTH;
    work->field_BA4 = ZAKO11E_NO_POINT;
    work->subweapon = 0;


    work->control.mov = work->nodes[ 0 ] ;
    work->field_B7B = work->field_B78;
    work->field_C4C = 0;
    //work->faseout = 0;
    work->param_c_root = 0;

    for ( i = 0 ; i <= 7 ; i++ )
    {
        work->modetime[i] = 0;
    }

    work->field_BA3 =  7;
    work->field_BA0 = -1;

    GM_ConfigControlRadarparam( &work->control , 0, 0x200, ZAKO11E_EYE_LENGTH, 0 );
    work->start_pos = work->nodes[ 0 ] ;
    work->start_map = GM_CurrentMap;
    addr = HZD_GetAddress( work->control.map->hzd, &( work->control.mov ), -1 );

    work->start_addr = addr;
    work->field_C10  = addr;
    work->field_BF0  = addr;

    work->field_C1C = work->start_pos;
}

/*---------------------------------------------------------------------------*/

void *NewZako11E( int name, int where, int argc, char **argv )
{
    ZakoWork *work ;

    work = GV_NewActor( GV_ACTOR_PREV, sizeof( ZakoWork ) ) ;
    if ( work != NULL ) {
        GV_SetNamedActor( &( work->actor ), Act, Die, "zako11e.c" );
        GetResources( work, name, where );
    }
    return (void *)work ;
}
