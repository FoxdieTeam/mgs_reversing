#include <stdio.h>
#include <sys/types.h>
#include <libcd.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>

#include "mts.h"
#include "taskid.h"
#include "sd_cli.h"

#include "mgstype.h"
#include "libgv.h"
#include "libfs.h"
#include "libdg.h"
#include "libgcl.h"
#include "libhzd.h"
#include "memcard/memcard.h"
#include "game.h"

unsigned int _ramsize = 0x200000; //  2MB RAM size
unsigned int _stacksize = 0x8000; // 32KB stack size

/*--------------------------------------------------------------------------*/

#define DECLARE_NEWCHARA_PROTOS
#include "charalst.h"

CHARA MainCharacterEntries[] = {
    CHARA_SNAKE,        /* chara スネーク */
    CHARA_ITEM,         /* chara アイテム */
    CHARA_DOOR,         /* chara ドア */
    CHARA_END
};

#include "sonycode.h"

const char *MGS_DiskName[] = {
#ifdef DISC1_SONY_CODE
    DISC1_SONY_CODE,
#endif
#ifdef DISC2_SONY_CODE
    DISC2_SONY_CODE,
#endif
    NULL
};
const char *MGS_MemoryCardName = {
#ifdef PAL
    "BE" SONY_CODE  // SCEE
#else
#ifdef ENGLISH
    "BA" SONY_CODE  // SCEA
#else
    "BI" SONY_CODE  // SCEI
#endif
#endif // PAL
};

/*--------------------------------------------------------------------------*/

#define GAME_STACK_SIZE (2048)
#define SD_STACK_SIZE   (2048)

static char SECTION(".bss") GameStack[ GAME_STACK_SIZE ];
static char SECTION(".bss") SdStack[ SD_STACK_SIZE ];
#ifdef PAL
static char SECTION(".bss") SdStackEnd[ 0 ]; // == STACK_BOTTOM( SdStack ), a separate symbol so it is not CSE'd
#endif

static void Main( void )
{
    RECT rect;

    ResetGraph(0);
    SetGraphDebug(0);
    CdInit();
    SetDispMask(0);

    setRECT( &rect, 0, 0, 1024, 511 );
    ClearImage( &rect, 0, 0, 0 );

    DrawSync( 0 );
    SetDispMask( 1 );
    InitGeom();

    mts_init_vsync();
    mts_set_vsync_task();

    printf( "mem:" );
    memcard_init();

    printf( "pad:" );
    mts_init_controller();

    printf( "gv:" );
    GV_StartDaemon();

    printf( "fs:" );
    FS_StartDaemon();

    printf( "dg:" );
    DG_StartDaemon();

    printf( "gcl:" );
    GCL_StartDaemon();

    printf( "hzd:" );
    HZD_StartDaemon();

    printf( "sound:" );
    {
        extern void SdMain(void); /* in sd_main.c */
#ifdef PAL
        // PAL does not CSE the stack bottom between both calls (and does not keep it in s0)
        mts_set_stack_check( MTSID_SOUND_MAIN, STACK_BOTTOM( SdStack ), SD_STACK_SIZE );
        mts_sta_tsk( MTSID_SOUND_MAIN, SdMain, SdStackEnd );
#else
        mts_start_task( MTSID_SOUND_MAIN, SdMain, STACK_BOTTOM( SdStack ), SD_STACK_SIZE );
#endif
        while ( !sd_task_active() ) mts_wait_vbl( 1 );
    }

    printf( "gm:" );
    GM_StartDaemon();

    printf( "start\n" );

    for ( ;; ){
        GV_ExecActorSystem();
    }
}

static inline void START_GAME( void (*proc)(void) )
{
    // the game task stack was originally declared static here
    // ...or at least it is in 5thMix's work.5th/main/bm.c

    mts_boot_task( MTSID_GAME, proc, STACK_BOTTOM( GameStack ), GAME_STACK_SIZE );
}

int main()
{
#ifdef PAL
    SetVideoMode( MODE_PAL );
#endif
    START_GAME( Main );
}
