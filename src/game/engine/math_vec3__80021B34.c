/* game/engine/math_vec3__80021B34.c: Vec3_Reject. Belongs to game/engine/math_vec3.c, kept apart because its declarations differ from its neighbours'. */
/* 80021B34 size 0x40 proven: a - b * dot(a, b) */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
/* v without its part along the normal */
VEC3 Vec3_Reject(const VEC3 *normal, const VEC3 *v) {
    f32 dot = normal->x * v->x + normal->y * v->y + normal->z * v->z;

    return VEC3(v->x - dot * normal->x, v->y - dot * normal->y, v->z - dot * normal->z);
}
}
#pragma cplusplus reset
