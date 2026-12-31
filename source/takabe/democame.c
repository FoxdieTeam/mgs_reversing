#include "democame.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

static void MakeTarget( SVECTOR *pos, SVECTOR *trg, SVECTOR *rot, int *track );
static void MakeCamera( SVECTOR *pos, SVECTOR *trg, SVECTOR *rot, int *track );

/*---------------------------------------------------------------------------*/

static void SetCameraType( DemoCameraWork *work )
{
    switch ( work->type )
    {
    case 0:
        break;
    case 1:
        MakeTarget( &work->position, &work->target, &work->rotate, &work->track );
        break;
    case 2:
        MakeCamera( &work->position, &work->target, &work->rotate, &work->track );
        break;
    }
}

static void MakeRotate( SVECTOR *pos, SVECTOR *trg, SVECTOR *rot, int *track )
{
    SVECTOR tmp;

    GV_SubVec3( trg, pos, &tmp );
    *track = GV_VecLen3( &tmp );

    rot->vz = 0;
    rot->vy = GV_VecDir2( &tmp );
    rot->vx = ratan2( -tmp.vy, SquareRoot0( tmp.vx * tmp.vx + tmp.vz * tmp.vz ) );
}

static void MakeTarget( SVECTOR *pos, SVECTOR *trg, SVECTOR *rot, int *track )
{
    SVECTOR tmp;

    GV_DirVec3( rot, *track, &tmp );
    GV_AddVec3( pos, &tmp, trg );
}

static void MakeCamera( SVECTOR *pos, SVECTOR *trg, SVECTOR *rot, int *track )
{
    SVECTOR tmp;

    GV_DirVec3( rot, *track, &tmp );
    GV_SubVec3( trg, &tmp, pos );
}

static int InterpExp2( int from, int to, int interp )
{
    return GV_NearExp2( from, to );
}

static int InterpExp4( int from, int to, int interp )
{
    return GV_NearExp4( from, to );
}

static int InterpExp8( int from, int to, int interp )
{
    return GV_NearExp8( from, to );
}

static int InterpLinear( int from, int to, int interp )
{
    return GV_NearTime( from, to, interp );
}

static void InterpExp2V( SVECTOR *from, SVECTOR *to, int interp )
{
    GV_NearExp2V( (short *)from, (short *)to, 3 );
}

static void InterpExp4V( SVECTOR *from, SVECTOR *to, int interp )
{
    GV_NearExp4V( (short *)from, (short *)to, 3 );
}

static void InterpExp8V( SVECTOR *from, SVECTOR *to, int interp )
{
    GV_NearExp8V( (short *)from, (short *)to, 3 );
}

static void InterpExpLinearV( SVECTOR *from, SVECTOR *to, int interp )
{
    GV_NearTimeV( (short *)from, (short *)to, interp, 3 );
}

static void InterpExp2PV( SVECTOR *from, SVECTOR *to, int interp )
{
    GV_NearExp2PV( (short *)from, (short *)to, 3 );
}

static void InterpExp4PV( SVECTOR *from, SVECTOR *to, int interp )
{
    GV_NearExp4PV( (short *)from, (short *)to, 3 );
}

static void InterpExp8PV( SVECTOR *from, SVECTOR *to, int interp )
{
    GV_NearExp8PV( (short *)from, (short *)to, 3 );
}

static void InterpExpLinearPV( SVECTOR *from, SVECTOR *to, int interp )
{
    GV_NearTimePV( (short *)from, (short *)to, interp, 3 );
}

static INTERPINT TrackInterpFunctions[] = {
    InterpExp2,
    InterpExp4,
    InterpExp8,
    InterpLinear
};

static INTERPVEC PositionInterpFunctions[] = {
    InterpExp2V,
    InterpExp4V,
    InterpExp8V,
    InterpExpLinearV
};

static INTERPVEC RotationInterpFunctions[] = {
    InterpExp2PV,
    InterpExp4PV,
    InterpExp8PV,
    InterpExpLinearPV
};

static void NextKeyframe( DemoCameraWork *work, DEMOCAMKEY *key )
{
    int mode;

    switch ( key->type )
    {
    case 0:
        work->key_position = key->pos;
        work->key_target = key->arg;
        MakeRotate( &work->key_position, &work->key_target, &work->key_rotate, &work->key_track );
        work->type = 0;
        break;
    case 1:
        work->key_position = key->pos;
        work->key_rotate.vx = key->arg.vx;
        work->key_rotate.vy = key->arg.vy;
        work->key_rotate.vz = 0;
        work->key_track = key->arg.vz;
        MakeTarget( &work->key_position, &work->key_target, &work->key_rotate, &work->key_track );
        work->type = 1;
        break;
    case 2:
        work->key_target = key->pos;
        work->key_rotate.vx = key->arg.vx;
        work->key_rotate.vy = key->arg.vy;
        work->key_rotate.vz = 0;
        work->key_track = key->arg.vz;
        MakeCamera( &work->key_position, &work->key_target, &work->key_rotate, &work->key_track );
        work->type = 2;
        break;
    }

    work->mode = key->mode;
    work->time = key->time;
    work->flag = key->flag;

    mode = work->mode;
    work->interp1 = TrackInterpFunctions[ mode ];
    work->interp2 = PositionInterpFunctions[ mode ];
    work->interp3 = RotationInterpFunctions[ mode ];
}

static void Act( DemoCameraWork *work )
{
    int time, flag;

    if ( work->done != 0 ) return;

    time = work->time - 1;
    flag = work->flag;

    if ( flag & 0x1 )
    {
        SVECTOR *dst, *vec;

        dst = &work->position;
        vec = work->set_position;
        if ( vec == NULL )
        {
            vec = &work->key_position;
        }

        if ( time == 0 )
        {
            *dst = *vec;
        }
        else
        {
            work->interp2( dst, vec, time );
        }
    }

    if ( flag & 0x2 )
    {
        SVECTOR *dst, *vec;

        dst = &work->target;
        vec = work->set_target;
        if ( vec == NULL )
        {
            vec = &work->key_target;
        }

        if ( time == 0 )
        {
            *dst = *vec;
        }
        else
        {
            work->interp2( dst, vec, time );
        }
    }

    if ( flag & 0x4 )
    {
        SVECTOR *dst, *vec;

        dst = &work->rotate;
        vec = work->set_rotate;
        if ( vec == NULL )
        {
            vec = &work->key_rotate;
        }

        if ( time == 0 )
        {
            *dst = *vec;
        }
        else
        {
            work->interp3( dst, vec, time );
        }
    }

    if ( flag & 0x8 )
    {
        int *track;

        track = work->set_track;
        if ( track == NULL )
        {
            track = &work->key_track;
        }

        if ( time == 0 )
        {
            work->track = *track;
        }
        else
        {
            work->track = work->interp1( work->track, *track, time );
        }
    }

    if ( flag & 0x10 )
    {
        SVECTOR *vec;

        vec = work->set_position;
        if ( vec == NULL )
        {
            vec = &work->key_position;
        }

        work->position = *vec;
    }

    if ( flag & 0x20 )
    {
        SVECTOR *vec;

        vec = work->set_target;
        if ( vec == NULL )
        {
            vec = &work->key_target;
        }

        work->target = *vec;
    }

    if ( flag & 0x40 )
    {
        SVECTOR *vec;

        vec = work->set_rotate;
        if ( vec == NULL )
        {
            vec = &work->key_rotate;
        }

        work->rotate = *vec;
    }

    if ( flag & 0x80 )
    {
        int *track;

        track = work->set_track;
        if ( track == NULL )
        {
            track = &work->key_track;
        }

        work->track = *track;
    }

    if ( flag & 0x100 )
    {
        work->position = GM_Camera.position;
    }

    if ( flag & 0x200 )
    {
        work->target = GM_Camera.target;
    }

    if ( flag & 0x400 )
    {
        work->rotate = GM_Camera.rotate;
    }

    if ( flag & 0x800 )
    {
        work->track = GM_Camera.track;
    }

    if ( --work->time <= 0 )
    {
        SetCameraType( work );
        NextKeyframe( work, work->key );
        work->key++;
        work->n_keys++;

        if ( work->mode == -1 )
        {
            work->done = 1;
        }
        else
        {
            work->time -= work->key[ -2 ].time;
        }
    }

    work->frame++;
}

static void Die( void )
{
    /* do nothing */
}

/*---------------------------------------------------------------------------*/

void *NewDemoCamera( DEMOCAMKEY *keys )
{
    DemoCameraWork *work;

    work = GV_NewActor( GV_ACTOR_AFTER, sizeof(DemoCameraWork) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "democame.c" );
        work->position = GM_RenderCamera.position;
        work->target = GM_RenderCamera.target;
        work->rotate = GM_RenderCamera.rotate;
        work->track = GM_RenderCamera.track;
        work->type = GM_RenderCamera.type;
        SetCameraType( work );
        NextKeyframe( work, keys );
        work->key = keys + 1;
        work->n_keys = 1;
    }
    return (void *)work;
}
