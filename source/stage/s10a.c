#define DECLARE_NEWCHARA_PROTOS
#include "charalst.h"

CHARA _StageCharacterEntries[] = {
    CHARA_CAT_IN,       /* chara カットインカメラ */
    CHARA_ASIATOKUN,    /* chara 足跡君 */
    CHARA_ASIOTOKUN,    /* chara 足音君 */
    CHARA_CAMERAGUN,    /* chara カメラ付随ガン */
    CHARA_FADEIO,       /* chara フェードイン・アウト */
    CHARA_TEXTURE,      /* chara テクスチャ */
    { 0x8e64, (NEWCHARA *)0x800ceee4 }, //  CHARA_ZAKO10COM,    /* chara ざこ１０コマンダー */
    { 0x31e3, (NEWCHARA *)0x800ca2dc }, //  CHARA_ZAKO10,       /* chara ざこ１０ */
    CHARA_CINEMA,       /* chara シネマスクリーン */
    CHARA_CLAYMORE,     /* chara クレイモア地雷 */
    CHARA_DEMODOLL,     /* chara デモ人形 */
    CHARA_WOLF,         /* chara ウルフ */
    { 0x1158, (NEWCHARA *)0x800dcfdc }, //  CHARA_BLOODY_MERYL, /* chara 血まみれメリル */
    CHARA_BLOOD_POOL,   /* chara 血溜り */
    CHARA_MOUSE,        /* chara ネズミ */
    { 0x40e9, (NEWCHARA *)0x800d6654 }, //  CHARA_10A_DEMO,
    CHARA_WALL,         /* chara 障害物 */
    CHARA_LIFEUP,       /* chara ライフ増加 */
    CHARA_SNEBREATH,    /* chara スネーク息 */
    CHARA_RSURFACE,
    CHARA_ENV_SOUND,    /* chara 環境音 */
    CHARA_SCN_MARK,
    CHARA_DYNWALL,      /* chara 透明壁 */

    DEMO_FADEIN,
    DEMO_FADEOUT,
    DEMO_TEXT,
    DEMO_BLOOD,
    DEMO_BLOOD2,
    DEMO_BULLET,
    DEMO_BREATH,
    DEMO_SHADOW,
    DEMO_UNSHAPEVIEW,
    DEMO_BLUR,
    DEMO_MONOTONE,
    DEMO_ENVIRONMENTLIGHT,
    DEMO_ENVIRONMENTLIGHT2,
    DEMO_SPACK,
    DEMO_SPACK2,
    DEMO_GUSEFFECT,
    DEMO_GHOST,

    CHARA_END
};
