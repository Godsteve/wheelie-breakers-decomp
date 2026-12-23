/* game/engine/math_quaternion__8001EE60.c: Quat_Add. Belongs to game/engine/math_quaternion.c, kept apart because its declarations differ from its neighbours'. */
/* 8001EE60 size 0x44 proven: adds four components */
#include "wb/engine.h"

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
