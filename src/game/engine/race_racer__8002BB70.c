/* game/engine/race_racer__8002BB70.c: Racer_CalcSteerAngle. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002BB70 size 0x1B8 proven: steer input to angle with speed limit */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct SteerParam {
    f32 maxAngle; /* 0x00 */
    f32 maxAngleFast; /* 0x04, at top speed */
};
struct SteerEngine { u8 unk0[0x6C]; u8 isReverse; };
struct RacerSteerView {
    u8 unk0[0x2EC];
    f32 steerLimit; /* 0x2EC */
    u8 unk2F0[0x148];
    VEC3 velocity; /* 0x438 */
    u8 unk444[0x40];
    f32 steerInput; /* 0x484 */
    f32 unk488;
    f32 steer; /* 0x48C, follows steerInput */
    u8 unk490[0x3C];
    SteerParam *bikeParam; /* 0x4CC */
    void *rigidBody;
    SteerEngine *engine; /* 0x4D4 */
    u8 unk4D8[0x30];
    u32 flags; /* 0x508 */
};
f32 Vec3_Length(VEC3 v);
f64 pow(f64 x, f64 y);
static inline f32 Abs(f32 x) { return __fabsf(x); }
static inline f32 Sign(f32 x) { return 0.0f <= x ? 1.0f : -1.0f; }
static inline f32 Min(f32 a, f32 b) { return a < b ? a : b; }
static inline f32 Max(f32 a, f32 b) { return a > b ? a : b; }
static inline f32 Pow(f32 a, f32 b) { return (f32)pow(a, b); }

static inline f32 Clamp(f32 x, f32 lo, f32 hi) { return x < lo ? lo : (hi < x ? hi : x); }

/* Works out the steering angle for this frame from the stick input. The angle builds up slowly and is limited
 * more strongly at high speed. Returns the angle. */
f32 Racer_CalcSteerAngle(RacerSteerView *self) {
    f32 target, step, angle, rate, limit, ratio;

    /* Flag 1: no steering at all. */
    if (self->flags & 1) {
        return self->steerInput = 0.0f;
    }
    target = self->steerInput;
    /* Power 1.6 makes small stick movements gentler. */
    target = Sign(target) * Pow(Abs(target), 1.6f);
    /* Move by at most 1/42 per frame, twice as fast when steering to the other side. */
    step = 0.023809524f;
    if (self->steer * target < 0.0f) {
        step *= 2.0f;
    }
    if (self->steer < target) {
        self->steer = Min(target, self->steer + step);
    } else if (target < self->steer) {
        self->steer = Max(target, self->steer - step);
    }
    angle = self->bikeParam->maxAngle * self->steer;
    {
        f32 speed = Vec3_Length(self->velocity);
        /* 5.56 m/s = 20 km/h and 111.1 m/s = 400 km/h. Between them the limit goes from maxAngle to maxAngleFast. */
        f32 lo = 5.5555553f;
        f32 hi = 111.111115f;

        ratio = self->bikeParam->maxAngleFast / self->bikeParam->maxAngle;
        rate = (speed - lo) / (hi - lo);
    }
    rate = Clamp(rate, 0.0f, 1.0f);
    limit = self->bikeParam->maxAngle * (ratio * rate + (1.0f - rate));
    self->steerLimit = limit;
    /* Much less steering in reverse gear. */
    if (self->engine->isReverse) {
        limit *= 0.4f;
    }
    /* Keep the angle inside the limit on both sides. */
    if (angle > limit) {
        angle = limit;
    } else if (angle < -limit) {
        angle = -limit;
    }
    return angle;
}
}
#pragma cplusplus reset
