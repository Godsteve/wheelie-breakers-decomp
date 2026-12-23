/* game/engine/math_matrix__8001DBF0.c: Mtx34_RotateXYZ. Belongs to game/engine/math_matrix.c, kept apart because its declarations differ from its neighbours'. */
/* 8001DBF0 size 0x5C proven: multiplies by a rotation from a vector */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
/* Adds a rotation around all three axes to the matrix. The angles are in radians. */
void Mtx34_RotateXYZ(CMtx34 *self, const VEC3 *angles) {
    CMtx34 rotation;

    f32 z = angles->z;
    f32 y = angles->y;
    f32 x = angles->x;
    /* 40.743664 = 256 / (2 * pi): the library counts 256 units per full turn. */
    MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(&rotation, 40.743664f * x, 40.743664f * y, 40.743664f * z);
    MTX34Mult(self, self, &rotation);
}
}
#pragma cplusplus reset
