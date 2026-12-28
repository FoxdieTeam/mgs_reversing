#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

#define BODY_FLAG               (DG_FLAG_TEXT|DG_FLAG_TRANS|DG_FLAG_SHADE\
                                |DG_FLAG_GBOUND)

#define SOCOM_F                 GV_StrCode( "socom_f" )
#define PRIM_TYPE               (DG_PRIM_POLY_FT4|DG_PRIM_RECTANGLE)

#define ATK_HORIZON             1

#define ATTACK_SPEED            160

#define IS_NO_HIT               0x8
#define IS_LEAN_ATTACK          0x40
#define IS_SET_ATTACK_HEIGHT    0x100

typedef struct _Work {
    GV_ACT   actor;
    CONTROL  control;
    OBJECT   body;
    MATRIX   light[2];
    int      unused;
    int      shot_num;
    int      flag;
    u_short  attack;
    u_short  attack_mode;
    SVECTOR  attack_to;
    SVECTOR  gun;
    short    attack_height[2];
    short    lean_level;
    char     pad1[2];
    short    hover_state;
    short    hover_init;
    short    hover_height;
    short    global2;
    short    speed;
    short    roll;
    short    wind_x;
    short    wind_y;
    SVECTOR  stage;
    u_short  n_routes;
    u_short  route_len[7];
    SVECTOR  routes[7][32];
    SVECTOR *cur_route;
    u_short  route_no;
    u_short  point_no;
    int      next_point;
    int      avoid;
    int      end_proc; /* unused */
    DG_PRIM *prim;
    SVECTOR  vert;
    RECT     rect;
    DG_TEX  *tex;
    int      hover_data[7];
    int      hover_time;
    int      turn_x;
    int      turn_y;
    int      cur_roll;
    SVECTOR  next_dir;
    char     pad2[8];
    short    se_tick_count;
    short    se_num;
} Work;

/*---------------------------------------------------------------------------*/

static inline int Flag( Work *work, int flag )
{
    return ( work->flag & flag ) != 0;
}

static inline void SetFlag( Work *work, int flag )
{
    work->flag |= flag;
}

static inline void UnsetFlag( Work *work, int flag )
{
    work->flag &= ~flag;
}

/*---------------------------------------------------------------------------*/

extern void *NewHindBullet( SVECTOR *pos, SVECTOR *trg, int hurt, int damage );

static int BulletDamage = 96;
static SVECTOR GunPos = {0, -1440, 2980};

/*---------------------------------------------------------------------------*/

static int Approach( short *cur, int trg, int range )
{
    int dis;

    dis = trg - *cur;

    if ( dis < -range )
    {
        *cur -= range;
    }
    else if ( dis > range )
    {
        *cur += range;
    }
    else
    {
        *cur += dis;
    }

    return *cur == trg;
}

static void UpdateWind( Work *work )
{
    OBJECT *body;
    int rot;

    body = &work->body;

    rot = body->rots[ 1 ].vy;
    rot = ( rot + work->wind_x ) & 4095;
    body->rots[ 1 ].vy = rot;

    rot = body->rots[ 2 ].vx;
    rot = ( rot + work->wind_y ) & 4095;
    body->rots[ 2 ].vx = rot;
}

static void UpdateFlybySound( Work *work )
{
    if ( work->se_tick_count > 0 && --work->se_tick_count == 0 )
    {
        GM_SeSetMode( &work->control.mov, work->se_num, GM_SEMODE_BOMB );
    }
}

static void UpdateRotorSound( Work *work )
{
    SVECTOR pos;

    (void)pos;

    if ( ( GV_Time & 3 ) == 0 )
    {
        /* Rotor sound */
        GM_SeSetMode( &work->control.mov, 182, GM_SEMODE_BOMB );
    }
}

static void CheckRouteEvent(Work *work)
{
    int dir;

    dir = (work->cur_route->pad & 0x300) >> 8;
    if (dir == 3)
    {
        GV_DestroyActor(work);
        return;
    }

    if (dir == 1)
    {
        if (Flag(work, 0x2))
        {
            work->attack = 1;
            work->attack_mode = (work->cur_route->pad & 0xe0) >> 5;
        }
        else
        {
            work->attack = 0;
            work->attack_mode = 0xFFFF;
            work->shot_num = 0;
        }
    }
    else if (dir == 2)
    {
        work->attack = 0;
        work->attack_mode = 0xFFFF;
        work->shot_num = 0;
    }
}

static void SetRoute(Work *work, int index)
{
    SVECTOR *event;
    int act;

    index--;
    work->route_no = index;

    event = work->routes[ index ];

    work->point_no = 1;
    work->cur_route = event;

    act = (event->pad & 0x1F) << 5;
    if (act != 0)
    {
        work->speed = act;
    }

    if (Flag(work, 0x10))
    {
        SetFlag( work, 0x20 );
        work->hover_time = 0;
        work->hover_init = 0;
        work->hover_state = 0;
        work->hover_height = work->control.mov.vy;
    }

    UnsetFlag( work, 0x80 );
    if (((work->cur_route->pad & 0xe0) >> 5) == 4)
    {
        SetFlag( work, 0x80 );
    }
}

static void SetNextRoute(Work *work)
{
    int con;

    con = (work->cur_route->pad & 0x1C00) >> 10;
    if (con == 0) con = work->route_no + 1;

    SetRoute(work, con);
}

static void UpdateRouteMovement( Work *work )
{
    SVECTOR dir, pos, trg, step;
    int dis, turn, max;

    work->next_point = 0;

    pos = work->control.mov;
    trg = *work->cur_route;

    if ( Flag(work, 0x1) )
    {
        pos.vy = trg.vy = 0;
    }

    GV_SubVec3( &trg, &pos, &dir );
    dis = GV_VecLen3( &dir );

    if ( dis < work->speed )
    {
        work->next_point = 1;
    }

    turn = GV_DiffDirS( work->control.turn.vy, GV_VecDir2( &dir ) );
    if ( turn < -24 )
    {
        turn = -24;
    }
    else if ( turn > 24 )
    {
        turn = 24;
    }

    work->control.turn.vy += turn;
    work->control.interp = 15;

    GV_LenVec3( &dir, &step, dis, work->speed );

    max = work->speed / 8;
    Approach( &work->control.step.vx, step.vx, max );
    Approach( &work->control.step.vz, step.vz, max );

    if ( Flag(work, 0x1) )
    {
        dis = GM_PlayerPosition.vy - ( work->control.mov.vy + work->gun.vy );
        if ( dis < -128 ) dis = -128;
        if ( dis > 128 ) dis = 128;
        work->control.step.vy = dis;
    }
    else
    {
        work->control.step.vy = 0;
    }
}

static void UpdateRoll( Work *work )
{
    CONTROL *ctrl;
    int dir, dis;

    ctrl = &work->control;
    dir = GV_DiffDirS( ctrl->turn.vy, ctrl->rot.vy );

    if ( dir == 0 )
    {
        if ( work->cur_roll < -4 )
        {
            work->cur_roll += 4;
        }
        else if ( work->cur_roll > 4 )
        {
            work->cur_roll -= 4;
        }
        else
        {
            work->cur_roll = 0;
        }
    }
    else if ( dir > 0 )
    {
        dis = work->roll - work->cur_roll;
        if ( dis < -16 )
        {
            work->cur_roll -= 16;
        }
        else if ( dis > 16 )
        {
            work->cur_roll += 16;
        }
        else
        {
            work->cur_roll += dis;
        }
    }
    else
    {
        dis = -work->roll - work->cur_roll;
        if ( dis < -16 )
        {
            work->cur_roll -= 16;
        }
        else if ( dis > 16 )
        {
            work->cur_roll += 16;
        }
        else
        {
            work->cur_roll += dis;
        }
    }

    ctrl->turn.vz += work->cur_roll;
}

static void UpdateCruiseMotion( Work *work )
{
    int time, step;

    time = GV_Time % 64;

    step = ( rsin( time * 64 ) - rsin( ( time - 1 ) * 64 ) ) / 8;
    work->control.step.vy += step;

    step = rsin( time * 64 ) * 48 / 4096;
    work->control.turn.vx = step + work->turn_x;

    step = rsin( time * 64 ) * 80 / 4096;
    work->control.turn.vz = step;
}

static void UpdateHover( Work *work )
{
    SVECTOR dir, pos, trg;
    int *adjust;
    SVECTOR *step, *turn;
    int phase, freq, valid, act, time, dis;

    adjust = work->hover_data;
    step = &work->control.step;
    turn = &work->control.turn;

    if ( work->hover_state > 0 )
    {
        phase = GV_Time % adjust[ 3 ];
        freq = 4096 / adjust[ 3 ];
        phase = rsin( freq * phase );
        phase = adjust[ 6 ] * phase / 4096;
        turn->vz = phase;
    }

    if ( work->hover_state < 2 )
    {
        phase = GV_Time % adjust[ 1 ];
        freq = 4096 / adjust[ 1 ];
        phase = rsin( freq * phase ) - rsin( freq * ( phase - 1 ) );
        phase = adjust[ 4 ] * phase / 4096;
        step->vy = phase;
    }

    switch ( work->hover_state )
    {
    case 0:
        if ( work->hover_init == 0 )
        {
            trg = GM_PlayerPosition;
            pos = work->control.mov;

            if ( Flag(work, 0x1) )
            {
                trg.vy = 0;
                pos.vy = 0;
            }
            else
            {
                trg = work->cur_route[ 1 ];
            }

            GV_SubVec3( &trg, &pos, &dir );
            work->turn_y = turn->vy + GV_DiffDirS( turn->vy, GV_VecDir2( &dir ) );
            GV_LenVec3( &dir, &work->next_dir, GV_VecLen3( &dir ), work->speed );
            work->hover_init = 1;
        }

        valid = Approach( &step->vx, 0, work->speed / 8 );
        valid += Approach( &step->vz, 0, work->speed / 8 );
        valid += Approach( &turn->vx, 0, 8 );
        valid += Approach( &turn->vy, work->turn_y, 24 );
        valid += Approach( &turn->vz, 0, 8 );

        if ( valid == 5 )
        {
            work->hover_init = 0;
            work->hover_state++;
        }
        break;
    case 1:
        if ( work->hover_init == 0 )
        {
            CheckRouteEvent( work );
            work->hover_init++;
        }

        if ( ++work->hover_time == adjust[ 0 ] )
        {
            work->hover_time = 0;
            work->hover_init = 0;
            work->hover_state++;
        }

        phase = GV_Time % adjust[ 2 ];
        freq = 4096 / adjust[ 2 ];
        phase = rsin( freq * phase );
        phase = adjust[ 5 ] * phase / 4096;
        turn->vx = work->turn_x + phase;
        break;
    case 2:
        if ( work->hover_init == 0 )
        {
            trg = work->cur_route[ 1 ];
            pos = work->control.mov;

            if ( Flag(work, 0x1) )
            {
                trg.vy = 0;
                pos.vy = 0;
            }

            GV_SubVec3( &trg, &pos, &dir );
            work->turn_y = turn->vy + GV_DiffDirS( turn->vy, GV_VecDir2( &dir ) );
            GV_LenVec3( &dir, &work->next_dir, GV_VecLen3( &dir ), work->speed );
            work->hover_init = 1;
        }

        valid = Approach( &turn->vx, work->turn_x, 8 );
        valid += Approach( &turn->vy, work->turn_y, 16 );

        if ( valid == 2 )
        {
            work->control.interp = 15;
            work->cur_route++;
            work->point_no++;

            act = ( work->cur_route->pad & 0x1F ) << 5;
            if ( act != 0 )
            {
                work->speed = act;
            }

            UnsetFlag( work, 0x80 );
            time = ( work->cur_route->pad & 0xE0 ) >> 5;
            if ( time == 4 )
            {
                SetFlag( work, 0x80 );
            }

            UnsetFlag( work, 0x20 );

            if ( Flag(work, 0x200) )
            {
                /* Fly-by from left or right */
                work->se_num = ( work->control.mov.vx < 0 ) ? 187 : 188;
                work->se_tick_count = 16;
            }

            SetFlag( work, 0x200 );
        }
        break;
    }

    if ( Flag(work, 0x1) )
    {
        dis = GM_PlayerPosition.vy - ( work->hover_height + work->gun.vy );
        if ( dis < -128 ) dis = -128;
        if ( dis > 128 ) dis = 128;
        step->vy += dis;
        work->hover_height += dis;
    }
}

static void UpdateHeading(Work *work)
{
    SVECTOR dir, pos;

    if (Flag(work, 0x80))
    {
        pos = GM_PlayerPosition;
        pos.vx = 0;
        GV_SubVec3(&pos, &work->control.mov, &dir);
        work->control.turn.vy = GV_VecDir2(&dir);
    }
}

static void CheckVisible(Work *work)
{
    if (work->control.mov.vz < -14000
        && work->control.mov.vx > -4000
        && work->control.mov.vx < 3000)
    {
        DG_InvisibleObjs(work->body.objs);
    }
    else
    {
        DG_VisibleObjs(work->body.objs);
    }
}

static void CheckEvent( Work *work )
{
    int mes1, mes2, mes3;
    int n_msg, arg;
    GV_MSG *msg;

    if ( Flag(work, 0x4) ) return;

    if ( GM_Weapon == WP_Stinger )
    {
        work->attack = 0;
        SetRoute( work, work->avoid );
        SetFlag( work, 0x4 );
        return;
    }

    mes1 = 0x5A47; /* "attack" */
    mes2 = 0x983F; /* "trace" */
    mes3 = 0x6A3E; /* "route" */

    if ( work->control.n_msg != 0 )
    {
        n_msg = work->control.n_msg;
        msg = &work->control.msg[ n_msg ] - 1;

        for ( ; n_msg > 0; n_msg--, msg-- )
        {
            if ( msg->message[ 0 ] == mes1 )
            {
                if ( msg->message[ 1 ] == 0 )
                {
                    UnsetFlag( work, 0x2 );
                }
                else
                {
                    SetFlag( work, 0x2 );
                }
            }
            else if ( msg->message[ 0 ] == mes2 )
            {
                if ( msg->message[ 1 ] == 0 )
                {
                    UnsetFlag( work, 0x1 | 0x10 );
                }
                else
                {
                    SetFlag( work, 0x1 );
                }
            }
            else if ( msg->message[ 0 ] == mes3 )
            {
                arg = msg->message[ 1 ];
                if ( arg >= 0 || arg < work->n_routes )
                {
                    work->attack = 0;
                    SetRoute( work, arg );
                }
            }
            else if ( msg->message[ 0 ] == 0xFFFA ) /* "height" */
            {
                work->attack_height[ 0 ] = msg->message[ 1 ];
                work->attack_height[ 1 ] = msg->message[ 2 ];
                SetFlag( work, IS_SET_ATTACK_HEIGHT );
            }
        }
    }
}

static void UpdateTarget( Work *work, int time )
{
    SVECTOR sv;
    int tmp, tmp2;

    switch ( work->attack_mode )
    {
    case 0:
        UnsetFlag( work, IS_NO_HIT );
        sv = DG_ZeroVector;
        sv.vz = 30000;
        DG_PutVector( &sv, &work->attack_to, 1 );
        break;
    case ATK_HORIZON:
        if ( time == 0 )
        {
            UnsetFlag( work, IS_NO_HIT );
            if ( ( work->control.rot.vy & 4095 ) < 2048 )
            {
                work->global2 = ATTACK_SPEED;
                work->attack_to.vx = work->stage.vx;
            }
            else
            {
                work->global2 = -ATTACK_SPEED;
                work->attack_to.vx = work->stage.vy;
            }

            UnsetFlag( work, IS_LEAN_ATTACK );

            if ( Flag(work, IS_SET_ATTACK_HEIGHT) )
            {
                work->attack_to.vy = work->attack_height[0];
                tmp2 = work->attack_height[1] - work->attack_height[0];
                if ( tmp2 != 0 )
                {
                    SetFlag( work, IS_LEAN_ATTACK );
                    tmp = ABS( work->stage.vy - work->stage.vx );
                    work->lean_level = -tmp2 / ( tmp / ATTACK_SPEED );
                }
            }
            else
            {
                work->attack_to.vy = GM_PlayerPosition.vy;
                work->attack_to.vy -= 450;
            }

            work->attack_to.vz = work->stage.vz;
            if ( ( GV_Time & 1 ) != 0 && !Flag( work, IS_SET_ATTACK_HEIGHT ) )
            {
                SetFlag( work, IS_LEAN_ATTACK );
                tmp = ABS( work->attack_to.vx - GM_PlayerPosition.vx );
                work->lean_level = 64;
                work->attack_to.vy += ( tmp / ATTACK_SPEED ) * 64;
            }

            UnsetFlag( work, IS_SET_ATTACK_HEIGHT );
        }
        else
        {
            if ( Flag(work, IS_LEAN_ATTACK) )
            {
                work->attack_to.vy -= work->lean_level;
            }

            work->attack_to.vx += work->global2;
        }
        break;
    case 2:
        if ( time == 0 )
        {
            SetFlag( work, IS_NO_HIT );

            sv = GM_PlayerPosition;
            sv.vy = GM_PlayerControl->levels[ 0 ] - 2000;

            tmp = GM_PlayerPosition.vz - work->control.mov.vz;
            if ( tmp > 0 )
            {
                sv.vz -= 2400;
            }
            else
            {
                sv.vz += 2400;
            }

            sv.vx -= work->control.step.vx * 4;
            work->attack_to = sv;
        }
        else
        {
            tmp = GM_PlayerPosition.vz - work->control.mov.vz;
            if ( tmp > 0 )
            {
                sv.vz -= 2400;
            }
            else
            {
                sv.vz += 2400;
            }

            work->attack_to.vx += work->control.step.vx / 2;
        }
        break;
    case 3:
        if ( time == 0 )
        {
            SetFlag( work, IS_NO_HIT );

            sv = GM_PlayerPosition;
            sv.vy = GM_PlayerControl->levels[ 0 ] - 2000;

            tmp = GM_PlayerPosition.vx - work->control.mov.vx;
            if ( tmp > 0 )
            {
                sv.vx -= 2400;
            }
            else
            {
                sv.vx += 2400;
            }

            sv.vz -= work->control.step.vz * 4;
            work->attack_to = sv;
        }
        else
        {
            tmp = GM_PlayerPosition.vx - work->control.mov.vx;
            if ( tmp > 0 )
            {
                sv.vx -= 2400;
            }
            else
            {
                sv.vx += 2400;
            }

            work->attack_to.vz += work->control.step.vz / 2;
        }
        break;
    default:
        printf( "invalid attack mode\n" );
        break;
    }
}

static void FireGun( Work *work, int shot )
{
    MATRIX rot;
    SVECTOR pos;
    DG_PRIM *prim;
    int sx, sy, x, y, w, h;
    POLY_FT4 *packs;

    UpdateTarget( work, shot );

    prim = work->prim;
    DG_InvisiblePrim( work->prim );

    if ( ( GV_Time & 1 ) != 0 )
    {
        if ( work->attack_to.vx >= work->stage.vx
             && work->attack_to.vx <= work->stage.vy )
        {
            DG_MovePos( &work->gun );
            ReadRotMatrix( &rot );

            DG_VisiblePrim( prim );
            DG_PutPrim( prim );

            sx = GV_RandU( 1024 ) % 2;
            sy = GV_RandU( 1024 ) % 2;
            x = work->tex->off_x;
            y = work->tex->off_y;
            w = work->tex->w;
            h = work->tex->h;

            packs = prim->packs[ GV_Time & 1 ];
            packs->u0 = packs->u2 = x + w * sx / 2;
            packs->u1 = packs->u3 = x + w * ( sx + 1 ) / 2 - 1;
            packs->v0 = packs->v1 = y + h * sy / 2;
            packs->v2 = packs->v3 = y + h * ( sy + 1 ) / 2 - 1;

            pos.vx = rot.t[ 0 ];
            pos.vy = rot.t[ 1 ];
            pos.vz = rot.t[ 2 ];

            NewHindBullet( &pos, &work->attack_to, !Flag(work, IS_NO_HIT), BulletDamage );

            /* Bullet sound */
            GM_SeSetMode( &work->control.mov, 180, 1 );
        }
    }
}

static void UpdateRoute(Work *work)
{
    int act;

    UpdateRouteMovement(work);
    if (work->next_point == 0) return;

    CheckRouteEvent(work);

    if (work->point_no == work->route_len[work->route_no])
    {
        SetNextRoute(work);
        return;
    }

    work->control.interp = 15;
    work->cur_route++;
    work->point_no++;

    act = (work->cur_route->pad & 0x1F) << 5;
    if (act != 0)
    {
        work->speed = act;
    }

    UnsetFlag( work, 0x80 );

    if (((work->cur_route->pad & 0xe0) >> 5) == 4)
    {
        SetFlag( work, 0x80 );
    }
}

static void UpdateMain(Work *work)
{
    int shot;

    CheckVisible(work);
    CheckEvent(work);

    if (Flag(work, 0x20))
    {
        UpdateHover(work);
    }
    else
    {
        UpdateRoute(work);
        UpdateCruiseMotion(work);
        UpdateRoll(work);
    }

    UpdateHeading(work);
    DG_InvisiblePrim(work->prim);

    if (work->attack == 1)
    {
        shot = work->shot_num;
        work->shot_num = shot + 1;
        FireGun(work, shot);
    }

    UpdateFlybySound(work);
}

static void Act(Work *work)
{
    CONTROL *ctrl;
    OBJECT *body;

    ctrl = &work->control;
    body = &work->body;

    GM_ActControl(ctrl);
    work->control.mov.vy += work->control.step.vy;
    GM_ActObject2(body);
    DG_GetLightMatrix(&ctrl->mov, work->light);

    UpdateWind(work);
    UpdateRotorSound(work);
    UpdateMain(work);
}

static void Die(Work *work)
{
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body);
    GM_FreePrim(work->prim);
}

static int ReadNodes( HZD_PAT *patrol, u_short *count, SVECTOR *node )
{
    int n_points;
    HZD_PTP *point;

    n_points = *count = patrol->n_points;
    point = patrol->points;
    while ( --n_points >= 0 )
    {
        node->vx = point->x;
        node->vy = point->y;
        node->vz = point->z;
        node->pad = point->command;
        point++;
        node++;
    }

    return 0;
}

static int InitRoute( Work *work )
{
    HZD_DEF *hzd;
    HZD_PAT *route;
    int n_routes, i, turn;
    u_short *n_points;

    hzd = work->control.map->hzd->def;
    route = hzd->routes;
    n_routes = hzd->n_routes;
    work->n_routes = n_routes;
    n_points = work->route_len;

    for ( i = 0; i < n_routes; i++, route++, n_points++ )
    {
        if ( ReadNodes( route, n_points, work->routes[ i ] ) < 0 ) goto exit;
    }

    work->speed = 32;

    if ( GCL_GetOption( 'r' ) != NULL )
    {
        SetRoute( work, GCL_StrToInt( GCL_NextStr() ) );

        turn = work->control.mov.vy;
        work->control.mov = *work->cur_route;
        work->control.mov.vy = turn;

        work->next_point = 0;
        UnsetFlag( work, 0x20 );
        return 0;
    }

exit:
    return -1;
}

static int InitPrim( Work *work )
{
    RECT *rect;
    DG_PRIM *prim;
    DG_TEX *tex;
    int i;
    POLY_FT4 *packs;

    rect = &work->rect;
    rect->x = rect->y = 400;
    rect->w = rect->h = 800;
    work->vert = DG_ZeroVector;
    prim = work->prim = GM_MakePrim( PRIM_TYPE, 1, &work->vert, rect );
    if ( work->prim == NULL ) return -1;

    tex = work->tex = DG_GetTexture( SOCOM_F );

    for ( i = 0; i < 2; i++ )
    {
        packs = prim->packs[ i ];
        setPolyFT4( packs );
        setRGB0( packs, 128, 128, 128 );
        setSemiTrans( packs, 1 );
        DG_SetPacketTextureUV( packs, tex );
        packs->tpage &= ~(3<<5);
        packs->tpage |= 1<<5;
    }

    DG_InvisiblePrim( prim );
    return 0;
}

static void ReadHoverData(Work *work)
{
    int i, *data;
    char *str;

    if (GCL_GetOption('h') == NULL) return;

    i = 0;
    data = work->hover_data;
    while ((str = GCL_NextStr()) != NULL)
    {
        if (i == 7) break;
        *data = GCL_StrToInt(str);
        data++;
        i++;
    }

    SetFlag( work, 0x10 );
}

static int GetResources( Work *work, int name, int where )
{
    CONTROL *ctrl;
    char *opt;
    OBJECT *body;
    int level, i;

    ctrl = &work->control;
    if ( GM_InitControl( ctrl, name, where ) < 0 ) return -1;

    GM_ConfigControlString( ctrl, GCL_GetOption( 'p' ), GCL_GetOption( 'd' ) );
    GM_ConfigControlAttribute( ctrl, RADAR_VISIBLE );
    GM_ConfigControlTrapCheck( ctrl );
    GM_ConfigControlHazard( ctrl, 0, -2, -2 );
    ctrl->seg_flag = HZD_SEG_NO_NAVIGATE;

    opt = GCL_GetOption( 'm' );
    if ( opt == NULL ) return -1;

    body = &work->body;
    GM_InitObject( body, GCL_StrToInt( opt ), BODY_FLAG, 0 );
    GM_ConfigObjectJoint( body );
    GM_ConfigObjectLight( body, work->light );

    work->attack = 0;
    work->attack_mode = 1;
    work->attack_to = DG_ZeroVector;
    work->flag = 0;
    work->unused = 0;
    work->shot_num = 0;
    work->hover_init = 0;
    work->hover_state = 0;
    work->global2 = 0;
    work->hover_height = 0;

    if ( GCL_GetOption( 'w' ) != NULL )
    {
        work->wind_x = GCL_StrToInt( GCL_NextStr() );
        work->wind_y = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        work->wind_x = 0;
        work->wind_y = 0;
    }

    if ( GCL_GetOption( 's' ) != NULL )
    {
        if ( GCL_StrToInt( GCL_NextStr() ) != 0 )
        {
            SetFlag( work, 0x1 );
        }
    }

    if ( GCL_GetOption( 'x' ) != NULL )
    {
        work->turn_x = ctrl->turn.vx = GCL_StrToInt( GCL_NextStr() );
    }

    if ( GCL_GetOption( 'z' ) != NULL )
    {
        work->roll = GCL_StrToInt( GCL_NextStr() );
    }

    opt = GCL_GetOption( 'b' );
    if ( opt != NULL )
    {
        GCL_StrToSV( opt, (short *)&work->stage );
    }
    else
    {
        work->stage = DG_ZeroVector;
    }

    opt = GCL_GetOption( 'e' );
    if ( opt != NULL )
    {
        work->end_proc = GCL_StrToInt( opt );
    }
    else
    {
        work->end_proc = -1;
    }

    if ( GCL_GetOption( 'g' ) != NULL )
    {
        GCL_StrToSV( GCL_NextStr(), (short *)&work->gun );
    }
    else
    {
        work->gun = GunPos;
    }

    if ( GCL_GetOption( 'a' ) != NULL )
    {
        work->avoid = GCL_StrToInt(GCL_NextStr());
    }
    else
    {
        work->avoid = 0;
    }

    if ( InitRoute( work ) < 0 ) return -1;
    if ( InitPrim( work ) < 0 ) return -1;

    ReadHoverData( work );

    level = GM_GameLevel;
    if ( level < GM_LEVEL_EASY ) level = GM_LEVEL_EASY;

    if ( GCL_GetOption( 'y' ) != NULL )
    {
        for ( i = 0; i < level; i++ )
        {
            GCL_GetNextInt();
        }

        BulletDamage = GCL_GetNextInt();
    }

    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewHind( int name, int where )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof( Work ) );
    if ( work == NULL ) return NULL;

    GV_SetNamedActor( work, Act, Die, "hind.c" );

    if ( GetResources( work, name, where ) < 0 )
    {
        GV_DestroyActor( work );
        return NULL;
    }

    return (void *)work;
}
