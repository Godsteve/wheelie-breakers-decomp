#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

void PSVECNormalize(const BpcVec3 *src, BpcVec3 *dst);

/* Starts a four-number track (colours) with keys: start value and direction, each with a random part. Always
 * returns BPC_OK. */
s32 BpcVec4Curve_InitKeys(BpcTrack *self, const BpcTrackDef *def) {
    BpcVec4 *velocity;

    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->value.y = BPC_RANDOM(def->value.y, def->valueRange.y);
    self->value.z = BPC_RANDOM(def->value.z, def->valueRange.z);
    self->value.w = BPC_RANDOM(def->value.w, def->valueRange.w);
    self->velocity.x = BPC_RANDOM(def->velocity.x, def->velocityRange.x);
    velocity = &self->velocity;
    self->velocity.y = BPC_RANDOM(def->velocity.y, def->velocityRange.y);
    self->velocity.z = BPC_RANDOM(def->velocity.z, def->velocityRange.z);
    self->velocity.w = BPC_RANDOM(def->velocity.w, def->velocityRange.w);
    /* the direction is normalised unless it is zero; the function handles only x, y and z, so w stays as it is */
    if (velocity->x * velocity->x + self->velocity.y * self->velocity.y + self->velocity.z * self->velocity.z
            + self->velocity.w * self->velocity.w) {
        PSVECNormalize((BpcVec3 *) velocity, (BpcVec3 *) velocity);
    }
    return BPC_OK;
}
