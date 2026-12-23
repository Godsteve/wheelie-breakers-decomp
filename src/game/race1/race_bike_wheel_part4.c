/* game/race1/race_bike_wheel_part4.c  0x80065728-0x80065880. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

f32 BikeWheel_GetStrokeRatio(void *arg0);
void BikeWheel_SetHandlingLevel(void *arg0, s32 arg1);

/* 80065728 size 0xC4 likely: largest side force | live: ran only where expected */
f64 log(f64 x);
typedef struct WheelView {
    u8 unk0[0x28];
    /* 0x28 */ f32 gripMu;
    u8 unk2C[0x4];
    /* 0x30 */ f32 standardLoad;
    u8 unk34[0x70];
    /* 0xA4 */ f32 load;
    /* 0xA8 */ f32 staticLoad;
    u8 unkAC[0x9C];
    /* 0x148 */ f32 surfaceMu;
} WheelView;

/* Returns the grip force of the tyre for its current load. The curve is a logarithm, so grip grows more slowly
 * than the load. */
f32 BikeWheel_GetGripForce(WheelView *self) {
    f32 load = self->load;
    f32 minLoad = self->staticLoad / 2.0f;
    f32 mu;
    f32 scale;
    f32 rate;
    f32 base;

    /* The tyre always counts at least half of its load at rest. */
    if (load < minLoad) {
        load = minLoad;
    }
    /* Grip of the tyre times the handling factor of the wheel (field surfaceMu, 1 at the start). */
    mu = self->gripMu * self->surfaceMu;
    load *= mu;
    scale = self->standardLoad * mu;
    if (load < 0.0f) {
        load = 0.0f;
    }
    rate = load / scale;
    /* log(0.6 * rate + 1) / log(1.6) is 1 at the standard load (rate 1). */
    base = (f32)log(1.6f);
    rate = (f32)log(0.6f * rate + 1.0f) / base;
    rate = scale * rate;
    /* Final scaling to 80%. */
    rate *= 0.8f;
    return rate;
}

/* 800657EC size 0x28 likely: stroke between bound and rebound limits | live: ran only where expected */
typedef struct BikeWheelStroke {
    u8 unk0[0x20];
    /* 0x20 */ f32 boundLimit;
    /* 0x24 */ f32 reboundLimit;
    u8 unk28[0x74];
    /* 0x9C */ f32 stroke;
} BikeWheelStroke;

/* Returns the suspension travel, limited to the range from -reboundLimit to boundLimit. */
f32 BikeWheel_GetClampedStroke(BikeWheelStroke *self) {
    f32 stroke = self->stroke;

    if (stroke < -self->reboundLimit) {
        return -self->reboundLimit;
    }
    if (stroke > self->boundLimit) {
        return self->boundLimit;
    }
    return stroke;
}

/* 80065814 size 0x4C proven: factor 0.8 + 0.6 * level / 20 in +0x148 */
void BikeWheel_SetHandlingLevel(void *arg0, s32 arg1) {
    s32 var_r4;

    var_r4 = arg1;
    if (var_r4 < 0) {
        var_r4 = 0;
    }
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) ((0.6f * ((f32) var_r4 / 20.0f)) + 0.8f);
}

/* 80065860 size 0x20 likely: stroke divided by its limit | live: not reached */
f32 BikeWheel_GetStrokeRatio(void *arg0) {
    return (M2C_FIELD(arg0, f32 *, 0x24) + (M2C_FIELD(arg0, f32 *, 0) - M2C_FIELD(arg0, f32 *, 8))) / M2C_FIELD(arg0, f32 *, 0x98);
}
