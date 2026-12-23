/* game/engine/race_racer_duel__8003AC90.c: RacerDuel_UpdateEffectModelMtx. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 8003AC90 size 0x484 proven: matrices of the barrier models */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
struct Mtx34 { f32 m[3][4]; };
struct FxRacer {
    u8 unk0[0x2B8];
    VEC3 monsterOffset; /* 0x2B8 */
    u8 unk2C4[0x44];
    f32 angleY; /* 0x308 */
    u8 unk30C[0x120];
    VEC3 pos; /* 0x42C */
    u8 unk438[0x128];
    u8 inTunnel; /* 0x560 */
    u8 unk561[0x7];
    u8 soundEnabled; /* 0x568 */
};
struct FxMonster {
    u8 unk0[0x124];
    VEC3 summonPos; /* 0x124 */
    u8 unk130[0x40];
    VEC3 pos; /* 0x170 */
};
struct FxRecord {
    u8 unk0[0xA0];
    s16 type; /* 0xA0 */
};
struct CardMotion {
    void *vtable;
    FxRecord *record; /* 0x4 */
};
struct FxManager {
    u8 unk0[0x418];
    u8 soundEnabled; /* 0x418 */
};
struct FxDuel {
    u8 unk0[0x8];
    FxRacer *racer;         /* 0x08 */
    FxMonster *monster;     /* 0x0C */
    FxManager *raceManager; /* 0x10 */
    u8 unk14[0x4];
    void *modelEffect;           /* 0x18 */
    CardMotion *magicEffects[2]; /* 0x1C */
    u8 unk24[0x18];
    s32 barrierTypes[2];          /* 0x3C */
    CardMotion *barrierModels[2]; /* 0x44 */
    u8 unk4C[0x1F8];
    s16 fieldMonster; /* 0x244 */
    u8 unk246[0xA6];
    u8 modelEffectActive;    /* 0x2EC */
    u8 modelEffectOnMonster; /* 0x2ED */
    f32 modelEffectAngle; /* 0x2F0 */
    u8 magicActive;          /* 0x2F4 */
    u8 magicOnMonster;       /* 0x2F5 */
    u8 magic2Active;         /* 0x2F6 */
    u8 magic2OnMonster;      /* 0x2F7 */
    u8 unk2F8[0x4];
    Mtx34 modelEffectMtx; /* 0x2FC */
    Mtx34 magicMtx;       /* 0x32C */
    Mtx34 magic2Mtx;      /* 0x35C */
    Mtx34 barrierMtx[2];  /* 0x38C */
};
void RaceMonster_GetFrontMatrix(FxMonster *self, Mtx34 *out, f32 angle);
void Racer_GetEffectCenterMtx(FxRacer *self, Mtx34 *out, f32 angle);
void RacerEffect_Update(void *self, VEC3 pos, s32 isLocal, s32 soundOn);
s32 RacerEffect_IsEnd(void *self);
void RacerEffect_Stop(void *self);
void CRaceCardMotion_Update(CardMotion *self, VEC3 pos, s32 isLocal, s32 soundOn);
s32 CRaceCardMotion_IsFinished(CardMotion *self);
void CRaceCardMotion_Stop(CardMotion *self);
VEC3 RaceMonster_GetCenterPosition(FxMonster *self);
VEC3 Racer_GetEffectCenterPos(FxRacer *self);
void RaceMonster_GetMtx(Mtx34 *out, FxMonster *self);
VEC3 Mtx34_GetTrans(const Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, const VEC3 *trans);
void Mtx34_RotateY(Mtx34 *mtx, f32 angle);
void *Mtx34_dtor(Mtx34 *mtx, s16 inCharge);

static inline VEC3 GetPos(FxRacer *racer) { return racer->pos; }
static inline VEC3 GetMonsterOffset(FxRacer *racer) { return racer->monsterOffset; }
static inline VEC3 GetMonsterPos(FxMonster *monster) { return monster->pos; }
static inline VEC3 GetSummonPos(FxMonster *monster) { return monster->summonPos; }

/* moves the running card effects along with the racer or the monster */
void RacerDuel_UpdateEffectModelMtx(FxDuel *self) {
    Mtx34 monsterMtx;
    s32 soundOn = 0;
    if (self->raceManager->soundEnabled & self->racer->soundEnabled) {
        soundOn = 1;
    }
    s32 isLocal = self->racer->inTunnel;

    if (self->modelEffectActive) {
        if (self->modelEffectOnMonster) {
            RaceMonster_GetFrontMatrix(self->monster, &self->modelEffectMtx, self->modelEffectAngle);
        } else {
            Racer_GetEffectCenterMtx(self->racer, &self->modelEffectMtx, self->modelEffectAngle);
        }
        VEC3 pos;
        pos = Mtx34_GetTrans(&self->modelEffectMtx);
        RacerEffect_Update(self->modelEffect, pos, isLocal, soundOn);
        if (RacerEffect_IsEnd(self->modelEffect)) {
            RacerEffect_Stop(self->modelEffect);
            self->modelEffectActive = 0;
        }
    }
    if (self->magicActive) {
        VEC3 pos = GetPos(self->racer);
        f32 angle = self->racer->angleY;
        if (self->magicEffects[0]->record->type == 25) {
            if (self->fieldMonster >= 0) {
                pos = GetMonsterPos(self->monster);
            } else {
                pos += GetSummonPos(self->monster);
            }
        } else if (self->magicOnMonster && self->fieldMonster >= 0) {
            RaceMonster_GetMtx(&monsterMtx, self->monster);
            pos = Mtx34_GetTrans(&monsterMtx);
            Mtx34_dtor(&monsterMtx, -1);
        }
        Mtx34_SetTrans(&self->magicMtx, &pos);
        Mtx34_RotateY(&self->magicMtx, angle);
        CRaceCardMotion_Update(self->magicEffects[0], pos, isLocal, soundOn);
        if (CRaceCardMotion_IsFinished(self->magicEffects[0])) {
            CRaceCardMotion_Stop(self->magicEffects[0]);
            self->magicActive = 0;
        }
    }
    if (self->magic2Active) {
        VEC3 pos;
        if (self->magic2OnMonster) {
            pos = RaceMonster_GetCenterPosition(self->monster);
        } else {
            pos = Racer_GetEffectCenterPos(self->racer);
        }
        f32 angle = self->racer->angleY;
        Mtx34_SetTrans(&self->magic2Mtx, &pos);
        Mtx34_RotateY(&self->magic2Mtx, angle);
        CRaceCardMotion_Update(self->magicEffects[1], pos, isLocal, soundOn);
        if (CRaceCardMotion_IsFinished(self->magicEffects[1])) {
            CRaceCardMotion_Stop(self->magicEffects[1]);
            self->magic2Active = 0;
        }
    }
    for (s32 i = 0; i < 2; i++) {
        if (self->barrierTypes[i]) {
            VEC3 pos = GetPos(self->racer);
            f32 angle = self->racer->angleY;
            if (self->barrierModels[i]->record->type == 25) {
                if (self->fieldMonster >= 0) {
                    pos = GetMonsterPos(self->monster);
                } else {
                    pos += GetMonsterOffset(self->racer);
                }
            }
            Mtx34_SetTrans(&self->barrierMtx[i], &pos);
            Mtx34_RotateY(&self->barrierMtx[i], angle);
            CRaceCardMotion_Update(self->barrierModels[i], pos, isLocal, soundOn);
        }
    }
}
}
#pragma cplusplus reset
