/* game/engine/math_matrix__8001DEA4.c: Mtx34_GetAxisY. Belongs to game/engine/math_matrix.c, kept apart because its declarations differ from its neighbours'. */
/* 8001DEA4 size 0x7C proven: column 1, normalised */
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

/* column 1 of the matrix as a direction of length one */
VEC3 Mtx34_GetAxisY(const CMtx34 *self) {
    VEC3 axis;

    axis.x = self->m[0][1];
    axis.y = self->m[1][1];
    axis.z = self->m[2][1];
    axis = Normalized(axis);
    return axis;
}
}
#pragma cplusplus reset
