/* game/race1/race_bike_engine__80063FEC.c: BikeEngine_UpdateGear. Belongs to game/race1/race_bike_engine.c, kept apart because its declarations differ from its neighbours'. */
/* 80063FEC size 0xB4 tested: shifts gear by rpm | live: off: stays in the written gear 2, 10 m/s */
#include "wb/race1.h"

typedef struct BikeEngineEx {
    /* 0x00 */ f32 torque;
    /* 0x04 */ f32 maxTorque;
    /* 0x08 */ f32 finalRatio;
    /* 0x0C */ f32 gearRatio[20];
    /* 0x5C */ f32 wheelRpm;
    /* 0x60 */ f32 rpm;
    /* 0x64 */ f32 outTorque;
    /* 0x68 */ s32 gear;
    /* 0x6C */ u8 reverse;
    /* 0x6D */ u8 clutch;
    /* 0x70 */ u32 gearCount;
    /* 0x74 */ f32 accelFactor;
    /* 0x78 */ f32 maxRpm;
} BikeEngineEx;

/* Automatic gear box: one gear up above 75% of the maximum rpm, one gear down when the rpm falls low enough.
 * Does nothing in reverse or while the clutch is pulled. */
void BikeEngine_UpdateGear(BikeEngineEx *self) {
    f32 rpmRate;
    s32 shifted;
    f32 *ratio;

    if (self->reverse || self->clutch) {
        return;
    }
    shifted = 0;
    rpmRate = self->wheelRpm / self->maxRpm;
    /* Shift up. */
    if (self->gear < self->gearCount - 1 && rpmRate > 0.75f) {
        self->gear++;
        shifted = 1;
    }
    if (!shifted) {
        if (self->gear > 1U) {
            ratio = &self->gearRatio[self->gear];
            /* Shift down when the lower gear would stay under 60% of the maximum rpm. */
            if (rpmRate < 0.6f * ratio[0] / ratio[-1]) {
                self->gear--;
            }
        }
    }
    /* Safety limit: never above the last gear. */
    if (self->gear >= self->gearCount) {
        self->gear = self->gearCount - 1;
    }
}
