#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3b.h"
extern "C" {
f32 Vec3_Length(VEC3 v);
VEC3 Vec3_Normalize(VEC3 v);
struct SpeedLimitRacer {
    u8 unk0[0x438];
    VEC3 velocity; /* 0x438 */
    u8 unk444[0x34];
    f32 unk478;
    u8 unk47C[0x50];
    f32 *bikeParam; /* 0x4CC */
    u8 unk4D0[0xB8];
    s32 noAccelTimer; /* 0x588 */
    f32 speedLimit;   /* 0x58C */
    s32 hitSpinTimer; /* 0x590 */
};

/* counts the time of a speed limit down; the braking force is computed but no longer used */
void Racer_UpdateSlowdown(SpeedLimitRacer *self) {
    if (self->noAccelTimer >= 0) {
        if (Vec3_Length(self->velocity) > self->speedLimit) {
            s32 frames = self->hitSpinTimer;
            if (frames <= 0) {
                frames = 1;
            }
            f32 direction = -1.0f;
            VEC3 brakeForce = Vec3_Normalize(self->velocity) * direction;
            brakeForce *= self->bikeParam[6] / self->unk478 / frames;
        }
        if (--self->hitSpinTimer <= 0) {
            self->noAccelTimer = 0;
            self->speedLimit = -1.0f;
            self->hitSpinTimer = 0;
        }
    }
}
}
#pragma cplusplus reset
