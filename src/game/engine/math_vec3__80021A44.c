/* game/engine/math_vec3__80021A44.c: Vec3_Length. Belongs to game/engine/math_vec3.c, kept apart because its declarations differ from its neighbours'. */
/* 80021A44 size 0x90 proven: square root of the squared length */
#include "wb/engine.h"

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
