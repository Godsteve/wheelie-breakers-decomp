#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Starts a four-number track (colours) that moves by itself: start value, speed and acceleration, each with a
 * random part. Always returns BPC_OK. */
s32 BpcVec4Curve_InitMotion(BpcTrack *self, const BpcTrackDef *def) {
    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->value.y = BPC_RANDOM(def->value.y, def->valueRange.y);
    self->value.z = BPC_RANDOM(def->value.z, def->valueRange.z);
    self->value.w = BPC_RANDOM(def->value.w, def->valueRange.w);
    self->velocity.x = BPC_RANDOM(def->velocity.x, def->velocityRange.x);
    self->velocity.y = BPC_RANDOM(def->velocity.y, def->velocityRange.y);
    self->velocity.z = BPC_RANDOM(def->velocity.z, def->velocityRange.z);
    self->velocity.w = BPC_RANDOM(def->velocity.w, def->velocityRange.w);
    self->acceleration.x = BPC_RANDOM(def->u.motion.acceleration.x, def->u.motion.accelerationRange.x);
    self->acceleration.y = BPC_RANDOM(def->u.motion.acceleration.y, def->u.motion.accelerationRange.y);
    self->acceleration.z = BPC_RANDOM(def->u.motion.acceleration.z, def->u.motion.accelerationRange.z);
    self->acceleration.w = BPC_RANDOM(def->u.motion.acceleration.w, def->u.motion.accelerationRange.w);
    return BPC_OK;
}
