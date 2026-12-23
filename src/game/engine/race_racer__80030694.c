/* game/engine/race_racer__80030694.c: Racer_UpdateLeanMotion. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 80030694 size 0x2A8 tested: blends rider motions by steer | live: off: drift state and lean speed no longer develop while steering */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
struct Mtx34 { f32 m[3][4]; };
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Mtx34_GetAxisZ(const Mtx34 *mtx);
void AnmBlend_SetWeight(void *self, s32 index, f32 weight);

struct LeanRacer {
    u8 unk0[0xB8];
    void *motionBlends[2]; /* 0xB8 */
    u8 unkC0[0x8];
    u8 motionActive[2]; /* 0xC8 */
    u8 unkCA[0x2A2];
    Mtx34 bodyMtx; /* 0x36C */
    u8 unk39C[0x9C];
    VEC3 velocity; /* 0x438 */
    u8 unk444[0x4C];
    f32 steerAngle; /* 0x490 */
    u8 unk494[0x38];
    f32 *bikeParam; /* 0x4CC */
    u8 unk4D0[0x38];
    u32 flags; /* 0x508 */
    u8 unk50C[0x74];
    u8 spinning; /* 0x580 */
};

static inline f32 Min(f32 a, f32 b) {
    return a < b ? a : b;
}

/* blends the four rider motions: forward, upright, left, right */
void Racer_UpdateLeanMotion(LeanRacer *self) {
    if ((self->motionActive[0] || self->motionActive[1]) && !(self->flags & 0x100000)) {
        f32 lean = 0.0f;
        f32 maxAngle = self->bikeParam[0];
        f32 deadZone = 0.1f * maxAngle;
        f32 range = 0.9f * maxAngle;
        if (self->steerAngle > deadZone) {
            lean = (self->steerAngle - deadZone) / range;
        } else if (self->steerAngle < -deadZone) {
            lean = (self->steerAngle + deadZone) / range;
        }
        if (self->flags & 0x20000) {
            lean *= -1.0f;
        }
        f32 forward = 0.0f;
        f32 speed = Vec3_Length(self->velocity);
        if (speed >= 1.0f && !self->spinning) {
            VEC3 axis = Mtx34_GetAxisZ(&self->bodyMtx);
            if (Vec3_Dot(self->velocity, axis) > 0.0f) {
                forward = Min(1.0f, speed / 5.0f);
            }
        }
        f32 weights[4];
        if (lean == 0.0f) {
            weights[2] = weights[3] = 0.0f;
            weights[0] = forward;
            weights[1] = 1.0f - forward;
        } else if (forward == 0.0f) {
            weights[0] = 0.0f;
            if (lean > 0.0f) {
                weights[2] = lean;
                weights[3] = 0.0f;
                weights[1] = 1.0f - lean;
            } else {
                weights[2] = 0.0f;
                weights[3] = -lean;
                weights[1] = 1.0f + lean;
            }
        } else {
            if (lean > 0.0f) {
                weights[2] = lean;
                weights[3] = 0.0f;
                weights[0] = (1.0f - lean) * forward;
                weights[1] = (1.0f - lean) * (1.0f - forward);
            } else {
                weights[2] = 0.0f;
                weights[3] = -lean;
                weights[0] = (1.0f + lean) * forward;
                weights[1] = (1.0f + lean) * (1.0f - forward);
            }
        }
        for (s32 i = 0; i < 2; i++) {
            if (self->motionActive[i]) {
                for (s32 j = 0; j < 4; j++) {
                    AnmBlend_SetWeight(self->motionBlends[i], j, weights[j]);
                }
            }
        }
    }
}
}
#pragma cplusplus reset
