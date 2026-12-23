/* game/race1/race_bike_wheel.c  0x800643B0-0x800644E0. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 BikeWheel_dtor(s32 arg0, s32 arg1);
s32 Mtx34_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800643B0 size 0xC8 likely: constructor | live: ran only where expected */
void *Mtx34_ctor(f32 (*self)[4]);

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
    u8 unk40[0x90];
    f32 mtxD0[3][4]; /* 0xD0 */
    f32 mtx100[3][4]; /* 0x100 */
    u8 unk130[0x18];
    f32 handlingFactor; /* 0x148 */
} BikeWheel; /* size not known, at least 0x14C */

/* Constructor of a bike wheel. Copies the wheel data (size, spring, dampers, grip) and stores the update rate,
 * 1 / timeStep. */
BikeWheel *BikeWheel_ctor(BikeWheel *self, BikeWheelSpec *spec, f32 timeStep) {
    self->spec.radius = spec->radius;
    self->spec.groundPos = spec->groundPos;
    self->spec.spring = spec->spring;
    self->spec.boundDamper = spec->boundDamper;
    self->spec.reboundDamper = spec->reboundDamper;
    self->spec.staticStroke = spec->staticStroke;
    self->spec.boundLimit = spec->boundLimit;
    self->spec.reboundLimit = spec->reboundLimit;
    self->spec.gripMu = spec->gripMu;
    self->spec.gripPower = spec->gripPower;
    self->spec.standardLoad = spec->standardLoad;
    self->spec.space = spec->space;
    self->spec.slipDamper = spec->slipDamper;
    /* Updates per second. */
    self->rate = 1.0f / timeStep;
    Mtx34_ctor(self->mtxD0);
    Mtx34_ctor(self->mtx100);
    self->handlingFactor = 1.0f;
    return self;
}

/* 80064478 size 0x68 likely: destructor | live: ran only where expected */
s32 BikeWheel_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        Mtx34_dtor(arg0 + 0x100, -1);
        Mtx34_dtor(arg0 + 0xD0, -1);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
