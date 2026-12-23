/* game/engine/math_matrix__8001E258.c: Mtx34_WorldToLocalPos. Belongs to game/engine/math_matrix.c, kept apart because its declarations differ from its neighbours'. */
/* 8001E258 size 0x550 tested: subtracts translation, projects on the three normalised axes | live: local point/direction (1,2,3) sent through a rotated and moved matrix: got 1,2,3 back */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3a.h"
extern "C" {
static inline VEC3 Normalized(VEC3 v) {
    VEC3 out;

    VEC3Normalize(&out, &v);
    return out;
}

static inline f32 Dot(VEC3 a, VEC3 b) {
    return VEC3Dot(&a, &b);
}

static inline VEC3 GetAxis(const CMtx34 *self, s32 column) {
    VEC3 axis;

    axis.x = self->m[0][column];
    axis.y = self->m[1][column];
    axis.z = self->m[2][column];
    axis = Normalized(axis);
    return axis;
}

static inline VEC3 GetTrans(const CMtx34 *self) {
    VEC3 pos;

    pos.x = self->m[0][3];
    pos.y = self->m[1][3];
    pos.z = self->m[2][3];
    return pos;
}

/* coordinates of a world position in the space of the matrix */
VEC3 Mtx34_WorldToLocalPos(const CMtx34 *self, const VEC3 *pos) {
    VEC3 local;
    f32 lengthSq;
    VEC3 offset = *pos - GetTrans(self);

    lengthSq = Dot(GetAxis(self, 0), GetAxis(self, 0));
    local.x = Dot(GetAxis(self, 0), offset) / lengthSq;
    lengthSq = Dot(GetAxis(self, 1), GetAxis(self, 1));
    local.y = Dot(GetAxis(self, 1), offset) / lengthSq;
    lengthSq = Dot(GetAxis(self, 2), GetAxis(self, 2));
    local.z = Dot(GetAxis(self, 2), offset) / lengthSq;
    return local;
}
}
#pragma cplusplus reset
