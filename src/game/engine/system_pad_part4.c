/* game/engine/system_pad_part4.c  0x8001B19C-0x8001B214. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

f32 Pad_GetClassicTrigger(Pad *self, s32 arg1);
s32 Pad_HasFeature(Pad *self, s32 arg1, s32 arg2);

/* 8001B19C size 0x78 likely: classic only (feature 0x104), one float at +78 | live: ran only where expected */
f32 Pad_GetClassicTrigger(Pad *self, s32 arg1) {
    f32 var_f31;

    var_f31 = 0.0f;
    if ((arg1 >= 0) && (arg1 < 4) && (Pad_HasFeature(self, arg1, 0x104) != 0)) {
        var_f31 = M2C_FIELD(&self[arg1], f32 *, 0x78);
    }
    return var_f31;
}
