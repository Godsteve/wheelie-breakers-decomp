#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Starts a one-number track that moves by itself: start value, speed and acceleration, each with a random part.
 * Always returns BPC_OK. */
s32 BpcAlphaCurve_InitMotion(BpcTrack *self, const BpcTrackDef *def) {
    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->velocity.x = BPC_RANDOM(def->velocity.x, def->velocityRange.x);
    self->acceleration.x = BPC_RANDOM(def->u.motion.acceleration.x, def->u.motion.accelerationRange.x);
    return BPC_OK;
}
