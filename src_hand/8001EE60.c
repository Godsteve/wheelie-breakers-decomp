#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
/* Returns the sum of two quaternions, component by component. */
CQuat Quat_Add(const CQuat *a, const CQuat *b) {
    CQuat out;

    out.x = a->x + b->x;
    out.y = a->y + b->y;
    out.z = a->z + b->z;
    out.w = a->w + b->w;
    return out;
}
}
#pragma cplusplus reset
