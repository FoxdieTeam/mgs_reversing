#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "takabe/cinema.h"
#include "takabe/democame.h"
#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

typedef struct _DEMO_STATE {
    SVECTOR position;
    int     mode;
    int     dist;
    int     height;
    int     unused;
    int     use_target;
    SVECTOR target;
} DEMO_STATE;

/*---------------------------------------------------------------------------*/

extern void *NewBlurSet();
extern void *NewDemoCamera( DEMOCAMKEY * );

extern void Voicesys_800CE2D0( void );

extern void s19b_jeep_gls_800CEC24( int, SVECTOR * );
extern int s19b_jeep_800D39B4( SVECTOR * );

static void s19b_jlamp_800D06E0( DemoCameraWork *work );
static void s19b_jlamp_800D072C( DemoCameraWork *work );
static void s19b_jlamp_800D07EC( DemoCameraWork *work );
static void s19b_jlamp_800D087C( DemoCameraWork *work );
static void s19b_jlamp_800D08C8( DemoCameraWork *work );
static void s19b_jlamp_800D08F0( DemoCameraWork *work );
static void s19b_jlamp_800D0928( DemoCameraWork *work );
static void s19b_jlamp_800D094C( DemoCameraWork *work );
static void s19b_jlamp_800D0970( DemoCameraWork *work );
static void s19b_jlamp_800D0990( DemoCameraWork *work );
static void s19b_jlamp_800D09B8( DemoCameraWork *work );
static void s19b_jlamp_800D09DC( DemoCameraWork *work );

void s19b_jlamp_800D0FE4( int mode );

static SVECTOR s19b_dword_800C3760 = {500, 3000, 5000};
static SVECTOR s19b_dword_800C3768 = {0, 0, 0};
static SVECTOR s19b_dword_800C3770 = {250, 1400, 1500};

static DEMOCAMKEY s19b_dword_800C3778[] = {
    {
        3,
        30,
        0,
        {0, 0, 0},
        {0, 0, 0},
        0x300
    },
    {
        3,
        31,
        0,
        {0, 0, 0},
        {0, 0, 0},
        0x30
    },
    {
        3,
        130,
        0,
        {0, 0, 0},
        {0, 0, 0},
        3
    },
    {
        0,
        175,
        0,
        {0, 0, 0},
        {0, 0, 0},
        0x21
    },
    {
        3,
        176,
        2,
        {0, 0, 0},
        {-170, -1300, 500},
        0xE0
    },
    {
        3,
        275,
        2,
        {0, 0, 0},
        {-170, -800, 500},
        0x24
    },
    {
        3,
        305,
        2,
        {0, 0, 0},
        {170, -1024, 500},
        0xE0
    },
    {
        1,
        335,
        2,
        {0, 0, 0},
        {270, -20, 3000},
        0x2C
    },
    {
        -1,
        0,
        0,
        {0, 0, 0},
        {0, 0, 0},
        0
    }
};

static DEMOCAMCMD s19b_dword_800C3898[] = {
    {1, s19b_jlamp_800D06E0},
    {30, s19b_jlamp_800D072C},
    {130, s19b_jlamp_800D07EC},
    {141, s19b_jlamp_800D087C},
    {275, s19b_jlamp_800D08C8},
    {335, s19b_jlamp_800D08F0},
    {-1, s19b_jlamp_800D072C}
};

static DEMOCAMKEY s19b_dword_800C38D0[] = {
    {
        3,
        30,
        0,
        {0, 0, 0},
        {0, 0, 0},
        0x300
    },
    {
        1,
        130,
        2,
        {0, 0, 0},
        {4050, 3000, 500, 0},
        0x2C
    },
    {
        1,
        630,
        0,
        {0, 0, 0},
        {0, 4000, -12000},
        0x2
    },
    {
        -1,
        0,
        0,
        {0, 0, 0},
        {0, 0, 0},
        0
    }
};

static DEMOCAMCMD s19b_dword_800C3950[] = {
    {1, s19b_jlamp_800D0928},
    {30, s19b_jlamp_800D094C},
    {60, s19b_jlamp_800D0970},
    {130, s19b_jlamp_800D09B8},
    {140, s19b_jlamp_800D0990},
    {150, s19b_jlamp_800D09DC},
    {-1, s19b_jlamp_800D094C},
};

void             *SECTION(".bss") blur_work;
int               SECTION(".bss") s19b_dword_800DE5BC;
int               SECTION(".bss") s19b_dword_800DE5C0;
int               SECTION(".bss") s19b_dword_800DE5C4;
static DEMO_STATE SECTION(".bss") DemoState;
int               SECTION(".bss") s19b_dword_800DE5EC;

/*---------------------------------------------------------------------------*/

static void MakeRotate( SVECTOR *cam, SVECTOR *trg, SVECTOR *rot, int *track )
{
    SVECTOR tmp;

    GV_SubVec3( trg, cam, &tmp );
    *track = GV_VecLen3( &tmp );

    rot->vz = 0;
    rot->vy = GV_VecDir2( &tmp );
    rot->vx = ratan2( -tmp.vy, SquareRoot0( tmp.vx * tmp.vx + tmp.vz * tmp.vz ) );
}

static void s19b_jlamp_800D06E0( DemoCameraWork *work )
{
    NewCinemaScreen( 300, 0 );
    work->set_target = &Takabe_JeepSystem.camera_pos;
    Takabe_JeepSystem.liq_flags |= 0x10000000;
}

static void s19b_jlamp_800D072C( DemoCameraWork *work )
{
    Takabe_JeepSystem.flags |= 0x10000;

    work->set_position = &Takabe_JeepSystem.attach_pos[ 0 ];
    Takabe_JeepSystem.attach[ 0 ].world = &Takabe_JeepSystem.body->objs->world;
    Takabe_JeepSystem.attach[ 0 ].pos = s19b_dword_800C3760;

    work->set_target = &Takabe_JeepSystem.attach_pos[ 1 ];
    Takabe_JeepSystem.attach[ 1 ].world = &Takabe_JeepSystem.body2->objs->world;
    Takabe_JeepSystem.attach[ 1 ].pos = s19b_dword_800C3768;

    GM_SeSet( NULL, 196 );
}

static void s19b_jlamp_800D07EC( DemoCameraWork *work )
{
    Voicesys_800CE2D0();

    work->set_target = &Takabe_JeepSystem.liq_pos;
    work->set_position = &Takabe_JeepSystem.attach_pos[ 0 ];

    Takabe_JeepSystem.attach[ 0 ].world = &Takabe_JeepSystem.body2->objs->world;
    Takabe_JeepSystem.attach[ 0 ].pos = s19b_dword_800C3770;

    blur_work = NewBlurSet( 0, 0, 0 );
    s19b_jlamp_800D0FE4( 1 );
}

static void s19b_jlamp_800D087C( DemoCameraWork *work )
{
    GV_DestroyActorQuick( blur_work );
    Takabe_JeepSystem.flags &= ~0x10000;
    Takabe_JeepSystem.flags |= 0x20000;
}

static void s19b_jlamp_800D08C8( DemoCameraWork *work )
{
    work->set_target = &Takabe_JeepSystem.camera_pos;
    Voicesys_800CE2D0();
}

static void s19b_jlamp_800D08F0( DemoCameraWork *work )
{
    GM_GameStatus &= ~STATE_PADDEMO;
    Takabe_JeepSystem.liq_flags &= ~0x10000000;
}

static void s19b_jlamp_800D0928( DemoCameraWork *work )
{
    work->set_target = &Takabe_JeepSystem.meryl_head;
    Takabe_JeepSystem.flags |= 0x40000;
}

static void s19b_jlamp_800D094C( DemoCameraWork *work )
{
    NewCinemaScreen( 270, 0 );
}

static void s19b_jlamp_800D0970( DemoCameraWork *work )
{
    Voicesys_800CE2D0();
}

static void s19b_jlamp_800D0990( DemoCameraWork *work )
{
    work->set_target = &Takabe_JeepSystem.liq_pos;
    Voicesys_800CE2D0();
}

static void s19b_jlamp_800D09B8( DemoCameraWork *work )
{
    work->set_target = NULL;
    Takabe_JeepSystem.flags &= ~0x40000;
}

static void s19b_jlamp_800D09DC( DemoCameraWork *work )
{
    GM_SeSet( NULL, 181 );
    GM_SetSound( SNG_FOUTS_S, SD_ASYNC );
    GM_SetSound( SE_JOUCHUU_OFF, SD_ASYNC );
}

/*---------------------------------------------------------------------------*/

void s19b_jlamp_800D0A20( int mode )
{
    if ( GM_GameOverTimer == 0 && Takabe_JeepSystem.demo_camera == NULL )
    {
        if ( mode == 0 )
        {
            Takabe_JeepSystem.demo_camera = NewDemoCamera( s19b_dword_800C3778 );
            Takabe_JeepSystem.demo_camera->cmd = s19b_dword_800C3898;
            GV_DemoPadStatus[ 0 ] = 0;
            GM_GameStatus |= STATE_PADDEMO;
        }
        else if ( mode == 1 )
        {
            Takabe_JeepSystem.demo_camera = NewDemoCamera( s19b_dword_800C38D0 );
            Takabe_JeepSystem.demo_camera->cmd = s19b_dword_800C3950;
            GV_DemoPadStatus[ 0 ] = 0;
            GM_GameStatus |= STATE_PADDEMO;
        }
    }
}

/*---------------------------------------------------------------------------*/

static void s19b_jlamp_800D0ABC( void )
{
    DemoCameraWork *work;
    DEMOCAMCMD *cmd;

    work = Takabe_JeepSystem.demo_camera;
    if ( work == NULL ) return;

    cmd = work->cmd;
    if ( cmd != NULL && cmd->frame != -1 && work->frame >= cmd->frame )
    {
        cmd->func( work );
        work->cmd = cmd + 1;
    }

    if ( Takabe_JeepSystem.attach[ 0 ].world != NULL )
    {
        DG_SetPos( Takabe_JeepSystem.attach[ 0 ].world );
        DG_PutVector( &Takabe_JeepSystem.attach[ 0 ].pos, &Takabe_JeepSystem.attach_pos[ 0 ], 1 );
    }

    if ( Takabe_JeepSystem.attach[ 1 ].world != NULL )
    {
        DG_SetPos( Takabe_JeepSystem.attach[ 1 ].world );
        DG_PutVector( &Takabe_JeepSystem.attach[ 1 ].pos, &Takabe_JeepSystem.attach_pos[ 1 ], 1 );
    }

    GM_Camera.position = work->position;
    GM_Camera.target = work->target;
    GM_Camera.rotate = work->rotate;
    GM_Camera.track = work->track;
    GM_Camera.type = work->type;

    if ( work->done != 0 )
    {
        GV_DestroyActor( work );
        Takabe_JeepSystem.demo_camera = NULL;
        Takabe_JeepSystem.flags &= ~0x20000;
    }
}

static void s19b_jlamp_800D0C44( void )
{
    GV_NearExp4V( &GM_Camera.position, &DemoState.position, 3 );

    if ( DemoState.use_target == 0 )
    {
        GM_Camera.target = GM_SnakeCamera.target;
        GV_NearExp4V( &GM_Camera.target, &GM_SnakeCamera.position, 3 );
    }
    else
    {
        GV_NearExp4V( &GM_Camera.target, &DemoState.target, 3 );
    }

    GM_Camera.type = 0;
    s19b_jlamp_800D0ABC();
}

/*---------------------------------------------------------------------------*/

void s19b_jlamp_800D0CE0( void )
{
    DemoState.position.vx = 0;
    DemoState.position.vy = 1500;
    DemoState.position.vz = 2000;
    DemoState.dist = 2000;
    DemoState.mode = 0;
    DemoState.height = 1500;
    DemoState.unused = 0;
    DemoState.use_target = 0;
    GM_SetCameraCallbackFunc( 1, s19b_jlamp_800D0C44 );
}

void s19b_jlamp_800D0D40( void )
{
    SVECTOR mov, tmp, pos, trg;

    switch ( DemoState.mode )
    {
    case 0:
        DemoState.dist = GV_NearExp4( DemoState.dist, 2000 );
        break;
    case 1:
        DemoState.dist = GV_NearExp4( DemoState.dist, -2000 );
        break;
    case 2:
        DemoState.dist = GV_NearExp4( DemoState.dist, 2000 );
        break;
    }

    switch ( DemoState.mode )
    {
    case 3:
        pos = (SVECTOR){ -540, 1214, -963 };
        trg = (SVECTOR){ 428, 597, 1718 };
        DemoState.position = pos;
        DemoState.target = trg;
        DemoState.use_target = 1;
        MakeRotate( &DemoState.position, &DemoState.target, &GM_SnakeCamera.rotate, &GM_SnakeCamera.track );
        break;
    case 4:
        pos = (SVECTOR){ -689, 990, -431 };
        trg = (SVECTOR){ 459, 879, 59 };
        DemoState.position = pos;
        DemoState.target = trg;
        DemoState.use_target = 1;
        MakeRotate( &DemoState.position, &DemoState.target, &GM_SnakeCamera.rotate, &GM_SnakeCamera.track );
        break;
    default:
        s19b_jeep_gls_800CEC24( Takabe_JeepSystem.control->mov.vz + DemoState.dist, &mov );
        DemoState.height = GV_NearSpeed( DemoState.height, 1500, 100 );
        mov.vy += DemoState.height;
        mov.vx += s19b_jeep_800D39B4( &tmp );
        DemoState.use_target = 0;
        DemoState.position = mov;
        MakeRotate( &DemoState.position, &GM_SnakeCamera.position, &GM_SnakeCamera.rotate, &GM_SnakeCamera.track );
        break;
    }
}

void s19b_jlamp_800D0FE4( int mode )
{
    DemoState.mode = mode;
}
