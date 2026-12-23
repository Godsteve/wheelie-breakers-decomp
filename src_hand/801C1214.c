#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Starts a constant four-number track (colours): the value with a random part. Always returns BPC_OK. */
s32 BpcVec4Curve_InitConst(BpcTrack *self, const BpcTrackDef *def) {
    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->value.y = BPC_RANDOM(def->value.y, def->valueRange.y);
    self->value.z = BPC_RANDOM(def->value.z, def->valueRange.z);
    self->value.w = BPC_RANDOM(def->value.w, def->valueRange.w);
    return BPC_OK;
}
