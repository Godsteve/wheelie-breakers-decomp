/* game/engine/race_racer_part5.c  0x8002997C-0x8002A058. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void CRaceAICtrl_SetAutoDrive(void *arg0, s8 arg1);
void CRaceAICtrl_SetTemporary(void *arg0, s8 arg1);
void Effect_AddToDraw(Effect *self);
void *Effect_dtor(Effect *effect, s16 inCharge);
void ModelGroup_SetAlpha(void *group, u8 alpha);
void RaceManager_OnPlayerDown(RaceManager *manager);
void RaceMonster_DrawEffects(void *arg0);
void RacerDuel_AddLifeNeg(RacerDuel *self, s16 arg1);
void RacerDuel_ApplyMagic(RacerDuel *self, Racer *source, s16 card);
void RacerDuel_CheckTraps(RacerDuel *self, s32 arg1, s32 arg2, s16 arg3);
M2C_UNK RacerDuel_DamageMonster(s32, s16);
void RacerDuel_Draw(RacerDuel *self);
M2C_UNK RacerDuel_OnAttackHit(s32);
M2C_UNK RacerDuel_PlayPendingCard(s32);
void RacerDuel_SetDownFlags(RacerDuel *duel);
void RacerDuel_ShowMessage(RacerDuel *self, s32 arg1);
M2C_UNK RacerDuel_TriggerMonsterEffect(s32, s16, s16, s16);
M2C_UNK RacerDuel_TriggerMonsterEffectEx(s32, s16, s16, s16, s16);
void RacerDuel_Update(RacerDuel *self, s32 arg1);
void RacerEffect_DrawEffects(void *arg0);
void Racer_AddLifeNeg(Racer *self, s16 arg1);
void Racer_ApplyMagic(Racer *self, Racer *source, s16 card);
void Racer_CheckTraps(Racer *self, s16 arg1, s16 arg2, s16 arg3);
void Racer_ClearFlags(Racer *self, s32 arg1);
void Racer_DamageMonster(void *arg0, s16 arg1);
void Racer_DamageWithMessage(Racer *self, s16 arg1);
void Racer_DrawEffects(Racer *self);
s32 Racer_GetFlags(Racer *self);
s32 Racer_IsAutoDrive(Racer *self);
void Racer_Lock(Racer *self);
void Racer_OnAttackHit(void *arg0);
void Racer_PlayPendingCard(void *arg0);
void Racer_SetAutoDrive(Racer *self, s32 arg1);
void Racer_SetControlEnabled(Racer *self, s32 arg1);
void Racer_SetFlags(Racer *self, s32 arg1);
void Racer_SetTemporaryAI(Racer *self, s32 arg1);
void Racer_SetTireEffect(Racer *self, s32 slot, s32 type);
void Racer_StartDown(Racer *self, s32 silent);
void Racer_StartEngineSound(Racer *self);
void Racer_TriggerMonsterEffect(void *arg0, s16 arg1, s16 arg2, s16 arg3);
void Racer_TriggerMonsterEffectEx(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void Racer_Unlock(Racer *self);
void Racer_UpdateDuel(Racer *self);
void Racer_UpdateFadeAlpha(Racer *self);
void SoundManager_Play3D(void *manager, s32 soundId, Vec3f *pos, s32 *handle, s32 paramA, s32 paramB, s32 paramC, f32 volume, f32 pitch);
void SoundManager_SetEngineSound(s32 arg0, s32 arg1, s32 arg2, void *arg3, s32 arg4, f32 farg0, f32 farg1);
void SoundManager_SetFxSend(void *manager, s32 *handle, s32 enable);
void SoundManager_Stop(void *manager, s32 *handle, s32 fadeFrames);
extern s32 gSoundManager;
extern const f32 lbl_803B2FA8;

/* 8002997C size 0x80 likely: model alpha near the camera | live: ran only where expected */
/* Makes the second bike model of a retiring racer more and more transparent. It runs in retire step 2, whose timer counts
 * down from 180 frames. */
void Racer_UpdateFadeAlpha(Racer *self) {
    if (self->retireState == 2 && self->retireTimer >= 0) {
        s32 alpha = (255.0f * (self->retireTimer / 180.0f));

        if (self->effect3C != NULL) {
            ModelGroup_SetAlpha(self->effect3C, alpha);
        }
    }
}

/* 800299FC size 0x130 proven: draws rider, bike and shadow models */
typedef struct BikeParam { u8 unk0[0x38]; s16 wheelType; } BikeParam;
typedef struct RacerTail { u8 unk0[0x5C4]; s32 delay; u8 delayDone; } RacerTail;
void ModelGroup_Draw(void *group, SceneLayer *layer, Mtx34f *mtx);
void fn_80032E8C(RacerDuel *duel);
void RaceMonster_SetupDraw(void *monster, SceneLayer *layer, SceneLayer *effectLayer, SceneLayer *layer3);
void Model_DrawMtx(Model *model, SceneLayer *layer, Mtx34f *mtx, Vec3f *scale);
void RacerEffect_DrawModel(void *effect, SceneLayer *layer);

/* Adds the racer to the scene layers: bike and rider models, monster, shadows and the model effect. Effects
 * made of particles are added in Racer_DrawEffects. */
void Racer_Draw(Racer *self, SceneLayer *layer, SceneLayer *effectLayer, SceneLayer *layer3) {
    s32 count;
    s32 i;

    /* Flag 0x10000000: the racer is not drawn at all. */
    if (self->flags & 0x10000000) {
        return;
    }
    ModelGroup_Draw(self->effect74, layer, &self->mtx3FC);
    /* Flag 0x20000000: the bike (effect38, effect3C) and the monster are hidden; the rider (effect74) is still drawn. */
    if (!(self->flags & 0x20000000)) {
        ModelGroup_Draw(self->effect38, layer, &self->mtx3CC);
        if (self->effect3C != NULL) {
            ModelGroup_Draw(self->effect3C, effectLayer, &self->mtx3CC);
        }
    }
    if (!(self->flags & 0x20000000)) {
        fn_80032E8C(self->duel);
        RaceMonster_SetupDraw(self->monster, layer, effectLayer, layer3);
        /* The shadow is made of five models for wheel type 2 and of three for the others. */
        count = 3;
        if (((BikeParam *)self->bikeParam)->wheelType == 2) {
            count = 5;
        }
        for (i = 0; i < count; i++) {
            Model_DrawMtx(self->models178[i], effectLayer, &self->mtx18C[i], NULL);
        }
    }
    if (self->modelEffectOn) {
        RacerEffect_DrawModel(self->modelEffect, effectLayer);
    }
    /* A countdown of drawn frames; when it ends, delayDone is set. */
    if (((RacerTail *)self)->delay > 0) {
        if (--((RacerTail *)self)->delay == 0) {
            ((RacerTail *)self)->delayDone = 1;
        }
    }
}

/* 80029B2C size 0xB8 proven: adds its effects to the draw list */
/* Puts the effects of the racer into the draw list: tyre effects, boost flames, the model effect, card effects
 * and monster effects. */
void Racer_DrawEffects(Racer *self) {
    Effect *tireEffect;
    Effect *boostEffect;
    Racer *tireWalk;
    Racer *boostWalk;
    s32 i;
    s32 j;

    i = 0;
    /* The pointer moves on by 4 bytes per round, so [0] is always the next of the three tyre effects. */
    tireWalk = self;
    do {
        tireEffect = tireWalk->tireEffects[0];
        if (tireEffect != NULL) {
            Effect_AddToDraw(tireEffect);
        }
        i += 1;
        tireWalk = (Racer *)((s8 *)tireWalk + 4);
    } while (i < 3);
    /* Flag 0x10000 = boost is on: draw its seven effects the same way. */
    if (self->flags & 0x10000) {
        boostWalk = self;
        j = 0;
        do {
            boostEffect = boostWalk->effects29C[0];
            if (boostEffect != NULL) {
                Effect_AddToDraw(boostEffect);
            }
            j += 1;
            boostWalk = (Racer *)((s8 *)boostWalk + 4);
        } while (j < 7);
    }
    if ((s32) self->modelEffectOn != 0) {
        RacerEffect_DrawEffects(self->modelEffect);
    }
    RacerDuel_Draw(self->duel);
    RaceMonster_DrawEffects(self->monster);
}

/* 80029BE4 size 0x24 tested: sets the no-control flag before the start | live: Lock: brake, speed 0, IsControllable 0; Unlock: drives again, 1 */
void Racer_Lock(Racer *self) {
    self->flags |= 1;
    M2C_FIELD(self->engine, s8 *, 0x6D) = 1;
    self->brake = 1.0f;
}

/* 80029C08 size 0x4C proven: starts engine sound handle */
void Racer_StartEngineSound(Racer *self) {
    s16 temp_r5;

    self->engineSoundState = 2;
    self->engineVolume = 0.0f;
    self->enginePitch = 1.0f;
    temp_r5 = M2C_FIELD(self->bikeParam, s16 *, 0x3A);
    SoundManager_SetEngineSound(gSoundManager, self->index, ((temp_r5 * 4) - temp_r5) + 0x3C8, &self->pos, self->inTunnel != 0, 0.0f, 1.0f);
}

/* 80029C54 size 0x1C tested: clears the no-control flag at the start signal | live: Lock: brake, speed 0, IsControllable 0; Unlock: drives again, 1 */
void Racer_Unlock(Racer *self) {
    self->flags &= 0xFFFFFFFE;
    M2C_FIELD(self->engine, s8 *, 0x6D) = 0;
}

/* 80029C70 size 0xB8 proven: makes the AI controller active */
void Racer_SetAutoDrive(Racer *self, s32 arg1) {
    u32 temp_r4;

    if (arg1 != 0) {
        temp_r4 = self->flags;
        if (!(temp_r4 & 2)) {
            self->flags = temp_r4 | 0x102;
            if ((s32) self->isHuman != 0) {
                CRaceAICtrl_SetAutoDrive(self->aiCtrl, 1);
                self->controller = self->aiCtrl;
                return;
            }
            CRaceAICtrl_SetAutoDrive(self->playerCtrl, 1);
        }
    } else {
        self->flags &= ~0x102;
        if ((s32) self->isHuman != 0) {
            CRaceAICtrl_SetAutoDrive(self->aiCtrl, 0);
            self->controller = self->playerCtrl;
            return;
        }
        CRaceAICtrl_SetAutoDrive(self->playerCtrl, 0);
    }
}

/* 80029D28 size 0xC likely: tests the matching flag | live: ran only where expected */
s32 Racer_IsAutoDrive(Racer *self) {
    return ((u32) self->flags >> 1U) & 1;
}

/* 80029D34 size 0x8C proven: swaps 0 between player and AI controller, flag 0x400000 */
void Racer_SetTemporaryAI(Racer *self, s32 arg1) {
    if ((s32) self->isHuman != 0) {
        if (arg1 != 0) {
            CRaceAICtrl_SetTemporary(self->aiCtrl, 1);
            self->controller = self->aiCtrl;
            self->flags |= 0x400000;
            return;
        }
        CRaceAICtrl_SetTemporary(self->aiCtrl, 0);
        if (!(self->flags & 2)) {
            self->controller = self->playerCtrl;
        }
        self->flags &= 0xFFBFFFFF;
    }
}

/* 80029DC0 size 0x180 tested: called when life points reach zero, sets flag 4 | live: racer stops for 300 frames with smoke, flags 104, then goes on */
#define gSoundManager (*(void * *)&gSoundManager)
/* Knocks the racer down. It sets the down flags and a timer of 300 frames. With silent set, the effect, the
 * sound and the message to the race manager are left out. */
void Racer_StartDown(Racer *self, s32 silent) {
    /* Set the down flags and end looking back (0x1000). */
    self->flags |= 0x104;
    self->flags &= ~0x1000;
    self->downTimer = 300;
    self->downCount = 0;
    RacerDuel_SetDownFlags(self->duel);
    if (silent) {
        return;
    }
    /* End tyre effect 0 with its sound. The time is set to 40 just before the test for 30, so the test is always true. */
    if (self->tireEffectType[0] != 0) {
        self->tireEffectTime[0] = 40;
        if (self->tireEffectTime[0] > 30) {
            if (self->tireEffectType[0] == 2) {
                SoundManager_Stop(gSoundManager, &self->soundSkid, 5);
                self->soundSkid = 0;
            } else if (self->tireEffectType[0] == 3) {
                SoundManager_Stop(gSoundManager, &self->sound55C, 5);
                self->sound55C = 0;
            }
            if (self->tireEffects[0] != NULL) {
                Effect_dtor(self->tireEffects[0], 1);
                self->tireEffects[0] = NULL;
            }
            self->tireEffectType[0] = 0;
        }
    }
    /* Start smoke (type 1) as tyre effect 0. */
    Racer_SetTireEffect(self, 0, 1);
    if (self->raceManager->soundEnabled && self->soundEnabled) {
        /* Sound of the fall; in a tunnel it gets reverb. */
        SoundManager_Play3D(gSoundManager, 0x419, &self->pos, &self->sound550, 0, 0, 0, lbl_803B2FA8, 1.0f);
        if (self->inTunnel) {
            SoundManager_SetFxSend(gSoundManager, &self->sound550, 1);
        } else {
            SoundManager_SetFxSend(gSoundManager, &self->sound550, 0);
        }
    }
    if (self->isHuman) {
        RaceManager_OnPlayerDown(self->raceManager);
    }
}
#undef gSoundManager

/* 80029F40 size 0x28 tested: flag 0x40000000 skips control in Racer_Update | live: 0: input frozen, 1: control returns */
void Racer_SetControlEnabled(Racer *self, s32 arg1) {
    if (arg1 == 0) {
        self->flags |= 0x40000000;
        return;
    }
    self->flags &= 0xBFFFFFFF;
}

/* 80029F68 size 0x10 proven: ors into 508 */
void Racer_SetFlags(Racer *self, s32 arg1) {
    self->flags |= arg1;
}

/* 80029F78 size 0x10 proven: clears bits in 508 */
void Racer_ClearFlags(Racer *self, s32 arg1) {
    self->flags &= ~arg1;
}

/* 80029F88 size 0x8 proven: returns 508 */
s32 Racer_GetFlags(Racer *self) {
    return (s32) self->flags;
}

/* 80029F90 size 0x8 proven: forwards to RacerDuel */
void Racer_PlayPendingCard(void *arg0) {
    RacerDuel_PlayPendingCard(M2C_FIELD(arg0, s32 *, 0x10));
}

/* 80029F98 size 0x14 proven: forwards to RacerDuel_Update */
void Racer_UpdateDuel(Racer *self) {
    RacerDuel_Update(self->duel, (s32) self->raceManager->hud);
}

/* 80029FAC size 0x8 proven: forwards to RacerDuel */
void Racer_OnAttackHit(void *arg0) {
    RacerDuel_OnAttackHit(M2C_FIELD(arg0, s32 *, 0x10));
}

/* 80029FB4 size 0xC proven: forwards to RacerDuel */
/* Lets a magic card of another racer act on this one. It only passes the call on to the card game part. */
void Racer_ApplyMagic(Racer *self, Racer *source, s16 card) {
    RacerDuel_ApplyMagic(self->duel, source, card);
}

/* 80029FC0 size 0x14 proven: forwards to RacerDuel */
void Racer_CheckTraps(Racer *self, s16 arg1, s16 arg2, s16 arg3) {
    RacerDuel_CheckTraps(self->duel, (s32) arg1, (s32) arg2, arg3);
}

/* 80029FD4 size 0x14 likely: forwards to 8003526C | live: ran only where expected */
void Racer_TriggerMonsterEffect(void *arg0, s16 arg1, s16 arg2, s16 arg3) {
    RacerDuel_TriggerMonsterEffect(M2C_FIELD(arg0, s32 *, 0x10), arg1, arg2, arg3);
}

/* 80029FE8 size 0x18 likely: forwards to 80035294 | live: ran only where expected */
void Racer_TriggerMonsterEffectEx(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    RacerDuel_TriggerMonsterEffectEx(M2C_FIELD(arg0, s32 *, 0x10), arg1, arg2, arg3, arg4);
}

/* 8002A000 size 0xC proven: forwards to RacerDuel */
void Racer_AddLifeNeg(Racer *self, s16 arg1) {
    RacerDuel_AddLifeNeg(self->duel, arg1);
}

/* 8002A00C size 0xC proven: forwards to RacerDuel */
void Racer_DamageMonster(void *arg0, s16 arg1) {
    RacerDuel_DamageMonster(M2C_FIELD(arg0, s32 *, 0x10), arg1);
}

/* 8002A018 size 0x40 tested: damage plus HUD message 4 | live: life points minus the damage and the LP dial is shown */
void Racer_DamageWithMessage(Racer *self, s16 arg1) {
    RacerDuel_AddLifeNeg(self->duel, arg1);
    RacerDuel_ShowMessage(self->duel, 4);
}
