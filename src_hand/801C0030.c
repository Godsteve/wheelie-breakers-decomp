#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Starts a two-number track (texture coordinates) that moves by itself: start value, speed and acceleration,
 * each with a random part. Always returns BPC_OK. */
s32 BpcUvCurve_InitMotion(BpcTrack *self, const BpcTrackDef *def) {
    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->value.y = BPC_RANDOM(def->value.y, def->valueRange.y);
    self->velocity.x = BPC_RANDOM(def->velocity.x, def->velocityRange.x);
    self->velocity.y = BPC_RANDOM(def->velocity.y, def->velocityRange.y);
    self->acceleration.x = BPC_RANDOM(def->u.motion.acceleration.x, def->u.motion.accelerationRange.x);
    self->acceleration.y = BPC_RANDOM(def->u.motion.acceleration.y, def->u.motion.accelerationRange.y);
    return BPC_OK;
}
