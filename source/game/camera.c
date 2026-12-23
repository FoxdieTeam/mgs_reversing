#define __GAME_CAMERA_C__
#include "camera.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"

STATIC int     SECTION(".sbss") dword_800ABA84; // UNUSED
STATIC SVECTOR SECTION(".sbss") svec_800ABA88;
STATIC int     SECTION(".sbss") dword_800ABA90;
STATIC int     SECTION(".sbss") dword_800ABA94;

int SECTION(".sbss") GM_CameraShakeOffset;
int SECTION(".sbss") GM_event_camera_flag;

int      GM_CameraTrackSave = 10000;
SVECTOR  GM_CameraRotateSave = { 640, 2048, 0, 0 };
int      GM_CameraTrackOrg = 10000;

STATIC int      GM_CameraFirstPersonOrg = 0;
STATIC int      GM_CameraFlagsOrg = 0;
STATIC HZD_TRP *GM_800AB444 = NULL;
STATIC int      GM_800AB448 = 0;

static GM_CameraSet SECTION(".bss") event_camera;

char                SECTION(".bss") gap_800B7714[ 4 ]; // TODO
GM_EventCamera      SECTION(".bss") GM_CameraList[ 8 ];
GM_SnakeCameraWork  SECTION(".bss") GM_SnakeCamera;
GM_CameraSystemWork SECTION(".bss") GM_Camera;
char                SECTION(".bss") gap_800B7864[ 4 ]; // TODO
GM_CameraSet        SECTION(".bss") GM_RenderCamera;
char                SECTION(".bss") gap_800B788C[ 4 ]; // TODO

#ifdef PAL
static const unsigned short dword_80010C60[][2] =
{
    { 0, 0 },
    { 1, 0x1E },
    { 2, 0x1E },
    { 3, 0x1E },
    { 3, 0x14 },
    { 3, 0xA },
    { 3, 0x5 },
    { 3, 0x3 }
};
#else
static const u_int dword_80010C60[] =
{
    0,
    0x1E0001,
    0x1E0002,
    0x1E0003,
    0x140003,
    0xA0003,
    0x50003,
    0x30003
};
#endif


/*
Camera Attributes:
 FLY: SVECTOR;
 TRG: SVECTOR;
 ROT: SVECTOR;
 TRK: INT;
 POS: INT;
 ANG: SHORT?
 TYPE: UNSIGNED INT (FLAG);
*/

static void MakeRotate( SVECTOR *cam, SVECTOR *trg, SVECTOR *rot, int *track );
static void MakeTarget( SVECTOR *cam, SVECTOR *trg, SVECTOR *rot, int *track );
static void MakeCamera( SVECTOR *cam, SVECTOR *trg, SVECTOR *rot, int *track );

STATIC void sub_8002FAAC(SVECTOR *eye, SVECTOR *center, SVECTOR *rotate, int *track);
STATIC void sub_8002FCF0(void);
STATIC void sub_800303E0(SVECTOR *arg0);

static inline int Bound(int v, int l, int h)
{
    if (v < l) v = l;
    if (v > h) v = h;
    return v;
}

#ifdef PAL
static void BoundTrace(int which)
{
    GM_Camera.position.vx = Bound(GM_Camera.position.vx, GM_Camera.bound2[which].vx, GM_Camera.bound1[which].vx);
    GM_Camera.position.vy = Bound(GM_Camera.position.vy, GM_Camera.bound2[which].vy, GM_Camera.bound1[which].vy);
    GM_Camera.position.vz = Bound(GM_Camera.position.vz, GM_Camera.bound2[which].vz, GM_Camera.bound1[which].vz);
}
#else
static void BoundTrace(int which)
{
    SVECTOR *pos;

    pos = &GM_Camera.position;
    pos->vx = Bound(pos->vx, GM_Camera.bound2[which].vx, GM_Camera.bound1[which].vx);
    pos->vy = Bound(pos->vy, GM_Camera.bound2[which].vy, GM_Camera.bound1[which].vy);
    pos->vz = Bound(pos->vz, GM_Camera.bound2[which].vz, GM_Camera.bound1[which].vz);
}
#endif

static void CushionTrace(SVECTOR *trg, SVECTOR *mov)
{
    trg->vx = GV_NearRange(trg->vx, mov->vx, 500);
    trg->vz = GV_NearRange(trg->vz, mov->vz, 500);
    trg->vy = GV_NearRange(trg->vy, mov->vy, 150);
}

#ifdef PAL
static void LimitTrace(SVECTOR *trg, int which)
{
    trg->vx = Bound(trg->vx, GM_Camera.limit2[which].vx, GM_Camera.limit1[which].vx);
    trg->vy = Bound(trg->vy, GM_Camera.limit2[which].vy, GM_Camera.limit1[which].vy);
    trg->vz = Bound(trg->vz, GM_Camera.limit2[which].vz, GM_Camera.limit1[which].vz);
}
#else
static void LimitTrace(SVECTOR *trg, int which)
{
    trg->vx = Bound(trg->vx, GM_Camera.limit2[which].vx, GM_Camera.limit1[which].vx);
    trg->vy = Bound(trg->vy, GM_Camera.limit2[which].vy, GM_Camera.limit1[which].vy);
    trg->vz = Bound(trg->vz, GM_Camera.limit2[which].vz, GM_Camera.limit1[which].vz);
}
#endif

static void SaturatedAdd( SVECTOR *vec1, SVECTOR *vec2, SVECTOR *vec3 )
{
    short *v1, *v2, *v3;
    int    i, val;

    v1 = (short *)vec1;
    v2 = (short *)vec2;
    v3 = (short *)vec3;
    for ( i = 0; i < 3; i++, v1++, v2++, v3++ )
    {
        val = *v1 + *v2;
        if ( val != (short)val ) val = ( val < 0 ) ? 0x8000 : 0x7FFF;
        *v3 = val;
    }
}

static void SaturatedSub( SVECTOR *vec1, SVECTOR *vec2, SVECTOR *vec3 )
{
    short *v1, *v2, *v3;
    int    i, val;

    v1 = (short *)vec1;
    v2 = (short *)vec2;
    v3 = (short *)vec3;
    for ( i = 0; i < 3; i++, v1++, v2++, v3++ )
    {
        val = *v1 - *v2;
        if ( val != (short)val ) val = ( val < 0 ) ? 0x8000 : 0x7FFF;
        *v3 = val;
    }
}

STATIC int camera_act_helper3_helper_8002ED3C(void)
{
    int uVar1;
    int uVar2;

    uVar2 = 32;
    uVar1 = GM_Camera.flag & uVar2;
    while (uVar1)
    {
        uVar2 >>= 1;
        uVar1 = GM_Camera.flag & uVar2;
    }
    return uVar1;
}

STATIC void sub_8002ED68(int arg0)
{
    switch (event_camera.position.pad & 3)
    {
    case 0:
        GV_OriginPadSystem(0);
        return;

    case 1:
        if (arg0 != 0)
        {
            MakeRotate(&GM_Camera.position, &GM_Camera.target, &event_camera.rotate, &event_camera.track);
        }

        GV_OriginPadSystem(event_camera.rotate.vy + 2048);
        break;

    case 2:
        GV_OriginPadSystem(event_camera.position.pad >> 2);
        break;

    default:
        break;
    }
}

STATIC void sub_8002EE04(void)
{
    GM_Camera.position = event_camera.position;
    GM_Camera.target = event_camera.target;
    GM_Camera.type = 0;
    sub_8002ED68(0);
}

STATIC void sub_8002EE80(void)
{
    event_camera.target.vz = GM_SnakeCamera.target.vz;
    GM_Camera.position = event_camera.position;
    GM_Camera.target = event_camera.target;
    GM_Camera.type = 0;
    GV_OriginPadSystem(0);
}

STATIC void sub_8002EF08(void)
{
    GM_Camera.position = event_camera.position;
    GM_Camera.target = GM_SnakeCamera.target;
    GM_Camera.type = 0;
    sub_8002ED68(1);
}

STATIC void sub_8002EF88(void)
{
    int unused[2]; (void)unused;
    GM_Camera.target = GM_SnakeCamera.target;
    GM_Camera.track = GM_SnakeCamera.track;
    GM_Camera.rotate = GM_SnakeCamera.rotate;
    GM_Camera.type = 2;
    GV_OriginPadSystem(0);
}

STATIC void camera_act_helper_helper_8002F008()
{
    GM_Camera.position = GM_SnakeCamera.position;
    GM_Camera.track = 1000;
    GM_Camera.rotate = GM_SnakeCamera.subject_rotate;
    GM_Camera.type = 1;
    GV_OriginPadSystem(GM_SnakeCamera.subject_rotate.vy + 2048);
}

static void InterpIntoSubject( int time )
{
    SVECTOR tmp;

    if ( time < 6 )
    {
        GV_NearExp4V( &GM_Camera.target, &GM_SnakeCamera.position, 3 );
        GV_NearExp4PV( &GM_Camera.rotate, &GM_SnakeCamera.subject_rotate, 3 );
        GM_Camera.track = GV_NearExp4( GM_Camera.track, 1000 );
        GV_DirVec3( &GM_Camera.rotate, GM_Camera.track, &tmp );
        SaturatedSub( &GM_Camera.target, &tmp, &GM_Camera.position );
        GM_Camera.type = 0;
    }
    else
    {
        GV_NearTimeV( &GM_Camera.position, &GM_SnakeCamera.position, 12 - time, 3 );
        GV_NearTimePV( &GM_Camera.rotate, &GM_SnakeCamera.subject_rotate, 12 - time, 3 );
        GM_Camera.track = GV_NearTime( GM_Camera.track, 1000, 12 - time );
        GV_DirVec3( &GM_Camera.rotate, GM_Camera.track, &tmp );
        SaturatedAdd( &GM_Camera.position, &tmp, &GM_Camera.target );
        GM_Camera.type = 0;
    }

    GV_OriginPadSystem( 0 );
}

STATIC void camera_act_helper_8002F1C8(void)
{
    if (GM_Camera.flag & 0x100)
    {
        if (GM_SnakeCamera.time >= 12)
        {
            GM_Camera.flag &= ~0x101;
        }

        InterpIntoSubject(GM_SnakeCamera.time);
    }
    else if (GM_Camera.flag & 0x200)
    {
        if (GM_Camera.callback[0])
        {
            GM_Camera.callback[0]();
        }
    }
    else
    {
        camera_act_helper_helper_8002F008();
    }

    GM_SnakeCamera.time++;
}

STATIC int sub_8002F274(void)
{
    if (GM_Camera.pan.pad == 1)
    {
        GV_AddVec3(&GM_SnakeCamera.position, &GM_Camera.pan, &GM_SnakeCamera.position);
        GM_Camera.pan.pad = 0;
    }

    sub_800303E0(&GM_SnakeCamera.target);

    if (GM_Camera.flag & 0x20)
    {
        sub_8002EF88();
        return 2;
    }

    else if (GM_Camera.flag & 0x10)
    {
        sub_8002EE04();
    }
    else if (GM_Camera.flag & 8)
    {
        sub_8002EE80();
    }
    else if (GM_Camera.flag & 4)
    {
        sub_8002EF08();
    }
    else if (GM_Camera.flag & 2)
    {
        if (GM_Camera.callback[1])
        {
            GM_Camera.callback[1]();
        }

        if ((GM_Camera.flag & 0x80))
        {
            return 1;
        }
        else if (GM_Camera.flag & 0x40)
        {
            return 2;
        }
        else
        {
            return 0;
        }
    }
    else
    {
        sub_8002EF88();
        return 1;
    }

    return 0;

}

static int InterpOutSubject( int time )
{
    SVECTOR trg, rot;
    int     ret, track;

    ret = 0;

    if ( time < 2 )
    {
        GV_NearTimeV( &GM_Camera.target, &GM_SnakeCamera.position, 2 - time, 3 );
        GV_NearTimePV( &GM_Camera.rotate, &GM_SnakeCamera.subject_rotate, 2 - time, 3 );
        GM_Camera.track = GV_NearTime( GM_Camera.track, 1000, 2 - time );
        GV_OriginPadSystem( 0 );
    }
    else
    {
        int ( *nearfunc )( int, int );
        void ( *nearfuncV )( void *, void *, int );
        void ( *nearfuncPV )( void *, void *, int );

        if ( time < 4 )
        {
            nearfuncV = &GV_NearExp4V;
            nearfuncPV = &GV_NearExp4PV;
            nearfunc = &GV_NearExp4;
        }
        else
        {
            nearfuncV = &GV_NearExp2V;
            nearfuncPV = &GV_NearExp2PV;
            nearfunc = &GV_NearExp2;
        }

        trg = GM_Camera.target;
        rot = GM_Camera.rotate;

        track = GM_Camera.track;
        ret = sub_8002F274();

        switch ( GM_Camera.type )
        {
        case 0:
            MakeRotate( &GM_Camera.position, &GM_Camera.target, &GM_Camera.rotate, &GM_Camera.track );
            break;
        case 1:
            MakeTarget( &GM_Camera.position, &GM_Camera.target, &GM_Camera.rotate, &GM_Camera.track );
            break;
        }

        nearfuncV( &trg, &GM_Camera.target, 3 );
        nearfuncPV( &rot, &GM_Camera.rotate, 3 );
        track = nearfunc( track, GM_Camera.track );

        GM_Camera.target = trg;
        GM_Camera.rotate = rot;
        GM_Camera.track = track;
    }

    GM_Camera.type = 2;
    return ret;
}

STATIC int camera_act_helper2_8002F5C4(void)
{
    int ret;

    if (GM_Camera.flag & 1)
    {
        if (GM_SnakeCamera.time >= 12)
        {
            GM_Camera.flag &= ~0x101;
            GM_Camera.time = -1;
            GM_Camera.mode = 0;
        }

        ret = InterpOutSubject(GM_SnakeCamera.time);
        GM_SnakeCamera.time++;

        return ret;
    }

    return sub_8002F274();
}

STATIC void camera_act_helper3_8002F64C(void)
{
    if (GM_Camera.first_person != GM_CameraFirstPersonOrg)
    {
        GM_SnakeCamera.time = 0;
        GM_Camera.mode = 0;

        if (GM_Camera.first_person == 0)
        {
            GM_Camera.flag |= 1;
            sub_8002FAAC(&GM_Camera.position, &GM_Camera.target, &GM_Camera.rotate, &GM_Camera.track);
        }
        else if (GM_Camera.first_person == 1)
        {
            GM_Camera.flag |= 0x100;
            sub_8002FAAC(&GM_Camera.position, &GM_Camera.target, &GM_Camera.rotate, &GM_Camera.track);

            if (!(GM_Camera.flag & 1))
            {
                if (camera_act_helper3_helper_8002ED3C() & 0x3001E)
                {
                    GM_SnakeCamera.rotate = GM_Camera.rotate;
                    GM_SnakeCamera.track = GM_Camera.track;
                }
                else
                {
                    sub_8002FCF0();
                }
            }
        }
        else
        {
            GM_Camera.first_person = 1;
        }
    }

    if (GM_Camera.flag != GM_CameraFlagsOrg)
    {
        GM_SnakeCamera.time = 0;
    }

    GM_CameraFirstPersonOrg = GM_Camera.first_person;
    GM_CameraFlagsOrg = GM_Camera.flag;
}

STATIC void camera_act_helper4_8002F78C(void)
{
    SVECTOR vec;

    GM_RenderCamera.type = 0;
    GM_RenderCamera.track = GM_Camera.track;
    GM_RenderCamera.zoom = GM_Camera.zoom;

    if (GM_Camera.mode == 0)
    {
        GM_RenderCamera.position = GM_Camera.position;
        GM_RenderCamera.rotate = GM_Camera.rotate;
        GM_RenderCamera.target = GM_Camera.target;
    }
    else
    {
        MakeRotate(&GM_Camera.position, &GM_Camera.target, &GM_Camera.rotate, &GM_Camera.track);

        GV_SubVec3(&GM_Camera.position, &svec_800ABA88, &vec);
        GV_AddVec3(&vec, &GM_RenderCamera.position, &GM_RenderCamera.position);

        svec_800ABA88 = GM_Camera.position;

        if (GM_Camera.mode == 3)
        {
            GV_NearTimeV(&GM_RenderCamera.position.vx, &GM_Camera.position.vx, GM_Camera.time, 3);
            GV_NearTimePV(&GM_RenderCamera.rotate.vx, &GM_Camera.rotate.vx, GM_Camera.time, 3);
        }
        else if (GM_Camera.mode == 1)
        {
            GV_NearExp2V(&GM_RenderCamera.position.vx, &GM_Camera.position.vx, 3);
            GV_NearExp2PV(&GM_RenderCamera.rotate.vx, &GM_Camera.rotate.vx, 3);
        }
        else if (GM_Camera.mode == 2)
        {
            GV_NearExp4V(&GM_RenderCamera.position.vx, &GM_Camera.position.vx, 3);
            GV_NearExp4PV(&GM_RenderCamera.rotate.vx, &GM_Camera.rotate.vx, 3);
        }

        if (GM_RenderCamera.track > 10000)
        {
            GM_RenderCamera.track = 10000;
        }

        MakeTarget(&GM_RenderCamera.position, &GM_RenderCamera.target, &GM_RenderCamera.rotate, &GM_RenderCamera.track);

        if (--GM_Camera.time < 0)
        {
            GM_Camera.mode = 0;
            GM_Camera.time = -1;
        }
    }

    if (GM_NoisePower >= 255)
    {
        if (GM_Camera.first_person == 0)
        {
            GM_RenderCamera.position.vy += (GV_RandS(512) * GM_NoiseLength) / 32;
        }
        else
        {
            GM_RenderCamera.position.vy += (GV_RandS(512) * GM_NoiseLength) / 128;
        }
    }

    if (GM_Camera.first_person == 0)
    {
        GM_RenderCamera.position.vy += GM_CameraShakeOffset;
        GM_CameraShakeOffset = 0;
    }
    else
    {
        GM_RenderCamera.position.vy += GM_CameraShakeOffset / 4;
        GM_CameraShakeOffset = 0;
    }
}

STATIC void sub_8002FAAC( SVECTOR *cam, SVECTOR *trg, SVECTOR *rot, int *track )
{
    if ( GM_RenderCamera.type == 0 )
    {
        *cam = GM_RenderCamera.position;
        *trg = GM_RenderCamera.target;
        MakeRotate( cam, trg, rot, track );
        GM_RenderCamera.rotate = *rot;
    }
}

STATIC void camera_act_helper7_8002FB54()
{
    switch (GM_Camera.type)
    {
    case 0:
        break;
    case 1:
        MakeTarget(&GM_Camera.position, &GM_Camera.target, &GM_Camera.rotate,
                     &GM_Camera.track);
        break;
    case 2:
        MakeCamera(&GM_Camera.position, &GM_Camera.target, &GM_Camera.rotate,
                     &GM_Camera.track);
        break;
    }
}

static void MakeRotate( SVECTOR *cam, SVECTOR *trg, SVECTOR *rot, int *track )
{
    SVECTOR tmp;

    GV_SubVec3( trg, cam, &tmp );
    *track = GV_VecLen3( &tmp );

    rot->vz = 0;
    rot->vy = GV_VecDir2( &tmp );
    rot->vx = ratan2( -tmp.vy, SquareRoot0( tmp.vx * tmp.vx + tmp.vz * tmp.vz ) );
}

static void MakeTarget( SVECTOR *cam, SVECTOR *trg, SVECTOR *rot, int *track )
{
    SVECTOR tmp;

    GV_DirVec3( rot, *track, &tmp );
    SaturatedAdd( cam, &tmp, trg );
}

static void MakeCamera( SVECTOR *cam, SVECTOR *trg, SVECTOR *rot, int *track )
{
    SVECTOR tmp;

    GV_DirVec3( rot, *track, &tmp );
    SaturatedSub( trg, &tmp, cam );
}

STATIC void sub_8002FCF0(void)
{
    if (!(GM_Camera.flag & 0x20))
    {
        GM_SnakeCamera.track = GM_CameraTrackSave;
        GM_SnakeCamera.rotate = GM_CameraRotateSave;
    }
    else
    {
        GM_SnakeCamera.track = event_camera.track;
        GM_SnakeCamera.rotate = event_camera.rotate;
    }
}

void GM_SetCameraCallbackFunc(int index, CAMERAFUNC func)
{
    GM_Camera.callback[index] = func;
}

STATIC void ChangeCamera(int new, int old)
{
    GM_EventCamera *camera;

    int cam_param1;

    GM_Camera.flag &= ~0x3C;

    if (new == -1)
    {
        if (!(GM_Camera.flag & 2))
        {
            sub_8002FCF0();
        }
    }
    else
    {
        camera = &GM_CameraList[new];
        cam_param1 = camera->flag;

        if (camera->flag == 0)
        {
            GM_Camera.flag |= 0x20;

            GM_SnakeCamera.rotate.vx = camera->trg.vx;
            GM_SnakeCamera.rotate.vy = camera->trg.vy;
            GM_SnakeCamera.rotate.vz = 0;

            event_camera.target = GM_SnakeCamera.target;
            event_camera.rotate = GM_SnakeCamera.rotate;
            event_camera.track = GM_SnakeCamera.track = camera->trg.vz;

            MakeCamera(&event_camera.position, &event_camera.target, &event_camera.rotate, &event_camera.track);
        }
        else
        {
            switch (camera->type)
            {
            case 0:
                event_camera.position = camera->pos;
                event_camera.target = camera->trg;
                MakeRotate(&event_camera.position, &event_camera.target, &event_camera.rotate, &event_camera.track);
                break;

            case 1:
                event_camera.position = camera->pos;

                event_camera.rotate.vx = camera->trg.vx;
                event_camera.rotate.vy = camera->trg.vy;
                event_camera.rotate.vz = 0;
                event_camera.track = camera->trg.vz;

                MakeTarget(&event_camera.position, &event_camera.target, &event_camera.rotate, &event_camera.track);
                break;

            case 2:
                event_camera.target = camera->pos;

                event_camera.rotate.vx = camera->trg.vx;
                event_camera.rotate.vy = camera->trg.vy;
                event_camera.rotate.vz = 0;
                event_camera.track = camera->trg.vz;

                MakeCamera(&event_camera.position, &event_camera.target, &event_camera.rotate, &event_camera.track);
                break;
            }

            event_camera.position.pad = camera->pad_type | ((u_short)camera->pos.pad * 4);
            event_camera.type = 0;

            if (cam_param1 == 1)
            {
                GM_Camera.flag |= 0x10;
            }
            else if (cam_param1 == 2)
            {
                GM_Camera.flag |= 0x8;
            }
            else
            {
                GM_Camera.flag |= 0x4;
            }
        }
    }

    if ((GM_Camera.first_person == 1) || (DG_UnDrawFrameCount > 0))
    {
        GM_Camera.mode = 0;
        GM_Camera.time = -1;
    }
    else if (old < 0)
    {
        GM_Camera.mode = 2;
        GM_Camera.time = 30;
    }
    else
    {
        camera = &GM_CameraList[old];
#ifdef PAL
        GM_Camera.mode = dword_80010C60[camera->mode][0];
        GM_Camera.time = dword_80010C60[camera->mode][1];
#else
        GM_Camera.mode = dword_80010C60[camera->mode];
        GM_Camera.time = dword_80010C60[camera->mode] >> 16;
#endif
    }
}

STATIC void CheckMessage(GV_ACT *work)
{
    GV_MSG *msg;
    int     n_msg;
    int     bitmap;
    GV_MSG *iter;
    int     i;
    int     index;
    int     type;

    n_msg = GV_ReceiveMessage(0xC356, &msg);
    if (n_msg == 0)
    {
        return;
    }

    bitmap = 0;

    iter = msg;
    for (i = n_msg; i > 0; i--)
    {
        index = iter->message[0];
        type = iter->message[1];

        if (type == HASH_LEAVE)
        {
            bitmap |= (1 << index);
            GM_event_camera_flag &= ~(1 << index);
            printf("[%d]cam out %d\n", GV_Time, index);
        }

        iter++;
    }

    iter = msg;
    for (i = n_msg; i > 0; i--)
    {
        index = iter->message[0];
        type = iter->message[1];

        if (type == HASH_ENTER)
        {
            GM_event_camera_flag |= (1 << index);

            if (bitmap & (1 << index))
            {
                dword_800ABA90 &= ~(1 << index);
            }

            printf("[%d]cam in %d\n", GV_Time, index);
        }

        iter++;
    }
}

STATIC int CheckEvents(GV_ACT *work)
{
    int event;
    int changed;

    u_int mask;
    int i;
    int old_i;

    event = GM_event_camera_flag;

    if (GM_AlertMode == ALERT_ACTIVE)
    {
        if (GM_Camera.alert_mask < 8)
        {
            event &= ~((1 << GM_Camera.alert_mask) - 1);
        }

        if (dword_800ABA94 != 0)
        {
            event &= ~dword_800ABA94;
        }
    }

    changed = event ^ dword_800ABA90;
    if (changed == 0)
    {
        return 0;
    }

    dword_800ABA90 = event;

    for (mask = 1, i = 0; i < 7; i++, mask <<= 1)
    {
        if (changed & mask)
        {
            break;
        }
    }

    changed = event;
    old_i = i;

    for (mask = 0x80, i = 7; i >= 0; i--, mask >>= 1)
    {
        if (changed & mask)
        {
            if (GM_CameraList[i].flag != -1)
            {
                break;
            }

            GM_event_camera_flag &= ~mask;
        }
    }


    sub_8002FAAC(&GM_Camera.position, &GM_Camera.target, &GM_Camera.rotate, &GM_Camera.track);
    ChangeCamera(i, old_i);
    printf("[%d]change camera %d\n", GV_Time, i);

    GM_GameStatus &= ~STATE_CUT_IN;

    if (GM_CameraList[i].trg.pad & 1)
    {
        GM_GameStatus |= STATE_CUT_IN;
    }

    return 1;
}

STATIC void sub_800303E0(SVECTOR *trg)
{
    SVECTOR cushion;
    GM_SnakeCameraWork *cam;
    int index;

    cushion = *trg;
    cam = &GM_SnakeCamera;

    if (DG_UnDrawFrameCount > 0)
    {
        *trg = cam->position;
    }
    else
    {
        CushionTrace(&cushion, &cam->position);
        GV_NearExp4V((short *)trg, (short *)&cushion, 3);
    }

#ifdef VR_EXE
    index = !!(GM_Camera.flag & 0x28);
#else
    index = !!(GM_Camera.flag & 0x20);
#endif

    LimitTrace(trg, index);
}

#ifdef PAL
void GM_PanCamera(SVECTOR *pan)
{
    GM_Camera.pan = *pan;
    GM_Camera.pan.pad = 1;

    GV_AddVec3(&GM_RenderCamera.position, pan, &GM_RenderCamera.position);
    GV_AddVec3(&GM_RenderCamera.target, pan, &GM_RenderCamera.target);

    GV_AddVec3(&GM_Camera.position, pan, &GM_Camera.position);
    GV_AddVec3(&GM_Camera.target, pan, &GM_Camera.target);

    GV_AddVec3(&GM_SnakeCamera.pan, pan, &GM_SnakeCamera.pan);
    GV_AddVec3(&GM_SnakeCamera.position, pan, &GM_SnakeCamera.position);
    GV_AddVec3(&GM_SnakeCamera.target, pan, &GM_SnakeCamera.target);

    GV_AddVec3(&svec_800ABA88, pan, &svec_800ABA88);
}
#else
void GM_PanCamera(SVECTOR *pan)
{
    GM_CameraSystemWork *pCamera;

    pCamera = &GM_Camera;
    pCamera->pan = *pan;
    pCamera->pan.pad = 1;

    GV_AddVec3(&GM_RenderCamera.position, pan, &GM_RenderCamera.position);
    GV_AddVec3(&GM_RenderCamera.target, pan, &GM_RenderCamera.target);

    GV_AddVec3(&pCamera->position, pan, &pCamera->position);
    GV_AddVec3(&pCamera->target, pan, &pCamera->target);

    GV_AddVec3(&GM_SnakeCamera.pan, pan, &GM_SnakeCamera.pan);
    GV_AddVec3(&GM_SnakeCamera.position, pan, &GM_SnakeCamera.position);
    GV_AddVec3(&GM_SnakeCamera.target, pan, &GM_SnakeCamera.target);

    GV_AddVec3(&svec_800ABA88, pan, &svec_800ABA88);
}
#endif

static void Act(GV_ACT *work)
{
    int changed;

    int iVar2;

    if (GM_GameStatus >= 0)
    {
        if (GV_PauseLevel == 0)
        {
            CheckMessage(work);
            changed = CheckEvents(work);

            camera_act_helper3_8002F64C();

            if (GM_Camera.first_person == 1)
            {
                camera_act_helper_8002F1C8();
                camera_act_helper7_8002FB54();
            }
            else
            {
                iVar2 = camera_act_helper2_8002F5C4();
                camera_act_helper7_8002FB54();

                if (iVar2 > 0)
                {
                    BoundTrace(iVar2 - 1);
                }
            }

            if (changed)
            {
                svec_800ABA88 = GM_Camera.position;
            }

            camera_act_helper4_8002F78C();
        }

        DG_MakeCameraMatrix(DG_Chanl(0),
            &GM_RenderCamera.position,
            &GM_RenderCamera.target,
            GM_RenderCamera.zoom);
    }
}

void *GM_StartCamera(void)
{
    GV_ACT *work;

    work = GV_NewActor(GV_ACTOR_ASSIST, sizeof(GV_ACT));
    if (work)
    {
        GV_SetNamedActor(work, Act, NULL, "camera.c");
    }

#ifdef PAL
    GM_Camera.zoom = 320;
    GM_RenderCamera.zoom = 320;
    dword_800ABA90 = 0;
    GM_event_camera_flag = 0;
    GM_Camera.first_person = 0;
    GM_CameraFirstPersonOrg = 0;
    GM_Camera.flag = 0;
    GM_CameraFlagsOrg = 0;
    GM_Camera.pan.pad = 0;
#else
    GM_Camera.zoom = 320;
    GM_Camera.first_person = 0;
    GM_Camera.flag = 0;
    GM_Camera.pan.pad = 0;
    GM_RenderCamera.zoom = 320;
    dword_800ABA90 = 0;
    GM_event_camera_flag = 0;
    GM_CameraFirstPersonOrg = 0;
    GM_CameraFlagsOrg = 0;
#endif
    GM_SnakeCamera.track = 10000;
    GM_Camera.track = 10000;
    GM_RenderCamera.track = 10000;
    sub_8002FCF0();
    GM_SnakeCamera.subject_rotate.vx = 0;
    GM_SnakeCamera.subject_rotate.vy = 2048;
    GM_SnakeCamera.subject_rotate.vz = 0;

    return (void *)work;
}

#ifdef PAL
void GM_ResetCamera(void)
{
    int i;
    int param = -1;
    int max = 0x7fff;
    int min = -0x7fff;

    GM_Camera.alert_mask = 100;

    GM_Camera.bound1[0].vx = max;
    GM_Camera.bound1[0].vy = max;
    GM_Camera.bound2[0].vx = min;
    GM_Camera.bound1[0].vz = max;
    GM_Camera.limit1[0].vx = 0x7fff;
    GM_Camera.limit1[0].vy = 0x7fff;
    GM_Camera.limit1[0].vz = 0x7fff;

    GM_Camera.bound1[1].vx = 0x7fff;
    GM_Camera.bound1[1].vy = 0x7fff;
    GM_Camera.bound1[1].vz = 0x7fff;
    GM_Camera.limit1[1].vx = 0x7fff;
    GM_Camera.limit1[1].vy = 0x7fff;
    GM_Camera.limit1[1].vz = 0x7fff;

    GM_CameraRotateSave.vx = 0x280;

    GM_Camera.bound2[0].vy = min;
    GM_Camera.bound2[0].vz = min;
    GM_Camera.limit2[0].vx = min;
    GM_Camera.limit2[0].vy = min;
    GM_Camera.limit2[0].vz = min;

    GM_Camera.bound2[1].vx = min;
    GM_Camera.bound2[1].vy = min;
    GM_Camera.bound2[1].vz = min;
    GM_Camera.limit2[1].vx = min;
    GM_Camera.limit2[1].vy = min;
    GM_Camera.limit2[1].vz = min;

    GM_CameraRotateSave.vy = 0x800;
    GM_CameraRotateSave.vz = 0;

    for (i = 7 * sizeof(GM_EventCamera); i >= 0; i -= sizeof(GM_EventCamera))
    {
        ((GM_EventCamera *)((char *)GM_CameraList + i))->flag = param;
    }

    dword_800ABA94 = 0;
}
#else
void GM_ResetCamera(void)
{
    int i;

    GM_Camera.alert_mask = 100;

    GM_Camera.bound1[0].vx = 32767;
    GM_Camera.bound1[0].vy = 32767;
    GM_Camera.bound1[0].vz = 32767;
    GM_Camera.bound2[0].vx = -32767;
    GM_Camera.bound2[0].vy = -32767;
    GM_Camera.bound2[0].vz = -32767;

    GM_Camera.limit1[0].vx = 32767;
    GM_Camera.limit1[0].vy = 32767;
    GM_Camera.limit1[0].vz = 32767;
    GM_Camera.limit2[0].vx = -32767;
    GM_Camera.limit2[0].vy = -32767;
    GM_Camera.limit2[0].vz = -32767;

    GM_Camera.bound1[1].vx = 32767;
    GM_Camera.bound1[1].vy = 32767;
    GM_Camera.bound1[1].vz = 32767;
    GM_Camera.bound2[1].vx = -32767;
    GM_Camera.bound2[1].vy = -32767;
    GM_Camera.bound2[1].vz = -32767;

    GM_Camera.limit1[1].vx = 32767;
    GM_Camera.limit1[1].vy = 32767;
    GM_Camera.limit1[1].vz = 32767;
    GM_Camera.limit2[1].vx = -32767;
    GM_Camera.limit2[1].vy = -32767;
    GM_Camera.limit2[1].vz = -32767;

    GM_CameraRotateSave.vx = 640;
    GM_CameraRotateSave.vy = 2048;
    GM_CameraRotateSave.vz = 0;

    for (i = 0; i < 8; i++)
    {
        GM_CameraList[i].flag = -1;
    }

    dword_800ABA94 = 0;
}
#endif

void GM_ResetSubjectCamera(void)
{
    GM_SnakeCamera.target = GM_SnakeCamera.position;
}

void GM_CameraSetAlertMask(u_int id, u_int mask)
{
    if ( mask & 0x2 )
    {
        mask = 1 << id;
    }
    else
    {
        mask = 0;
    }

    dword_800ABA94 &= ~(1 << id);
    dword_800ABA94 |= mask;
}

void GM_SetCameraBound(SVECTOR *min, SVECTOR *max, int which)
{
    GM_Camera.bound2[which] = *min;
    GM_Camera.bound1[which] = *max;
}

void GM_SetCameraLimit(SVECTOR *min, SVECTOR *max, int which)
{
    GM_Camera.limit2[which] = *min;
    GM_Camera.limit1[which] = *max;
}

void GM_SetCameraRotate(SVECTOR *rot)
{
    GM_CameraRotateSave = *rot;
    sub_8002FCF0();
}

void GM_SetCameraTrack(int track)
{
    GM_CameraTrackOrg = track;
    GM_CameraTrackSave = track;
    sub_8002FCF0();
}

void GM_CameraEventReset(void)
{
    dword_800ABA90 = 0;
    return;
}

void GM_SetCameraInterpMode(int mode, int time)
{
    GM_Camera.mode = mode;
    GM_Camera.time = time;
    svec_800ABA88 = GM_Camera.position;
}

void sub_800309F8(int mode, int time)
{
    GM_SetCameraInterpMode(mode, time);
    GM_Camera.flag |= 0x2;
}

void sub_80030A30(void)
{
    if (GM_Camera.first_person == 0)
    {
        GM_SnakeCamera.position = GM_SnakeCamera.target = GM_Camera.target;
    }

    GM_Camera.flag &= ~0x2;
}

void GM_CameraBoundTrace(int which)
{
    BoundTrace(which);
}

void GM_CameraLimitTrace(int which)
{
    LimitTrace(&GM_Camera.target, which);
}

void GM_ExitBehindCamera(void)
{
    if (GM_GameStatus & STATE_BEHIND_CAMERA)
    {
        GM_GameStatus &= ~STATE_BEHIND_CAMERA;
        GM_event_camera_flag &= ~8;
        dword_800ABA90 = dword_800ABA90 | 8;
    }

    GM_800AB448 = 0;
    GM_800AB444 = NULL;
}

void GM_CheckBehindCamera(HZD_HDL *hzd, CONTROL *control)
{
    HZD_TRP *trp;
    GM_EventCamera*cam;
    short *name;

    if ((GM_StatusEvent & 0x100 || GM_AlertMode != ALERT_ACTIVE) &&
        (trp = HZD_CheckBehindTrap(hzd, &control->mov)) != NULL)
    {
        if (GM_800AB444 != trp)
        {
            if (++GM_800AB448 >= 10)
            {
                GM_800AB444 = trp;

                cam = &GM_CameraList[3];
                cam->flag = 1;
                cam->mode = 2;
                cam->type = 0;
                cam->pad_type = 2;
                cam->pos.pad = GV_GetPadOrigin();

                name = (short *)trp->name; // TODO: Is char[] name array in HZD_TRP correct? Is it really a name?
                cam->trg.vx = name[0];
                cam->trg.vy = name[1];
                cam->trg.vz = name[2];

                GM_event_camera_flag |= 8;
                dword_800ABA90 &= ~8;
                GM_GameStatus |= STATE_BEHIND_CAMERA;

                cam->pos.vx = name[3];
                cam->pos.vy = name[4];
                cam->pos.vz = name[5];
            }
        }
    }
    else
    {
        GM_ExitBehindCamera();
    }
}
