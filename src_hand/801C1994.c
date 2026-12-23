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

extern void (*const lbl_80262620[3])(BpcTrack *self, s32 ticks);

/* Advances a two-number track (texture coordinates) by the given ticks. A constant one only gets older. The
 * first call uses a step of 0, so that the start value is shown once. */
void BpcUvCurve_Update(BpcTrack *self, s32 ticks) {
    if (self->type != BPC_TRACK_CONST) {
        lbl_80262620[self->type](self, self->age == 0 ? 0 : ticks);
    }
    self->age += ticks;
}
