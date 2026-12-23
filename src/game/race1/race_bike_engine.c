/* game/race1/race_bike_engine.c  0x80063A28-0x80063FEC. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

f32 BikeEngine_CalcRpmFactor(BikeEngine *self, f32 angularSpeed);
f32 BikeEngine_GetWheelTorque(BikeEngine *self);
void BikeEngine_Reset(BikeEngine *self);
void BikeEngine_SetAccelLevel(BikeEngine *self, s32 arg1);
void BikeEngine_SetReverse(BikeEngine *self, u8 reverse);
void BikeEngine_SetSpeedLevel(BikeEngine *self, s32 arg1);
void BikeEngine_SetWheelSpeed(BikeEngine *self, f32 angularSpeed);
void BikeEngine_SyncRpm(BikeEngine *self);
s32 BikeEngine_dtor(BikeEngine *self, s32 arg1);
void __dl__FPv(s32 arg0);
f32 __fabsf(f32 x);

/* 80063A28 size 0x5C likely: copies torque, max rpm and gear ratios from BikeParam +0x108 | live: ran only where expected */
typedef struct BikeEngineSpec {
    /* 0x00 */ f32 torque;
    /* 0x04 */ f32 maxRpm;
    /* 0x08 */ u32 gearCount;
    /* 0x0C */ f32 gearRatio[20];
} BikeEngineSpec; /* size 0x5C */
typedef struct BikeEngineEx {
    /* 0x00 */ BikeEngineSpec spec;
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

/* Sets up a bike engine from its data: copies the data, starts in first gear and with no speed. Returns self. */
BikeEngineEx *BikeEngine_Init(BikeEngineEx *self, const BikeEngineSpec *spec) {
    self->spec = *spec;
    self->wheelRpm = 0.0f;
    self->outTorque = 0.0f;
    self->gearCount = self->spec.gearCount;
    self->maxRpm = self->spec.maxRpm;
    self->gear = 1;
    self->accelFactor = 1.0f;
    return self;
}

/* 80063A84 size 0x40 likely: deletes itself | live: ran only where expected */
s32 BikeEngine_dtor(BikeEngine *self, s32 arg1) {
    if ((self != NULL) && (arg1 > 0)) {
        __dl__FPv((s32) self);
    }
    return (s32) self;
}

/* 80063AC4 size 0x28 tested: clears rpm and gear | live: restart, off: rpm and gear 6 are kept; on: rpm 0, gear 1 */
/* Sets the engine back to its start state: first gear, no rpm, no torque, clutch and reverse off. */
void BikeEngine_Reset(BikeEngine *self) {
    self->wheelRpm = 0.0f;
    self->rpm = 0.0f;
    self->outTorque = 0.0f;
    self->gear = 1;
    self->clutch = self->reverse = 0;
}

/* 80063AEC size 0x2BC tested: throttle to rpm and torque | live: off: rpm and torque frozen */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
void BikeEngine_UpdateGear(BikeEngine *self);

static inline f32 Abs(f32 x) {
    return __fabsf(x);
}

/* rpm follows the throttle, then the difference to the wheel gives the torque */
void BikeEngine_Update(BikeEngine *self, f32 throttle) {
    f32 step;
    f32 target;
    f32 delta;
    f32 rpm;
    f32 wheelRpm;
    s32 backwards;

    BikeEngine_UpdateGear(self);
    target = 0.95f * self->maxRpm;
    step = self->maxRpm / 120.0f;
    target = throttle * target;
    delta = target - self->rpm;
    if (delta > step) {
        delta = step;
    } else if (self->clutch) {
        if (delta < -(2.0f * step)) {
            delta = -(2.0f * step);
        }
    } else {
        if (delta < -(40.0f * step)) {
            delta = -(40.0f * step);
        }
    }
    rpm = self->rpm + delta;
    self->rpm = rpm;
    wheelRpm = Abs(self->wheelRpm);
    backwards = 0;
    if (self->wheelRpm < 0.0f) {
        backwards = 1;
    }
    if (self->clutch == 0) {
        delta = wheelRpm - self->rpm;
        if (delta < -(2.0f * step)) {
            self->rpm = self->rpm - 2.0f * step;
        } else {
            self->rpm = wheelRpm;
        }
        if ((backwards || self->reverse) && (!backwards || !self->reverse)) {
            wheelRpm = 0.0f;
        }
        if (wheelRpm < rpm) {
            f32 diff = 100.0f + (rpm - wheelRpm);
            f32 rate = diff / self->maxRpm;
            f32 power = 0.5f + 0.5f * (rpm / self->maxRpm);

            rate *= 1.0f > power ? 1.0f : power;
            if (throttle > 0.9f) {
                rate = 8.0f * (1.0f - wheelRpm / self->maxRpm);
            }
            self->outTorque = self->torque * (rate < 0.0f ? 0.0f : 1.0f < rate ? 1.0f : rate);
        } else if (wheelRpm < self->maxRpm) {
            if (self->rpm < 10.0f) {
                self->outTorque = 0.0f;
            } else {
                f32 rate = 1.0f;
                f32 torque;

                if (self->rpm < self->maxRpm / 4.0f) {
                    rate = self->rpm / (self->maxRpm / 3.6f);
                }
                torque = -1.2f * (1.0f - rpm / self->rpm);
                self->outTorque = torque * self->torque * rate;
                if (backwards && !self->reverse) {
                    self->outTorque *= -1.0f;
                }
            }
        } else if (wheelRpm < 1.0f) {
            self->outTorque = 0.0f;
        } else {
            f32 torque = -4.0f * (1.0f - rpm / wheelRpm);

            torque *= self->torque;
            self->outTorque = torque;
            if (backwards && !self->reverse) {
                self->outTorque *= -1.0f;
            }
        }
    }
}
#pragma pop

/* 80063DA8 size 0x48 tested: torque times gear ratio | live: off: speed falls 28 to 15 with full throttle; on: rises */
f32 BikeEngine_GetWheelTorque(BikeEngine *self) {
    s32 var_r4;

    if ((s32) self->clutch != 0) {
        return 0.0f;
    }
    var_r4 = self->gear;
    if ((s32) self->reverse != 0) {
        var_r4 = 0;
    }
    return self->accelFactor * (self->outTorque * self->gearRatio[var_r4]);
}

/* 80063DF0 size 0x40 tested: rpm from wheel speed | live: off: wheel rpm field frozen */
/* Calculates the engine rpm that belongs to the turning speed of the wheel (radians per second) in the current
 * gear. */
void BikeEngine_SetWheelSpeed(BikeEngine *self, f32 angularSpeed) {
    f32 ratio;
    s32 gear = self->gear;

    /* Entry 0 of the gear ratios is the reverse gear. */
    if (self->reverse) {
        gear = 0;
    }
    ratio = __fabsf(self->gearRatio[gear]);
    /* 60 / (2 * pi) changes radians per second into turns per minute. */
    self->wheelRpm = 60.0f * angularSpeed / 6.2831855f * ratio;
}

/* 80063E30 size 0xC tested: copies wheel rpm to engine rpm | live: in the air a written wheel rpm of 100 is replaced by the engine rpm; off: stays 100 */
void BikeEngine_SyncRpm(BikeEngine *self) {
    self->wheelRpm = self->rpm;
}

/* 80063E3C size 0x18 tested: writes +0x6C | live: written flag +0x6C is cleared each frame; off: stays, bike slow */
/* Switches the reverse gear on or off. Switching it on also sets the gear to first. */
void BikeEngine_SetReverse(BikeEngine *self, u8 reverse) {
    self->reverse = reverse;
    if (self->reverse) {
        self->gear = 1;
    }
}

/* 80063E54 size 0x3C likely: ratio of the last gear | live: ran only where expected */
typedef struct BikeEngineGears {
    /* 0x00 */ f32 torque;
    /* 0x04 */ f32 maxTorque;
    /* 0x08 */ u32 gearCount;
    /* 0x0C */ f32 gearRatio[20];
} BikeEngineGears;

/* Returns the ratio of the highest gear. A ratio that is not above 0 ends the list early. */
f32 BikeEngine_GetTopGearRatio(BikeEngineGears *self) {
    f32 ratio = self->gearRatio[1];
    u32 i;

    for (i = 2; i < self->gearCount; i++) {
        if (!(self->gearRatio[i] > 0.0f)) {
            break;
        }
        ratio = self->gearRatio[i];
    }
    return ratio;
}

/* 80063E90 size 0x88 likely: rpm factor used to cap the throttle | live: ran only where expected */
/* Returns a factor, at most 1, that tells how close the rpm at the given wheel turning speed comes to the upper
 * rpm range. It is 1 from 75% of the maximum rpm on. */
f32 BikeEngine_CalcRpmFactor(BikeEngine *self, f32 angularSpeed) {
    f32 factor = 1.0f;
    s32 gear = self->gear;
    f32 rpm;
    f32 low;
    f32 high;
    f32 ratio;

    if (gear == 0) {
        gear = 1;
    }
    ratio = __fabsf(self->gearRatio[gear]);
    /* Radians per second to turns per minute, times the gear ratio. */
    rpm = 60.0f * angularSpeed / 6.2831855f * ratio;
    high = 0.75f * self->maxRpm;
    low = 0.6f * self->maxRpm;
    if (rpm < high) {
        /* Below 60% of the maximum the factor has a fixed low value. */
        if (rpm < low) {
            factor = low / (0.95f * self->maxRpm) - 0.05f;
        } else {
            factor = rpm / (0.95f * self->maxRpm);
        }
    }
    return factor;
}

/* 80063F18 size 0x44 likely: stores base and range of the maximum rpm | live: ran only where expected */
typedef struct BikeEngineRange {
    u8 unk0[0x78];
    /* 0x78 */ f32 maxRpm;
    /* 0x7C */ f32 baseMaxRpm;
    /* 0x80 */ f32 maxRpmStep;
} BikeEngineRange;

/* Sets the base of the maximum rpm and the step for each level. The level is always 0 here, so the maximum rpm
 * becomes the base value. */
void BikeEngine_SetMaxRpmRange(BikeEngineRange *self, f32 base, f32 step) {
    s32 level = 0;

    self->baseMaxRpm = base;
    self->maxRpmStep = step;
    self->maxRpm = self->baseMaxRpm + self->maxRpmStep * level;
}

/* 80063F5C size 0x44 proven: max rpm = base + k * level */
void BikeEngine_SetSpeedLevel(BikeEngine *self, s32 arg1) {
    s32 var_r4;

    var_r4 = arg1;
    if (var_r4 < 0) {
        var_r4 = 0;
    }
    self->maxRpm = (M2C_FIELD(self, f32 *, 0x80) * (f32) var_r4) + M2C_FIELD(self, f32 *, 0x7C);
}

/* 80063FA0 size 0x4C proven: factor 0.6 + 1.2 * level / 20 */
void BikeEngine_SetAccelLevel(BikeEngine *self, s32 arg1) {
    s32 var_r4;

    var_r4 = arg1;
    if (var_r4 < 0) {
        var_r4 = 0;
    }
    self->accelFactor = (1.2f * ((f32) var_r4 / 20.0f)) + 0.6f;
}
