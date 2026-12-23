/* game/engine/race_racer__800282FC.c: Racer_Update. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 800282FC size 0x13EC proven: control, physics, collision, duel items and engine sound */
#include "wb/engine.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct HitRay; /* 0x48 bytes */
struct BikeParam { u8 unk0[0xC]; VEC3 center; /* 0x0C */ f32 mass; /* 0x18 */ u8 unk1C[0x1E]; s16 soundType; /* 0x3A */ };
struct RigidBody {
    f32 mass; /* 0x00 */
    u8 unk4[0x20];
    VEC3 vel; /* 0x24 */
    VEC3 force; /* 0x30 */
    u8 unk3C[0x2C];
    MTX34 mtx; /* 0x68 */
};
struct BikeEngine { u8 unk0[0x6C]; u8 isReverse; /* 0x6C */ u8 clutch; /* 0x6D */ };
struct BikeWheel { f32 radius; /* 0x00 */ u8 unk4[0xC0]; VEC3 direction; /* 0xC4 */ };
struct ModelParam { u8 unk0[0x1EC]; f32 maxTilt; /* 0x1EC */ };
struct RacerDuelView { u8 unk0[0x122]; s16 lifePoints; /* 0x122 */ };
struct RaceManagerView { u8 unk0[0x418]; u8 soundOn; /* 0x418 */ };
struct BikeCollider { u8 unk0[0x4F8]; f32 margin; /* 0x4F8 */ };
struct ModelColor { u8 r, g, b; };
struct RacerView;
struct RaceCtrl {
    virtual void Reset();
    virtual void Update(RacerView *racer, RacerDuelView *duel, s32 a3);
};
struct RaceMonster {
    u8 unk0[0x28];
    void *duel; /* 0x28 */
    RacerView *racer; /* 0x2C */
};
struct RacerView {
    RaceCtrl *controller; /* 0x000 */
    RaceCtrl *playerCtrl; /* 0x004 */
    RaceCtrl *aiCtrl; /* 0x008 */
    void *tutorialCtrl; /* 0x00C */
    RacerDuelView *duel; /* 0x010 */
    RaceMonster *monster; /* 0x014 */
    s32 unk18; /* 0x018 */
    void *telop; /* 0x01C */
    void *stage; /* 0x020 */
    RaceManagerView *raceManager; /* 0x024 */
    void *resource; /* 0x028 */
    s32 index; /* 0x02C */
    u8 isHuman; /* 0x030 */
    s32 unk34; /* 0x034 */
    void *bikeModel; /* 0x038, ModelGroup */
    void *bikeModel2; /* 0x03C, ModelGroup */
    void *models40[2]; /* 0x040, Model */
    void *models48[2]; /* 0x048, Model */
    void *resources50[2]; /* 0x050, G3dResource */
    void *anmSets58[2]; /* 0x058, AnmSet */
    void *anmSets60[2]; /* 0x060, AnmSet */
    void *anms68[2]; /* 0x068, Anm */
    void *anm70; /* 0x070, Anm */
    void *riderModel; /* 0x074, ModelGroup */
    void *resources78[2]; /* 0x078, G3dResource */
    void *models80[2]; /* 0x080, Model */
    void *motions[2][6]; /* 0x088, Motion */
    void *motionBlends[2]; /* 0x0B8, AnmBlend */
    void *anmsC0[2]; /* 0x0C0, Anm */
    u8 hasMotions[2]; /* 0x0C8, all motions were found */
    s32 motionIdC[2]; /* 0x0CC, places of the last two motions in the blend, -1 none */
    s32 motionIdD[2]; /* 0x0D4 */
    void *anmObjs[2]; /* 0x0DC */
    s32 headNodeId; /* 0x0E4 */
    s32 wheelNodeIds[2][3]; /* 0x0E8 */
    s32 armNodeIds[2][3]; /* 0x100 */
    f32 armLengths[2][3]; /* 0x118 */
    f32 unk130[2][3]; /* 0x130 */
    VEC3 forkPositions[2]; /* 0x148 */
    VEC3 forkDirections[2]; /* 0x160 */
    void *partModels[5]; /* 0x178, Model */
    CMtx34 shadowMtx[5]; /* 0x18C, one for each ground ray */
    s16 tireEffectType[3]; /* 0x27C */
    void *tireEffects[3]; /* 0x284, Effect */
    s32 tireEffectTime[3]; /* 0x290 */
    void *boostEffects[7]; /* 0x29C, Effect */
    VEC3 monsterPos; /* 0x2B8 */
    VEC3 followOffset; /* 0x2C4 */
    f32 followDistance; /* 0x2D0 */
    f32 radius; /* 0x2D4 */
    VEC3 boxSize; /* 0x2D8 */
    f32 unk2E4; /* 0x2E4 */
    f32 unk2E8; /* 0x2E8 */
    f32 maxSteer; /* 0x2EC */
    VEC3 startPos; /* 0x2F0 */
    f32 startAngle; /* 0x2FC */
    s32 riderId; /* 0x300 */
    s32 unk304; /* 0x304 */
    f32 angleY; /* 0x308, radians */
    MTX34 worldMtx; /* 0x30C */
    MTX34 mtx33C; /* 0x33C */
    MTX34 bodyMtx; /* 0x36C */
    CMtx34 headingMtx; /* 0x39C */
    CMtx34 mtx3CC; /* 0x3CC */
    CMtx34 mtx3FC; /* 0x3FC */
    VEC3 pos; /* 0x42C */
    VEC3 velocity; /* 0x438 */
    VEC3 unk444; /* 0x444 */
    VEC3 groundNormal; /* 0x450 */
    VEC3 courseNormal; /* 0x45C */
    u8 airborne; /* 0x468 */
    s32 airFrames; /* 0x46C */
    void *surface; /* 0x470 */
    u8 blendColor; /* 0x474 */
    f32 timeStep; /* 0x478 */
    f32 accel; /* 0x47C */
    f32 brake; /* 0x480 */
    f32 steer; /* 0x484 */
    u8 reverse; /* 0x488 */
    f32 steerSmooth; /* 0x48C */
    f32 steerAngle; /* 0x490 */
    f32 driveTorque[2]; /* 0x494, front, rear */
    f32 brakeForce[2]; /* 0x49C, front, rear */
    f32 loadRate[2]; /* 0x4A4 */
    f32 staticLoadRate[2]; /* 0x4AC */
    f32 springLoad[2]; /* 0x4B4 */
    f32 tireLoad[2]; /* 0x4BC */
    f32 totalLoad; /* 0x4C4 */
    ModelParam *modelParam; /* 0x4C8 */
    BikeParam *bikeParam; /* 0x4CC */
    RigidBody *rigidBody; /* 0x4D0 */
    BikeEngine *engine; /* 0x4D4 */
    BikeWheel *wheels[2]; /* 0x4D8, BikeWheel: front, rear */
    f32 tilt; /* 0x4E0 */
    BikeCollider *collider; /* 0x4E4 */
    BikeCollider *collider2; /* 0x4E8 */
    HitRay *wheelRays; /* 0x4EC, 3 records */
    HitRay *groundRays; /* 0x4F0, 5 records */
    s32 levels[3]; /* 0x4F4, speed, acceleration, handling */
    u8 wheelContact[2]; /* 0x500 */
    s32 rank; /* 0x504 */
    u32 flags; /* 0x508 */
    s16 downTimer; /* 0x50C */
    s16 turnTimer; /* 0x50E */
    u8 unk510; /* 0x510 */
    s16 lap; /* 0x512 */
    s16 maxLap; /* 0x514 */
    s16 invincibleTimer; /* 0x516 */
    s16 downCount; /* 0x518 */
    s8 boostCount[3]; /* 0x51A */
    s8 boostTotal; /* 0x51D */
    s32 timer520; /* 0x520 */
    s32 rankAtLap; /* 0x524 */
    s32 engineSound; /* 0x528 */
    f32 engineVolume; /* 0x52C */
    f32 enginePitch; /* 0x530 */
    f32 enginePitchExp; /* 0x534 */
    f32 enginePitchStep; /* 0x538 */
    f32 engineFade; /* 0x53C */
    s32 engineSoundState; /* 0x540 */
    s32 skidSound; /* 0x544 */
    s32 boostSound; /* 0x548 */
    s32 jumpSound; /* 0x54C */
    s32 downSound; /* 0x550 */
    s32 tireSound; /* 0x554 */
    s32 turnSound; /* 0x558 */
    s32 tireSound2; /* 0x55C */
    u8 inTunnel; /* 0x560 */
    s32 landSoundTimer; /* 0x564 */
    u8 soundEnabled; /* 0x568 */
    s32 unk56C; /* 0x56C */
    s32 blinkCounter; /* 0x570 */
    s32 blinkInterval; /* 0x574 */
    u8 blinkOn; /* 0x578 */
    u8 unk579;
    u8 modelEffectOn; /* 0x57A */
    void *modelEffect; /* 0x57C, RacerEffect */
    u8 spinning; /* 0x580 */
    s32 spinTimer; /* 0x584 */
    s32 noAccelTimer; /* 0x588 */
    f32 speedLimit; /* 0x58C */
    s32 speedLimitTimer; /* 0x590 */
    s32 unk594; /* 0x594 */
    f32 unk598; /* 0x598 */
    s32 unk59C; /* 0x59C */
    u32 eventBits; /* 0x5A0 */
    s32 timer5A4; /* 0x5A4 */
    s16 finishState; /* 0x5A8 */
    s32 unk5AC; /* 0x5AC */
    s32 unk5B0; /* 0x5B0 */
    f32 unk5B4; /* 0x5B4 */
    u8 unk5B8[0x4];
    s32 retireState; /* 0x5BC */
    s32 retireTimer; /* 0x5C0 */
    s32 unk5C4; /* 0x5C4 */
    u8 unk5C8; /* 0x5C8 */
};

extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
f64 pow(f64 x, f64 y);
s32 __fpclassifyf(f32 x);
VEC3 Mtx34_GetAxisZ(const MTX34 *self);
void Mtx34_RotateY(MTX34 *self, f32 angle);
f32 SinFIdx__Q24nw4r4mathFf(f32 fidx);
f32 Atan2FIdx__Q24nw4r4mathFff(f32 y, f32 x);
RacerView *RaceManager_GetRacerByRank(RaceManagerView *self, s32 rank);
void RaceManager_StartScreenDarken(RaceManagerView *self, s32 racerIndex, s32 a2);
void RacerDuel_CheckTraps(RacerDuelView *self, s32 trigger, s32 value, s16 racerIndex);
void RacerDuel_Revive(RacerDuelView *self);
void RacerDuel_AddDGauge(RacerDuelView *self, s32 amount);
void RacerDuel_AddDCounter(RacerDuelView *self, s32 amount, s32 source);
s32 RacerDuel_DrawCard(RacerDuelView *self, s32 normalDraw, s32 instant, s32 useBonus);
void RacerDuel_ShowMessage(RacerDuelView *self, s32 message);
void Racer_UpdateCollisionSound(RacerView *self);
void Racer_AlignToGround(RacerView *self);
void Racer_UpdateDrift(RacerView *self);
f32 Racer_CalcSteerAngle(RacerView *self);
void Racer_CalcBrake(RacerView *self);
void Racer_UpdatePhysics(RacerView *self);
void Racer_UpdateWheelNodes(RacerView *self);
void Racer_LimitTilt(RacerView *self);
void Racer_UpdateSpin(RacerView *self);
void Racer_UpdateSlowdown(RacerView *self);
void Racer_UpdateHeadingMtx(RacerView *self);
void Racer_UpdateLeanMotion(RacerView *self);
void Racer_UpdateLean(RacerView *self);
void Racer_UpdateRetire(RacerView *self);
void RigidBody_Integrate(RigidBody *self);
VEC3 RigidBody_GetPosition(const RigidBody *self);
VEC3 RigidBody_GetVelocity(const RigidBody *self);
void RigidBody_AddForce(RigidBody *self, const VEC3 *force);
void BikeEngine_SetReverse(BikeEngine *self, u8 reverse);
f32 BikeEngine_CalcRpmFactor(BikeEngine *self, f32 angularSpeed);
void BikeEngine_Update(BikeEngine *self, f32 throttle);
void BikeCollider_SetTransform(BikeCollider *self, const MTX34 *mtx, s32 restart);
void BikeCollider_SetPointOffset(BikeCollider *self, VEC3 offset, s32 isFront);
void RaceCollision_Add(void *self, BikeCollider *collider, u8 checkPairs, u8 checkStage, u32 mask);
void RaceMonster_Update(RaceMonster *self, u8 soundOn);
s32 Stage_CheckDrawPointHit(void *self, const MTX34 *mtx, const VEC3 *size, f32 radius);
s32 Stage_CheckActionPointHit(void *self, const MTX34 *mtx, const VEC3 *size, f32 radius);
s32 RaceVoice_Request(void *self, s16 racerIndex, s16 kind, u8 front);
void *Effect_dtor(void *self, s16 inCharge);
void Model_SetAlpha(void *self, u8 alpha);
void Model_ClearOutlineIds(void *self);
void ModelGroup_ResetMaterials(void *self);
s32 ModelGroup_SetOutlineIds(void *self, s32 firstId);
void SoundManager_Play3D(void *self, s32 soundId, VEC3 *pos, s32 *handle, s32 a, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
void SoundManager_Stop(void *self, s32 *handle, s32 fadeFrames);
void SoundManager_SetFxSend(void *self, s32 *handle, s32 on);
void SoundManager_SetPosition(void *self, s32 *handle, const VEC3 *pos);
void SoundManager_SetVolume(void *self, s32 *handle, f32 volume, s32 frames);
s32 SoundManager_IsPlaying(void *self, s32 *handle);
void SoundManager_SetEngineSound(void *self, s32 racerIndex, s32 soundId, const VEC3 *pos, s32 fx, f32 volume, f32 pitch);

static inline f32 GetSpeed(const RacerView *self) { return Vec3_Length(self->velocity); }
static inline f32 GetAngularSpeed(f32 speed, f32 radius) { return speed / radius; }
static inline f32 Atan2Rad(f32 y, f32 x) { return 0.024543693f * Atan2FIdx__Q24nw4r4mathFff(y, x); }
static inline f32 SinRad(f32 angle) { return SinFIdx__Q24nw4r4mathFf(40.743664f * angle); }
static inline f32 DegToRad(f32 degrees) { return 3.1415927f * degrees / 180.0f; }
static inline f32 Abs(f32 x) { return __fabsf(x); }
static inline f32 Pow(f32 x, f32 y) { return pow(x, y); }

/* echo for the sounds in the tunnel */
static inline void SetSoundFx(RacerView *self, s32 *handle) {
    if (self->inTunnel) {
        SoundManager_SetFxSend(gSoundManager, handle, 1);
    } else {
        SoundManager_SetFxSend(gSoundManager, handle, 0);
    }
}
static inline void PlayRacerSound(RacerView *self, s32 soundId) {
    s32 sound;

    if (self->raceManager->soundOn && self->soundEnabled) {
        SoundManager_Play3D(gSoundManager, soundId, &self->pos, &sound, 0, 0, 0, lbl_803B2FA8, 1.0f);
        SetSoundFx(self, &sound);
    }
}
static inline void RemoveTireEffect(RacerView *self, s32 slot) {
    if (self->tireEffectTime[slot] > 30) {
        if (self->tireEffectType[slot] == 2) {
            SoundManager_Stop(gSoundManager, &self->tireSound, 5);
            self->tireSound = 0;
        } else if (self->tireEffectType[slot] == 3) {
            SoundManager_Stop(gSoundManager, &self->tireSound2, 5);
            self->tireSound2 = 0;
        }
        if (self->tireEffects[slot] != NULL) {
            Effect_dtor(self->tireEffects[slot], 1);
            self->tireEffects[slot] = NULL;
        }
        self->tireEffectType[slot] = 0;
    }
}
#define IDLE_PITCH -15.0f /* half tones */
/* one step of the race for one racer: input, physics, collisions, sounds and counters */
void Racer_Update(RacerView *self, void *collision, s32 useItems, s32 mode) {
    if (self->invincibleTimer > 0) {
        self->invincibleTimer--;
        if (self->invincibleTimer <= 0) {
            self->flags |= 0x400;
            self->finishState = 4;
        }
    }
    if (self->finishState == 0 && (self->duel->lifePoints > 0 || !(self->flags & 8))) {
        if (self->flags & 0x20) {
            self->flags &= ~0x20;
            if (self->rank > 0) {
                RacerView *other = RaceManager_GetRacerByRank(self->raceManager, self->rank - 1);
                RacerDuel_CheckTraps(self->duel, 10, 2, other->index);
            }
        } else if (self->flags & 0x10) {
            self->flags &= ~0x10;
        }
    }
    Racer_UpdateCollisionSound(self);

    /* comes to rest without throttle */
    VEC3 force = self->rigidBody->force;
    force.y = 0.0f;
    f32 forceSize = Vec3_Length(force);
    if (forceSize < 0.001f && !self->airborne && self->accel < 0.01f) {
        self->rigidBody->vel *= 0.8f;
    }
    if ((self->flags & 4) && !self->spinning) {
        VEC3 front = Mtx34_GetAxisZ(&self->bodyMtx);
        f32 speed = Vec3_Dot(front, self->velocity);
        if (speed < 0.1f && speed > -0.1f) {
            self->rigidBody->vel *= 0.5f;
        }
    }
    RigidBody_Integrate(self->rigidBody);
    Racer_AlignToGround(self);
    self->mtx33C = self->worldMtx;
    self->worldMtx = self->rigidBody->mtx;
    self->bodyMtx = self->worldMtx;
    self->pos = RigidBody_GetPosition(self->rigidBody);
    self->velocity = RigidBody_GetVelocity(self->rigidBody);
    self->angleY = Atan2Rad(self->rigidBody->mtx.m[0][2], self->rigidBody->mtx.m[2][2]);

    /* half turn in 30 frames */
    if (self->turnTimer > 0) {
        f32 angle;
        if (self->flags & 0x20000) {
            angle = 180.0f * (30 - self->turnTimer) / 30.0f;
        } else {
            angle = -180.0f * self->turnTimer / 30.0f;
        }
        if (!self->unk510) {
            angle *= -1.0f;
        }
        Mtx34_RotateY(&self->worldMtx, DegToRad(angle));
        self->turnTimer--;
    } else if (self->flags & 0x20000) {
        Mtx34_RotateY(&self->worldMtx, 3.1415927f);
    }
    if (self->speedLimitTimer > 0) {
        f32 angle = 10.0f * SinRad(3.1415927f * (2.0f * ((f32)(self->speedLimitTimer % 30) / 30.0f)));
        Mtx34_RotateY(&self->worldMtx, DegToRad(angle));
    }

    if (!(self->flags & 0x40000000)) {
        if (self->flags & 4) {
            self->downCount++;
            if (self->downCount == 180 && self->duel->lifePoints <= 0 && (self->flags & 8)) {
                RaceManager_StartScreenDarken(self->raceManager, self->index, 0);
            }
            self->steer = 0.0f;
            self->accel = 0.0f;
            self->brake = 1.0f;
            self->reverse = 0;
            if (!(self->flags & 8)) {
                self->downTimer--;
                if (self->downTimer < 0) {
                    self->flags &= ~0x104;
                    RacerDuel_Revive(self->duel);
                    if (self->downSound != 0) {
                        SoundManager_Stop(gSoundManager, &self->downSound, 10);
                    }
                    if (self->tireEffectType[0] == 1) {
                        RemoveTireEffect(self, 0);
                    }
                }
            }
        } else {
            if (self->isHuman) {
                mode = 1;
            }
            if (self->isHuman && useItems && !(self->flags & 2) && !(self->flags & 0x400000)) {
                self->controller->Update(self, NULL, mode);
            } else {
                self->controller->Update(self, self->duel, mode);
            }
        }
    }
    Racer_UpdateDrift(self);
    if (self->airborne) {
        self->steer = 0.0f;
    }
    if (self->flags & 0x40000) {
        self->brake = 0.0f;
    }
    if (self->reverse) {
        self->brake = 0.0f;
        self->accel = 1.0f;
    }
    BikeEngine_SetReverse(self->engine, self->reverse);
    self->steerAngle = Racer_CalcSteerAngle(self);
    f32 speed = GetSpeed(self);
    f32 steer = Abs(self->steer);
    if (!self->engine->isReverse && speed < 10.0f && steer >= 1.0f) {
        f32 limit = BikeEngine_CalcRpmFactor(self->engine, GetAngularSpeed(15.0f, self->wheels[0]->radius));
        if (self->accel > limit) {
            self->accel = limit;
        }
    }
    if (self->noAccelTimer > 0) {
        self->accel = 0.0f;
    }
    BikeEngine_Update(self->engine, self->accel);
    Racer_CalcBrake(self);
    Racer_UpdatePhysics(self);
    if (!(self->flags & 0x10000000) && collision != NULL) {
        BikeCollider_SetTransform(self->collider, &self->worldMtx, 0);
        RaceCollision_Add(collision, self->collider, 1, 1, 2);
        if (self->collider2 != NULL) {
            BikeCollider_SetTransform(self->collider2, &self->worldMtx, 0);
            RaceCollision_Add(collision, self->collider2, 1, 1, 2);
        }
    }
    RaceMonster_Update(self->monster, self->raceManager->soundOn && self->soundEnabled);
    Racer_UpdateWheelNodes(self);
    Racer_LimitTilt(self);
    Racer_UpdateSpin(self);
    Racer_UpdateSlowdown(self);
    s32 gauge = Vec3_Length(self->velocity);
    if (gauge > 4) {
        RacerDuel_AddDGauge(self->duel, gauge / 5 + 1);
    }
    Racer_UpdateHeadingMtx(self);

    /* gates of the stage; the box is wider when the bike leans */
    VEC3 size = self->boxSize;
    size.x += 2.0f * Abs(self->tilt);
    if (!(self->flags & 2) && Stage_CheckDrawPointHit(self->stage, &self->worldMtx, &size, self->radius)) {
        RacerDuel_DrawCard(self->duel, 1, 0, 0);
        self->eventBits |= 1;
        if (self->isHuman) {
            PlayRacerSound(self, 0x4C6);
        }
    }
    if (!(self->flags & 2) && Stage_CheckActionPointHit(self->stage, &self->worldMtx, &size, self->radius)) {
        RacerDuel_AddDCounter(self->duel, 12, -1);
        RacerDuel_ShowMessage(self->duel, 2);
        if (self->isHuman) {
            PlayRacerSound(self, 0x4C5);
        }
        if (self->raceManager->soundOn && self->soundEnabled) {
            RaceVoice_Request(self->telop, self->index, 3, 0);
        }
        self->eventBits |= 2;
    }

    if (self->flags & 0x10000) { /* boost */
        if (self->wheelContact[1] && self->accel > 0.0f && !self->reverse) {
            VEC3 thrust = self->wheels[1]->direction;
            thrust *= 50.0f * self->rigidBody->mass;
            RigidBody_AddForce(self->rigidBody, &thrust);
        }
        if (self->boostSound != 0) {
            SoundManager_SetPosition(gSoundManager, &self->boostSound, &self->pos);
            SetSoundFx(self, &self->boostSound);
        }
    }
    Racer_UpdateLeanMotion(self);
    if (self->flags & 0x200000) { /* the rider blinks, slower each time */
        if (self->blinkOn) {
            self->blinkOn = 0;
            self->blinkCounter = 0;
            self->blinkInterval++;
            Model_SetAlpha(self->models80[0], 0xF0);
            Model_ClearOutlineIds(self->models80[0]);
        } else {
            if (self->blinkCounter == 0) {
                ModelGroup_ResetMaterials(self->riderModel);
            }
            self->blinkCounter++;
            if (self->blinkCounter == self->blinkInterval) {
                self->blinkOn = 1;
            }
        }
    }

    /* engine sound, its volume and pitch; all sounds of the racer stay at its position */
    void *manager = gSoundManager;
    s32 soundId = 0x3C6 + self->bikeParam->soundType * 3;
    f32 engineSpeed = Vec3_Length(self->velocity);
    f32 volume = 1.0f;
    f32 runPitch = 18.0f * (engineSpeed / 90.0f) + IDLE_PITCH;
    f32 pitch = IDLE_PITCH;
    f32 fadeStep;
    s32 changePitch;

    if (self->engine->clutch) {
        if (self->accel > 0.0f) {
            pitch = 2.0f;
        } else if (self->enginePitchExp < -14.0f) {
            pitch = -16.0f;
        } else {
            pitch = IDLE_PITCH;
        }
    } else {
        if (engineSpeed > 1.0f && __fpclassifyf(engineSpeed) == 1) {
            pitch = IDLE_PITCH;
        }
        if (self->accel > 0.0f) {
            pitch = runPitch;
        } else {
            pitch = (runPitch - IDLE_PITCH) / 2.0f + IDLE_PITCH;
            pitch -= 1.0f;
            if (pitch < IDLE_PITCH && engineSpeed > 1.0f) {
                pitch = IDLE_PITCH;
            }
        }
    }
    if (self->accel <= 0.0001f) {
        volume = 0.6f;
    }
    changePitch = 0;
    fadeStep = 0.3f;
    switch (self->engineSoundState) {
    case 0: /* running */
        if (self->engineFade < 1.0f) {
            self->engineFade += fadeStep;
        } else {
            self->engineFade = 1.0f;
            if (engineSpeed < 3.0f && pitch < IDLE_PITCH) {
                self->engineSoundState = 1;
            }
        }
        changePitch = 1;
        break;
    case 1: /* running to idle */
        if (self->engineFade > 0.0f) {
            self->engineFade -= 0.4f;
        }
        if (self->engineFade <= 0.0f) {
            self->engineSoundState = 2;
        }
        volume = 0.0f;
        changePitch = 1;
        fadeStep = 0.4f;
        break;
    case 2: /* idle */
        volume = 1.0f;
        fadeStep = 0.4f;
        soundId = 0x3C8 + self->bikeParam->soundType * 3;
        if (self->engineFade < 1.0f) {
            self->engineFade += 0.3f;
        } else {
            self->engineFade = 1.0f;
            if (engineSpeed > 3.0f || pitch > IDLE_PITCH) {
                self->engineSoundState = 3;
            }
        }
        break;
    case 3: /* idle to running */
        soundId = 0x3C8 + self->bikeParam->soundType * 3;
        if (self->engineFade > 0.0f) {
            self->engineFade -= fadeStep;
        }
        if (self->engineFade <= 0.0f) {
            self->engineSoundState = 0;
            self->engineFade -= 0.3f;
        }
        volume = 0.0f;
        break;
    }
    if (changePitch) {
        f32 difference = pitch - self->enginePitchExp;
        if (difference >= 0.0f) {
            if (self->enginePitchStep <= 0.0f) {
                self->enginePitchStep = difference / 24.0f;
            } else if (20.0f * self->enginePitchStep < difference) {
                self->enginePitchStep *= 1.1f;
            } else {
                self->enginePitchStep *= 0.8f;
            }
        } else {
            if (self->enginePitchStep >= 0.0f) {
                self->enginePitchStep = difference / 16.0f;
            } else if (20.0f * self->enginePitchStep > difference) {
                self->enginePitchStep *= 1.3f;
            } else {
                self->enginePitchStep *= 0.8f;
            }
        }
        self->enginePitchExp += self->enginePitchStep;
        f32 semitone = Pow(2.0f, 1.0f / 12.0f);
        self->enginePitch = Pow(semitone, self->enginePitchExp);
    } else {
        self->enginePitchExp = IDLE_PITCH;
        self->enginePitch = 1.0f;
    }

    f32 volumeChange = volume - self->engineVolume;
    if (volumeChange > fadeStep) {
        volumeChange = fadeStep;
    } else if (volumeChange < -fadeStep) {
        volumeChange = -fadeStep;
    }
    self->engineVolume += volumeChange;
    if (self->engineVolume < 0.0f) {
        self->engineVolume = 0.0f;
    } else if (self->engineVolume > 1.0f) {
        self->engineVolume = 1.0f;
    }
    s32 fx = self->inTunnel != 0;
    if ((self->flags & 2) || self->retireState != 0) {
        self->engineVolume = 0.0f;
    }
    if (self->soundEnabled) {
        SoundManager_SetEngineSound(manager, self->index, soundId, &self->pos, fx, self->engineVolume, self->enginePitch);
    }

    SoundManager_SetPosition(manager, &self->skidSound, &self->pos);
    f32 skidVolume = 1.0f;
    if (engineSpeed < 10.0f) {
        if (engineSpeed > 1.0f) {
            skidVolume = (engineSpeed - 1.0f) / 9.0f;
        } else {
            skidVolume = 0.0f;
        }
    }
    if ((self->flags & 0x40) && skidVolume > 0.1f) {
        if (self->skidSound == 0 && self->raceManager->soundOn && self->soundEnabled) {
            SoundManager_Play3D(manager, 0x41B, &self->pos, &self->skidSound, 0, self->isHuman, 10, lbl_803B2FA8, 1.0f);
        }
        if (self->skidSound != 0) {
            SoundManager_SetVolume(manager, &self->skidSound, skidVolume, 0);
            SoundManager_SetFxSend(manager, &self->skidSound, fx);
            SoundManager_SetPosition(manager, &self->skidSound, &self->pos);
        }
    } else {
        SoundManager_Stop(manager, &self->skidSound, 5);
        self->skidSound = 0;
    }
    if (self->jumpSound != 0) {
        SoundManager_SetPosition(manager, &self->jumpSound, &self->pos);
        SoundManager_SetFxSend(manager, &self->jumpSound, fx);
        if (!SoundManager_IsPlaying(manager, &self->jumpSound)) {
            self->jumpSound = 0;
        }
    }
    if (self->downSound != 0) {
        SoundManager_SetPosition(manager, &self->downSound, &self->pos);
        SoundManager_SetFxSend(manager, &self->downSound, fx);
    }
    if (self->tireSound != 0) {
        SoundManager_SetPosition(manager, &self->tireSound, &self->pos);
        SoundManager_SetFxSend(manager, &self->tireSound, fx);
    }
    if (self->turnSound != 0) {
        SoundManager_SetPosition(manager, &self->turnSound, &self->pos);
        SoundManager_SetFxSend(manager, &self->turnSound, fx);
        if (!SoundManager_IsPlaying(manager, &self->turnSound)) {
            self->turnSound = 0;
        }
    }
    if (self->tireSound2 != 0) {
        SoundManager_SetPosition(manager, &self->tireSound2, &self->pos);
        SoundManager_SetFxSend(manager, &self->tireSound2, fx);
    }

    for (s32 i = 0; i < 3; i++) {
        if (self->tireEffectType[i] != 0) {
            self->tireEffectTime[i]++;
        }
    }
    self->unk56C++;
    self->timer5A4++;

    /* the sideways shift from leaning follows its target in steps of 0.05 and moves the collider points of that side */
    VEC3 offset(0.0f, 0.0f, 0.0f);
    s32 isFront = 1;
    f32 lean = self->unk2E8;
    if (lean < 0.0f) {
        isFront = 0;
    }
    f32 target = 0.8f * (self->modelParam->maxTilt * SinRad(lean));
    if (target * self->tilt < 0.0f) {
        self->tilt = 0.0f;
    }
    f32 change = target - self->tilt;
    if (change > 0.05f) {
        change = 0.05f;
    } else if (change < -0.05f) {
        change = -0.05f;
    }
    self->tilt = offset.x = self->tilt + change;
    BikeCollider_SetPointOffset(self->collider, offset, isFront);

    Racer_UpdateLean(self);
    Racer_UpdateRetire(self);
    if (self->unk5C8) {
        s32 outlineId = ModelGroup_SetOutlineIds(self->bikeModel, 0);
        ModelGroup_SetOutlineIds(self->riderModel, (u8)outlineId);
        self->unk5C8 = 0;
    }
    if (self->timer520 >= 0) {
        self->timer520++;
    }
}
}
#pragma cplusplus reset
