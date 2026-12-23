/* game/engine/math_vec3__80021B08.c: Quat_FromMtx. Belongs to game/engine/math_vec3.c, kept apart because its declarations differ from its neighbours'. */
/* 80021B08 size 0x2C proven: matrix trace test and square root, inverse of Mtx34_FromQuat */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
/* Returns the quaternion that belongs to a rotation matrix. */
CQuat Quat_FromMtx(const CMtx34 *mtx) {
    CQuat out;

    MTX34ToQUAT(&out, mtx);
    return out;
}
}
#pragma cplusplus reset
