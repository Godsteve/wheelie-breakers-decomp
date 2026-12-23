/* game/engine/math_quaternion__8001EE34.c: Mtx34_FromQuat. Belongs to game/engine/math_quaternion.c, kept apart because its declarations differ from its neighbours'. */
/* 8001EE34 size 0x2C proven: quaternion to matrix routine */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
/* Returns the rotation matrix that belongs to the quaternion. */
CMtx34 Mtx34_FromQuat(const CQuat *self) {
    CMtx34 out;

    QUATToMTX34(&out, self);
    return out;
}
}
#pragma cplusplus reset
