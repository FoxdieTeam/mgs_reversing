#include "strctrl.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

#include "libfs.h"
#include "game.h"
#include "game/jimctrl.h"

#include "kojo/demo.h"  // for DM_ThreadStream

/*---------------------------------------------------------------------------*/

typedef struct {
    GV_ACT actor;
    short  field_20_state;
    short  field_22_sub_state;
    short  field_24;
    short  field_26_flags;
    int    field_28;
    int    map;
    int    field_30_voxStream;
    int   *field_34_pStreamData;
    int    field_38_proc;
    int    field_3C;
} Work;

static Work StrctrlWork;

/*---------------------------------------------------------------------------*/

int str_sector_8009E280 = 0;
int str_gcl_proc_8009E284 = 0;
int str_8009E288 = 0;

static void Act2( Work *work )
{
#ifdef PAL
    printf( "FS_StreamTaskState = %d\n", FS_StreamTaskState() );
#endif
    if ( !FS_StreamTaskState() )
    {
        GV_DestroyActor( &work->actor );
    }
}

static void Act( Work *work )
{
    int sd_code;
    int stream_data;
#ifdef PAL
    int tick;
#endif

    GM_CurrentMap = work->map;
    FS_StreamSync();
    switch ( work->field_20_state )
    {
    case 1:
        if ( FS_StreamTaskState() < 0 )
        {
            return;
        }
        work->field_20_state = 2;

    case 2:
        if ( !work->field_22_sub_state )
        {
            work->field_20_state = 3;
            GM_GameStatus |= STATE_VOX_STREAM;
            work->field_34_pStreamData = ( int* )FS_StreamGetData( 0x10 );
            FS_StreamTickStart();
            work->field_22_sub_state = 1;
            return;
        }
        break;

    case 3:
loop_case3:
        if ( work->field_34_pStreamData ||
            ( work->field_34_pStreamData = ( int* )FS_StreamGetData( 0x10 ) ) )
        {
            stream_data = *work->field_34_pStreamData;
#ifdef PAL
            tick = stream_data >> 8;
            if ( ( FS_StreamGetTick() >= tick ) &&
#else
            if ( ( FS_StreamGetTick() >= ( stream_data >> 8 ) ) &&
#endif
                !FS_StreamIsForceStop() )
            {
                switch ( stream_data & 0xFF )
                {
                case 1:
                    if ( !sd_str_play() )
                    {
                        FS_StreamClearType( work->field_34_pStreamData, 1 );
#ifdef PAL
                        printf( "START PCM %d\n", tick );
#endif
                        FS_StreamSoundMode();
                        sd_code = 0xE0000000;
                        if ( !work->field_26_flags )
                        {
                            sd_code++;
                        }
                        GM_SetSound( sd_code, SD_ASYNC );
                        break;
                    }
                    printf( "Double Pcm !!\n" );
                    return;
                case 5:
#ifdef PAL
                    printf( "START DEMO\n" );
#endif
                    DG_UnDrawFrameCount = 3;
                    DM_ThreadStream( DMT_EXECUTE, 0 );
                    work->field_24 = 1;
                    break;
                case 3:
#ifdef PAL
                    printf( "START JIMAKU( type %d )\n", work->field_26_flags );
#endif
                    NewJimakuControl( work->field_26_flags );
                    break;
#ifndef PAL
                case 6:
                    NewJimakuControl( work->field_26_flags | 0x80 );
                    break;
#endif
                default:
                    printf( "??? WRONG TYPE HEADER!!\n" );
                    break;
                }
                FS_StreamClear( work->field_34_pStreamData );
                work->field_34_pStreamData = NULL;
                work->field_22_sub_state = 2;
                goto loop_case3;
            }
        }
        if ( work->field_22_sub_state == 2 && !FS_StreamIsEnd() )
        {
            work->field_22_sub_state = 0;
        }
        if ( ( !work->field_22_sub_state || FS_StreamIsForceStop() )
            && FS_StreamIsEnd() && !FS_StreamSync() )
        {
            printf( "StreamPlay end\n" );
            if ( work->field_24 )
            {
                DG_UnDrawFrameCount = 0x7FFF0000;
            }
            work->actor.act = ( GV_ACTFUNC )&Act2;
        }
        break;
    }
}

static void Die( Work *work )
{
    int cb_proc;

    cb_proc = work->field_38_proc;
    work->field_20_state = 0;
    GM_GameStatus &= ~STATE_VOX_STREAM;
    if ( cb_proc >= 0 )
    {
        work->field_38_proc = -1;
        GCL_ExecProc( cb_proc, 0 );

    }
    if ( str_sector_8009E280 )
    {
        NewStreamControl( str_sector_8009E280, str_gcl_proc_8009E284, str_8009E288 );
        str_sector_8009E280 = 0;
    }
}

void *NewStreamControl( int stream_code, int gcl_proc, int flags )
{
    printf( "NewStream %d\n", stream_code );

    if ( StrctrlWork.field_20_state )
    {
        printf( "pend!!\n" );
        if ( str_sector_8009E280 )
        {
            if ( str_gcl_proc_8009E284 < 0 )
            {
                GCL_ExecProc( str_gcl_proc_8009E284 & 0xFFFF, 0 );
            }
        }
        GM_StreamPlayStop();
        str_sector_8009E280 = stream_code;
        str_gcl_proc_8009E284 = gcl_proc;
        str_8009E288 = flags;
        return (void *)&StrctrlWork;
    }

    FS_StreamInit( ( void * )0x801E7800, FS_CDLOAD_BUF_SIZE );
    GV_InitActor( GV_ACTOR_MANAGER, ( GV_ACT * )&StrctrlWork, NULL );
    GV_SetNamedActor( ( GV_ACT * )&StrctrlWork, &Act, &Die, "strctrl.c" );

    StrctrlWork.field_20_state = 1;
    StrctrlWork.field_38_proc = ( gcl_proc < 0 ) ? ( gcl_proc & 0xFFFF ) : -1;
    if ( gcl_proc & 0x40000000 )
    {
        StrctrlWork.field_22_sub_state = 1;
    }
    else
    {
        StrctrlWork.field_22_sub_state = 0;
    }
    StrctrlWork.field_26_flags = flags;
    StrctrlWork.field_24 = 0;
    StrctrlWork.map = GM_CurrentMap;

    FS_StreamTaskStart( stream_code );
    return (void *)&StrctrlWork;
}

/*---------------------------------------------------------------------------*/

int GM_StreamStatus( void )
{
    int state;

    state = StrctrlWork.field_20_state - 1;
#ifdef PAL
    if ( GV_PadData[1].status & PAD_B )
    {
        int force_stop = FS_StreamIsForceStop();
        printf( "stream status = %d %d %d\n", state, force_stop, FS_StreamIsEnd() );
    }
#endif
#ifdef PAL
    if ( state == -1 && FS_StreamTaskState() )
#else
    if ( !(StrctrlWork.field_20_state || !FS_StreamTaskState()) )
#endif
    {
        return 2;
    }
    return state;
}

void GM_StreamPlayStart( void )
{
    // TODO: Probably a switch
    if ( (u_int)(u_short)StrctrlWork.field_20_state - 1 < 2 )
    {
        StrctrlWork.field_22_sub_state = 0;
    }
    else
    {
        printf( "stream is not ready\n" );
    }
}

void GM_StreamPlayStop( void )
{
    printf( "GM_StreamPlayStop\n" );
    FS_StreamStop();

    // TODO: Probably a switch
    if ( (u_int)(u_short)StrctrlWork.field_20_state - 1 < 2 )
    {
        GV_DestroyOtherActor( &StrctrlWork.actor );
    }
}

void GM_StreamCancelCallback( void )
{
    StrctrlWork.field_38_proc = -1;
}

int GM_StreamGetLastCode( void )
{
    return StrctrlWork.field_30_voxStream;
}

void *GM_DemoStream( int base_sector, int gcl_proc )
{
    int total_sector;

    StrctrlWork.field_30_voxStream = base_sector;
    GM_GameStatus |= STATE_VOX_STREAM;
    total_sector = base_sector + FS_StreamGetTop( 1 );
    do {} while (0);
    srand( 1 );
    return NewStreamControl( total_sector, gcl_proc, 2 );
}

void *GM_VoxStream( int vox_code, int proc )
{
    StrctrlWork.field_30_voxStream = vox_code;
    vox_code++; vox_code--;
    if ( GM_GameStatus & STATE_GAME_OVER )
    {
        return 0;
    }

    printf( "VoxStream %d\n", vox_code );
    if ( !(proc & 0x40000000) )
    {
        GM_GameStatus |= STATE_VOX_STREAM;
    }
    return NewStreamControl( vox_code + FS_StreamGetTop(0), proc, 0 );
}

void *sub_80037EE0( int vox_stream, int gcl_proc )
{
    StrctrlWork.field_30_voxStream = vox_stream;
    return NewStreamControl( vox_stream + FS_StreamGetTop(0), gcl_proc, 1 );
}
