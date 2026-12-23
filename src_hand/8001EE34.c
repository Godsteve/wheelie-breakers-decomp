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
