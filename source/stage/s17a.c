#define DECLARE_NEWCHARA_PROTOS
#include "charalst.h"

CHARA _StageCharacterEntries[] = {
    CHARA_ASIOTOKUN,    /* chara 足音君 */
    { 0x4754, (NEWCHARA *)0x800d7b38 }, //  CHARA_MGREX,
    { 0x954b, (NEWCHARA *)0x800d1ec4 }, //  CHARA_MG_DEMO1,
    CHARA_VOICESYS,     /* chara 音声制御 */
    CHARA_WALL,         /* chara 障害物 */
    { 0x4be8, (NEWCHARA *)0x800cf424 }, //  CHARA_DRUMCAN2,     /* chara ドラム缶２ */
    CHARA_CINEMA,       /* chara シネマスクリーン */
    CHARA_FADEIO,       /* chara フェードイン・アウト */
    CHARA_TEXTURE,      /* chara テクスチャ */
    CHARA_BREAK_OBJECT, /* chara 破壊オブジェクト */
    CHARA_PUTHZD,

    DEMO_EXPLOSION,
    DEMO_FADEIN,
    DEMO_FADEOUT,
    DEMO_BLOOD,
    DEMO_BLOOD2,
    DEMO_BULLET,
    DEMO_BLOODCIRCLE,
    DEMO_SHADOW,
    DEMO_PLASMA,
    { 0x0020, (NEWCHARA *)0x800d6480 }, //  DEMO_METALGEARLASER,
    { 0x0024, (NEWCHARA *)0x800ca330 }, //  DEMO_PLASMA2,
    DEMO_BLUR,
    DEMO_MONOTONE,
    { 0x002a, (NEWCHARA *)0x800c617c }, //  DEMO_BLACKSMOKE,
    DEMO_BLASTLINE,
    DEMO_SMOKELINE,
    DEMO_ENVIRONMENTLIGHT,
    DEMO_ENVIRONMENTLIGHT2,
    DEMO_CRASHSMOKE,
    DEMO_INVERSLIGHT,
    DEMO_SPACK,
    DEMO_SPACK2,
    { 0x003e, (NEWCHARA *)0x8006e6cc }, //  DEMO_STEAMEXPLOSION,
    DEMO_INVERSLIGHT2,
    { 0x0041, (NEWCHARA *)0x800d4994 }, //  DEMO_NINJALASER,
    DEMO_GHOST,
    { 0x0047, (NEWCHARA *)0x800d6a4c }, //  DEMO_BLOODHAZARD,
    DEMO_BLOODDRIP,
    { 0x0049, (NEWCHARA *)0x800d15fc }, //  DEMO_NINJAGROUND,

    CHARA_END
};
