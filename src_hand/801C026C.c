#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Starts a constant two-number track (texture coordinates): the value with a random part. Always returns
 * BPC_OK. */
s32 BpcUvCurve_InitConst(BpcTrack *self, const BpcTrackDef *def) {
    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->value.y = BPC_RANDOM(def->value.y, def->valueRange.y);
    return BPC_OK;
}
