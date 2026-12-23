/* game/engine/math_vec3__80021AD4.c: Vec3_Dot. Belongs to game/engine/math_vec3.c, kept apart because its declarations differ from its neighbours'. */
/* 80021AD4 size 0x20 proven: dot product wrapper */
#include "wb/engine.h"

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
