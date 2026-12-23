#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
/* Returns the length of a vector. */
f32 Vec3_Length(VEC3 self) {
    return FSqrt(self.LenSq());
}
}
#pragma cplusplus reset
