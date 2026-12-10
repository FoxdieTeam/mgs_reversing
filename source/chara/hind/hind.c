#include "game.h"

#include <stdio.h>

/*---------------------------------------------------------------------------*/

#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND )

#define SOCOM_F     GV_StrCode( "socom_f" )
#define PRIM_TYPE   ( DG_PRIM_POLY_FT4 | DG_PRIM_RECTANGLE )

typedef struct _Work {
    GV_ACT   actor;
    CONTROL  control;
    OBJECT   body;
    MATRIX   light[2];
    int      field_1C0; // unused
    int      field_1C4;
    int      flag;
    u_short  attack;
    u_short  attack_mode;
    SVECTOR  trg;
    SVECTOR  gun;
    short    field_1E0;
    short    field_1E2;
    short    field_1E4;
    char     pad1[2];
    short    field_1E8;
    short    field_1EA;
    short    height;
    short    field_1EE;
    short    speed;
    short    roll;
    short    wind_x;
    short    wind_y;
    SVECTOR  bound;
    u_short  n_routes;
    u_short  route_len[7];
    SVECTOR  routes[7][32];
    SVECTOR *cur_route;
    u_short  route_no;
    u_short  point_no;
    int      next_point;
    int      avoid;
    int      end_proc; // unused
    DG_PRIM *prim;
    SVECTOR  vert;
    RECT     rect;
    DG_TEX  *tex;
    int      field_93C[7];
    int      field_958;
    int      turn_x;
    int      turn_y;
    int      turn_z;
    SVECTOR  next_dir;
    char     pad2[8];
    short    se_count;
    short    se_id;
} Work;

/*---------------------------------------------------------------------------*/

extern void *NewHindBullet( SVECTOR *pos, SVECTOR *trg, int hurt, int damage );

static int BulletDamage = 96;
static SVECTOR GunPos = {0, -1440, 2980};

/*---------------------------------------------------------------------------*/

static int s11d_hind_800C976C( short *val, int trg, int range )
{
    int dis;

    dis = trg - *val;

    if ( dis < -range )
    {
        *val -= range;
    }
    else if ( dis > range )
    {
        *val += range;
    }
    else
    {
        *val += dis;
    }

    return *val == trg;
}

static void s11d_hind_800C97B8( Work *work )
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

static void s11d_hind_800C97F0( Work *work )
{
    if ( work->se_count > 0 && --work->se_count == 0 )
    {
        GM_SeSetMode( &work->control.mov, work->se_id, GM_SEMODE_BOMB );
    }
}

static void s11d_hind_800C9838( Work *work )
{
    SVECTOR pos;

    (void)pos;

    if ( ( GV_Time & 3 ) == 0 )
    {
        GM_SeSetMode( &work->control.mov, 182, GM_SEMODE_BOMB );
    }
}

static void s11d_hind_800C9870(Work *work)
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
        if (work->flag & 0x2)
        {
            work->attack = 1;
            work->attack_mode = (work->cur_route->pad & 0xe0) >> 5;
        }
        else
        {
            work->attack = 0;
            work->attack_mode = 0xFFFF;
            work->field_1C4 = 0;
        }
    }
    else if (dir == 2)
    {
        work->attack = 0;
        work->attack_mode = 0xFFFF;
        work->field_1C4 = 0;
    }
}

static void s11d_hind_800C9908(Work *work, int index)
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

    if (work->flag & 0x10)
    {
        work->flag |= 0x20;
        work->field_958 = 0;
        work->field_1EA = 0;
        work->field_1E8 = 0;
        work->height = work->control.mov.vy;
    }

    work->flag &= ~0x80;
    if (((work->cur_route->pad & 0xe0) >> 5) == 4)
    {
        work->flag |= 0x80;
    }
}

static void s11d_hind_800C99A8(Work *work)
{
    int con;

    con = (work->cur_route->pad & 0x1C00) >> 10;
    if (con == 0) con = work->route_no + 1;

    s11d_hind_800C9908(work, con);
}

static void s11d_hind_800C99F4( Work *work )
{
    SVECTOR dir, pos, trg, step;
    int dis, turn, max;

    work->next_point = 0;

    pos = work->control.mov;
    trg = *work->cur_route;

    if ( work->flag & 0x1 )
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
    s11d_hind_800C976C( &work->control.step.vx, step.vx, max );
    s11d_hind_800C976C( &work->control.step.vz, step.vz, max );

    if ( work->flag & 0x1 )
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

static void s11d_hind_800C9B94( Work *work )
{
    CONTROL *ctrl;
    int dir, dis;

    ctrl = &work->control;
    dir = GV_DiffDirS( ctrl->turn.vy, ctrl->rot.vy );

    if ( dir == 0 )
    {
        if ( work->turn_z < -4 )
        {
            work->turn_z += 4;
        }
        else if ( work->turn_z > 4 )
        {
            work->turn_z -= 4;
        }
        else
        {
            work->turn_z = 0;
        }
    }
    else if ( dir > 0 )
    {
        dis = work->roll - work->turn_z;
        if ( dis < -16 )
        {
            work->turn_z -= 16;
        }
        else if ( dis > 16 )
        {
            work->turn_z += 16;
        }
        else
        {
            work->turn_z += dis;
        }
    }
    else
    {
        dis = -work->roll - work->turn_z;
        if ( dis < -16 )
        {
            work->turn_z -= 16;
        }
        else if ( dis > 16 )
        {
            work->turn_z += 16;
        }
        else
        {
            work->turn_z += dis;
        }
    }

    ctrl->turn.vz += work->turn_z;
}

static void s11d_hind_800C9C7C( Work *work )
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

static void s11d_hind_800C9D60( Work *work )
{
    SVECTOR dir, pos, trg;
    int *adjust;
    SVECTOR *step, *turn;
    int phase, freq, valid, act, time, dis;

    adjust = work->field_93C;
    step = &work->control.step;
    turn = &work->control.turn;

    if ( work->field_1E8 > 0 )
    {
        phase = GV_Time % adjust[ 3 ];
        freq = 4096 / adjust[ 3 ];
        phase = rsin( freq * phase );
        phase = adjust[ 6 ] * phase / 4096;
        turn->vz = phase;
    }

    if ( work->field_1E8 < 2 )
    {
        phase = GV_Time % adjust[ 1 ];
        freq = 4096 / adjust[ 1 ];
        phase = rsin( freq * phase ) - rsin( freq * ( phase - 1 ) );
        phase = adjust[ 4 ] * phase / 4096;
        step->vy = phase;
    }

    switch ( work->field_1E8 )
    {
    case 0:
        if ( work->field_1EA == 0 )
        {
            trg = GM_PlayerPosition;
            pos = work->control.mov;

            if ( work->flag & 0x1 )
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
            work->field_1EA = 1;
        }

        valid = s11d_hind_800C976C( &step->vx, 0, work->speed / 8 );
        valid += s11d_hind_800C976C( &step->vz, 0, work->speed / 8 );
        valid += s11d_hind_800C976C( &turn->vx, 0, 8 );
        valid += s11d_hind_800C976C( &turn->vy, work->turn_y, 24 );
        valid += s11d_hind_800C976C( &turn->vz, 0, 8 );

        if ( valid == 5 )
        {
            work->field_1EA = 0;
            work->field_1E8++;
        }
        break;
    case 1:
        if ( work->field_1EA == 0 )
        {
            s11d_hind_800C9870( work );
            work->field_1EA++;
        }

        if ( ++work->field_958 == adjust[ 0 ] )
        {
            work->field_958 = 0;
            work->field_1EA = 0;
            work->field_1E8++;
        }

        phase = GV_Time % adjust[ 2 ];
        freq = 4096 / adjust[ 2 ];
        phase = rsin( freq * phase );
        phase = adjust[ 5 ] * phase / 4096;
        turn->vx = work->turn_x + phase;
        break;
    case 2:
        if ( work->field_1EA == 0 )
        {
            trg = work->cur_route[ 1 ];
            pos = work->control.mov;

            if ( work->flag & 0x1 )
            {
                trg.vy = 0;
                pos.vy = 0;
            }

            GV_SubVec3( &trg, &pos, &dir );
            work->turn_y = turn->vy + GV_DiffDirS( turn->vy, GV_VecDir2( &dir ) );
            GV_LenVec3( &dir, &work->next_dir, GV_VecLen3( &dir ), work->speed );
            work->field_1EA = 1;
        }

        valid = s11d_hind_800C976C( &turn->vx, work->turn_x, 8 );
        valid += s11d_hind_800C976C( &turn->vy, work->turn_y, 16 );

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

            work->flag &= ~0x80;
            time = ( work->cur_route->pad & 0xE0 ) >> 5;
            if ( time == 4 )
            {
                work->flag |= 0x80;
            }

            work->flag &= ~0x20;

            if ( work->flag & 0x200 )
            {
                work->se_id = ( work->control.mov.vx < 0 ) ? 187 : 188;
                work->se_count = 16;
            }

            work->flag |= 0x200;
        }
        break;
    }

    if ( work->flag & 0x1 )
    {
        dis = GM_PlayerPosition.vy - ( work->height + work->gun.vy );
        if ( dis < -128 ) dis = -128;
        if ( dis > 128 ) dis = 128;
        step->vy += dis;
        work->height += dis;
    }
}

static void s11d_hind_800CA424(Work *work)
{
    SVECTOR dis, pos;

    if ((work->flag >> 7) & 0x1)
    {
        pos = GM_PlayerPosition;
        pos.vx = 0;
        GV_SubVec3(&pos, &work->control.mov, &dis);
        work->control.turn.vy = GV_VecDir2(&dis);
    }
}

static void s11d_hind_800CA49C(Work *work)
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

static void s11d_hind_800CA504( Work *work )
{
    int mes1, mes2, mes3;
    int n_msg, arg;
    GV_MSG *msg;

    if ( work->flag & 0x4 ) return;

    if ( GM_Weapon == WP_Stinger )
    {
        work->attack = 0;
        s11d_hind_800C9908( work, work->avoid );
        work->flag |= 0x4;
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
                    // FIXME: duplicated
                    work->flag &= ~0x2;
                    work->flag &= ~0x2;
                }
                else
                {
                    work->flag |= 0x2;
                }
            }
            else if ( msg->message[ 0 ] == mes2 )
            {
                if ( msg->message[ 1 ] == 0 )
                {
                    // FIXME: duplicated
                    work->flag &= ~0x11;
                    work->flag &= ~0x11;
                }
                else
                {
                    work->flag |= 0x1;
                }
            }
            else if ( msg->message[ 0 ] == mes3 )
            {
                arg = msg->message[ 1 ];
                if ( arg >= 0 || arg < work->n_routes )
                {
                    work->attack = 0;
                    s11d_hind_800C9908( work, arg );
                }
            }
            else if ( msg->message[ 0 ] == 0xFFFA ) /* "height" */
            {
                work->field_1E0 = msg->message[ 1 ];
                work->field_1E2 = msg->message[ 2 ];
                work->flag |= 0x100;
            }
        }
    }
}

static void s11d_hind_800CA6D8( Work *work, int count )
{
    SVECTOR trg;
    int dis, len;

    switch ( work->attack_mode )
    {
    case 0:
        work->flag &= ~0x8;
        trg = DG_ZeroVector;
        trg.vz = 30000;
        DG_PutVector( &trg, &work->trg, 1 );
        break;
    case 1:
        if ( count == 0 )
        {
            work->flag &= ~0x8;

            if ( ( work->control.rot.vy & 4095 ) < 2048 )
            {
                work->field_1EE = 160;
                work->trg.vx = work->bound.vx;
            }
            else
            {
                work->field_1EE = -160;
                work->trg.vx = work->bound.vy;
            }

            work->flag &= ~0x40;

            if ( work->flag & 0x100 )
            {
                work->trg.vy = work->field_1E0;
                dis = work->field_1E2 - work->field_1E0;

                if ( dis != 0 )
                {
                    work->flag |= 0x40;

                    len = ABS( work->bound.vy - work->bound.vx );
                    work->field_1E4 = -dis / ( len / 160 );
                }
            }
            else
            {
                work->trg.vy = GM_PlayerPosition.vy - 450;
            }

            work->trg.vz = work->bound.vz;

            if ( ( GV_Time & 1 ) != 0 && !(work->flag & 0x100) )
            {
                work->flag |= 0x40;

                len = ABS( work->trg.vx - GM_PlayerPosition.vx );
                work->field_1E4 = 64;
                work->trg.vy += ( len / 160 ) * 64;
            }

            work->flag &= ~0x100;
        }
        else
        {
            if ( work->flag & 0x40 )
            {
                work->trg.vy -= work->field_1E4;
            }

            work->trg.vx += work->field_1EE;
        }
        break;
    case 2:
        if ( count == 0 )
        {
            work->flag |= 0x8;

            trg = GM_PlayerPosition;
            trg.vy = GM_PlayerControl->levels[ 0 ] - 2000;

            len = GM_PlayerPosition.vz - work->control.mov.vz;
            if ( len > 0 )
            {
                trg.vz -= 2400;
            }
            else
            {
                trg.vz += 2400;
            }

            trg.vx -= work->control.step.vx * 4;
            work->trg = trg;
        }
        else
        {
            len = GM_PlayerPosition.vz - work->control.mov.vz;
            if ( len > 0 )
            {
                trg.vz -= 2400;
            }
            else
            {
                trg.vz += 2400;
            }

            work->trg.vx += work->control.step.vx / 2;
        }
        break;
    case 3:
        if ( count == 0 )
        {
            work->flag |= 0x8;

            trg = GM_PlayerPosition;
            trg.vy = GM_PlayerControl->levels[ 0 ] - 2000;

            len = GM_PlayerPosition.vx - work->control.mov.vx;
            if ( len > 0 )
            {
                trg.vx -= 2400;
            }
            else
            {
                trg.vx += 2400;
            }

            trg.vz -= work->control.step.vz * 4;
            work->trg = trg;
        }
        else
        {
            len = GM_PlayerPosition.vx - work->control.mov.vx;
            if ( len > 0 )
            {
                trg.vx -= 2400;
            }
            else
            {
                trg.vx += 2400;
            }

            work->trg.vz += work->control.step.vz / 2;
        }
        break;
    default:
        printf( "invalid attack mode\n" );
        break;
    }
}

static void s11d_hind_800CABA8( Work *work, int count )
{
    MATRIX rot;
    SVECTOR pos;
    DG_PRIM *prim;
    int sx, sy, x, y, w, h;
    POLY_FT4 *packs;

    s11d_hind_800CA6D8( work, count );

    prim = work->prim;
    DG_InvisiblePrim( work->prim );

    if ( ( GV_Time & 1 ) != 0 )
    {
        if ( work->trg.vx >= work->bound.vx
             && work->trg.vx <= work->bound.vy )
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

            NewHindBullet( &pos, &work->trg, (work->flag & 0x8) <= 0, BulletDamage );
            GM_SeSetMode( &work->control.mov, 180, 1 );
        }
    }
}

static void s11d_hind_800CAD9C(Work *work)
{
    int act;

    s11d_hind_800C99F4(work);

    if (work->next_point == 0) return;

    s11d_hind_800C9870(work);

    if (work->point_no == work->route_len[work->route_no])
    {
        s11d_hind_800C99A8(work);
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

    work->flag &= ~0x80;

    if (((work->cur_route->pad & 0xe0) >> 5) == 4)
    {
        work->flag |= 0x80;
    }
}

static void s11d_hind_800CAE6C(Work *work)
{
    int count;

    s11d_hind_800CA49C(work);
    s11d_hind_800CA504(work);

    if (work->flag & 0x20)
    {
        s11d_hind_800C9D60(work);
    }
    else
    {
        s11d_hind_800CAD9C(work);
        s11d_hind_800C9C7C(work);
        s11d_hind_800C9B94(work);
    }

    s11d_hind_800CA424(work);
    DG_InvisiblePrim(work->prim);

    if (work->attack == 1)
    {
        count = work->field_1C4;
        work->field_1C4 = count + 1;
        s11d_hind_800CABA8(work, count);
    }

    s11d_hind_800C97F0(work);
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

    s11d_hind_800C97B8(work);
    s11d_hind_800C9838(work);
    s11d_hind_800CAE6C(work);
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
        s11d_hind_800C9908( work, GCL_StrToInt( GCL_NextStr() ) );

        turn = work->control.mov.vy;
        work->control.mov = *work->cur_route;
        work->control.mov.vy = turn;

        work->next_point = 0;
        work->flag &= ~0x20;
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

static void s11d_hind_800CB310(Work *work)
{
    int i, *data;
    char *str;

    if (GCL_GetOption('h') == NULL) return;

    i = 0;
    data = work->field_93C;
    while ((str = GCL_NextStr()) != NULL)
    {
        if (i == 7) break;
        *data = GCL_StrToInt(str);
        data++;
        i++;
    }

    work->flag |= 0x10;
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
    work->trg = DG_ZeroVector;
    work->flag = 0;
    work->field_1C0 = 0;
    work->field_1C4 = 0;
    work->field_1EA = 0;
    work->field_1E8 = 0;
    work->field_1EE = 0;
    work->height = 0;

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
            work->flag |= 0x1;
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
        GCL_StrToSV( opt, (short *)&work->bound );
    }
    else
    {
        work->bound = DG_ZeroVector;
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

    s11d_hind_800CB310( work );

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
