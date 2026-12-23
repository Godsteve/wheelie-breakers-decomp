/* game/race1/race_bike_wheel__80064754.c: BikeWheel_UpdateSuspension. Belongs to game/race1/race_bike_wheel.c, kept apart because its declarations differ from its neighbours'. */
/* 80064754 size 0x2D8 tested: spring and damper force from the stroke | live: off: stroke and load frozen */
#include "wb/race1.h"

#pragma use_lmw_stmw off
typedef struct Mtx34f {
    f32 m[3][4];
} Mtx34f;
/* tyre and suspension values of one wheel, copied from BikeParam */
typedef struct BikeWheelSpec {
    f32 radius; /* 0x0 */
    RaceVec3 groundPos; /* 0x4 */
    f32 spring; /* 0x10 */
    f32 boundDamper; /* 0x14 */
    f32 reboundDamper; /* 0x18 */
    f32 staticStroke; /* 0x1C */
    f32 boundLimit; /* 0x20 */
    f32 reboundLimit; /* 0x24 */
    f32 gripMu; /* 0x28 */
    f32 gripPower; /* 0x2C */
    f32 standardLoad; /* 0x30 */
    f32 space; /* 0x34 */
    f32 slipDamper; /* 0x38 */
} BikeWheelSpec; /* size 0x3C */
typedef struct BikeWheel {
    BikeWheelSpec spec; /* 0x0 */
    f32 rate; /* 0x3C 1 / time step */
    f32 unk40; /* 0x40 */
    f32 unk44; /* 0x44 */
    RaceVec3 unk48; /* 0x48 */
    RaceVec3 prevPos; /* 0x54 */
    RaceVec3 up; /* 0x60 */
    RaceVec3 unk6C; /* 0x6C */
    RaceVec3 unk78; /* 0x78 */
    RaceVec3 unk84; /* 0x84 */
    f32 unk90; /* 0x90 */
    f32 unk94; /* 0x94 */
    f32 rayLength; /* 0x98 */
    f32 stroke; /* 0x9C */
    f32 springForce; /* 0xA0 */
    f32 load; /* 0xA4 */
    f32 staticLoad; /* 0xA8 */
    RaceVec3 localPos; /* 0xAC */
    RaceVec3 worldPos; /* 0xB8 */
    u8 unkC4[0xC];
    Mtx34f mtx; /* 0xD0 */
    Mtx34f prevMtx; /* 0x100 */
    s32 unk130; /* 0x130 */
    f32 unk134; /* 0x134 */
    f32 steer; /* 0x138 */
    u8 grounded; /* 0x13C */
    u8 prevGrounded; /* 0x13D */
    s32 airFrames; /* 0x140 */
    f32 preload; /* 0x144 */
    f32 handlingFactor; /* 0x148 */
    u8 unk14C; /* 0x14C */
    u8 unk14D; /* 0x14D */
} BikeWheel; /* size not known, at least 0x14E */

void Mtx34_MultVec(RaceVec3 *out, const Mtx34f *self, const RaceVec3 *vec);
void Mtx34_GetAxisY(RaceVec3 *out, const Mtx34f *self);
void Mtx34_Translate(Mtx34f *self, const RaceVec3 *trans);
void Mtx34_RotateY(Mtx34f *self, f32 angle);

/* moves the wheel along the spring for the distance hitRate of the ray and works out the load */
void BikeWheel_UpdateSuspension(BikeWheel *self, const Mtx34f *bodyMtx, s32 hit, const RaceVec3 *hitPos, const RaceVec3 *up, f32 hitRate) {
    f32 prevStroke = self->stroke;
    f32 newStroke;
    f32 stroke = -(self->rayLength * hitRate - (self->spec.radius - self->spec.groundPos.y));
    f32 over;
    f32 speed;
    f32 rate;
    f32 y;
    f32 x;
    f32 z;
    RaceVec3 trans;

    self->stroke = stroke;
    if (stroke < -self->spec.reboundLimit) {
        hit = 0;
    }
    self->prevGrounded = self->grounded;
    if (hit == 0) {
        if (self->grounded) {
            self->airFrames = 0;
        } else {
            self->airFrames++;
        }
        self->grounded = 0;
        self->stroke = prevStroke - 0.1f / self->rate;
        if (self->stroke < -self->spec.reboundLimit) {
            self->stroke = -self->spec.reboundLimit;
        }
    } else {
        self->grounded = 1;
    }
    newStroke = self->stroke;
    speed = self->rate * (newStroke - prevStroke);
    rate = 1.0f;
    over = newStroke - self->spec.boundLimit / 2.0f;
    if (0.0f < over) {
        newStroke *= 1.0f + 10.0f * over;
        rate = 1.0f + 2.0f * over;
    }
    self->springForce = self->load = rate * (self->spec.spring * (newStroke + self->preload));
    if (0.0f < speed) {
        if (2.0f < speed) {
            speed = 2.0f;
        }
        self->load += rate * (self->spec.boundDamper * speed);
    } else {
        self->load += rate * (self->spec.reboundDamper * speed);
    }
    if (hit == 0) {
        self->load = -490.0f;
        self->springForce = 0.0f;
    }
    self->load = -490.0f > self->load ? -490.0f : self->load;
    y = self->spec.groundPos.y + (self->stroke < self->spec.boundLimit ? self->stroke : self->spec.boundLimit);
    x = self->spec.groundPos.x;
    z = self->spec.groundPos.z;
    self->localPos.x = x;
    self->localPos.z = z;
    self->localPos.y = y;
    self->prevMtx = self->mtx;
    self->mtx = *bodyMtx;
    trans.x = 0.0f;
    trans.y = y;
    trans.z = z;
    Mtx34_Translate(&self->mtx, &trans);
    Mtx34_RotateY(&self->mtx, self->steer);
    self->up.x = up->x;
    self->up.y = up->y;
    self->up.z = up->z;
}
