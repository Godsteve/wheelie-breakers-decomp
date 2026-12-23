#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
struct RigidBodyForce {
    u8 unk0[0x30];
    VEC3 force; /* 0x30 */
    u8 unk3C[0x20];
    VEC3 torque; /* 0x5C */
};
/* Adds a force to the sum for this step. */
void RigidBody_AddForce(RigidBodyForce *self, const VEC3 *force) {
    self->force += *force;
}
}
#pragma cplusplus reset
