#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

void PSVECAdd(const BpcVec3 *a, const BpcVec3 *b, BpcVec3 *out);
void PSVECSubtract(const BpcVec3 *a, const BpcVec3 *b, BpcVec3 *out);
void PSVECScale(const BpcVec3 *src, BpcVec3 *dst, f32 scale);

/* Linear interpolation of a vector between key a and key b. The result for time goes to out. */
void BpcCurve_LerpVec3(BpcVec3 *out, BpcVec3 *a, u32 timeA, BpcVec3 *b, u32 timeB, u32 time) {
    BpcVec3 step;
    f32 scale = 1.0f / (timeB - timeA);

    PSVECSubtract(b, a, &step);
    PSVECScale(&step, &step, scale);
    PSVECScale(&step, &step, time - timeA);
    PSVECAdd(&step, a, out);
}
