#define DECLARE_NEWCHARA_PROTOS
#include "charalst.h"

CHARA _StageCharacterEntries[] = {
    CHARA_MOTIONSE,
    CHARA_PADVIBRATE,   /* chara パッド振動 */
    CHARA_COUNTDOWN2,   /* chara カウントダウンタイマー */
    CHARA_CAMERASHAKE,  /* chara カメラ揺らし */
    CHARA_CAT_IN,       /* chara カットインカメラ */
    CHARA_FADEIO,       /* chara フェードイン・アウト */
    CHARA_CINEMA,       /* chara シネマスクリーン */
    CHARA_ASIOTOKUN,    /* chara 足音君 */
    CHARA_VOICESYS,     /* chara 音声制御 */
    CHARA_FADEIO,       /* chara フェードイン・アウト */
    { 0x8e88, (NEWCHARA *)0x800d7724 }, //  CHARA_ZAKO19COM,    /* chara ざこ１９コマンダー */
    { 0x31ec, (NEWCHARA *)0x800cdbf4 }, //  CHARA_ZAKO19,       /* chara ざこ１９ */
    { 0xb58d, (NEWCHARA *)0x800d86e0 }, //  CHARA_DRUMCAN,      /* chara ドラム缶 */
    { 0xb47a, (NEWCHARA *)0x800d9b28 }, //  CHARA_PK_JEEP,      /* chara 駐車ジープ */
    { 0x9c6c, (NEWCHARA *)0x800dc414 }, //  CHARA_PK_GATE,      /* chara 駐車場ゲート */
    CHARA_DEMODOLL,     /* chara デモ人形 */
    CHARA_VOICESYS,     // duplicate
    { 0x22c6, (NEWCHARA *)0x800c5330 }, //  CHARA_COUNTDOWN,    /* chara カウントダウン */
    CHARA_CAMERA2,      /* chara カメラ２ */

    CHARA_END
};
