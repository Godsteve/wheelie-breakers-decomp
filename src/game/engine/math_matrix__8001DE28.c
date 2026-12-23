/* game/engine/math_matrix__8001DE28.c: Mtx34_GetAxisX. Belongs to game/engine/math_matrix.c, kept apart because its declarations differ from its neighbours'. */
/* 8001DE28 size 0x7C proven: column 0, normalised */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
static inline VEC3 Normalized(VEC3 v) {
    VEC3 out;

    VEC3Normalize(&out, &v);
    return out;
}

/* column 0 of the matrix as a direction of length one */
VEC3 Mtx34_GetAxisX(const CMtx34 *self) {
    VEC3 axis;

    axis.x = self->m[0][0];
    axis.y = self->m[1][0];
    axis.z = self->m[2][0];
    axis = Normalized(axis);
    return axis;
}
}
#pragma cplusplus reset
