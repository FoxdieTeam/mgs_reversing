#define DECLARE_NEWCHARA_PROTOS
#include "charalst.h"

CHARA _StageCharacterEntries[] = {
    CHARA_OPEN,         /* chara タイトル */
#ifndef PAL
    CHARA_VRWINDOW,     /* chara ＶＲウィンドウ */
    CHARA_SAFETY,
    CHARA_FONTTEXT,
#endif

    CHARA_END
};
