#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Linear interpolation of a pair of numbers between key a and key b. The result for time goes to out. */
void BpcCurve_LerpVec2(BpcVec2 *out, BpcVec2 *a, u32 timeA, BpcVec2 *b, u32 timeB, u32 time) {
    BpcVec4 step;
    f32 scale = 1.0f / (timeB - timeA);

    step.x = b->x - a->x;
    step.y = b->y - a->y;
    step.x *= scale;
    step.y *= scale;
    step.x *= time - timeA;
    step.y *= time - timeA;
    out->x = step.x + a->x;
    out->y = step.y + a->y;
}
