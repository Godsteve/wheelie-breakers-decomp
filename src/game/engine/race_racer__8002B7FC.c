/* game/engine/race_racer__8002B7FC.c: Racer_HalveSpeed. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002B7FC size 0xDC tested: scales velocity down and adds an impulse | live: speed 43.3 to 22.5 (force against the motion) */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3a.h"
extern "C" {
struct RacerBikeParam {
    u8 unk0[0x18];
    f32 mass; /* 0x18 */
};
struct BounceBody {
    u8 unk0[0x10];
    f32 deltaTime; /* 0x10 */
};
struct RacerBounceView {
    u8 unk0[0x438];
    VEC3 velocity; /* 0x438 */
    u8 unk444[0x88];
    RacerBikeParam *bikeParam; /* 0x4CC */
    BounceBody *body; /* 0x4D0 */
};
f32 Vec3_Length(VEC3 v);
VEC3 Vec3_Normalize(VEC3 v);
void RigidBody_AddForce(BounceBody *self, const VEC3 &force);

/* adds a force against the direction of travel that takes away half of the speed in one time step */
void Racer_HalveSpeed(RacerBounceView *self) {
    f32 speed = Vec3_Length(self->velocity);
    VEC3 force = Vec3_Normalize(self->velocity * -1.0f);

    force *= 0.5f * (self->bikeParam->mass * speed) / self->body->deltaTime;
    RigidBody_AddForce(self->body, force);
}
}
#pragma cplusplus reset
