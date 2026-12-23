#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

void PSVECNormalize(const BpcVec3 *src, BpcVec3 *dst);

/* Starts a two-number track (texture coordinates) with keys: start value and direction, each with a random
 * part. Always returns BPC_OK. */
s32 BpcUvCurve_InitKeys(BpcTrack *self, const BpcTrackDef *def) {
    BpcVec2 *velocity;

    self->value.x = BPC_RANDOM(def->value.x, def->valueRange.x);
    self->value.y = BPC_RANDOM(def->value.y, def->valueRange.y);
    self->velocity.x = BPC_RANDOM(def->velocity.x, def->velocityRange.x);
    velocity = (BpcVec2 *) &self->velocity;
    self->velocity.y = BPC_RANDOM(def->velocity.y, def->velocityRange.y);
    /* the direction gets the length 1, unless it is zero; the function works on three numbers, so z is included */
    if (velocity->x * velocity->x + velocity->y * velocity->y) {
        PSVECNormalize((BpcVec3 *) velocity, (BpcVec3 *) velocity);
    }
    return BPC_OK;
}
