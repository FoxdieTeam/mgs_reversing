#include "zako.h"
#include "mgstype.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "enemy/asiato.h"

#define SEGMENT_ATR ( HZD_SEG_NO_PLAYER )

void s11e_zk11ecom_800D80E0( Work *work )
{
    VISION            *vision = &work->vision;
    RADAR_SIGHT_PARAM *r_param = &work->control.radar_param;

    r_param->dir = vision->facedir;
    r_param->dis = vision->length;
    r_param->range = vision->range * 2;
    r_param->r = 0;
}

void s11e_zk11ecom_800D810C( Work *work )
{
    unsigned short flags;
    if ( !( work->modetime[ 7 ] & 4 ) )
    {
        return;
    }

    flags = work->target->damaged;
    if ( flags & 6 )
    {
        work->modetime[ 6 ] |= 4;
        return;
    }

    flags = work->touch.damaged;
    if ( flags & 0x80 )
    {
        if ( ( GM_PlayerStatus & ( PLAYER_MOVE | PLAYER_CB_BOX ) ) == PLAYER_CB_BOX )
        {
            return;
        }
        work->modetime[ 6 ] |= 12;
    }
}

int s11e_zk11ecom_800D8190( HZD_HDL *hzd, SVECTOR *pos, SVECTOR *pos2 )
{
    int from;
    int to;

    from = HZD_GetAddress( hzd, pos, -1 );
    to = HZD_GetAddress( hzd, pos2, -1 );
    from &= 0xFF;
    to &= 0xFF;
    return HZD_ZoneDistance( hzd, from, to );
}

void s11e_zk11ecom_800D81F0( Work *work )
{
    CONTROL *ctrl;
    if ( !( work->modetime[ 7 ] & 1 ) )
    {
        return;
    }

    if ( work->act_status & 0x68 )
    {
        return;
    }

    ctrl = &work->control;

    if ( !( ctrl->map->index & GM_PlayerMap ) )
    {
        return;
    }

    if ( !GM_NoisePower )
    {
        return;
    }

    switch ( GM_NoisePower )
    {
    case 5:
        if ( GV_DiffVec3( &GM_NoisePosition, &ctrl->mov ) < 500 )
        {
            break;
        }
        return;
    case 200:
        if ( GV_DiffVec3( &GM_NoisePosition, &ctrl->mov ) < 8000 )
        {
            break;
        }
        return;
    case 255:
        break;
    case 100:
        if ( GV_DiffVec3( &GM_NoisePosition, &ctrl->mov ) < 8000 && s11e_zk11ecom_800D8190( ctrl->map->hzd, &ctrl->mov, &GM_NoisePosition ) < 300 )
        {
            work->modetime[ 6 ] |= 1;
            GM_NoiseLength = 0;
            GM_NoisePower  = 0;
            return;
        }
        return;
    default:
        return;
    }
    work->modetime[ 6 ] |= 1;
}

void s11e_zk11ecom_800D8370( Work *work )
{
    if ( work->modetime[ 7 ] & 2 && work->vision.pad == 2 && ( ( GM_PlayerStatus & PLAYER_CB_BOX ) == PLAYER_CB_BOX ) )
    {
        if ( ( GV_DiffVec3( &work->player_pos, &GM_PlayerPosition ) > 50 ) || ( work->player_dir != GM_WhereList[ 0 ]->rot.vy ) )
        {
            if ( ZAKO14Command.alert_mode != TOP_COMM_ALERT )
            {
                work->player_pos = GM_PlayerPosition;
                work->player_dir = GM_WhereList[ 0 ]->rot.vy;
                work->modetime[ 6 ] |= 0x2;
            }
            else
            {
                return;
            }
        }
        else
        {
            if ( GV_DiffVec3( &work->control.mov, &GM_PlayerPosition ) < 1500 )
            {
                work->modetime[ 6 ] |= 0x40;
            }
        }
        work->vision.pad = 0;
        work->modetime[ 6 ] |= 0x80;
    }
}

void s11e_zk11ecom_800D8498( Work *work )
{
    HZD_HDL *hzd;
    CONTROL *ctrl;
    VISION  *vision;

    if ( !( work->modetime[ 7 ] & 16 ) )
    {
        return;
    }

    ctrl = &work->control;
    if ( work->think2 == 5 )
    {
        return;
    }

    hzd = work->control.map->hzd;
    vision = &work->vision;
    if ( !( AsiatoCheck( hzd, &ctrl->mov ) ) )
    {
        return;
    }

    if ( SearchNearAsiato( hzd, &ctrl->mov, vision->facedir, vision->range, vision->length ) < 0 )
    {
        return;
    }

    work->modetime[ 6 ] |= 16;
}

void s11e_zk11ecom_800D8544( Work *work )
{
    work->modetime[ 6 ] = 0;
    s11e_zk11ecom_800D81F0( work );

    if ( ZAKO14Command.alert_mode != TOP_COMM_ALERT )
    {
        s11e_zk11ecom_800D810C( work );
        s11e_zk11ecom_800D8370( work );
        s11e_zk11ecom_800D8498( work );
    }
}

void s11e_zk11ecom_800D8598( Work *work )
{
    int val;
    val = work->vision.pad;
    switch ( val )
    {
        case 0:
            if ( work->field_B94 != 2 || !( GM_PlayerStatus & PLAYER_INTRUDE ) || work->vision.length == 0 )
            {
                work->field_B94 = 0;
                work->alert_level -= 4;
            }
            break;
        case 1:
            work->field_B94 = val;
            work->alert_level -= 1;
            break;
        case 2:
            work->field_B94 = val;
            work->alert_level += 1;
            break;
    }

    if ( work->alert_level < 0 )
    {
        work->alert_level = 0;
    }
    else if ( work->alert_level > 255 )
    {
        work->alert_level = 255;
    }
}

void s11e_zk11ecom_800D8668( Work *work )
{
    int dir;
    int dis;
    int diff;
    SVECTOR *pos;
    SVECTOR svec;
    CONTROL *ctrl;
    MAP *map;

    ctrl = &work->control;
    pos = &GM_PlayerPosition;
    GV_SubVec3( pos, &ctrl->mov, &svec );

    dir = GV_VecDir2( &svec );
    work->sn_dir = dir;
    dis = GV_VecLen3( &svec );

    work->sn_dis = dis;

    diff = pos->vy - work->control.mov.vy;
    if ( diff < 0 )
    {
        diff = work->control.mov.vy - pos->vy;
    }

    if ( !( work->control.map->index & GM_PlayerMap ) || GM_PlayerStatus & PLAYER_INTRUDE )
    {
        work->vision.pad = 0;
        return;
    }

    if ( ZAKO14Command.time % ZAKO14Command.n_watchers == work->param.index )
    {
        //ridiculous, but its the only way it matches
        if ( ZAKO14_EYE_LENGTH + 2000 >= dis )
        {
            if ( 2000 >= diff )
            {
                if ( dis < 500 || GV_DiffDirAbs( work->vision.facedir, dir ) < work->vision.range )
                {
                    map = work->control.map;
                    if ( !( HZD_OnlineHazardCheck( map->hzd, pos, &ctrl->mov, HZD_CHK_ALL, SEGMENT_ATR ) ) )
                    {
                        if ( !( GM_OnlineTargetCheckAny( &ctrl->mov, pos, map->index, &svec ) ) )
                        {
                            if ( work->vision.length < dis )
                            {
                                work->vision.pad = 1;
                            }
                            else
                            {
                                work->vision.pad = 2;
                            }
                        }
                        else
                        {
                            work->vision.pad = 0;
                        }
                    }
                    else
                    {
                        work->vision.pad = 0;
                    }
                }
                else
                {
                    work->vision.pad = 0;
                }
            }
            else
            {
                work->vision.pad = 0;
            }
        }
        else
        {
            work->vision.pad = 0;
        }
    }
}

void Zako11EActionMain_800D8830( Work *work )
{
    if ( work->act.motion1 < 0x31 )
    {
        s11e_zk11ecom_800D80E0( work );
        s11e_zk11ecom_800D8668( work );
        s11e_zk11ecom_800D8544( work );
        s11e_zk11ecom_800D8598( work );
        Zako11EThink_800D99B8( work );
        ZAKO11E_ExecPutChar_800D8080( work );
    }

    s10a_800CADC4( work );
}

void Zako11EPushMove_800D889C( Work *work )
{
    int s1;
    CONTROL *ctrl;
    TARGET *target;

    target = work->target;
    s1 = 0;
    if ( !( target->damaged & 0x8 ) )
    {
        return;
    }

    GV_AddVec3( &target->offset, &work->control.step, &work->control.step );
    target->damaged &= ~( 0x8 );

    if ( work->act.motion1 - 1 >= 2u )
    {
        return;
    }

    if ( target->offset.pad )
    {
        if ( GV_Time & 256 )
        {
            s1 = target->offset.pad * 1024;
            if ( !( work->param.index & 1 ) )
            {
                s1 = ( target->offset.pad + 2 ) * 1024;
            }
        }
        else
        {
            if ( work->param.index & 1 )
            {
                s1 = ( target->offset.pad + 2 ) * 1024;
            }
            else
            {
                s1 = target->offset.pad * 1024;
            }
        }
        s1 &= 0xFFF;
    }

    ctrl = &work->control;
    ctrl->turn.vy = s1;
    ctrl->r_sphere = GV_NearExp2( ctrl->r_sphere, work->act.field_1C );
}
