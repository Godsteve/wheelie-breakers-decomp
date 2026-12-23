#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
/* Returns the position part of the matrix. */
VEC3 Mtx34_GetTrans(const CMtx34 *self) {
    VEC3 pos;

    pos.x = self->m[0][3];
    pos.y = self->m[1][3];
    pos.z = self->m[2][3];
    return pos;
}
}
#pragma cplusplus reset
