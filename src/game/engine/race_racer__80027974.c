/* game/engine/race_racer__80027974.c: Racer_Reset. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 80027974 size 0x920 proven: returns every state to the start position */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3a.h"
extern "C" {
struct ContactRecord { u8 unk0[0x44]; s32 active; /* 0x44 */ };
struct BikeParam { u8 unk0[0xC]; VEC3 center; /* 0x0C */ f32 mass; /* 0x18 */ };
struct RigidBody { u8 unk0[0xA8]; f32 maxSpeed; /* 0xA8 */ };
struct BikeCollider { u8 unk0[0x4F8]; f32 margin; /* 0x4F8 */ };
struct ModelColor { u8 r, g, b; };
struct RaceCtrl { virtual void Reset(); };
struct RacerView {
    RaceCtrl *controller; /* 0x000 */
    RaceCtrl *playerCtrl; /* 0x004 */
    RaceCtrl *aiCtrl; /* 0x008 */
    void *tutorialCtrl; /* 0x00C */
    void *duel; /* 0x010 */
    void *monster; /* 0x014 */
    s32 unk18; /* 0x018 */
    void *telop; /* 0x01C */
    void *stage; /* 0x020 */
    void *raceManager; /* 0x024 */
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
    u8 unkC8[0x14];
    void *anmObjs[2]; /* 0x0DC */
    u8 unkE4[0x4C];
    f32 unk130[2][3]; /* 0x130 */
    u8 unk148[0x30];
    void *partModels[5]; /* 0x178, Model */
    CMtx34 partMtx[5]; /* 0x18C */
    s16 tireEffectType[3]; /* 0x27C */
    void *tireEffects[3]; /* 0x284, Effect */
    s32 tireEffectTime[3]; /* 0x290 */
    void *boostEffects[7]; /* 0x29C, Effect */
    u8 unk2B8[0x30];
    f32 unk2E8; /* 0x2E8 */
    f32 maxSteer; /* 0x2EC */
    VEC3 startPos; /* 0x2F0 */
    f32 startAngle; /* 0x2FC */
    u8 unk300[0x8];
    f32 angleY; /* 0x308, radians */
    CMtx34 worldMtx; /* 0x30C */
    CMtx34 mtx33C; /* 0x33C */
    CMtx34 bodyMtx; /* 0x36C */
    CMtx34 headingMtx; /* 0x39C */
    CMtx34 mtx3CC; /* 0x3CC */
    CMtx34 mtx3FC; /* 0x3FC */
    VEC3 pos; /* 0x42C */
    VEC3 velocity; /* 0x438 */
    VEC3 unk444; /* 0x444 */
    VEC3 groundNormal; /* 0x450 */
    VEC3 unk45C; /* 0x45C */
    u8 steerLocked; /* 0x468 */
    s32 unk46C; /* 0x46C */
    void *surface; /* 0x470 */
    u8 blendColor; /* 0x474 */
    f32 timeStep; /* 0x478 */
    f32 accel; /* 0x47C */
    f32 brake; /* 0x480 */
    f32 steer; /* 0x484 */
    u8 reverse; /* 0x488 */
    f32 steerSmooth; /* 0x48C */
    f32 steerAngle; /* 0x490 */
    f32 unk494[2]; /* 0x494 */
    f32 brakeForce[2]; /* 0x49C, front, rear */
    f32 wheelLoad[2]; /* 0x4A4 */
    f32 weightRate[2]; /* 0x4AC */
    u8 unk4B4[0x10];
    f32 weight; /* 0x4C4 */
    void *modelParam; /* 0x4C8 */
    BikeParam *bikeParam; /* 0x4CC */
    RigidBody *rigidBody; /* 0x4D0 */
    void *engine; /* 0x4D4 */
    void *wheels[2]; /* 0x4D8, BikeWheel: front, rear */
    f32 tilt; /* 0x4E0 */
    BikeCollider *collider; /* 0x4E4 */
    BikeCollider *collider2; /* 0x4E8 */
    ContactRecord *contacts; /* 0x4EC, 3 records */
    ContactRecord *contacts2; /* 0x4F0, 5 records */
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
    s32 sounds[7]; /* 0x544 */
    u8 inTunnel; /* 0x560 */
    s32 unk564; /* 0x564 */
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
extern const f32 lbl_80244530[3]; /* 300, 330 and 360 km/h in m/s */
void ModelGroup_ResetMaterials(void *self);
void Model_ResetMaterials(void *self);
void Mtx34_SetTrans(CMtx34 *self, const VEC3 &trans);
void Mtx34_RotateXYZ(CMtx34 *self, const VEC3 &angles);
void BikeEngine_Reset(void *self);
void BikeWheel_Reset(void *self, const CMtx34 *bodyMtx, f32 mass);
void RigidBody_Reset(RigidBody *self, const CMtx34 *mtx, const VEC3 *velocity);
void BikeCollider_SetPointOffset(BikeCollider *self, VEC3 velocity, u8 isFront);
void BikeCollider_Reset(BikeCollider *self, const CMtx34 *mtx);
void CRaceAICtrl_Setup(RaceCtrl *self, u8 isHuman, RacerView *racer, void *stage, s32 a, s32 b, s32 c);
void RacerDuel_Reset(void *self);
void RaceMonster_Reset(void *self);
void *Effect_dtor(void *self, s16 inCharge);
s32 SoundManager_IsPlaying(void *self, s32 *handle);
void SoundManager_Stop(void *self, s32 *handle, s32 fadeFrames);
void SoundManager_SetEngineListenerActive(void *self, s32 racer, s32 active);
void SoundManager_SetSoundAreaListenerEnable(void *self, s32 racer, s32 enable);
const ModelColor *Stage_GetBikeColor(void *self, void *surface);
void ModelGroup_SetColor(void *self, s32 r, s32 g, s32 b);
void RacerEffect_Stop(void *self);
void Model_SetAnim(void *model, void *anmObj);
void Racer_Update(RacerView *self, void *collision, s32 a, s32 b);
static inline void StopSound(void *manager, s32 *handle) {
    if (*handle != 0 && SoundManager_IsPlaying(manager, handle)) {
        SoundManager_Stop(manager, handle, 5);
    }
}
static inline void StopSounds(RacerView *self) {
    void *manager = gSoundManager;

    StopSound(manager, &self->sounds[0]);
    StopSound(manager, &self->sounds[1]);
    StopSound(manager, &self->sounds[2]);
    StopSound(manager, &self->sounds[3]);
    StopSound(manager, &self->sounds[4]);
    StopSound(manager, &self->sounds[5]);
    StopSound(manager, &self->sounds[6]);
}
/* puts the racer on its start position and clears everything that belongs to one race */
void Racer_Reset(RacerView *self) {
    if (self->retireState != 0) {
        ModelGroup_ResetMaterials(self->bikeModel);
        if (self->bikeModel2 != NULL) {
            ModelGroup_ResetMaterials(self->bikeModel2);
        }
        ModelGroup_ResetMaterials(self->riderModel);
        for (s32 i = 0; i < 5; i++) {
            Model_ResetMaterials(self->partModels[i]);
        }
    }
    self->pos = self->startPos + self->bikeParam->center;
    self->angleY = self->startAngle;
    self->velocity = VEC3(0.0f, 0.0f, 0.0f);
    self->unk444 = VEC3(0.0f, 0.0f, 0.0f);
    Mtx34_SetTrans(&self->worldMtx, self->pos);
    Mtx34_RotateXYZ(&self->worldMtx, VEC3(0.0f, self->angleY, 0.0f));
    self->headingMtx = self->worldMtx;
    self->mtx33C = self->worldMtx;
    self->bodyMtx = self->worldMtx;
    self->mtx3CC = self->worldMtx;
    self->mtx3FC = self->worldMtx;
    BikeEngine_Reset(self->engine);
    for (s32 i = 0; i < 2; i++) {
        BikeWheel_Reset(self->wheels[i], &self->worldMtx, self->bikeParam->mass);
    }
    RigidBody_Reset(self->rigidBody, &self->worldMtx, &self->velocity);
    BikeCollider_SetPointOffset(self->collider, VEC3(0.0f, 0.0f, 0.0f), 0);
    BikeCollider_SetPointOffset(self->collider, VEC3(0.0f, 0.0f, 0.0f), 1);
    BikeCollider_Reset(self->collider, &self->worldMtx);
    self->collider->margin = 10.0f;
    if (self->collider2 != NULL) {
        BikeCollider_SetPointOffset(self->collider2, VEC3(0.0f, 0.0f, 0.0f), 0);
        BikeCollider_SetPointOffset(self->collider2, VEC3(0.0f, 0.0f, 0.0f), 1);
        BikeCollider_Reset(self->collider2, &self->worldMtx);
        self->collider2->margin = 10.0f;
    }
    self->accel = 0.0f;
    self->brake = 0.0f;
    self->steer = 0.0f;
    self->reverse = 0;
    self->steerSmooth = 0.0f;
    self->steerAngle = 0.0f;
    self->unk494[0] = self->unk494[1] = 0.0f;
    self->brakeForce[0] = self->brakeForce[1] = 0.0f;
    self->wheelLoad[0] = self->weightRate[0];
    self->wheelLoad[1] = self->weightRate[1];
    self->groundNormal = VEC3(0.0f, 1.0f, 0.0f);
    self->unk45C = VEC3(0.0f, 1.0f, 0.0f);
    self->steerLocked = 0;
    self->unk46C = 0;
    if (self->isHuman) {
        CRaceAICtrl_Setup(self->aiCtrl, self->isHuman, self, self->stage, 0, self->unk18, -1);
    } else {
        CRaceAICtrl_Setup(self->playerCtrl, self->isHuman, self, self->stage, 0, self->unk18, self->unk34);
    }
    self->controller->Reset();
    RacerDuel_Reset(self->duel);
    RaceMonster_Reset(self->monster);
    self->flags = 0;
    self->rank = -1;
    self->downTimer = 0;
    self->invincibleTimer = 0;
    self->downCount = 0;
    self->unk56C = 0;
    self->timer5A4 = 0;
    for (s32 i = 0; i < 3; i++) {
        self->tireEffectType[i] = 0;
        if (self->tireEffects[i] != NULL) {
            Effect_dtor(self->tireEffects[i], 1);
            self->tireEffects[i] = NULL;
        }
        self->tireEffectTime[i] = 0;
    }
    for (s32 i = 0; i < 7; i++) {
        if (self->boostEffects[i] != NULL) {
            Effect_dtor(self->boostEffects[i], 1);
            self->boostEffects[i] = NULL;
        }
    }
    StopSounds(self);
    self->sounds[0] = 0;
    self->sounds[1] = 0;
    self->sounds[2] = 0;
    self->sounds[3] = 0;
    self->sounds[4] = 0;
    self->sounds[6] = 0;
    self->unk564 = 0;
    self->sounds[5] = 0;
    self->soundEnabled = 1;
    self->engineVolume = 0.0f;
    self->enginePitchExp = -10.0f;
    self->enginePitch = 1.0f;
    self->enginePitchStep = 0.0f;
    self->engineFade = 0.0f;
    if (self->isHuman) {
        SoundManager_SetEngineListenerActive(gSoundManager, self->index, 1);
        SoundManager_SetSoundAreaListenerEnable(gSoundManager, self->index, 1);
    }
    self->surface = NULL;
    const ModelColor *color = Stage_GetBikeColor(self->stage, NULL);
    ModelGroup_SetColor(self->bikeModel, color->r, color->g, color->b);
    if (self->bikeModel2 != NULL) {
        ModelGroup_SetColor(self->bikeModel2, color->r, color->g, color->b);
    }
    ModelGroup_SetColor(self->riderModel, color->r, color->g, color->b);
    self->turnTimer = 0;
    self->unk510 = 0;
    self->inTunnel = 0;
    self->unk594 = 0;
    self->unk598 = 0.0f;
    self->unk59C = 0;
    self->eventBits = 0;
    self->finishState = 0;
    self->unk5AC = 0;
    self->tilt = 0.0f;
    self->modelEffectOn = 0;
    RacerEffect_Stop(self->modelEffect);
    self->unk2E8 = 0.0f;
    self->maxSteer = 1.0f;
    self->lap = 0;
    self->maxLap = 0;
    self->weight = 9.8f * self->bikeParam->mass;
    if (self->retireState != 0) {
        self->unk5C8 = 0;
        self->unk5C4 = 2;
    }
    self->retireState = 0;
    self->retireTimer = 0;
    for (s32 i = 0; i < 2; i++) {
        if (self->anmObjs[i] != NULL) {
            Model_SetAnim(self->models80[i], self->anmObjs[i]);
            self->anmObjs[i] = NULL;
        }
    }
    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 3; j++) {
            self->unk130[i][j] = 0.0f;
        }
    }
    self->wheelContact[0] = self->wheelContact[1] = 1;
    self->spinning = 0;
    self->spinTimer = 0;
    self->noAccelTimer = 0;
    self->speedLimit = -1.0f;
    self->speedLimitTimer = 0;
    self->unk594 = 0;
    self->unk598 = 0.0f;
    self->unk59C = 0;
    for (s32 i = 0; i < 3; i++) {
        self->contacts[i].active = 0;
    }
    for (s32 i = 0; i < 5; i++) {
        self->contacts2[i].active = 0;
    }
    self->unk5B0 = 0;
    self->unk5B4 = 0.0f;
    self->timer520 = -1;
    self->rankAtLap = 10000;
    self->soundEnabled = 0;
    self->flags |= 0x40000000;
    for (s32 i = 0; i < 20; i++) {
        Racer_Update(self, NULL, 0, 1);
    }
    self->flags &= ~0x40000000;
    self->soundEnabled = 1;
    self->unk56C = 0;
    self->timer5A4 = 0;
    self->boostCount[0] = 0;
    self->boostCount[1] = 0;
    self->boostCount[2] = 0;
    self->boostTotal = 0;
    self->rigidBody->maxSpeed = lbl_80244530[0];
}
}
#pragma cplusplus reset
