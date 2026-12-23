/* game/engine/race_racer__8002B0C8.c: Racer_ApplySlowdown. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002B0C8 size 0x164 tested: reduces speed by a damage value | live: gas cut for 60 frames, coasting down */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct RacerSlowView {
    u8 unk0[0x438];
    VEC3 velocity; /* 0x438 */
    u8 unk444[0x144];
    s32 noAccelTimer; /* 0x588 */
    f32 speedLimit; /* 0x58C */
    s32 speedLimitTimer; /* 0x590 */
};
f32 Vec3_Length(VEC3 v);
s32 Random_Get(void);
/* slows the racer down after losing life points: no gas for a while. It also stores a lower speed limit, which is never applied */
void Racer_ApplySlowdown(RacerSlowView *self, s32 damage) {
    s32 amount;

    if (damage < 0) {
        return;
    }
    if (damage <= 1000) {
        amount = 10;
    } else if (damage <= 1500) {
        amount = 20;
    } else if (damage <= 2000) {
        amount = 30;
    } else {
        amount = 40;
    }
    amount += Random_Get() % 10;
    if (self->noAccelTimer <= 0) {
        self->speedLimit = Vec3_Length(self->velocity);
        self->speedLimit -= amount;
        if (self->speedLimit < 0.0f) {
            self->speedLimit = 0.0f;
        }
        self->noAccelTimer = amount;
        self->speedLimitTimer = 60;
    } else if (self->noAccelTimer < amount) {
        self->speedLimit -= amount - self->noAccelTimer;
        if (self->speedLimit < 0.0f) {
            self->speedLimit = 0.0f;
        } else if (self->speedLimitTimer < 30) {
            self->speedLimitTimer += 30;
        }
        self->noAccelTimer = amount;
    }
}
}
#pragma cplusplus reset
