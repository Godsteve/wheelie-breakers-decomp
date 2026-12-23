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
