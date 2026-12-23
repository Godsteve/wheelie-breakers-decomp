#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Starts a constant one-number track: the value with a random part. Always returns BPC_OK. */
s32 BpcAlphaCurve_InitConst(BpcTrack *self, const BpcTrackDef *def) {
    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    return BPC_OK;
}
