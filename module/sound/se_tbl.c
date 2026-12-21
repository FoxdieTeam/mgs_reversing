#include "sd_incl.h"

/*---------------------- Sound Effect Data -----------------------------*/

#include "se_data/blob.h"

unsigned char se_dummy[] = { 0x00,0x00,0xFE,0xFF };

/*---------------------- Sound Effect Table ----------------------------*/

struct SETBL se_tbl[128] = {
    /* pri,tracks,kind,character */
    { 0x01, 0x01, 0x01, 0x00, { se_dummy,   se_dummy,   se_dummy   }}, /* 0 */
    { 0x40, 0x01, 0x01, 0x00, { shot_0100,  se_dummy,   se_dummy   }}, /* 1 */
    { 0x10, 0x01, 0x01, 0x00, { stepl0100,  se_dummy,   se_dummy   }}, /* 2 */
    { 0x10, 0x01, 0x01, 0x00, { stepr0100,  se_dummy,   se_dummy   }}, /* 3 */
    { 0x30, 0x01, 0x01, 0x00, { karasht100, se_dummy,   se_dummy   }}, /* 4 */
    { 0x20, 0x01, 0x01, 0x00, { hohuku0300, se_dummy,   se_dummy   }}, /* 5 */
    { 0x20, 0x01, 0x01, 0x00, { hohuku0400, se_dummy,   se_dummy   }}, /* 6 */
    { 0x20, 0x01, 0x01, 0x00, { senaka0100, se_dummy,   se_dummy   }}, /* 7 */
    { 0x20, 0x01, 0x01, 0x00, { stand0100,  se_dummy,   se_dummy   }}, /* 8 */
    { 0x30, 0x01, 0x01, 0x00, { kamae0100,  se_dummy,   se_dummy   }}, /* 9 */
    { 0x30, 0x01, 0x00, 0x00, { heart0100,  se_dummy,   se_dummy   }}, /* 10 */
    { 0x90, 0x01, 0x00, 0x00, { full000500, se_dummy,   se_dummy   }}, /* 11 */
    { 0xB0, 0x01, 0x00, 0x00, { kaihuku100, se_dummy,   se_dummy   }}, /* 12 */
    { 0x90, 0x01, 0x00, 0x00, { item000300, se_dummy,   se_dummy   }}, /* 13 */
    { 0x90, 0x01, 0x00, 0x00, { radar00100, se_dummy,   se_dummy   }}, /* 14 */
    { 0xF0, 0x03, 0x00, 0x00, { over0300,   over0301,   over0302   }}, /* 15 */
    { 0x20, 0x01, 0x00, 0x00, { call0100,   se_dummy,   se_dummy   }}, /* 16 */
    { 0x90, 0x01, 0x00, 0x00, { camera0200, se_dummy,   se_dummy   }}, /* 17 */
    { 0xA0, 0x01, 0x01, 0x01, { pout000300, se_dummy,   se_dummy   }}, /* 18 */
    { 0xA0, 0x01, 0x01, 0x01, { sneeze0100, se_dummy,   se_dummy   }}, /* 19 */
    { 0x90, 0x01, 0x01, 0x00, { idec0300,   se_dummy,   se_dummy   }}, /* 20 */
    { 0x20, 0x01, 0x00, 0x00, { idisp0200,  se_dummy,   se_dummy   }}, /* 21 */
    { 0x90, 0x02, 0x00, 0x00, { iget0100,   iget0101,   se_dummy   }}, /* 22 */
    { 0x10, 0x01, 0x00, 0x00, { isel0200,   se_dummy,   se_dummy   }}, /* 23 */
    { 0xA0, 0x01, 0x01, 0x01, { pdmg0100,   se_dummy,   se_dummy   }}, /* 24 */
    { 0xA0, 0x01, 0x01, 0x01, { pdmg0200,   se_dummy,   se_dummy   }}, /* 25 */
    { 0xF0, 0x01, 0x00, 0x01, { pout000100, se_dummy,   se_dummy   }}, /* 26 */
    { 0x40, 0x01, 0x01, 0x00, { rifle0100,  se_dummy,   se_dummy   }}, /* 27 */
    { 0x20, 0x01, 0x01, 0x00, { step0200,   se_dummy,   se_dummy   }}, /* 28 */
    { 0x10, 0x01, 0x01, 0x00, { moustep200, se_dummy,   se_dummy   }}, /* 29 */
    { 0x20, 0x01, 0x01, 0x00, { wstep0100,  se_dummy,   se_dummy   }}, /* 30 */
    { 0x90, 0x01, 0x00, 0x00, { cur0100,    se_dummy,   se_dummy   }}, /* 31 */
    { 0x90, 0x02, 0x00, 0x00, { win0100,    win0101,    se_dummy   }}, /* 32 */
    { 0x90, 0x03, 0x00, 0x00, { start0100,  start0101,  start0102  }}, /* 33 */
    { 0x90, 0x02, 0x00, 0x00, { idec0200,   idec0201,   se_dummy   }}, /* 34 */
    { 0x90, 0x01, 0x01, 0x00, { buzzer0100, se_dummy,   se_dummy   }}, /* 35 */
    { 0x20, 0x02, 0x00, 0x00, { zoom0100,   zoom0101,   se_dummy   }}, /* 36 */
    { 0x60, 0x01, 0x01, 0x00, { ataru0100,  se_dummy,   se_dummy   }}, /* 37 */
    { 0x60, 0x01, 0x01, 0x00, { edmg0100,   se_dummy,   se_dummy   }}, /* 38 */
    { 0x10, 0x01, 0x01, 0x00, { reb0100,    se_dummy,   se_dummy   }}, /* 39 */
    { 0x40, 0x01, 0x01, 0x00, { rebdrm0100, se_dummy,   se_dummy   }}, /* 40 */
    { 0x90, 0x01, 0x01, 0x00, { exp_0500,   se_dummy,   se_dummy   }}, /* 41 */
    { 0xA0, 0x01, 0x00, 0x00, { siren0600,  se_dummy,   se_dummy   }}, /* 42 */
    { 0x20, 0x01, 0x01, 0x00, { bound0200,  se_dummy,   se_dummy   }}, /* 43 */
    { 0x30, 0x01, 0x01, 0x00, { pin0100,    se_dummy,   se_dummy   }}, /* 44 */
    { 0x30, 0x01, 0x01, 0x00, { shot_e0300, se_dummy,   se_dummy   }}, /* 45 */
    { 0x30, 0x01, 0x01, 0x00, { shot_e0200, se_dummy,   se_dummy   }}, /* 46 */
    { 0x30, 0x01, 0x01, 0x00, { reload0100, se_dummy,   se_dummy   }}, /* 47 */
    { 0x40, 0x01, 0x01, 0x00, { famas0300,  se_dummy,   se_dummy   }}, /* 48 */
    { 0x40, 0x01, 0x01, 0x00, { c4put0100,  se_dummy,   se_dummy   }}, /* 49 */
    { 0x40, 0x01, 0x01, 0x00, { c4sw0100,   se_dummy,   se_dummy   }}, /* 50 */
    { 0x70, 0x01, 0x01, 0x00, { down000200, se_dummy,   se_dummy   }}, /* 51 */
    { 0x40, 0x01, 0x01, 0x00, { punchit100, se_dummy,   se_dummy   }}, /* 52 */
    { 0x40, 0x01, 0x01, 0x00, { kickhit100, se_dummy,   se_dummy   }}, /* 53 */
    { 0x10, 0x01, 0x00, 0x00, { isel000300, se_dummy,   se_dummy   }}, /* 54 */
    { 0x30, 0x01, 0x01, 0x00, { wall0200,   se_dummy,   se_dummy   }}, /* 55 */
    { 0x20, 0x01, 0x01, 0x00, { p_swing100, se_dummy,   se_dummy   }}, /* 56 */
    { 0x20, 0x01, 0x01, 0x00, { k_swing100, se_dummy,   se_dummy   }}, /* 57 */
    { 0x90, 0x02, 0x00, 0x00, { chaf000300, chaf000301, se_dummy   }}, /* 58 */
    { 0x60, 0x01, 0x01, 0x00, { hibana0100, se_dummy,   se_dummy   }}, /* 59 */
    { 0x40, 0x01, 0x01, 0x00, { panel0100,  se_dummy,   se_dummy   }}, /* 60 */
    { 0x30, 0x01, 0x01, 0x00, { chair0100,  se_dummy,   se_dummy   }}, /* 61 */
    { 0x40, 0x01, 0x01, 0x00, { rebglass00, se_dummy,   se_dummy   }}, /* 62 */
    { 0x60, 0x01, 0x01, 0x00, { glass1100,  se_dummy,   se_dummy   }}, /* 63 */
    { 0x30, 0x01, 0x01, 0x00, { paper0100,  se_dummy,   se_dummy   }}, /* 64 */
    { 0x90, 0x02, 0x01, 0x00, { bakuha0100, bakuha0101, se_dummy   }}, /* 65 */
    { 0x70, 0x01, 0x01, 0x00, { chaf000200, se_dummy,   se_dummy   }}, /* 66 */
    { 0x30, 0x01, 0x01, 0x00, { backcls100, se_dummy,   se_dummy   }}, /* 67 */
    { 0x30, 0x01, 0x01, 0x00, { backcls200, se_dummy,   se_dummy   }}, /* 68 */
    { 0x01, 0x00, 0x00, 0x00, { se_dummy,   se_dummy,   se_dummy   }}, /* 69 */
    { 0x01, 0x00, 0x00, 0x00, { se_dummy,   se_dummy,   se_dummy   }}, /* 70 */
    { 0x01, 0x00, 0x00, 0x00, { se_dummy,   se_dummy,   se_dummy   }}, /* 71 */
    { 0x30, 0x01, 0x01, 0x00, { magazi0100, se_dummy,   se_dummy   }}, /* 72 */
    { 0x40, 0x01, 0x01, 0x00, { shot_m0200, se_dummy,   se_dummy   }}, /* 73 */
    { 0x80, 0x02, 0x00, 0x00, { facechg100, facechg101, se_dummy   }}, /* 74 */
    { 0xFF, 0x01, 0x00, 0x00, { run0000100, se_dummy,   se_dummy   }}, /* 75 */
    { 0x40, 0x01, 0x01, 0x00, { missil0100, se_dummy,   se_dummy   }}, /* 76 */
    { 0x40, 0x01, 0x01, 0x00, { misile0300, se_dummy,   se_dummy   }}, /* 77 */
    { 0x30, 0x01, 0x01, 0x00, { ninja0100,  se_dummy,   se_dummy   }}, /* 78 */
    { 0x30, 0x01, 0x00, 0x00, { signal0100, se_dummy,   se_dummy   }}, /* 79 */
    { 0x30, 0x01, 0x01, 0x00, { ninja0200,  se_dummy,   se_dummy   }}, /* 80 */
    { 0x60, 0x01, 0x01, 0x00, { hiza0100,   se_dummy,   se_dummy   }}, /* 81 */
    { 0x40, 0x01, 0x01, 0x00, { sosire0100, se_dummy,   se_dummy   }}, /* 82 */
    { 0xA0, 0x03, 0x00, 0x00, { bikkri0100, bikkri0101, bikkri0102 }}, /* 83 */
    { 0x80, 0x02, 0x00, 0x00, { r_windw100, r_windw101, se_dummy   }}, /* 84 */
    { 0x80, 0x01, 0x00, 0x00, { r_sel0100,  se_dummy,   se_dummy   }}, /* 85 */
    { 0x80, 0x01, 0x00, 0x00, { r_snd0100,  se_dummy,   se_dummy   }}, /* 86 */
    { 0x80, 0x02, 0x00, 0x00, { r_windw200, r_windw201, se_dummy   }}, /* 87 */
    { 0x30, 0x01, 0x01, 0x00, { dclose0300, se_dummy,   se_dummy   }}, /* 88 */
    { 0x30, 0x01, 0x01, 0x00, { dclose0400, se_dummy,   se_dummy   }}, /* 89 */
    { 0x30, 0x01, 0x01, 0x00, { dclose0500, se_dummy,   se_dummy   }}, /* 90 */
    { 0x30, 0x01, 0x01, 0x00, { dopen0300,  se_dummy,   se_dummy   }}, /* 91 */
    { 0x30, 0x01, 0x01, 0x00, { dopen0400,  se_dummy,   se_dummy   }}, /* 92 */
    { 0x30, 0x01, 0x01, 0x00, { dopen0500,  se_dummy,   se_dummy   }}, /* 93 */
    { 0x10, 0x01, 0x01, 0x00, { camera0700, se_dummy,   se_dummy   }}, /* 94 */
    { 0x90, 0x01, 0x01, 0x00, { camera0300, se_dummy,   se_dummy   }}, /* 95 */
    { 0x20, 0x01, 0x01, 0x00, { button0100, se_dummy,   se_dummy   }}, /* 96 */
    { 0x20, 0x01, 0x01, 0x00, { elecls0300, se_dummy,   se_dummy   }}, /* 97 */
    { 0x20, 0x01, 0x01, 0x00, { eleopn0300, se_dummy,   se_dummy   }}, /* 98 */
    { 0x10, 0x01, 0x01, 0x00, { sight0800,  se_dummy,   se_dummy   }}, /* 99 */
    { 0xFF, 0x03, 0x00, 0x00, { inelev0200, inelev0201, inelev0202 }}, /* 100 */
#ifdef PAL
    { 0x10, 0x01, 0x01, 0x00, { case0300,   se_dummy,   se_dummy   }}, /* 101 */
#else
    { 0x40, 0x01, 0x01, 0x00, { case0300,   se_dummy,   se_dummy   }}, /* 101 */
#endif
    { 0xF0, 0x02, 0x00, 0x00, { start00100, start00101, se_dummy   }}, /* 102 */
    { 0x20, 0x01, 0x00, 0x00, { r_tune0100, se_dummy,   se_dummy   }}, /* 103 */
    { 0x80, 0x01, 0x00, 0x00, { r_cancel00, se_dummy,   se_dummy   }}, /* 104 */
    { 0x80, 0x01, 0x00, 0x00, { r_cursor00, se_dummy,   se_dummy   }}, /* 105 */
    { 0x90, 0x01, 0x00, 0x00, { o2damage00, se_dummy,   se_dummy   }}, /* 106 */
    { 0x90, 0x01, 0x00, 0x01, { pout000200, se_dummy,   se_dummy   }}, /* 107 */
    { 0x80, 0x02, 0x00, 0x00, { r_noise100, r_noise101, se_dummy   }}, /* 108 */
    { 0x20, 0x01, 0x01, 0x00, { camera0600, se_dummy,   se_dummy   }}, /* 109 */
    { 0x40, 0x02, 0x01, 0x00, { shattr0400, shattr0401, se_dummy   }}, /* 110 */
    { 0x30, 0x02, 0x01, 0x00, { shattr0600, shattr0601, se_dummy   }}, /* 111 */
    { 0x20, 0x01, 0x01, 0x00, { el_chm0200, se_dummy,   se_dummy   }}, /* 112 */
    { 0x30, 0x02, 0x01, 0x00, { elstop0600, elstop0601, se_dummy   }}, /* 113 */
    { 0x90, 0x01, 0x00, 0x00, { mask000200, se_dummy,   se_dummy   }}, /* 114 */
    { 0xB0, 0x01, 0x00, 0x00, { ration0100, se_dummy,   se_dummy   }}, /* 115 */
    { 0x40, 0x01, 0x00, 0x00, { signal0200, se_dummy,   se_dummy   }}, /* 116 */
    { 0xB0, 0x01, 0x00, 0x00, { clock00100, se_dummy,   se_dummy   }}, /* 117 */
    { 0x80, 0x01, 0x00, 0x00, { mmask00100, se_dummy,   se_dummy   }}, /* 118 */
    { 0xB0, 0x01, 0x00, 0x00, { signal0400, se_dummy,   se_dummy   }}, /* 119 */
    { 0x90, 0x02, 0x00, 0x00, { radar00300, radar00301, se_dummy   }}, /* 120 */
    { 0xF0, 0x02, 0x00, 0x00, { jingle0100, jingle0101, se_dummy   }}, /* 121 */
    { 0xF0, 0x03, 0x00, 0x00, { jingle0200, jingle0201, jingle0202 }}, /* 122 */
    { 0xF0, 0x03, 0x00, 0x00, { chr_dsp100, chr_dsp101, chr_dsp102 }}, /* 123 */
    { 0x40, 0x02, 0x01, 0x00, { shattr0b00, shattr0b01, se_dummy   }}, /* 124 */
    { 0xF0, 0x02, 0x00, 0x00, { menuopn100, menuopn101, se_dummy   }}, /* 125 */
    { 0xB0, 0x03, 0x00, 0x00, { kaihuku400, kaihuku401, kaihuku402 }}, /* 126 */
    { 0x90, 0x01, 0x00, 0x00, { idec0400,   se_dummy,   se_dummy   }}  /* 127 */
};
