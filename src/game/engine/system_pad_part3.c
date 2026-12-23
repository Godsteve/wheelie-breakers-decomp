/* game/engine/system_pad_part3.c  0x8001B008-0x8001B0F8. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

f32 Pad_GetStickX(Pad *self, s32 arg1);
f32 Pad_GetStickY(Pad *self, s32 arg1);
s32 Pad_HasFeature(Pad *self, s32 arg1, s32 arg2);

/* 8001B008 size 0x78 proven: extension stick x */
f32 Pad_GetStickX(Pad *self, s32 arg1) {
    f32 var_f31;

    var_f31 = 0.0f;
    if ((arg1 >= 0) && (arg1 < 4) && (Pad_HasFeature(self, arg1, 0x103) != 0)) {
        var_f31 = M2C_FIELD(&self[arg1], f32 *, 0x6C);
    }
    return var_f31;
}

/* 8001B080 size 0x78 proven: extension stick y */
f32 Pad_GetStickY(Pad *self, s32 arg1) {
    f32 var_f31;

    var_f31 = 0.0f;
    if ((arg1 >= 0) && (arg1 < 4) && (Pad_HasFeature(self, arg1, 0x103) != 0)) {
        var_f31 = M2C_FIELD(&self[arg1], f32 *, 0x70);
    }
    return var_f31;
}
