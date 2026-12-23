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
