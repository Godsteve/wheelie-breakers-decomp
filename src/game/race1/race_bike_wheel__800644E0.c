/* game/race1/race_bike_wheel__800644E0.c: BikeWheel_Reset. Belongs to game/race1/race_bike_wheel.c, kept apart because its declarations differ from its neighbours'. */
/* 800644E0 size 0x274 likely: clears stroke and slip | live: ran only where expected */
#include "wb/race1.h"

#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC_LIBRARY
#include "wb/vec_r3d.h"
extern "C" {
struct RaceMtx { f32 m[3][4]; };
/* tyre and suspension values of one wheel, copied from BikeParam */
struct WheelSpec {
    f32 radius; /* 0x00 */
    VEC3 groundPos; /* 0x04 */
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
}; /* size 0x3C */
struct WheelVec {
    WheelSpec spec; /* 0x00 */
    f32 rate; /* 0x3C, 1 / time step */
    f32 unk40; /* 0x40 */
    f32 unk44; /* 0x44 */
    VEC3 rayPos; /* 0x48 */
    VEC3 prevPos; /* 0x54 */
    VEC3 up; /* 0x60 */
    VEC3 unk6C; /* 0x6C */
    VEC3 unk78; /* 0x78 */
    VEC3 unk84; /* 0x84 */
    f32 unk90; /* 0x90 */
    f32 unk94; /* 0x94 */
    f32 rayLength; /* 0x98 */
    f32 stroke; /* 0x9C */
    f32 springForce; /* 0xA0 */
    f32 load; /* 0xA4 */
    f32 staticLoad; /* 0xA8 */
    VEC3 localPos; /* 0xAC */
    VEC3 worldPos; /* 0xB8 */
    u8 unkC4[0xC];
    RaceMtx mtx; /* 0xD0 */
    RaceMtx prevMtx; /* 0x100 */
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
    f32 unk150; /* 0x150 */
};
VEC3 Mtx34_MultVec(const RaceMtx *mtx, const VEC3 *pos);
VEC3 Mtx34_GetAxisY(const RaceMtx *mtx);
void Mtx34_Translate(RaceMtx *mtx, const VEC3 *trans);
void Mtx34_RotateY(RaceMtx *mtx, f32 angle);

/* wheel at rest under the bike; mass is the mass of the bike, from which the place of the wheel gives its share */
void BikeWheel_Reset(WheelVec *self, const RaceMtx *bodyMtx, f32 mass) {
    self->stroke = self->spec.staticStroke;
    self->rayLength = 3.0f * self->spec.radius - self->spec.groundPos.y;
    self->rayPos.x = self->spec.groundPos.x;
    self->rayPos.y = self->spec.groundPos.y;
    self->rayPos.z = self->spec.groundPos.z;
    self->rayPos.y = 0.0f;
    f32 share = 1.0f - FAbs(self->spec.groundPos.z) / self->spec.space;
    self->load = 9.8f * mass * share;
    self->staticLoad = self->load;
    self->steer = 0.0f;
    self->grounded = 1;
    self->prevGrounded = 1;
    self->preload = self->load / self->spec.spring - self->spec.staticStroke;
    self->localPos.x = self->spec.groundPos.x;
    self->localPos.y = self->spec.groundPos.y + self->spec.staticStroke;
    self->localPos.z = self->spec.groundPos.z;
    self->worldPos = Mtx34_MultVec(bodyMtx, &self->localPos);
    self->up = Mtx34_GetAxisY(bodyMtx);
    self->mtx = *bodyMtx;
    Mtx34_Translate(&self->mtx, &self->localPos);
    Mtx34_RotateY(&self->mtx, self->steer);
    self->prevMtx = self->mtx;
    self->unk40 = 0.0f;
    self->unk44 = 0.0f;
    self->prevPos = self->worldPos;
    self->unk6C = VEC3(0.0f, 0.0f, 0.0f);
    self->unk78 = VEC3(0.0f, 0.0f, 0.0f);
    self->unk84 = VEC3(0.0f, 0.0f, 0.0f);
    self->unk90 = 0.0f;
    self->unk94 = 0.0f;
    self->unk130 = 0;
    self->unk134 = 0.0f;
    self->steer = 0.0f;
    self->airFrames = 0;
    self->unk14C = 0;
    self->unk14D = 1;
}
}
#pragma cplusplus reset
