#define DECLARE_NEWCHARA_PROTOS
#include "charalst.h"

CHARA _StageCharacterEntries[] = {
    { 0x6b6c, (NEWCHARA *)0x800d10e4 }, //  CHARA_BLACKSMOKE,   /* chara 黒煙 */
    { 0x9093, (NEWCHARA *)0x800e10d4 }, //  CHARA_BLUR,         /* chara ブラー */
    CHARA_ASIOTOKUN,    /* chara 足音君 */
    CHARA_FADEIO,       /* chara フェードイン・アウト */
    CHARA_CINEMA,       /* chara シネマスクリーン */
    { 0x7bf2, (NEWCHARA *)0x800c6948 }, //  CHARA_LIQUID,       /* chara リキッド */
    CHARA_DEMODOLL,     /* chara デモ人形 */
    CHARA_SNAKE18,      /* chara スネーク１８ */
    CHARA_WALL,         /* chara 障害物 */
    CHARA_SMKTRGT,
    CHARA_WAKE,         /* chara 覚醒スネーク */

    DEMO_FADEIN,
    DEMO_FADEOUT,
    DEMO_BLUR,
    DEMO_MONOTONE,

    CHARA_DEMOCANCEL,   /* chara デモキャンセル */

    CHARA_END
};
