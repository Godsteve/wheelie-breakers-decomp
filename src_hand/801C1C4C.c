#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"
void PSVECScale(const BpcVec3 *src, BpcVec3 *dst, f32 scale);
void PSVECAdd(const BpcVec3 *a, const BpcVec3 *b, BpcVec3 *out);

typedef u32 (*BpcWrapFunc)(u32 time, u32 start, u32 end);

/* seconds of a number of ticks */
#define SECONDS(ticks) (0.005f * (u32) (ticks))

/* tick of a key; relative keys give a part of the life time */
#define KEY_TICK(key, ratio, life) ((ratio) == 0 ? (key).time.tick : (u32) ((life) * (key).time.ratio))

/* Advances a vector track that moves by itself. The jerk changes the acceleration, the acceleration changes the
 * speed and the speed changes the value. SECONDS gives time units of 200 ticks. */
void BpcVec3Curve_UpdateMotion(BpcTrack *self, s32 ticks) {
    f32 seconds = SECONDS(ticks);
    BpcVec4 step;
    BpcVec3 *source;

    PSVECScale((const BpcVec3 *) &self->def->u.motion.jerk, (BpcVec3 *) &step, seconds);
    source = (BpcVec3 *) &self->acceleration;
    PSVECAdd(source, (BpcVec3 *) &step, source);
    PSVECScale(source, (BpcVec3 *) &step, seconds);
    source = (BpcVec3 *) &self->velocity;
    PSVECAdd(source, (BpcVec3 *) &step, source);
    PSVECScale(source, (BpcVec3 *) &step, seconds);
    PSVECAdd((BpcVec3 *) &self->value, (BpcVec3 *) &step, (BpcVec3 *) &self->value);
}
