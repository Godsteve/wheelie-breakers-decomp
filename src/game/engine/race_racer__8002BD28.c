/* game/engine/race_racer__8002BD28.c: Racer_CalcBrake. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002BD28 size 0x20C proven: front and rear brake torque */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3a.h"
extern "C" {
struct BrakeParam {
    u8 unk0[0x10];
    f32 centerHeight; /* 0x10 */
    f32 unk14;
    f32 mass; /* 0x18 */
};
struct BrakeWheel {
    u8 unk0[0xC];
    f32 offsetZ; /* 0x0C */
    u8 unk10[0x24];
    f32 wheelBase; /* 0x34 */
    u8 unk38[0x4];
    f32 radius; /* 0x3C */
    f32 unk40;
    f32 angularSpeed; /* 0x44 */
};
struct RacerBrakeView {
    u8 unk0[0x36C];
    CMtx34 bodyMtx; /* 0x36C */
    u8 unk39C[0x9C];
    VEC3 velocity; /* 0x438 */
    u8 unk444[0x3C];
    f32 brakeInput; /* 0x480 */
    f32 steerInput; /* 0x484 */
    u8 unk488[0x14];
    f32 brakeForce[2]; /* 0x49C, front and rear wheel */
    u8 unk4A4[0x28];
    BrakeParam *bikeParam; /* 0x4CC */
    void *rigidBody;
    void *engine;
    BrakeWheel *wheels[2]; /* 0x4D8 */
    u8 unk4E0[0x28];
    u32 flags; /* 0x508 */
};
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Mtx34_GetAxisZ(const CMtx34 *self);
static inline f32 GetOffsetZ(const BrakeWheel *w) { return w->offsetZ; }
static inline f32 Abs(f32 x) { return __fabsf(x); }
static inline f32 Max(f32 a, f32 b) { return a > b ? a : b; }
/* Works out the braking force of both wheels. Braking moves weight to the front, so the front wheel can brake
 * harder. */
void Racer_CalcBrake(RacerBrakeView *self) {
    f32 mass = self->bikeParam->mass;

    /* Normal braking; a negative input is handled at the end. */
    if (0.0f <= self->brakeInput) {
        f32 steer;
        f32 base;
        f32 decel;
        f32 transfer;
        steer = Abs(self->steerInput);
        base = self->wheels[0]->wheelBase;
        decel = 3.0f;
        /* Weight that moves from the rear wheel to the front wheel. */
        transfer = mass * (self->bikeParam->centerHeight * decel);
        transfer /= base;
        f32 frontLoad = transfer + -1.0f * (mass * GetOffsetZ(self->wheels[1])) / base;
        f32 rearLoad = mass * GetOffsetZ(self->wheels[0]) / base - transfer;
        /* Steering while braking takes up to 40 % of the grip away. */
        f32 friction = (0.4f * (1.0f - steer) + 0.6f) * decel;
        VEC3 forward = Mtx34_GetAxisZ(&self->bodyMtx);
        f32 speed = Vec3_Dot(self->velocity, forward);
        f32 rate = 1.0f;

        /* Below 10 m/s the brake gets weaker, and it is off when the bike stands. */
        if (!(self->flags & 1)) {
            if (speed < 0.01f) {
                rate = 0.0f;
            } else if (speed < 10.0f) {
                rate = speed / 10.0f;
            }
        }
        /* 9.8 = gravity. */
        self->brakeForce[0] = Max(0.0f, rate * (self->brakeInput * (9.8f * (friction * frontLoad))));
        self->brakeForce[1] = Max(0.0f, rate * (self->brakeInput * (9.8f * (friction * rearLoad))));
        /* When the front wheel turns backwards, both forces change direction. */
        if (self->wheels[0]->angularSpeed * self->wheels[0]->radius < 0.0f) {
            self->brakeForce[0] *= -1.0f;
            self->brakeForce[1] *= -1.0f;
        }
    } else {
        self->brakeForce[0] = 0.0f;
        /* Negative input: a fixed force in the other direction, on the rear wheel only. */
        self->brakeForce[1] = 9.8f * (-0.5f * mass);
    }
}
}
#pragma cplusplus reset
