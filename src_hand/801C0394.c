#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

f32 PSVECSquareMag(const BpcVec3 *v);
void PSVECNormalize(const BpcVec3 *src, BpcVec3 *dst);

/* Starts a vector track with keys: start value and direction, each with a random part. Always returns BPC_OK. */
s32 BpcVec3Curve_InitKeys(BpcTrack *self, const BpcTrackDef *def) {
    BpcVec3 *velocity;

    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->value.y = BPC_RANDOM(def->value.y, def->valueRange.y);
    self->value.z = BPC_RANDOM(def->value.z, def->valueRange.z);
    self->velocity.x = BPC_RANDOM(def->velocity.x, def->velocityRange.x);
    velocity = (BpcVec3 *) &self->velocity;
    self->velocity.y = BPC_RANDOM(def->velocity.y, def->velocityRange.y);
    self->velocity.z = BPC_RANDOM(def->velocity.z, def->velocityRange.z);
    /* the direction gets the length 1, unless it is zero */
    if (PSVECSquareMag(velocity)) {
        PSVECNormalize(velocity, velocity);
    }
    return BPC_OK;
}
