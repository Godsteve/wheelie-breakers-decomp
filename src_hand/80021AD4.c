#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
/* Returns the dot product of two vectors. */
f32 Vec3_Dot(VEC3 a, VEC3 b) {
    return VEC3Dot(&a, &b);
}
}
#pragma cplusplus reset
