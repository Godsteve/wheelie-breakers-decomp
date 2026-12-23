#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
/* Returns a - b for two vectors. */
VEC3 SoundVec3_Sub(const VEC3 *a, const VEC3 *b) {
    return *a - *b;
}
}
#pragma cplusplus reset
