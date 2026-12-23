/* game/engine/math_matrix__8001DFB8.c: Mtx34_ToEuler. Belongs to game/engine/math_matrix.c, kept apart because its declarations differ from its neighbours'. */
/* 8001DFB8 size 0x2A0 tested: atan2/asin on matrix elements | live: matrix built from y .5 x .3 z .2: returned .5 .3 .2 in the order y, x, z */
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

static inline VEC3 GetAxis(const CMtx34 *self, s32 column) {
    VEC3 axis;

    axis.x = self->m[0][column];
    axis.y = self->m[1][column];
    axis.z = self->m[2][column];
    axis = Normalized(axis);
    return axis;
}

f64 atan2(f64 y, f64 x);
f64 asin(f64 x);
f64 acos(f64 x);
f64 cos(f64 x);

static inline f32 Abs(f32 x) {
    return __fabsf(x);
}

static inline f32 Atan2(f32 y, f32 x) {
    return atan2(y, x);
}

/* rotation angles of the matrix in radians */
void Mtx34_ToEuler(const CMtx34 *self, f32 *angleY, f32 *angleX, f32 *angleZ) {
    VEC3 axisX = GetAxis(self, 0);
    axisX = Normalized(axisX);
    VEC3 axisY = GetAxis(self, 1);
    VEC3 axisZ = GetAxis(self, 2);

    *angleY = Atan2(axisZ.x, axisZ.z);
    if (axisZ.y < -1.0f) {
        axisZ.y = -1.0f;
    }
    if (1.0f < axisZ.y) {
        axisZ.y = 1.0f;
    }
    *angleX = -(f32)asin(axisZ.y);
    if (Abs(axisZ.y) < 0.999999f) {
        *angleZ = axisY.y / (f32)cos(*angleX);
        if (*angleZ < -1.0f) {
            *angleZ = -1.0f;
        }
        if (1.0f < *angleZ) {
            *angleZ = 1.0f;
        }
        *angleZ = acos(*angleZ);
        if (axisX.y < 0.0f) {
            *angleZ = -*angleZ;
        }
    } else {
        if (0.0f < axisZ.y) {
            *angleY = Atan2(-axisY.x, -axisY.z);
            *angleX = -1.5707964f;
        } else {
            *angleY = Atan2(axisY.x, axisY.z);
            *angleX = 1.5707964f;
        }
        *angleZ = 0.0f;
    }
}
}
#pragma cplusplus reset
