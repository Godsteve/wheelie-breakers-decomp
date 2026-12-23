/* lib/libs/sound_sdy_3d__801E45B0.c: Sdy_Sound3DEngine_GetRequiredVoiceOutCount. Belongs to lib/libs/sound_sdy_3d.c, kept apart because its declarations differ from its neighbours'. */
/* 801E45B0 size 0x8 guess: returns ambient arg +0xC */
#include "wb/libs.h"

s32 Sdy_Sound3DEngine_GetRequiredVoiceOutCount(s32 arg0, void *arg1) {
    return M2C_FIELD(arg1, s32 *, 0xC);
}
