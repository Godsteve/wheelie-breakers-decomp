/* game/engine/race_racer__80031240.c: Racer_UpdateDrift. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 80031240 size 0x314 tested: drift constants 803B1EF0/1EF4 | live: off: no drift (state 0) in the same bend where it is 2 with it */
#include "wb/engine.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3b.h"
extern "C" {
extern f32 g_driftMaxAngle; /* largest drift angle */
extern f32 g_driftAngleStep; /* drift angle step */
double pow(double x, double y);
f32 Vec3_Length(VEC3 v);
void Mtx34_RotateY(Mtx34f *mtx, f32 angle);
struct DriftWheel {
    u8 unk0[0x14C];
    u8 drifting; /* 0x14C */
};
struct DriftCollider {
    u8 unk0[0x40C];
    f32 unk40C;
};
struct DriftRacer {
    u8 unk0[0x30];
    u8 isHuman; /* 0x30 */
    u8 unk31[0x2BB];
    f32 maxSteer; /* 0x2EC */
    u8 unk2F0[0x1C];
    Mtx34f worldMtx; /* 0x30C */
    u8 unk33C[0xFC];
    VEC3 velocity; /* 0x438 */
    u8 unk444[0x4C];
    f32 steerAngle; /* 0x490 */
    u8 unk494[0x44];
    DriftWheel *wheels[2]; /* 0x4D8 */
    f32 tilt;
    DriftCollider *collision; /* 0x4E4 */
    u8 unk4E8[0x20];
    u32 flags; /* 0x508 */
    u8 unk50C[0xA4];
    s32 driftState;  /* 0x5B0: 0 none, 1 right, 2 left, 3 and 4 ending */
    f32 driftAngle;  /* 0x5B4 */
    s32 driftFrames; /* 0x5B8 */
};

/* slides the bike sideways while it is steered fully at speed */
void Racer_UpdateDrift(DriftRacer *self) {
    f32 steerRate = self->steerAngle / self->maxSteer;
    f32 speed = Vec3_Length(self->velocity);
    f32 hit = self->collision->unk40C;
    if ((steerRate > 0.99f || steerRate < -0.99f) && speed > 10.0f && self->driftState <= 2 && hit == 0.0f) {
        switch (self->driftState) {
        case 0:
            if (++self->driftFrames > 2) {
                self->driftAngle = 0.0f;
                if (self->steerAngle > 0.0f) {
                    self->driftState = 2;
                } else {
                    self->driftState = 1;
                }
            }
            break;
        case 1:
            if (self->driftAngle > -g_driftMaxAngle) {
                self->driftAngle -= g_driftAngleStep;
            } else {
                self->driftAngle = -g_driftMaxAngle;
            }
            break;
        case 2:
            if (self->driftAngle < g_driftMaxAngle) {
                self->driftAngle += g_driftAngleStep;
            } else {
                self->driftAngle = g_driftMaxAngle;
            }
            break;
        }
    } else {
        self->driftFrames = 0;
        switch (self->driftState) {
        case 0:
            break;
        case 1:
            self->driftState = 3;
        case 3:
            if (self->driftAngle < 0.0f) {
                self->driftAngle += 8.0f * g_driftAngleStep;
                if (self->driftAngle >= 0.0f) {
                    self->driftAngle = 0.0f;
                    self->driftState = 0;
                }
            } else {
                self->driftAngle = 0.0f;
                self->driftState = 0;
            }
            break;
        case 2:
            self->driftState = 4;
        case 4:
            if (self->driftAngle > 0.0f) {
                self->driftAngle -= 8.0f * g_driftAngleStep;
                if (self->driftAngle <= 0.0f) {
                    self->driftAngle = 0.0f;
                    self->driftState = 0;
                }
            } else {
                self->driftAngle = 0.0f;
                self->driftState = 0;
            }
            break;
        }
    }
    if (self->isHuman) {
        /* ease in and out */
        f32 angle = self->driftAngle;
        f32 rate = angle / g_driftMaxAngle;
        f32 sign = 1.0f;
        if (rate < 0.0f) {
            sign = -1.0f;
            rate *= sign;
        }
        if (rate < 0.5f) {
            f32 eased = 0.5f * (f32)pow(2.0f * rate, 3.0);
            angle = g_driftMaxAngle * eased;
        } else {
            angle = g_driftMaxAngle * (0.5f * (2.0f + (f32)pow(2.0f * (rate - 1.0f), 3.0)));
        }
        angle *= sign;
        Mtx34_RotateY(&self->worldMtx, angle);
        if (self->driftAngle != 0.0f && !(self->flags & 0x10000)) {
            self->wheels[1]->drifting = 1;
        } else {
            self->wheels[1]->drifting = 0;
        }
    }
}
}
#pragma cplusplus reset
