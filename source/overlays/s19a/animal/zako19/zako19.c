#include "zako19.h"
#include "mgstype.h"
#include "libgv/libgv.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "game/item.h"
#include "include/linkvar.h"
#include "enemy/asiato.h"
#include <stdio.h>
#include "libgcl/libgcl.h"
#include "include/strcode.h"
#include "chara/snake/shadow.h"
#include "enemy/glight.h"
#include "enemy/eyeflash.h"
#include "mts.h"

/* Forward declarations */
int s19a_800CCD5C(Work *work);
void s19a_800CCE34(Work *work);
void s10a_800C9598( DG_OBJS *objs, DG_DEF *def );
void s10a_800C9614( Work *work );
void s19a_800CD048( Work *work );
void s19a_800CD180( Work *work );
void s14e_800C5DAC( Work *work );
int s19a_800CD308(Work *work, int name, int where);
void s14e_800C6028(char *work);
void s19a_800CD590(void *a0);
int s10a_800C9CC0( Work *work );
int s10a_800C9D5C(int unused, short *out);
int s10a_800C9DB4(int unused, int *out);
int s10a_800C9E0C( Work *work );
void s19a_800CD7D4( Work *work, int name, int where );




int s19a_800CCD5C(Work *work)
{
    CONTROL *ctrl;
    GV_MSG  *msg;
    int      count;
    SVECTOR  pos;

    ctrl = &work->control;
    count = ctrl->n_msg = GV_ReceiveMessage(ctrl->name, &ctrl->msg);
    msg = ctrl->msg;

    for (; count > 0; count--, msg++)
    {
        if (msg->message[0] == 0x430F)
        {
            work->param.c_root = msg->message[1];
            pos.vx = msg->message[2];
            pos.vy = msg->message[3];
            pos.vz = msg->message[4];
            if (pos.vy < 30000)
            {
                work->param.next = HZD_GetAddress(work->control.map->hzd, &pos, -1);
            }
            else
            {
                work->param.next = -1;
            }
            return 1;
        }
    }

    return 0;
}

void s19a_800CCE34(Work *work)
{
    if (work->field_C34 != 0 && ZAKO14_GameFlag > 0)
    {
        work->field_9E4 = 1;
        GM_ConfigControlAttribute(&work->control, 0xD);
        work->field_C34 = 0;
        work->act_status = 0;
    }

    s19a_800CCD5C(work);
}


#define __ZAKO_BUGFIX__
#define MOTION_DATA OAR_ENEMY
#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_AMBIENT | DG_FLAG_IRTEXTURE )
#define WEAPON_FLAG ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_ONEPIECE )

extern void *NewLSight( SVECTOR *from, SVECTOR *to, int color );
extern void   *AN_HeadMark( MATRIX *world, int mark );
extern void   *NewItemPut( SVECTOR *pos, SVECTOR *step, ITEM_INFO *info );
extern CONTROL *GM_WhereList[ 96 ];
extern int HZD_OnlineHazardCheck( HZD_HDL *hzd, SVECTOR *a, SVECTOR *b, int chk, int seg );
extern short ActionTable[];
extern void *NewHumanShadow2(CONTROL *control, OBJECT *parent, SVECTOR indices, int **enabled);
extern void *NewGunLight(MATRIX *world, int **pvisible);
extern void *NewEyeflash(MATRIX *world, SVECTOR *arg1, const char *texture, int arg3);
extern void AN_Breath(MATRIX *matrix);

static inline void SetModeZ14( Work *work, ACTION action )
{
    work->action = action;
    work->time = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
    GM_ConfigMotionAdjust( &work->body, NULL );
}

static inline void SetModeNoAdjustZ14( Work *work, ACTION action )
{
    work->action = action;
    work->time = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
}



void s10a_800C9598( DG_OBJS *objs, DG_DEF *def )
{
    DG_OBJ *obj;
    int i;

    DG_FreeObjsPacket( objs, 0 );
    DG_FreeObjsPacket( objs, 1 );

    objs->def = def;
    obj = objs->objs;
    for ( i = 0; i < 16; i++ )
    {
        obj->model = &def->models[ i ];
        obj->n_packs = def->models[ i ].n_faces;
        obj++;
    }
}

void s10a_800C9614( Work *work )
{
    if ( work->field_9E4 != 0 )
    {
        if ( work->param.low_poly == 1 )
        {
            if ( ( GM_GameStatus & STATE_CAM_CHANGE ) || GM_Camera.first_person )
            {
                if ( work->lod != 1 )
                {
                    work->lod = 1;
                    s10a_800C9598( work->body.objs, work->lod_models[ 1 ] );
                }
            }
            else
            {
                if ( work->lod != 0 )
                {
                    work->lod = 0;
                    s10a_800C9598( work->body.objs, work->lod_models[ 0 ] );
                }
            }
        }
        DG_VisibleObjs( work->body.objs );
        DG_VisibleObjs( work->weapon.objs );
        *work->shadow_enable = 1;
        *work->glight_enable = 1;
    }
    else
    {
        DG_InvisibleObjs( work->body.objs );
        DG_InvisibleObjs( work->weapon.objs );
        *work->shadow_enable = 0;
        *work->glight_enable = 0;
    }
}

/* s19a_800CD048.c
 *
 * zako19 actor update (retail 0x800CD048, 78 instructions) and the
 * target/capture/power setup helper that follows it in the same retail
 * blob (0x800CD180, 75 instructions, byte-identical to the copy at
 * 0x800CE008 in s10a_800CA358.s).
 *
 * Work is zako10's layout (ZAKO10_WORK): PARAM is 14 bytes and every
 * member from VISION on sits 4 bytes lower than the zako14 comments in
 * animal/zako14/zako.h, so field_C34 is 0xC30, field_BE8 is 0xBE4,
 * start_map is 0xBE8, target_addr 0xBF0 and target_map 0xBF4.
 */



extern void Zako11EActionMain_800D8830( Work *work );
extern void Zako11EPushMove_800D889C( Work *work );

/* 0x800CD048 -- per frame update, actor entry point. */
void s19a_800CD048( Work *work )
{
    CONTROL *control;
    TARGET  *target;
    TARGET  *touch;
    VECTOR   scale;

    control = &work->control;

    if ( GM_CheckMessage( work, control->name, HASH_KILL ) )
    {
        GV_DestroyActor( work );
        return;
    }

    s19a_800CCE34( work );

    if ( work->field_C34 == 0 )
    {
        Zako11EPushMove_800D889C( work );
        GM_ActControl( control );
        GM_ActObject2( &work->body );
        GM_ActObject2( &work->weapon );
        DG_GetLightMatrix2( &control->mov, work->light );
        Zako11EActionMain_800D8830( work );

        target = work->target;
        GM_MoveTarget( target, &control->mov );
        GM_PushTarget( target );

        if ( target->class & TARGET_TOUCH )
        {
            touch = &work->touch;
            if ( work->touch.class & TARGET_TOUCH )
            {
                if ( touch->damaged & TARGET_TOUCH )
                {
                    touch->damaged &= ~TARGET_TOUCH;
                }
                GM_MoveTarget( touch, &control->mov );
                GM_TouchTarget( touch );
            }
        }

        scale.vx = scale.vy = scale.vz = work->scale;
        ScaleMatrix( &work->body.objs->world, &scale );
    }

    s10a_800C9614( work );
}

/* 0x800CD180 -- target, capture, attack and touch setup. */
void s19a_800CD180( Work *work )
{
    TARGET *target;
    TARGET *trg;
    int     life, faint;

    target = work->target;
    life = work->param.life;
    faint = work->param.faint;
    GM_SetTarget( target, TARGET_FLAG, ENEMY_SIDE, &ZAKO14_TARGET_SIZE );
    GM_SetPowerTarget( target, POWER_DECREASE, -1, life, faint, &ZAKO14_TARGET_FORCE );
    GM_SetCaptureTarget( target, -1, faint, NULL, NULL );
    GM_SetC4Target( target, &work->body.objs->objs[ 1 ].world );

    trg = &work->attack;
    GM_SetTarget( trg, TARGET_POWER, PLAYER_SIDE, &ZAKO14_ATTACK_SIZE );
    GM_SetPowerTarget( trg, POWER_CONST | POWER_EXPLODE, 5, 0, 3, &ZAKO14_ATTACK_FORCE );

    trg = &work->touch;
    GM_SetTarget( trg, TARGET_TOUCH, ENEMY_SIDE, &ZAKO14_TOUCH_SIZE );
    GM_SetPowerTarget( trg, POWER_CONST | POWER_EXPLODE, 5, 0, 0, &ZAKO14_TOUCH_FORCE );
}


void s14e_800C5DAC( Work *work )
{
    ACT *act = &work->act;

    GV_ZeroMemory( act, 0x24 );
    work->act.field_00 = 0;
    act->field_1C = 0x1C2;
    act->field_1E = 1;
    work->action = 0;
    work->action2 = 0;
    work->time = 0;
    work->time2 = 0;
}


#define MOTION_DATA OAR_ENEMY
#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_AMBIENT | DG_FLAG_IRTEXTURE )
#define WEAPON_FLAG ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_ONEPIECE )

extern void  s10a_800CB370( Work *work, int arg1 );

int s19a_800CD308(Work *work, int name, int where)
{
    SVECTOR indices;
    OBJECT *body;
    OBJECT *weapon;
    CONTROL *control;
    int i;
    char *opt;

    control = &work->control;
    if (GM_InitControl(control, name, where) < 0)
    {
        return -1;
    }
    GM_ConfigControlString(control, GCL_GetOption('p'), GCL_GetOption('d'));
    GM_ConfigControlAttribute(control, (RADAR_VISIBLE | RADAR_SIGHT) | RADAR_ALL_MAP);
    GM_ConfigControlInterp(control, 4);
    control->seg_flag = HZD_SEG_NO_NAVIGATE;
    GM_ConfigControlTrapCheck(control);
    body = &work->body;
    weapon = &work->weapon;
    GM_InitObject(body, KMD_IPPANHEI, BODY_FLAG, MOTION_DATA);
    GM_ConfigObjectJoint(body);
    GM_ConfigMotionControl(body, &work->m_ctrl, MOTION_DATA, work->m_segs1, work->m_segs2, control, work->rots);
    GM_ConfigObjectLight(body, work->light);
    work->param.low_poly = 0;
    if ((opt = GCL_GetOption('y')))
    {
        work->param.low_poly = GCL_StrToInt(opt);
    }
    work->param.low_poly = 1;
    work->lod_models[ 1 ] = body->objs->def;
    work->lod_models[ 0 ] = GV_GetCache( GV_CacheID( KMD_LOPRYHEI, 'k' ) );
    work->lod = 1;

    work->hom = GM_SetHomingTarget( &body->objs->objs[ 6 ].world, control );
    GM_InitObject( weapon, KMD_FAMAS, WEAPON_FLAG, 0 );
    GM_ConfigObjectLight( weapon, work->light );
    GM_ConfigObjectRoot( weapon, body, 4 );

    for ( i = 0; i < 0; i++ )
    {
        work->putchar[ i ] = NULL;
    }

    indices.vx = 0;
    indices.vy = 6;
    indices.vz = 12;
    indices.pad = 15;
    work->shadow = NewHumanShadow2( control, body, indices, &work->shadow_enable );
    work->glight = NewGunLight( &body->objs->objs[ 4 ].world, &work->glight_enable );
    s10a_800CB370( work, 0 );
    s14e_800C5DAC( work );
    return 0;
}


extern void s19a_800D659C(int id);

void s14e_800C6028(char *work)
{
    s19a_800D659C(*(signed char *)(work + 0xB74));
    GM_FreeControl((CONTROL *)(work + 0x20));
    GM_FreeObject((OBJECT *)(work + 0x9C));
    GM_FreeObject((OBJECT *)(work + 0x7A4));
    GM_FreeTarget(*(TARGET **)(work + 0x900));
    GV_DestroyActor(*(GV_ACT **)(work + 0xAF8));
    GV_DestroyActor(*(GV_ACT **)(work + 0xAF0));
    GM_ResetHomingTarget(*(void **)(work + 0x9DC));
}


void s19a_800CD590(void *a0)
{
    s14e_800C6028(a0);
}


#define __ZAKO_BUGFIX__
#define MOTION_DATA OAR_ENEMY
#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_AMBIENT | DG_FLAG_IRTEXTURE )
#define WEAPON_FLAG ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_ONEPIECE )


int s10a_800C9CC0( Work *work )
{
    int      i;
    HZD_PAT *patrol;
    HZD_PTP *points;

    patrol = work->control.map->hzd->def->routes;
    patrol = &patrol[ work->param.root ];

    work->n_nodes = patrol->n_points;
    if ( work->n_nodes <= 0 )
    {
        return -1;
    }

    points = patrol->points;
    if ( work->n_nodes <= 0 )
    {
        return 0;
    }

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


int s10a_800C9D5C(int unused, short *out)
{
    int   count;
    char *str;

    count = 0;
    while ((str = GCL_NextStr()) != 0)
    {
        *out++ = GCL_StrToInt(str);
        count++;
    }
    return count;
}

int s10a_800C9DB4(int unused, int *out)
{
    int   count;
    char *str;

    count = 0;
    while ((str = GCL_NextStr()) != 0)
    {
        *out++ = GCL_StrToInt(str);
        count++;
    }
    return count;
}


#define __ZAKO_BUGFIX__
#define MOTION_DATA OAR_ENEMY
#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_AMBIENT | DG_FLAG_IRTEXTURE )
#define WEAPON_FLAG ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_ONEPIECE )


extern u_short s10a_dword_800C3468[];
extern const char s10a_dword_800E3874[];
extern const char s10a_dword_800E3890[];

typedef struct {
    char  _pad[ 0xBAC ];
    int   acttime[ 8 ];
    short dir[ 4 ];
} WorkTail10;

int s10a_800C9E0C( Work *work )
{
    int      i;
    char    *opt;
    WorkTail10 *wt = (WorkTail10 *)work;
    u_short *time_data = (u_short *)&s10a_dword_800C3468;

    for ( i = 0; i < 8; i++ )
    {
        wt->acttime[ i ] = time_data[ i ];
    }

    opt = GCL_GetOption( 't' );
    if ( opt )
    {
        if ( s10a_800C9DB4( (int)opt, &wt->acttime[ 1 ] ) > 4 )
        {
            printf( (char *)s10a_dword_800E3874 );
            return -1;
        }
    }

    for ( i = 0; i < 4; i++ )
    {
        wt->dir[ i ] = i * 1024;
    }

    opt = GCL_GetOption( 'i' );
    if ( opt )
    {
        if ( s10a_800C9D5C( (int)opt, wt->dir ) > 4 )
        {
            printf( (char *)s10a_dword_800E3890 );
            return -1;
        }
    }

    return 0;
}

/* s19a_800CD7D4.c
 *
 * The 0x800CD7D4..0x800CDC6C blob holds the zako19 actor:
 *   0x800CD7D4 (263 insns) script driven init + reset of the work fields
 *   0x800CDBF4 ( 31 insns) NewZako19 factory
 *
 * Ported from the zako14 twin s14e_800C62E0 / NewZako14 and the zako10
 * twin s10a_800C9EE4 / NewZako10; the option letters, defaults and the
 * trailing reset block are taken from the retail s19a code.
 *
 * Work is zako10's layout (ZAKO10_WORK): PARAM is 14 bytes, so the
 * zako14 "param.damage" slot is padB84[0], VISION is at 0xB88 and the
 * tail members are 4 bytes below their zako14 comments.
 */

#define __ZAKO_HACK__


#ifdef __ZAKO_HACK__
#endif


/* zako10_d.c diagnostics; retail keeps them ahead of this object's strings. */
const char s10a_dword_800E3874[] = "Err Err Err  Set time Over\n";
const char s10a_dword_800E3890[] = "Err Err Err  Set Dir Over\n";

/* chase distance per watcher index */
int s19a_dword_800C3584[] = {
    3000, 4000, 7000, 8000, 8000, 8000, 8000, 8000,
};

/* zako10_d.c reaction times */
u_short s10a_dword_800C3468[] = {
    300, 15, 30, 60, 90, 0, 32001, 30000,
};

extern int  s19a_800D6558( Work *work );                  /* zako14 SetWorkID */

/* 0x800CD7D4 */
void s19a_800CD7D4( Work *work, int name, int where )
{
    char *opt;
    int   addr, i;

    s19a_800CD308( work, name, where );

    work->param.index = s19a_800D6558( work );
    if ( work->param.index < 0 )
    {
        printf( "Err not enough work !!\n" );
    }

    s10a_800C9E0C( work );

    work->param.root = 0;
    opt = GCL_GetOption( 'r' );
    if ( opt != NULL )
    {
        work->param.root = GCL_StrToInt( opt );
    }

    work->param.life = 192;
    opt = GCL_GetOption( 'l' );
    if ( opt != NULL )
    {
        work->param.life = GCL_StrToInt( opt );
    }

    work->param.faint = 7;
    opt = GCL_GetOption( 'f' );
    if ( opt != NULL )
    {
        work->param.faint = GCL_StrToInt( opt );
    }

    *(short *)&work->padB84[ 0 ] = 40;
    opt = GCL_GetOption( 'z' );
    if ( opt != NULL )
    {
        *(short *)&work->padB84[ 0 ] = GCL_StrToInt( opt );
    }

    work->param.blood = 65;
    opt = GCL_GetOption( 'b' );
    if ( opt != NULL )
    {
        work->param.blood = GCL_StrToInt( opt );
    }

    printf( " low[pory=%d\n", work->param.low_poly );

    work->param.g_flag = 255;
    opt = GCL_GetOption( 'g' );
    if ( opt != NULL )
    {
        work->param.g_flag = GCL_StrToInt( opt );
    }

    if ( work->param.blood == 90 )
    {
        work->param.g_flag = 0;
    }

    work->chase_dis = s19a_dword_800C3584[ work->param.index ];
    work->chase_index = work->param.index;

    work->param.next = 255;
    opt = GCL_GetOption( 'n' );
    if ( opt != NULL )
    {
        work->param.next = GCL_StrToInt( opt );
    }

    work->param.area = 'A';
    opt = GCL_GetOption( 'a' );
    if ( opt != NULL )
    {
        work->param.area = GCL_StrToInt( opt );
    }

    if ( work->param.area == 'S' )
    {
        s10a_800CB370( work, 1 );
    }

    work->scale = 4096;
    opt = GCL_GetOption( 's' );
    if ( opt != NULL )
    {
        work->scale += GCL_StrToInt( opt );
    }

    work->param.item = 1;

    if ( s10a_800C9CC0( work ) < 0 )
    {
        fprintf( 1, "watchar.c : action point Err\n" );
    }

    work->target = GM_AllocTarget();
    if ( work->target != NULL )
    {
        s19a_800CD180( work );
    }

    work->think1 = 0;
    work->think2 = 0;
    work->think3 = 0;
    work->think4 = 0;
    work->count3 = 0;
    work->l_count = 0;
    work->t_count = 0;
    work->mark_time = 0;
    work->next_node = 0;
    work->search_flag = 0;
    work->act_status = 0;

    work->target_pos = work->nodes[ 0 ];
    work->target_addr = HZD_GetAddress( work->control.map->hzd, &work->target_pos, -1 );
    work->target_map = GM_CurrentMap;
    work->alert_level = 0;

    work->field_9E4 = 1;
    work->vision.range = 512;
    work->vision.facedir = 0;
    work->field_B94 = 0;
    work->pad.sound = 0;
    work->pad.time = 0;
    work->vision.length = ZAKO14_EYE_LENGTH;
    work->player_pos = ZAKO14_NO_POINT;
    work->subweapon = NULL;
    work->control.mov = work->nodes[ 0 ];
    work->field_C44 = 0;
    work->param.c_root = 0;
    work->param.c_next = work->param.next;

    for ( i = 0; i < 8; i++ )
    {
        work->modetime[ i ] = 0;
    }

    work->modetime[ 4 ] = 0xFF;
    work->modetime[ 7 ] = 0;

    ((void (*)(CONTROL *, u_short, u_short, int, u_short))GM_ConfigControlRadarparam)( &work->control, 0, 512, ZAKO14_EYE_LENGTH, 0 );

    work->start_pos = work->nodes[ 0 ];
    work->start_map = GM_CurrentMap;

    addr = HZD_GetAddress( work->control.map->hzd, &work->control.mov, -1 );
    work->field_BE8 = addr;
    work->next_addr = addr;
    work->last_addr = addr;
    work->next_pos = work->start_pos;

    work->hom->flag = 0;
    work->alert_level = 0;
    GM_ConfigControlAttribute( &work->control, 0 );
    work->field_9E4 = 0;
    work->target->class = TARGET_AVAIL;
    work->field_C34 = 1;
    work->act_status = 0x10000000;
}

/* 0x800CDBF4 */
void *NewZako19( int name, int where )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_PREV, sizeof( Work ) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, s19a_800CD048, s19a_800CD590, "zako19.c" );
        s19a_800CD7D4( work, name, where );
    }
    return (void *)work;
}
