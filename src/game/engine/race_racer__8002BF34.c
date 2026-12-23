/* game/engine/race_racer__8002BF34.c: Racer_UpdatePhysics. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002BF34 size 0x1F80 proven: suspension, tyre, drag and boost forces */
#include "wb/engine.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct EffectView;
struct HitGroup;
struct BikeEngineView;

struct GroundHitRay {
    VEC3 line[2]; /* 0x00, start and end */
    u32 mask; /* 0x18 */
    s32 ownerId; /* 0x1C */
    VEC3 hitPos; /* 0x20 */
    VEC3 hitNormal; /* 0x2C */
    f32 hitRate; /* 0x38, 1.0 = no hit */
    u32 hitAttr; /* 0x3C */
    u8 isHit; /* 0x40 */
    void *lastVertex; /* 0x44, tried first in the next frame */
}; /* size 0x48 */
struct BikeParamView {
    u8 unk0[0xC];
    VEC3 center; /* 0x0C */
    f32 mass; /* 0x18 */
    u8 unk1C[0x1C];
    s16 wheelType; /* 0x38, 2: two rear wheels side by side */
    s16 soundType; /* 0x3A */
};
struct RigidBodyView {
    u8 unk0[0x4C];
    QUAT angVel; /* 0x4C */
    VEC3 torque; /* 0x5C */
    MTX34 mtx; /* 0x68 */
};
struct BikeColliderView {
    u8 unk0[0x40C];
    f32 impactPower; /* 0x40C */
};
struct BikeWheelView {
    f32 radius; /* 0x00 */
    VEC3 groundPos; /* 0x04 */
    u8 unk10[0x2C];
    f32 rate; /* 0x3C, 1 / time step */
    f32 turnAngle; /* 0x40 */
    f32 turnSpeed; /* 0x44 */
    u8 unk48[0x24];
    VEC3 tireForce; /* 0x6C */
    VEC3 localTireForce; /* 0x78 */
    f32 slipSmoke; /* 0x84 */
    VEC3 velocity; /* 0x88 */
    u8 unk94[0x10];
    f32 load; /* 0xA4 */
    u8 unkA8[0x10];
    VEC3 worldPos; /* 0xB8 */
    u8 unkC4[0x74];
    f32 steer; /* 0x138 */
    u8 grounded; /* 0x13C */
    u8 prevGrounded; /* 0x13D */
    s32 airFrames; /* 0x140 */
    u8 unk144[0x9];
    u8 bothGrounded; /* 0x14D */
    u8 unk14E[0x6];
    VEC3 sideForce; /* 0x154 */
};
struct StageView {
    u8 unk0[0x430];
    HitGroup *hitGroup; /* 0x430 */
};
struct RaceManagerView {
    u8 unk0[0x418];
    u8 soundEnabled; /* 0x418 */
};
/* the part of Racer used by the physics */
struct PhysicsRacer {
    u8 unk0[0x20];
    StageView *stage; /* 0x020 */
    RaceManagerView *raceManager; /* 0x024 */
    u8 unk28[0x8];
    u8 isHuman; /* 0x030 */
    u8 unk31[0x15B];
    MTX34 shadowMtx[5]; /* 0x18C, one for each ray of groundRays */
    s16 tireEffectType[3]; /* 0x27C */
    EffectView *tireEffects[3]; /* 0x284 */
    s32 tireEffectTime[3]; /* 0x290 */
    u8 unk29C[0x70];
    MTX34 worldMtx; /* 0x30C */
    u8 unk33C[0x30];
    MTX34 bodyMtx; /* 0x36C */
    u8 unk39C[0x90];
    VEC3 pos; /* 0x42C */
    VEC3 velocity; /* 0x438 */
    u8 unk444[0xC];
    VEC3 groundNormal; /* 0x450 */
    VEC3 courseNormal; /* 0x45C, of the course under the bike */
    u8 airborne; /* 0x468 */
    s32 airFrames; /* 0x46C */
    s32 surface; /* 0x470 */
    u8 unk474[0x8];
    f32 accel; /* 0x47C */
    f32 brake; /* 0x480 */
    u8 unk484[0xC];
    f32 steerAngle; /* 0x490 */
    f32 driveTorque[2]; /* 0x494, front and rear wheel */
    f32 brakeForce[2]; /* 0x49C */
    f32 loadRate[2]; /* 0x4A4 */
    f32 staticLoadRate[2]; /* 0x4AC */
    f32 springLoad[2]; /* 0x4B4 */
    f32 tireLoad[2]; /* 0x4BC */
    f32 totalLoad; /* 0x4C4 */
    void *modelParam; /* 0x4C8 */
    BikeParamView *bikeParam; /* 0x4CC */
    RigidBodyView *rigidBody; /* 0x4D0 */
    BikeEngineView *engine; /* 0x4D4 */
    BikeWheelView *wheels[2]; /* 0x4D8 */
    f32 tilt; /* 0x4E0 */
    BikeColliderView *collider; /* 0x4E4 */
    BikeColliderView *collider2; /* 0x4E8 */
    GroundHitRay *wheelRays; /* 0x4EC, 3 records */
    GroundHitRay *groundRays; /* 0x4F0, 5 records */
    u8 unk4F4[0xC];
    u8 wheelContact[2]; /* 0x500 */
    u8 unk502[0x6];
    u32 flags; /* 0x508 */
    s16 downTimer; /* 0x50C */
    s16 turnTimer; /* 0x50E */
    u8 unk510[0x3C];
    s32 soundJump; /* 0x54C */
    s32 unk550; /* 0x550 */
    s32 soundSkid; /* 0x554 */
    s32 unk558; /* 0x558 */
    s32 soundSlip; /* 0x55C */
    u8 inTunnel; /* 0x560 */
    s32 landSoundTimer; /* 0x564 */
    u8 soundEnabled; /* 0x568 */
    u8 unk569[0x47];
    s32 unk5B0; /* 0x5B0 */
    u8 unk5B4[0x8];
    s32 retireState; /* 0x5BC */
};
/* result of the ray of one wheel */
struct WheelHitView {
    u8 isHit; /* 0x00 */
    f32 rate; /* 0x04 */
    VEC3 pos; /* 0x08 */
    VEC3 normal; /* 0x14 */
}; /* size 0x20 */

extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume */

s32 rand(void);
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);
VEC3 Vec3_Cross(VEC3 a, VEC3 b);
void Mtx34_ctor(MTX34 *self);
void Mtx34_dtor(MTX34 *self, s16 inCharge);
void Mtx34_SetScaleXYZ(MTX34 *self, f32 x, f32 y, f32 z);
void Mtx34_SetTrans(MTX34 *self, const VEC3 *trans);
void Mtx34_SetTransColumn(MTX34 *self, const VEC3 *trans);
void Mtx34_Scale(MTX34 *self, const VEC3 *scale);
MTX34 *Mtx34_MultAssign(MTX34 *self, const MTX34 *other);
void Mtx34_FromQuat(MTX34 *out, const QUAT *quat);
VEC3 Mtx34_GetAxisX(const MTX34 *self);
VEC3 Mtx34_GetAxisZ(const MTX34 *self);
VEC3 Mtx34_MultVec(const MTX34 *self, VEC3 v);
VEC3 Mtx34_WorldToLocalPos(const MTX34 *self, const VEC3 *pos);
VEC3 Mtx34_WorldToLocalDir(const MTX34 *self, const VEC3 *dir);
void Quat_ctor(QUAT *self);
void dtor_8001EDEC(QUAT *self, s16 inCharge); /* Quat_dtor */
void RigidBody_ClearForces(RigidBodyView *self);
void RigidBody_AddForce(RigidBodyView *self, const VEC3 *force);
void RigidBody_AddForceAtPoint(RigidBodyView *self, const VEC3 *pos, const VEC3 *force, const VEC3 *scale);
f32 BikeEngine_GetWheelTorque(BikeEngineView *self);
void BikeEngine_SetWheelSpeed(BikeEngineView *self, f32 speed);
void BikeEngine_SyncRpm(BikeEngineView *self);
void BikeWheel_GetGroundRay(BikeWheelView *self, const MTX34 *mtx, GroundHitRay *ray);
f32 BikeWheel_GetStrokeRatio(BikeWheelView *self);
void BikeWheel_UpdateSuspension(BikeWheelView *self, const MTX34 *bodyMtx, s32 hit, const VEC3 *hitPos, const VEC3 *up, f32 hitRate);
void BikeWheel_UpdateTire(BikeWheelView *self, const VEC3 *up, f32 load, f32 driveTorque, f32 brake);
VEC3 BikeWheel_GetWorldPos(BikeWheelView *self, const MTX34 *bodyMtx);
VEC3 BikeWheel_GetGroundForce(BikeWheelView *self);
void HitGroup_CheckRays(HitGroup *self, s32 rayCount, GroundHitRay *rays);
void Racer_SetTireEffect(PhysicsRacer *self, s16 index, s32 type);
EffectView *Effect_dtor(EffectView *self, s16 inCharge);
void SoundManager_Play3D(void *self, s32 soundNo, const VEC3 *pos, s32 *handle, s32 unk7, s32 unk8, s32 unk9, f32 volume, f32 pitch);
void SoundManager_SetFxSend(void *self, s32 *handle, s32 on);
void SoundManager_Stop(void *self, s32 *handle, s32 fadeFrames);

/* ends the effect of this type after 30 frames */
static inline void EndTireEffect(PhysicsRacer *self, s16 index, s16 type) {
    if (self->tireEffectType[index] == type && self->tireEffectTime[index] > 30) {
        if (self->tireEffectType[index] == 2) {
            SoundManager_Stop(gSoundManager, &self->soundSkid, 5);
            self->soundSkid = 0;
        } else if (self->tireEffectType[index] == 3) {
            SoundManager_Stop(gSoundManager, &self->soundSlip, 5);
            self->soundSlip = 0;
        }
        if (self->tireEffects[index] != NULL) {
            Effect_dtor(self->tireEffects[index], 1);
            self->tireEffects[index] = NULL;
        }
        self->tireEffectType[index] = 0;
    }
}

/* suspension, tyres, slope, brake and air drag: collects all forces of the frame in the rigid body */
void Racer_UpdatePhysics(PhysicsRacer *self) {
    u8 prevContact[2];
    f32 load[2];
    f32 average[2];
    MTX34 rayMtx;
    WheelHitView hits[2];
    VEC3 normals[2];

    RigidBody_ClearForces(self->rigidBody);
    u8 wasAirborne = self->airborne;
    self->driveTorque[0] = 0.0f;
    self->driveTorque[1] = BikeEngine_GetWheelTorque(self->engine);
    VEC3 heading = Mtx34_GetAxisZ(&self->worldMtx);
    Mtx34_ctor(&rayMtx);
    Mtx34_SetScaleXYZ(&rayMtx, 10.0f, 10.0f, 10.0f);
    Mtx34_MultAssign(&rayMtx, &self->bodyMtx);
    self->groundNormal = VEC3(0.0f, 1.0f, 0.0f);

    /* where do the wheels touch the ground? */
    GroundHitRay *rays = self->wheelRays;
    s32 rayCount = 0;
    for (s32 i = 0; i < 2; i++) {
        prevContact[i] = self->wheelContact[i];
        BikeWheel_GetGroundRay(self->wheels[i], &rayMtx, &rays[i]);
        rays[i].mask = 2;
        rayCount++;
        if (self->bikeParam->wheelType == 2 && i == 1) {
            rays[i + 1] = rays[i];
            rayCount++;
            VEC3 right = Mtx34_GetAxisX(&self->worldMtx);
            rays[i].line[0] += right * 10.0f;
            rays[i].line[1] += right * 10.0f;
            rays[i + 1].line[0] -= right * 10.0f;
            rays[i + 1].line[1] -= right * 10.0f;
        }
    }
    HitGroup_CheckRays(self->stage->hitGroup, rayCount, rays);
    for (s32 i = 0; i < 2; i++) {
        if (self->bikeParam->wheelType == 2 && i == 1) {
            if (rays[i].isHit && rays[i + 1].isHit) {
                BikeWheel_GetStrokeRatio(self->wheels[i]);
                hits[i].isHit = 1;
                hits[i].rate = 0.5f * rays[i].hitRate + 0.5f * rays[i + 1].hitRate;
                hits[i].pos = rays[i].hitPos / 10.0f * 0.5f + rays[i + 1].hitPos / 10.0f * 0.5f;
                VEC3 rightPos = rays[i].hitPos / 10.0f;
                VEC3 leftPos = rays[i + 1].hitPos / 10.0f;
                VEC3 side = Vec3_Normalize(leftPos - rightPos);
                VEC3 normal = Vec3_Normalize(rays[i].hitNormal + rays[i + 1].hitNormal);
                f32 slant = Vec3_Dot(side, normal);
                hits[i].normal = Vec3_Normalize(normal - side * slant);
                self->groundNormal = hits[i].normal * 2.0f;
                self->wheelContact[i] = 1;
            } else if (rays[i].isHit || rays[i + 1].isHit) {
                VEC3 right = Mtx34_GetAxisX(&self->worldMtx);
                hits[i].isHit = 1;
                if (rays[i].isHit) {
                    hits[i].rate = rays[i].hitRate;
                    hits[i].pos = rays[i].hitPos / 10.0f - right * 10.0f;
                    hits[i].normal = rays[i].hitNormal;
                } else {
                    hits[i].rate = rays[i + 1].hitRate;
                    hits[i].pos = rays[i + 1].hitPos / 10.0f + right * 10.0f;
                    hits[i].normal = rays[i + 1].hitNormal;
                }
                self->groundNormal += rays[i].hitNormal;
                self->wheelContact[i] = 1;
            } else {
                hits[i].isHit = 0;
                hits[i].normal = VEC3(0.0f, 1.0f, 0.0f);
                self->groundNormal += VEC3(0.0f, 1.0f, 0.0f);
                self->wheelContact[i] = 0;
            }
        } else {
            if (rays[i].isHit) {
                hits[i].isHit = 1;
                hits[i].rate = rays[i].hitRate;
                hits[i].pos = rays[i].hitPos / 10.0f;
                hits[i].normal = rays[i].hitNormal;
                self->groundNormal += rays[i].hitNormal;
                self->wheelContact[i] = 1;
            } else {
                hits[i].isHit = 0;
                hits[i].normal = VEC3(0.0f, 1.0f, 0.0f);
                self->groundNormal += VEC3(0.0f, 1.0f, 0.0f);
                self->wheelContact[i] = 0;
            }
        }
    }

    /* suspension */
    for (s32 i = 0; i < 2; i++) {
        if (i == 0 && self->wheelContact[1]) {
            self->wheels[i]->steer = self->steerAngle;
        } else {
            self->wheels[i]->steer = 0.0f;
        }
        MTX34 bodyMtx = self->bodyMtx;
        BikeWheel_UpdateSuspension(self->wheels[i], &bodyMtx, hits[i].isHit, &hits[i].pos, &hits[i].normal, hits[i].rate);
        Mtx34_dtor(&bodyMtx, -1);
        self->wheelContact[i] = self->wheels[i]->grounded;
        load[i] = self->wheels[i]->load;
        normals[i] = hits[i].normal;
        self->springLoad[i] = load[i];
    }
    f32 total = load[0] + load[1];
    if (self->isHuman && !(self->flags & 2) && !(self->flags & 0x400000)) {
        f32 step = total - self->totalLoad;
        f32 limit = 9.8f * self->bikeParam->mass / 60.0f;
        if (step > limit) {
            step = limit;
        } else if (step < -limit) {
            step = -limit;
        }
        total = self->totalLoad + step;
        self->totalLoad = total;
        VEC3 localVelocity = Mtx34_WorldToLocalDir(&self->bodyMtx, &self->velocity);
        VEC3 localDirection = Vec3_Normalize(localVelocity);
        Vec3_Length(localVelocity);
        f32 rateStep = load[0] / total - self->loadRate[0];
        if (rateStep > 0.02f) {
            rateStep = 0.02f;
        } else if (rateStep < -0.02f) {
            rateStep = -0.02f;
        }
        self->loadRate[0] += rateStep;
        if (self->loadRate[0] > 0.8f) {
            self->loadRate[0] = 0.8f;
        } else if (self->loadRate[0] < 0.2f) {
            self->loadRate[0] = 0.2f;
        }
        self->loadRate[1] = 1.0f - self->loadRate[0];
        load[0] = total * self->loadRate[0];
        load[1] = total * self->loadRate[1];
    } else {
        load[0] = total * self->staticLoadRate[0];
        load[1] = total * self->staticLoadRate[1];
    }
    if (self->flags & 0x10000) {
        load[0] += 0.25f * (9.8f * self->bikeParam->mass);
        load[1] += 0.25f * (9.8f * self->bikeParam->mass);
    }
    if (!self->wheelContact[0]) {
        self->driveTorque[1] *= 0.5f;
    }
    if (!self->wheelContact[0] && !self->wheelContact[1]) {
        self->airborne = 1;
    } else {
        self->airborne = 0;
    }

    /* tyres */
    u8 bothGrounded = 1;
    if (!self->wheelContact[0] || !self->wheelContact[1]) {
        bothGrounded = 0;
    }
    for (s32 i = 0; i < 2; i++) {
        self->wheels[i]->bothGrounded = bothGrounded;
        BikeWheel_UpdateTire(self->wheels[i], &normals[i], load[i], self->driveTorque[i], -self->brakeForce[i]);
        VEC3 tirePos = self->wheels[i]->worldPos;
        VEC3 tireForce = self->wheels[i]->tireForce;
        self->tireLoad[i] = load[i];
        if (self->flags & 0x40) {
            tireForce *= 0.8f;
        }
        RigidBody_AddForceAtPoint(self->rigidBody, &tirePos, &tireForce, NULL);
        VEC3 wheelPos = BikeWheel_GetWorldPos(self->wheels[i], &self->bodyMtx);
        VEC3 groundForce = BikeWheel_GetGroundForce(self->wheels[i]);
        RigidBody_AddForceAtPoint(self->rigidBody, &wheelPos, &groundForce, NULL);
        if (self->wheelContact[i] && !prevContact[i]) {
            VEC3 velocity = self->wheels[i]->velocity;
            s32 airFrames = self->wheels[i]->airFrames;
            if (velocity.y < -3.0f && airFrames > 30 && self->raceManager->soundEnabled && self->landSoundTimer > 60) {
                s32 handle;
                self->landSoundTimer = 0;
                if (self->soundEnabled) {
                    SoundManager_Play3D(gSoundManager, rand() % 5 + 0x414, &self->pos, &handle, 0, 0, 0, lbl_803B2FA8, 1.0f);
                    if (self->inTunnel) {
                        SoundManager_SetFxSend(gSoundManager, &handle, 1);
                    } else {
                        SoundManager_SetFxSend(gSoundManager, &handle, 0);
                    }
                }
            }
        }
    }
    self->landSoundTimer++;
    f32 impactPower = self->collider->impactPower;
    f32 sideForce = 0.0f;
    for (s32 i = 0; i < 2; i++) {
        sideForce += Vec3_Length(self->wheels[i]->sideForce);
    }
    if (sideForce < 0.1f && 0.0f == impactPower) {
        if (self->rigidBody->angVel.y < 0.5f && self->rigidBody->angVel.y > -0.5f) {
            self->rigidBody->angVel.y = 0.0f;
        }
    }

    /* smoke and sparks at the tyres */
    if (self->driveTorque[1] / self->bikeParam->mass > 18.0f && self->wheelContact[1] && self->accel > 0.5f && !(self->flags & 4)) {
        Racer_SetTireEffect(self, 0, 2);
    } else {
        EndTireEffect(self, 0, 2);
    }
    for (s32 i = 0; i < 2; i++) {
        f32 slip = self->wheels[i]->slipSmoke;
        if ((self->wheelContact[i] && (slip > 8.0f || (i == 1 && self->unk5B0))) || self->turnTimer > 0) {
            Racer_SetTireEffect(self, i + 1, 3);
        } else {
            EndTireEffect(self, i + 1, 3);
        }
    }

    /* average sideways tyre force of the last 30 frames, the result is not used */
    static f32 sideHistory[2][30];
    static s32 historyIndex;
    static u8 isHistoryEmpty = 1;
    if (isHistoryEmpty) {
        for (s32 i = 0; i < 2; i++) {
            for (s32 j = 0; j < 30; j++) {
                sideHistory[i][j] = 0.0f;
            }
        }
        isHistoryEmpty = 0;
    }
    for (s32 i = 0; i < 2; i++) {
        VEC3 tireForce = self->wheels[i]->tireForce;
        VEC3 localForce = Mtx34_WorldToLocalPos(&self->rigidBody->mtx, &tireForce);
        sideHistory[i][historyIndex] = localForce.x;
    }
    historyIndex++;
    if (historyIndex >= 30) {
        historyIndex = 0;
    }
    for (s32 i = 0; i < 2; i++) {
        average[i] = 0.0f;
        for (s32 j = 0; j < 30; j++) {
            average[i] += sideHistory[i][j];
        }
        average[i] /= 30.0f;
    }

    if (self->wheelContact[1]) {
        BikeEngine_SetWheelSpeed(self->engine, self->wheels[1]->turnSpeed * self->wheels[1]->rate);
    } else {
        BikeEngine_SyncRpm(self->engine);
    }
    self->groundNormal *= 0.5f;
    self->groundNormal = Vec3_Normalize(self->groundNormal);

    /* gravity; on a slope and with the brake its part along the axis is taken away again */
    VEC3 gravity(0.0f, 9.8f * -self->bikeParam->mass, 0.0f);
    if (self->flags & 0x10000) {
        gravity *= 1.1f;
    }
    RigidBody_AddForce(self->rigidBody, &gravity);
    VEC3 right = Mtx34_GetAxisX(&self->bodyMtx);
    f32 slope = Vec3_Dot(right, VEC3(0.0f, 1.0f, 0.0f));
    if (slope > 0.1f || slope < -0.1f) {
        f32 along = Vec3_Dot(right, gravity);
        right = right * -along;
        RigidBody_AddForce(self->rigidBody, &right);
    }
    if (self->brake > 0.01f) {
        VEC3 forward = Mtx34_GetAxisZ(&self->bodyMtx);
        f32 along = Vec3_Dot(forward, gravity);
        forward = forward * -along * 0.997f;
        RigidBody_AddForce(self->rigidBody, &forward);
    }

    /* the course under the bike: shadows, kind of ground and height */
    f32 height = 0.0f;
    s32 groundRayCount = 3;
    GroundHitRay *groundHits = self->groundRays;
    for (s32 i = 0; i < 2; i++) {
        groundHits[i].line[0] = Mtx34_MultVec(&self->worldMtx, self->wheels[i]->groundPos) * 10.0f;
        groundHits[i].line[0].y += 4.0f;
        groundHits[i].line[1] = groundHits[i].line[0];
        groundHits[i].line[1].y -= 1000.0f;
        groundHits[i].mask = 2;
        groundHits[i].ownerId = 0;
    }
    groundHits[2].line[0] = (groundHits[0].line[0] + groundHits[1].line[0]) * 0.5f;
    groundHits[2].line[1] = groundHits[2].line[0];
    groundHits[2].line[1].y -= 2000.0f;
    groundHits[2].mask = 2;
    groundHits[2].ownerId = 0;
    if (self->bikeParam->wheelType == 2) {
        groundHits[3] = groundHits[1];
        groundHits[4] = groundHits[1];
        VEC3 side = Mtx34_GetAxisX(&self->worldMtx);
        groundRayCount = 5;
        groundHits[3].line[0] += side * 10.0f;
        groundHits[3].line[1] += side * 10.0f;
        groundHits[4].line[0] -= side * 10.0f;
        groundHits[4].line[1] -= side * 10.0f;
    }
    HitGroup_CheckRays(self->stage->hitGroup, groundRayCount, groundHits);
    for (s32 i = 0; i < groundRayCount; i++) {
        if (groundHits[i].isHit) {
            VEC3 pos = groundHits[i].hitPos * 0.1f;
            pos.y += 0.05f;
            VEC3 normal = groundHits[i].hitNormal;
            VEC3 up(0.0f, 1.0f, 0.0f);
            VEC3 axis = Vec3_Normalize(Vec3_Cross(up, normal));
            f32 cosAngle = Vec3_Dot(normal, up);
            if (cosAngle >= 0.99999f) {
                Mtx34_SetTrans(&self->shadowMtx[i], &pos);
            } else {
                f32 cosHalf = FSqrt(0.5f * (1.0f + cosAngle));
                f32 sinHalf = FSqrt(0.5f * (1.0f - cosAngle));
                QUAT turn;
                Quat_ctor(&turn);
                turn.x = axis.x * sinHalf;
                turn.y = axis.y * sinHalf;
                turn.z = axis.z * sinHalf;
                turn.w = cosHalf;
                MTX34 turnMtx;
                Mtx34_FromQuat(&turnMtx, &turn);
                self->shadowMtx[i] = turnMtx;
                Mtx34_dtor(&turnMtx, -1);
                Mtx34_SetTransColumn(&self->shadowMtx[i], &pos);
                dtor_8001EDEC(&turn, -1);
            }
        } else {
            VEC3 pos = groundHits[i].line[0];
            pos *= 0.1f;
            pos.y -= 0.3f;
            Mtx34_SetTrans(&self->shadowMtx[i], &pos);
        }
        if (self->bikeParam->wheelType == 2) {
            Mtx34_Scale(&self->shadowMtx[i], &VEC3(0.4f, 0.4f, 0.4f));
        } else {
            Mtx34_Scale(&self->shadowMtx[i], &VEC3(0.25f, 0.25f, 0.25f));
        }
    }
    if (groundHits[2].isHit) {
        self->courseNormal = groundHits[2].hitNormal;
        if (!self->wheelContact[0] || !self->wheelContact[1]) {
            self->groundNormal = Vec3_Normalize(self->courseNormal);
        }
        self->inTunnel = 0;
        if (groundHits[2].hitAttr & 0x100) {
            self->inTunnel = 1;
        }
        if (self->retireState == 0) {
            self->surface = 0;
            if (groundHits[2].hitAttr & 0x200) {
                self->surface = 1;
            }
        }
        self->flags &= ~0x40;
        if ((groundHits[2].hitAttr & 0x2000) && !self->airborne) {
            self->flags |= 0x40;
        }
        VEC3 center = self->bikeParam->center;
        center.z = 0.0f;
        VEC3 difference = groundHits[2].hitPos * 0.1f - (self->pos - center);
        height = difference.y;
    }

    /* in the air: more gravity and drag, a sound after five frames */
    if (self->airborne) {
        RigidBody_AddForce(self->rigidBody, &VEC3(0.0f, 0.7f * (9.8f * -self->bikeParam->mass), 0.0f));
        VEC3 drag = self->velocity;
        drag.y = 0.0f;
        if (Vec3_Length(drag) > 0.0f) {
            drag = Vec3_Normalize(drag);
            f32 speed = Vec3_Length(self->velocity);
            drag = drag * (0.03f * (9.8f * -self->bikeParam->mass) * speed);
            RigidBody_AddForce(self->rigidBody, &drag);
        } else {
            VEC3 force = gravity * 0.5f;
            RigidBody_AddForce(self->rigidBody, &force);
        }
        if (!wasAirborne) {
            self->airFrames = 0;
        } else {
            self->airFrames++;
        }
        if (self->airFrames == 5 && self->soundJump == 0 && self->raceManager->soundEnabled && height < -0.8f && self->soundEnabled) {
            SoundManager_Play3D(gSoundManager, self->bikeParam->soundType * 3 + 0x3C7, &self->pos, &self->soundJump, 0, 0, 0, lbl_803B2FA8, 1.0f);
            if (self->inTunnel) {
                SoundManager_SetFxSend(gSoundManager, &self->soundJump, 1);
            } else {
                SoundManager_SetFxSend(gSoundManager, &self->soundJump, 0);
            }
        }
    } else {
        self->airFrames = 0;
    }
    Mtx34_dtor(&rayMtx, -1);
}
}
#pragma cplusplus reset
