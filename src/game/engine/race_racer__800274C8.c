/* game/engine/race_racer__800274C8.c: Racer_InitPhysics. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 800274C8 size 0x32C proven: creates rigid body, engine and wheels from parameters */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct BikeEngine;
struct BikeWheel { f32 radius; u8 unk4[8]; f32 offsetZ; };
struct RigidBody { f32 mass; VEC3 inertia; };
struct BikeCollider {
    u8 unk0[0x50C];
    u8 useHitTurnRate; /* 0x50C */
    VEC3 hitTurnRate; /* 0x510 */
    u8 useTurnRate; /* 0x51C */
    VEC3 turnRate; /* 0x520 */
    f32 unk52C;

    void SetHitTurnRate(VEC3 value) { hitTurnRate = value; }
    void SetTurnRate(VEC3 value) { turnRate = value; }
};
/* record of the D-Wheel in the parameter file */
struct BikeParam {
    u8 unk0[0x18];
    f32 mass; /* 0x18 */
    VEC3 inertia; /* 0x1C */
    u8 unk28[0xC];
    f32 unk34;
    u8 unk38[0x4];
    f32 unk3C;
    u8 unk40[0xC8];
    u8 engineSpec[0x5C]; /* 0x108 */
    u8 wheelSpecs[2][0x3C]; /* 0x164 */
    u8 colliderSpec[0xC]; /* 0x1DC */
    VEC3 boxSize; /* 0x1E8 */
};
struct RacerPhysicsView {
    u8 unk0[0x2C];
    s32 index; /* 0x02C */
    u8 unk30[0x28C];
    f32 unk2BC;
    u8 unk2C0[0x14];
    f32 radius; /* 0x2D4, largest side of boxSize */
    VEC3 boxSize; /* 0x2D8 */
    f32 unk2E4;
    u8 unk2E8[0x18];
    s32 unk300;
    s32 unk304;
    u8 unk308[0x4];
    CMtx34 worldMtx; /* 0x30C */
    u8 unk33C[0x13C];
    f32 timeStep; /* 0x478 */
    u8 unk47C[0x30];
    f32 weightRate[2]; /* 0x4AC, share of the weight on the front and rear wheel */
    u8 unk4B4[0x14];
    BikeParam *modelParam; /* 0x4C8 */
    BikeParam *bikeParam; /* 0x4CC */
    RigidBody *rigidBody; /* 0x4D0 */
    BikeEngine *engine; /* 0x4D4 */
    BikeWheel *wheels[2]; /* 0x4D8 */
    u8 unk4E0[0x4];
    BikeCollider *collider; /* 0x4E4 */
};
extern const f32 lbl_802444F0[];
void *operator_new(u32 size, s32 heap);
BikeEngine *BikeEngine_Init(void *self, const void *spec);
BikeWheel *BikeWheel_ctor(void *self, const void *spec, f32 timeStep);
void BikeWheel_Reset(BikeWheel *self, const CMtx34 *bodyMtx, f32 mass);
f32 BikeEngine_GetTopGearRatio(BikeEngine *self);
void BikeEngine_SetMaxRpmRange(BikeEngine *self, f32 base, f32 step);
RigidBody *RigidBody_ctor(void *self);
void RigidBody_SetTimeStep(RigidBody *self, f32 timeStep);
void RigidBody_ClearForces(RigidBody *self);
BikeCollider *BikeCollider_ctor(void *self);
void BikeCollider_Init(BikeCollider *self, const void *spec, f32 timeStep, s32 ownerId);
void BikeCollider_SetRigidBody(BikeCollider *self, RigidBody *body);

/* builds engine, wheels, body and collision of the D-Wheel from its parameter record */
void Racer_InitPhysics(RacerPhysicsView *self, BikeParam *param) {
    s32 i;
    void *memory;

    self->modelParam = param;
    self->bikeParam = param;
    self->unk2E4 = param->unk3C;
    if (self->unk304 == 0) {
        self->unk2E4 = lbl_802444F0[self->unk300];
    }
    self->timeStep = 0.016666668f;
    memory = operator_new(0x84, 1);
    if (memory != NULL) {
        memory = BikeEngine_Init(memory, self->modelParam->engineSpec);
    }
    self->engine = (BikeEngine *)memory;
    memory = operator_new(0x16C, 1);
    if (memory != NULL) {
        memory = BikeWheel_ctor(memory, self->modelParam->wheelSpecs[0], self->timeStep);
    }
    self->wheels[0] = (BikeWheel *)memory;
    memory = operator_new(0x16C, 1);
    if (memory != NULL) {
        memory = BikeWheel_ctor(memory, self->modelParam->wheelSpecs[1], self->timeStep);
    }
    self->wheels[1] = (BikeWheel *)memory;
    for (i = 0; i < 2; i++) {
        BikeWheel_Reset(self->wheels[i], &self->worldMtx, self->bikeParam->mass);
    }
    {
        f32 radius = self->wheels[1]->radius;
        f32 ratio = BikeEngine_GetTopGearRatio(self->engine);

        BikeEngine_SetMaxRpmRange(self->engine, 2416.668f * ratio / (3.1415927f * (2.0f * (0.95f * radius))), 83.333336f * ratio / (3.1415927f * (2.0f * (0.95f * radius))));
    }
    memory = operator_new(0xAC, 1);
    if (memory != NULL) {
        memory = RigidBody_ctor(memory);
    }
    self->rigidBody = (RigidBody *)memory;
    RigidBody_SetTimeStep(self->rigidBody, self->timeStep);
    RigidBody_ClearForces(self->rigidBody);
    self->rigidBody->mass = self->bikeParam->mass;
    self->rigidBody->inertia = self->bikeParam->inertia;
    memory = operator_new(0x530, 1);
    if (memory != NULL) {
        memory = BikeCollider_ctor(memory);
    }
    self->collider = (BikeCollider *)memory;
    BikeCollider_Init(self->collider, self->modelParam->colliderSpec, self->timeStep, self->index);
    BikeCollider_SetRigidBody(self->collider, self->rigidBody);
    self->collider->SetHitTurnRate(VEC3(0.3f, 1.0f, 0.7f));
    self->collider->useHitTurnRate = 1;
    self->collider->SetTurnRate(VEC3(0.1f, 0.2f, 0.1f));
    self->collider->useTurnRate = 1;
    self->collider->unk52C = 1.8f;
    {
        BikeWheel *rear = self->wheels[1];
        BikeWheel *front = self->wheels[0];
        f32 length = front->offsetZ + -rear->offsetZ;
        f32 rearRate = -rear->offsetZ / length;
        f32 frontRate = front->offsetZ / length;

        self->weightRate[0] = rearRate;
        self->weightRate[1] = frontRate;
    }
    self->boxSize.x = self->modelParam->boxSize.x;
    self->boxSize.y = self->modelParam->boxSize.y;
    self->boxSize.z = self->modelParam->boxSize.z;
    self->radius = self->boxSize.x;
    if (self->radius < self->boxSize.y) {
        self->radius = self->boxSize.y;
    }
    if (self->radius < self->boxSize.z) {
        self->radius = self->boxSize.z;
    }
    self->unk2BC = self->bikeParam->unk34;
}
}
#pragma cplusplus reset
