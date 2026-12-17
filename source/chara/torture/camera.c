#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"

SECTION(".bss") int     saved_camera_type;
SECTION(".bss") int     s03b_dword_800D331C;
SECTION(".bss") SVECTOR camera_pos;
SECTION(".bss") SVECTOR camera_trg;
SECTION(".bss") SVECTOR next_pos;
SECTION(".bss") SVECTOR next_trg;
SECTION(".bss") GV_MSG *message;
SECTION(".bss") int     message_count;

static int start_flag = 0;

static void CameraHandler( void )
{
    SVECTOR dis, step;
    int speed, len;

    if ( start_flag != 0 )
    {
        speed = next_pos.pad;
        if ( speed < 0 )
        {
            camera_pos = next_pos;
        }
        else
        {
            GV_SubVec3( &next_pos, &camera_pos, &dis );
            len = GV_VecLen3( &dis );
            if ( speed < len )
            {
                GV_LenVec3( &dis, &step, len, speed );
                GV_AddVec3( &camera_pos, &step, &camera_pos );
            }
        }

        speed = next_trg.pad;
        if ( speed < 0 )
        {
            camera_trg = next_trg;
        }
        else
        {
            GV_SubVec3( &next_trg, &camera_trg, &dis );
            len = GV_VecLen3( &dis );
            if ( speed < len )
            {
                GV_LenVec3( &dis, &step, len, speed );
                GV_AddVec3( &camera_trg, &step, &camera_trg );
            }
        }

        GM_Camera.type = 0;
        GM_Camera.position = camera_pos;
        GM_Camera.target = camera_trg;
    }
}

static void Start( void )
{
    if ( start_flag == 0 )
    {
        GM_Camera.flag = 2;
        GM_Camera.time = 0;
        GM_Camera.mode = 0;
        saved_camera_type = GM_Camera.type;
        GM_SetCameraCallbackFunc( 1, CameraHandler );
        start_flag = 1;
    }
}

static void End( void )
{
    if ( start_flag != 0 )
    {
        GM_Camera.mode = 2;
        GM_Camera.time = 0;
        GM_Camera.type = saved_camera_type;
        GM_Camera.flag &= ~0x2;
        GM_SetCameraCallbackFunc( 1, NULL );
        start_flag = 0;
    }
}

void s03b_800CA868( void )
{
    int n_msgs, i, code, len;
    GV_MSG *msg;

    n_msgs = GV_ReceiveMessage( 0xCED3, &message );
    message_count = n_msgs;
    if ( n_msgs == 0 ) return;

    msg = &message[ n_msgs ] - 1;
    for ( i = n_msgs; i > 0; i--, msg-- )
    {
        code = msg->message[ 0 ];
        len = msg->message_len;

        switch ( code )
        {
        case 0xA3AC: /* next */
            if ( len == 7 )
            {
                next_pos.vx = msg->message[ 4 ];
                next_pos.vy = msg->message[ 5 ];
                next_pos.vz = msg->message[ 6 ];
                next_trg.vx = msg->message[ 1 ];
                next_trg.vy = msg->message[ 2 ];
                next_trg.vz = msg->message[ 3 ];
            }
            break;
        case 0xA86D: /* speed */
            if ( len > 2 )
            {
                next_pos.pad = msg->message[ 1 ];
                next_trg.pad = msg->message[ 2 ];
            }
            break;
        case HASH_START:
            Start();
            break;
        case 0xA225: /* end */
            End();
            break;
        }
    }
}
