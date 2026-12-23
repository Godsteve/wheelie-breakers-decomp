/* game/race1/race_bike_wheel__800654AC.c: BikeWheel_GetGroundForce. Belongs to game/race1/race_bike_wheel.c, kept apart because its declarations differ from its neighbours'. */
/* 800654AC size 0x110 guess: sum of forces at the contact point | live: ran only where expected */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
struct BikeWheelGround {
    u8 unk0[0x60];
    VEC3 hitNormal; /* 0x60 */
    u8 unk6C[0x38];
    f32 suspensionForce; /* 0xA4 */
    u8 unkA8[0x94];
    u8 unk13C;
    u8 unk13D;
    u8 unk13E[0x12];
    f32 unk150;
};
VEC3 Vec3_Normalize(VEC3 v);
/* Returns the force with which the ground pushes the wheel: the suspension force along the ground normal, plus
 * an extra force when the wheel touches the ground again. */
VEC3 BikeWheel_GetGroundForce(BikeWheelGround *self) {
    VEC3 dir = Vec3_Normalize(self->hitNormal);
    VEC3 force = dir * self->suspensionForce;
    /* On the ground now (unk13C) but not in the frame before (unk13D): extra push of 6000 * fall height (unk150) along the normal. */
    if (!self->unk13D && self->unk13C) {
        force += Vec3_Normalize(self->hitNormal) * self->unk150 * 6000.0f;
    }
    return force;
}
}
#pragma cplusplus reset
