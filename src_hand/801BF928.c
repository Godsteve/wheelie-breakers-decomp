#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Linear interpolation of one number between key a and key b. The result for time goes to out. */
void BpcCurve_LerpScalar(f32 *out, f32 *a, u32 timeA, f32 *b, u32 timeB, u32 time) {
    *out = (time - timeA) * ((*b - *a) / (timeB - timeA)) + *a;
}
