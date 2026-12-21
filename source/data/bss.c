#define __BSSDEFINE__

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libspu.h> // for SpuVoiceAttr

#include "../../module/mts/private.h"
#include "../../module/mts/terminal.h"
#include "../../module/sound/sd_cli.h"
#include "../../module/sound/sd_incl.h"

#include "mgstype.h" // for SECTION

#define BSS SECTION(".bss")
#define gap char BSS

// WARNING:
// If any headers included by this file have externs to variables defined here,
// the build won't match!! DO NOT declare any BSS variables in a header without
// wrapping them with #if !defined(__BSSDEFINE__).
//
// The __BSSDEFINE__ flag needs to be defined here and nowhere else.
// This lets us properly declare BSS variables for the rest of the codebase.

// ----------------------------------------------------------------------------

/* sound.lib */

char BSS sd_main_stack[2048];           // in sd_main.c
char BSS sd_int_stack[2048];            // in sd_main.c (5thMIX)

gap gap_800BEFC8[0x4]; // 4 bytes

int BSS             str_stop_fg;

gap                                     gap_800BEFD0[0x4]; // 4 bytes

int BSS             sd_debug_mode;      // in sd_main.c (MGS2)
int BSS             str_pause_wait;     // in sd_main.c (MGS2)

gap                                     gap_800BEFDC[0x8]; // 12 bytes

char *BSS           str_data_ptr;
int BSS             str_mono_offset;    // in sd_str.c (MGS2)
int BSS             mute_l_r_fg;        // in sd_str.c (MGS2) "str_l_r_fg"
int BSS             str_mute_fg;        // in sd_str.c (MGS2)
unsigned int BSS    str_int_ctr;        // in sd_str.c (5thMIX)
#ifndef PAL
int BSS             song_end_last;      // PAL does not have it
#endif
#ifdef VR_EXE
gap                                     vrgap1[0x4]; // 4 bytes
#endif
#ifndef PAL
int BSS             se_stop_fg;         // in sd_cli.c (MGS2) VR-ONLY (absent in PAL)
#endif
int BSS             sd_print_fg;        // in sd_cli.c (MGS2)
int BSS             se_tracks;          // in sd_cli.c (5thMIX)
#ifdef VR_EXE
gap                                     vrgap2[0x4]; // 4 bytes
#endif
int BSS             sng_syukan_vol;     // in sd_wk.c (MGS2)
unsigned int BSS    blank_data_addr;    // in sd_wk.c (5thMIX, MGS2)
char* BSS           cdload_buf;         // in sd_wk.c (5thMIX)
int BSS             se_fp;              // in sd_wk.c (5thMIX, MGS2)
int BSS             sd_sng_code_buf[16];// in sd_wk.c (MGS2)
char* BSS           str_header;
int BSS             sng_fadein_time;    // in sd_wk.c (MGS2)
int BSS             spu_bgm_start_ptr_l;
int BSS             rev_on_bit;
struct SEPLAYTBL BSS se_playing[SE_TRACK_NUM]; // in sd_wk.c (5thMIX, MGS2)
int BSS             spu_bgm_start_ptr_r;
int BSS             str_fadein_time;
unsigned long BSS   mdata1;             // in sd_wk.c (5thMIX, MGS2)
unsigned long BSS   mdata2;             // in sd_wk.c (5thMIX, MGS2)
unsigned long BSS   mdata3;             // in sd_wk.c (5thMIX, MGS2)
unsigned long BSS   mdata4;             // in sd_wk.c (5thMIX, MGS2)
struct SEPLAYTBL BSS se_request[SE_TRACK_NUM]; // in sd_wk.c (5thMIX, MGS2)
unsigned int BSS    spu_load_offset;    // in sd_wk.c (5thMIX, MGS2)
int BSS             vox_rev_on;         // in sd_wk.c (MGS2)

gap                                     gap_800BF148[0xC]; // 12 bytes

int BSS             vox_on_vol;         // in sd_wk.c (MGS2)
int BSS             sng_status;         // in sd_wk.c (MGS2)
unsigned int BSS    str_volume;         // in sd_str.c (MGS2) Moved?
int BSS             str_vox_on;
int BSS             str_play_offset;    // in sd_str.c (MGS2) Moved?
int BSS             str_unload_size;    // in sd_str.c (MGS2) Moved?
unsigned int BSS    str_status;         // in sd_str.c (MGS2) Moved?
int BSS             str_read_status;    // in sd_str.c (MGS2) Moved?

gap                                     gap_800BF174[0x0C]; // 16 bytes

int BSS             se_pan_800BF180[SE_TRACK_NUM];
int BSS             stop_jouchuu_se;    // in sd_wk.c (5thMIX, MGS2)
int BSS             dword_800BF1A4;
int BSS             spu_irq_counter;
int BSS             str_unplay_size;    // in sd_str.c (MGS2) Moved?
unsigned long BSS   key_fg;             // in sd_wk.c (5thMIX, MGS2)

gap                                     gap_800BF1B4[0x4]; // 4 bytes

int BSS             se_pan[SE_TRACK_NUM]; // in sd_wk.c (5thMIX, MGS2)
int BSS             sng_fp;             // in sd_wk.c (MGS2)
int BSS             str_mute_status;
unsigned char *BSS  wave_header;        // in sd_wk.c (5thMIX, MGS2)

gap                                     gap_800BF1E4[0x4]; // 4 bytes

int BSS             bgm_idx;
unsigned long BSS   mtrack;             // in sd_wk.c (5thMIX, MGS2)
int BSS             se_vol[SE_TRACK_NUM]; // in sd_wk.c (5thMIX, MGS2)
int BSS             rev_off_bit;

gap                                     gap_800BF214[0x4]; // 4 bytes

SpuVoiceAttr BSS    s_attr;             // in sd_wk.c (5thMIX)
int BSS             str_fp;             // in sd_str.c (MGS2) Moved?
int BSS             sng_fout_fg;        // in sd_wk.c (MGS2)
unsigned long BSS   keyons;             // in sd_wk.c (5thMIX, MGS2)
int BSS             str_off_idx;
int BSS             str_mono_fg;        // in sd_str.c (MGS2) Moved?
int BSS             str_fout_fg;
int BSS             irq_addr;           // in sd_wk.c (5thMIX, MGS2)
unsigned int BSS    wave_unload_size;   // in sd_wk.c (5thMIX, MGS2)
int BSS             str_mute_off_idx;
unsigned int BSS    wave_load_status;   // in sd_wk.c (5thMIX, MGS2)
int BSS             str_trans_offset;   // in sd_str.c (MGS2) Moved?
char* BSS           se_data;            // in sd_wk.c (5thMIX, MGS2)
int BSS             sd_code_read;       // in sd_wk.c (MGS2)
unsigned int BSS    se_load_code;       // in sd_wk.c (5thMIX, MGS2)
int BSS             sng_kaihi_fg;       // in sd_wk.c (MGS2)
int BSS             wave_fp;            // in sd_wk.c (5thMIX, MGS2)
int BSS             sng_pause_fg;       // in sd_wk.c (MGS2)
unsigned long BSS   keyoffs;            // in sd_wk.c (5thMIX, MGS2)
int BSS             str_read_idx;       // in sd_str.c (MGS2) Moved?

gap                                     gap_800BF2A4[0x4]; // 8 bytes

struct SOUND_W BSS  sound_w[INTERNAL_TRACK_NUM]; // in sd_wk.c (5thMIX, MGS2)
int BSS             str_play_idx;       // in sd_str.c (MGS2) Moved?
int BSS             se_save_code2;      // in sd_wk.c (5thMIX, MGS2)
int BSS             str_next_idx;       // in sd_str.c (MGS2) Moved?
int BSS             str_mute_ctr;
int BSS             sng_fadein_fg;      // in sd_wk.c (MGS2)
unsigned char *BSS  sng_data;           // in sd_wk.c (MGS2)

gap                                     gap_800C0424[0x4]; // 4 bytes

int BSS             sng_load_code;      // in sd_wk.c (MGS2)

gap                                     gap_800C042C[0x4]; // 4 bytes

int BSS             sng_fade_time[SNG_TRACK_NUM+1]; // in sd_wk.c (MGS2)
char BSS            pcm_path[128];      // in sd_wk.c (MGS2)
unsigned int BSS    song_end;           // in sd_wk.c (5thMIX, MGS2)
int BSS             str_fadein_fg;
int BSS             str_load_code;      // in sd_str.c (MGS2) Moved?
int BSS             str_fade_time;
unsigned int BSS    sng_play_code;      // in sd_wk.c (MGS2)

gap                                     gap_800C04FC[0x4]; // 4 bytes

int BSS             reply_fg;
int BSS             str_freq;
char* BSS           wave_load_ptr;      // in sd_wk.c (5thMIX, MGS2)
int BSS             sound_mono_fg;      // in sd_wk.c (5thMIX, MGS2)
int BSS             sng_syukan_fg;      // in sd_wk.c (MGS2)
char* BSS           str_trans_buf;      // in sd_str.c (MGS2) Moved?
int BSS             sng_fout_term;      // in sd_wk.c (MGS2)
int BSS             str_wave_size;      // in sd_str.c (MGS2) Moved?
struct SETBL *BSS   se_header;          // in sd_wk.c (5thMIX, MGS2)
unsigned long BSS   keyd;               // in sd_wk.c (5thMIX, MGS2)
unsigned int BSS    wave_load_code;     // in sd_wk.c (5thMIX, MGS2)
unsigned int BSS    spu_wave_start_ptr; // in sd_wk.c (5thMIX, MGS2)
struct WAVE_W *BSS  voice_tbl;          // in sd_wk.c (5thMIX, MGS2)

gap                                     gap_800C0534[0x4]; // 4 bytes

int BSS             sng_fade_value[SNG_TRACK_NUM]; // in sd_wk.c (MGS2)
unsigned char BSS   wavs;               // in sd_wk.c (5thMIX, MGS2)

gap                                     gap_800C0570[0x0]; // 0 bytes

unsigned char *BSS  mptr;               // in sd_wk.c (5thMIX, MGS2)
int BSS             se_rev_on;          // in sd_wk.c (5thMIX, MGS2)
unsigned long BSS   wave_save_code;     // in sd_wk.c (5thMIX, MGS2)
struct SOUND_W *BSS sptr;               // in sd_wk.c (5thMIX, MGS2)
int BSS             dword_800C0580;
unsigned int BSS    str_fade_value;
char BSS spu_malloc_rec[SPU_MALLOC_RECSIZ * (24 + 1)]; // in sd_wk.c (5thMIX)
unsigned int BSS    wave_load_size;     // in sd_wk.c (5thMIX, MGS2)
int BSS             dword_800C0654;
struct SPU_TRACK_REG BSS spu_tr_wk[USE_TRACK_NUM]; // in sd_wk.c (5thMIX, MGS2)

gap                                     gap_800C0BBC[0x4]; // 4 bytes

int BSS             sng_tempo_move;     // in sd_wk.c (MGS2)

gap                                     gap_800C0BC4[0x4]; // 4 bytes

int BSS             sng_master_vol[SNG_TRACK_NUM]; // in sd_wk.c (MGS2)
volatile int BSS    sd_task_status;     // in sd_wk.c (5thMIX)

/*---------------------------------------------------------------------------*/
/* mts.lib (mts_new.obj) */

MTS_ITASK *BSS      D_800C0C00;
MTS_ITASK *BSS      D_800C0C04;

gap                                     gap_800C0C08[0x8]; // 8 bytes

signed char BSS     semaphore[MTS_MAX_SEMAPHORE];
MTS_TASK BSS        task[MTS_NR_TASK];
int BSS             current_task;
int BSS             mts_task_ready_table;

gap                                     gap_800C0DB8[0x8]; // 8 bytes

unsigned int BSS    system_task_stack[128];
unsigned int BSS    idle_task_stack[256];
volatile int BSS    target_task_id;

gap                                     gap_800C13C4[0xC]; // 12 bytes

MTS_ITASK BSS       int_table[MTS_NR_INT_TASK];

/* mts.lib (mts_pad.obj) */

char BSS            param_800C1470[2][6];

gap                                     gap_800C147C[0x4]; // 4 bytes

PAD_RECV_BUF BSS    padbuf_800C1480[2];

gap                                     gap_800C14C8[0x8]; // 8 bytes

unsigned char BSS   sendbuf_800C14D0[2][8];
MTS_PAD_IN BSS      pad_800C14E0[2];
int BSS             pad_state_800C14F0[2];
