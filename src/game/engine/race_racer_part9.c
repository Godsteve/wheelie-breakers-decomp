/* game/engine/race_racer_part9.c  0x8002A5D8-0x8002B0C8. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void BikeEngine_SetAccelLevel(void *arg0, s32 arg1);
void BikeEngine_SetSpeedLevel(void *arg0, s32 arg1);
void BikeWheel_SetHandlingLevel(void *arg0, s32 arg1);
M2C_UNK CRacePlayerCtrl_SetReplay(s32);
s32 RaceMonster_IsSynchro(void *arg0);
void RaceMonster_Summon(void *monster, s32 card, Vec3f *pos);
void RacerDuel_AddDCounter(RacerDuel *self, s32 arg1, s32 arg2);
void RacerDuel_AddLog(RacerDuel *duel, s32 card, s16 source, s32 type);
void RacerDuel_ClearLapUsedCards(RacerDuel *duel);
M2C_UNK RacerDuel_DestroyRandomTrap(s32);
M2C_UNK RacerDuel_DiscardRandomHand(s32);
M2C_UNK RacerDuel_DrawCard(s32);
s16 RacerDuel_GetPendingMagicType(RacerDuel *self);
void RacerDuel_HideMessage(RacerDuel *duel, s32 message);
void RacerDuel_ReturnMonsterToDeck(RacerDuel *self);
s32 RacerDuel_SearchDeck(RacerDuel *self, s32 arg1, s32 arg2);
void RacerDuel_SetLifeBonus(RacerDuel *self, s16 arg1);
void RacerDuel_ShowMessage(RacerDuel *duel, s32 message);
void Racer_AddAccelLevel(Racer *self, s32 arg1);
void Racer_AddDCounter(Racer *self, s16 arg1, s16 arg2);
void Racer_AddDuelLog(Racer *self, s32 card, s16 source, s32 type);
void Racer_AddHandlingLevel(Racer *self, s32 amount);
void Racer_AddSpeedLevel(Racer *self, s32 arg1);
void Racer_DestroyRandomTrap(void *arg0);
void Racer_DiscardRandomHand(void *arg0);
void Racer_DrawCard(void *arg0);
s32 Racer_GetDuel(Racer *self);
s16 Racer_GetFieldMonster(Racer *self);
void Racer_GetPendingMagicType(Racer *self);
s32 Racer_GetRank(Racer *self);
s32 Racer_GetSpeedLevel(Racer *self);
void Racer_IsMonsterSynchro(Racer *self);
void Racer_ReturnMonsterToDeck(Racer *self);
void Racer_SearchDeck(Racer *self, s32 arg1, s16 arg2);
void Racer_SetAccelLevel(Racer *self, s32 arg1);
void Racer_SetFinalLap(Racer *self);
void Racer_SetHandlingLevel(Racer *self, s32 level);
void Racer_SetInput(Racer *self, void *arg1);
void Racer_SetLap(Racer *self, s32 lap);
void Racer_SetLifeBonus(Racer *self, s16 arg1);
void Racer_SetRank(Racer *self, s32 arg1);
void Racer_SetReplay(void *arg0);
void Racer_SetSpeedLevel(Racer *self, s32 arg1);
void Racer_SetWrongWay(Racer *self, s32 wrongWay);
void Racer_StartSpin(Racer *self);
void Racer_SummonMonster(Racer *self, s32 card);
void Racer_ToggleBackward(Racer *self, s8 direction);
void SoundManager_Play3D(void *manager, s32 soundId, Vec3f *pos, s32 *handle, s32 paramA, s32 paramB, s32 paramC, f32 volume, f32 pitch);
void SoundManager_SetFxSend(void *manager, s32 *handle, s32 enable);
extern void *gSoundManager;
extern const f32 lbl_803B2FA8;

/* 8002A5D8 size 0x48 proven: writes accel, brake, steer and reverse */
void Racer_SetInput(Racer *self, void *arg1) {
    self->accel = M2C_FIELD(arg1, f32 *, 0);
    self->brake = M2C_FIELD(arg1, f32 *, 4);
    self->steer = M2C_FIELD(arg1, f32 *, 8);
    self->reverse = M2C_FIELD(arg1, u8 *, 0xC);
    if (self->flags & 1) {
        self->brake = 1.0f;
        self->steer = 0.0f;
        self->reverse = 0;
    }
}

/* 8002A620 size 0x10C tested: flips flag 0x20000 (half turn), sound 0x420 and HUD message | live: the bike turns by 180 degrees, second call back */
/* Turns the bike around to drive backward or forward again. The half turn takes 30 frames. Nothing happens
 * while flag 1 is set or a turn is still running. */
void Racer_ToggleBackward(Racer *self, s8 direction) {
    if (!(self->flags & 1) && self->turnTimer == 0) {
        /* Flag 0x20000 = driving backward; message 8 is switched on and off with it, but has no notice on the display. */
        if (self->flags & 0x20000) {
            self->flags &= ~0x20000;
            RacerDuel_HideMessage(self->duel, 8);
        } else {
            self->flags |= 0x20000;
            RacerDuel_ShowMessage(self->duel, 8);
        }
        /* unk510 keeps the side of the turn. */
        self->unk510[0] = direction;
        self->turnTimer = 30;
        if (self->raceManager->soundEnabled && self->sound558 == 0 && self->soundEnabled) {
            /* Sound of the turn; in a tunnel it gets reverb. */
            SoundManager_Play3D(gSoundManager, 0x420, &self->pos, &self->sound558, 0, 0, 0, lbl_803B2FA8, 1.0f);
            if (self->inTunnel) {
                SoundManager_SetFxSend(gSoundManager, &self->sound558, 1);
            } else {
                SoundManager_SetFxSend(gSoundManager, &self->sound558, 0);
            }
        }
    }
}

/* 8002A72C size 0x10 proven: passes monster data and own position to the Monster object */
/* Summons the monster of this card number at the monster place of the bike (node MNS_POS). */
void Racer_SummonMonster(Racer *self, s32 card) {
    RaceMonster_Summon(self->monster, card, &self->monsterPos);
}

/* 8002A73C size 0xC proven: RacerDuel fieldMonster */
s16 Racer_GetFieldMonster(Racer *self) {
    return self->duel->fieldMonster;
}

/* 8002A748 size 0x8 guess: forwards to Monster 8006E864 | live: ran only where expected */
void Racer_IsMonsterSynchro(Racer *self) {
    RaceMonster_IsSynchro(self->monster);
}

/* 8002A750 size 0x8 proven: forwards to RacerDuel */
void Racer_DrawCard(void *arg0) {
    RacerDuel_DrawCard(M2C_FIELD(arg0, s32 *, 0x10));
}

/* 8002A758 size 0xC proven: forwards to RacerDuel */
void Racer_SearchDeck(Racer *self, s32 arg1, s16 arg2) {
    RacerDuel_SearchDeck(self->duel, arg1, (s32) arg2);
}

/* 8002A764 size 0x18 tested: live test: Live: calling it with 1 and 0 on the human racer sets and clears the replay flag at +C of CRacePlayerCtrl. That flag makes the player control read recorded input. Its C draft misses the sec */
void Racer_SetReplay(void *arg0) {
    if ((s32) M2C_FIELD(arg0, u8 *, 0x30) != 0) {
        CRacePlayerCtrl_SetReplay(M2C_FIELD(arg0, s32 *, 4));
    }
}

/* 8002A77C size 0x3B4 proven: fills an index list for target types 0-8 */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
Racer *RaceManager_GetRacer(RaceManager *self, s32 index);
Racer *RaceManager_GetRacerByRank(RaceManager *self, s32 rank);
s32 RacerDuel_CanBeTargeted(RacerDuel *self);

static inline s32 CanBeTargeted(Racer *racer) {
    if (racer->flags & 0x100) {
        return 0;
    }
    return RacerDuel_CanBeTargeted(racer->duel);
}

/* fills targets with the indices of the racers that a card affects, unused entries with -1 */
void Racer_CollectTargets(Racer *self, s16 targets[8], u32 range) {
    s32 count = 0;
    s32 racerCount;
    s32 i;
    Racer *racer;

    switch (range) {
    case 0:
        targets[count++] = self->index;
        break;
    case 1:
        racerCount = self->raceManager->racerCount;
        for (i = 0; i < racerCount; i++) {
            racer = RaceManager_GetRacer(self->raceManager, i);
            if (CanBeTargeted(racer)) {
                targets[count++] = racer->index;
            }
        }
        break;
    case 2:
        for (i = self->rank - 1; i >= 0; i--) {
            racer = RaceManager_GetRacerByRank(self->raceManager, i);
            if (racer != NULL && CanBeTargeted(racer)) {
                targets[count++] = racer->index;
            }
        }
        break;
    case 3:
        for (i = self->rank - 1; i >= 0; i--) {
            racer = RaceManager_GetRacerByRank(self->raceManager, i);
            if (racer != NULL && CanBeTargeted(racer)) {
                targets[count++] = racer->index;
                break;
            }
        }
        break;
    case 4:
        racerCount = self->raceManager->racerCount;
        for (i = self->rank + 1; i < racerCount; i++) {
            racer = RaceManager_GetRacerByRank(self->raceManager, i);
            if (racer != NULL && CanBeTargeted(racer)) {
                targets[count++] = racer->index;
                break;
            }
        }
        break;
    case 5:
        racerCount = self->raceManager->racerCount;
        for (i = 0; i < racerCount; i++) {
            racer = RaceManager_GetRacer(self->raceManager, i);
            if (CanBeTargeted(racer)) {
                if ((s16)racer->index != self->index) {
                    targets[count++] = racer->index;
                }
            }
        }
        break;
    case 6:
        for (i = self->rank - 1; i >= 0; i--) {
            racer = RaceManager_GetRacerByRank(self->raceManager, i);
            if (racer != NULL && CanBeTargeted(racer)) {
                targets[count++] = racer->index;
                if (count >= 2) {
                    break;
                }
            }
        }
        break;
    case 7:
        targets[count++] = self->index;
        break;
    case 8:
        racer = RaceManager_GetRacerByRank(self->raceManager, 0);
        if (racer != NULL && CanBeTargeted(racer)) {
            targets[count++] = racer->index;
        }
        break;
    }
    for (; count < 8; count++) {
        targets[count] = -1;
    }
}
#pragma pop

/* 8002AB30 size 0x40 proven: 504, sets rank up/down flags 0x20/0x10 */
void Racer_SetRank(Racer *self, s32 arg1) {
    s32 temp_r0;
    u32 temp_r5;

    if (arg1 <= 8) {
        temp_r5 = self->flags;
        if (!(temp_r5 & 2)) {
            temp_r0 = self->rank;
            if (temp_r0 > arg1) {
                self->flags = temp_r5 | 0x10;
            } else if (temp_r0 < arg1) {
                self->flags = temp_r5 | 0x20;
            }
        }
        self->rank = arg1;
    }
}

/* 8002AB70 size 0x8 proven: field 504 */
s32 Racer_GetRank(Racer *self) {
    return self->rank;
}

/* 8002AB78 size 0x2C proven: 512, best 514, clears once-per-lap cards */
/* Sets the current lap and remembers the place the racer had at that moment. */
void Racer_SetLap(Racer *self, s32 lap) {
    self->lap = lap;
    self->rankAtLap = self->rank;
    /* A lap reached for the first time: cards that work once per lap may be used again. */
    if (self->lap > self->maxLap) {
        self->maxLap = self->lap;
        RacerDuel_ClearLapUsedCards(self->duel);
    }
}

/* 8002ABA4 size 0x10 tested: flag 0x1000000 when the lap equals the last lap | live: lap value and 0 to 1 in the last lap / after the call */
void Racer_SetFinalLap(Racer *self) {
    self->flags |= 0x01000000;
}

/* 8002ABB4 size 0x64 tested: flag 0x80 and HUD message 3 | live: flag 80 set and cleared by the game */
/* Shows or hides the "wrong way" message. Flag 0x80 remembers that it is on. */
void Racer_SetWrongWay(Racer *self, s32 wrongWay) {
    /* Not for racers that have finished (flag 2). */
    if (wrongWay && !(self->flags & 2)) {
        RacerDuel *duel = self->duel;
        s32 life = duel->lifePoints;

        /* Show it only once, and only while life points are left. */
        if (!(self->flags & 0x80) && life > 0) {
            self->flags |= 0x80;
            RacerDuel_ShowMessage(duel, 3);
        }
    } else if (self->flags & 0x80) {
        self->flags &= ~0x80;
        RacerDuel_HideMessage(self->duel, 3);
    }
}

/* 8002AC18 size 0xC proven: 4F4 and engine max speed */
void Racer_SetSpeedLevel(Racer *self, s32 arg1) {
    self->speedLevel = arg1;
    BikeEngine_SetSpeedLevel(self->engine, arg1);
}

/* 8002AC24 size 0xC proven: 4F8 and engine power */
void Racer_SetAccelLevel(Racer *self, s32 arg1) {
    self->accelLevel = arg1;
    BikeEngine_SetAccelLevel(self->engine, arg1);
}

/* 8002AC30 size 0x60 proven: 4FC and wheel grip */
/* Sets the handling level of the racer and passes it on to both wheels. */
void Racer_SetHandlingLevel(Racer *self, s32 level) {
    Racer *walk;
    s32 i;

    i = 0;
    /* The pointer moves on by 4 bytes per round, so wheels[0] is first one wheel and then the other. */
    walk = self;
    self->handlingLevel = level;
    do {
        BikeWheel_SetHandlingLevel(walk->wheels[0], self->handlingLevel);
        i += 1;
        walk = (Racer *)((s8 *)walk + 4);
    } while (i < 2);
}

/* 8002AC90 size 0x14 proven: 4F4 += value */
void Racer_AddSpeedLevel(Racer *self, s32 arg1) {
    s32 temp_r4;

    temp_r4 = self->speedLevel + arg1;
    self->speedLevel = temp_r4;
    BikeEngine_SetSpeedLevel(self->engine, temp_r4);
}

/* 8002ACA4 size 0x14 proven: 4F8 += value */
void Racer_AddAccelLevel(Racer *self, s32 arg1) {
    s32 temp_r4;

    temp_r4 = self->accelLevel + arg1;
    self->accelLevel = temp_r4;
    BikeEngine_SetAccelLevel(self->engine, temp_r4);
}

/* 8002ACB8 size 0x68 proven: 4FC += value */
/* Raises or lowers the handling level and passes the new level on to both wheels. */
void Racer_AddHandlingLevel(Racer *self, s32 amount) {
    Racer *walk;
    s32 i;

    i = 0;
    /* The pointer moves on by 4 bytes per round, so wheels[0] is first one wheel and then the other. */
    walk = self;
    self->handlingLevel += amount;
    do {
        BikeWheel_SetHandlingLevel(walk->wheels[0], self->handlingLevel);
        i += 1;
        walk = (Racer *)((s8 *)walk + 4);
    } while (i < 2);
}

/* 8002AD20 size 0xC tested: live test: Live: 1500 arrives at duel+12C. The duel code sets lifePoints = unk12C + 4000, so it is extra starting life. Use RacerDuel_SetLifeBonus for the function it forwards to. | was Racer_SetDuelU */
void Racer_SetLifeBonus(Racer *self, s16 arg1) {
    RacerDuel_SetLifeBonus(self->duel, arg1);
}

/* 8002AD2C size 0x8 proven: field 4F4 */
s32 Racer_GetSpeedLevel(Racer *self) {
    return self->speedLevel;
}

/* 8002AD34 size 0x8 proven: field 10 */
s32 Racer_GetDuel(Racer *self) {
    return (s32) self->duel;
}

/* 8002AD3C size 0x8 likely: forwards to RacerDuel | live: ran only where expected */
void Racer_GetPendingMagicType(Racer *self) {
    RacerDuel_GetPendingMagicType(self->duel);
}

/* 8002AD44 size 0xC tested: forwards to RacerDuel_AddLog | live: with the notice hud on, the source racer's face slides in */
/* Adds a card that hit this racer to the list of notices. It only passes the call on to the card game part. */
void Racer_AddDuelLog(Racer *self, s32 card, s16 source, s32 type) {
    RacerDuel_AddLog(self->duel, card, source, type);
}

/* 8002AD50 size 0x8 proven: forwards to RacerDuel */
void Racer_DiscardRandomHand(void *arg0) {
    RacerDuel_DiscardRandomHand(M2C_FIELD(arg0, s32 *, 0x10));
}

/* 8002AD58 size 0x8 proven: forwards to RacerDuel */
void Racer_DestroyRandomTrap(void *arg0) {
    RacerDuel_DestroyRandomTrap(M2C_FIELD(arg0, s32 *, 0x10));
}

/* 8002AD60 size 0x10 proven: forwards to RacerDuel */
void Racer_AddDCounter(Racer *self, s16 arg1, s16 arg2) {
    RacerDuel_AddDCounter(self->duel, (s32) arg1, (s32) arg2);
}

/* 8002AD70 size 0x32C proven: flag 0x10000, sound 0x3C5 and boost effect */
typedef struct BoostBikeParam { u8 unk0[0x40]; s32 thrusterCount; } BoostBikeParam;
typedef struct BoostBody { u8 unk0[0xA8]; f32 maxSpeed; } BoostBody;
typedef struct BoostRacer {
    u8 unk0[0x24];
    struct { u8 unk0[0x418]; u8 soundOn; } *raceManager; /* 0x024 */
    void *resource; /* 0x028 */
    u8 unk2C[0x270];
    Effect *boostEffects[7]; /* 0x29C */
    u8 unk2B8[0x174];
    Vec3f pos; /* 0x42C */
    u8 unk438[0x94];
    BoostBikeParam *bikeParam; /* 0x4CC */
    BoostBody *rigidBody; /* 0x4D0 */
    u8 unk4D4[0x34];
    u32 flags; /* 0x508, 0x10000: boost running */
    u8 unk50C[0xE];
    s8 boostCount[3]; /* 0x51A, one for each boost level */
    s8 boostTotal; /* 0x51D */
    u8 unk51E[0x2A];
    s32 soundBoost; /* 0x548 */
    u8 unk54C[0x14];
    u8 inTunnel; /* 0x560 */
    u8 unk561[0x7];
    u8 soundEnabled; /* 0x568 */
} BoostRacer;
extern void *gSoundManager;
extern EffectManager *g_effectManager;
extern const f32 lbl_803B2FA8; /* default volume 1.0 */
extern const f32 lbl_80244530[3]; /* top speed of the three boost levels */
void SoundManager_Play3D(void *manager, s32 soundId, Vec3f *pos, s32 *handle, s32 front, s32 speaker, s32 player, f32 volume, f32 pitch);
void SoundManager_SetFxSend(void *manager, s32 *handle, s32 on);
void SoundManager_Stop(void *manager, s32 *handle, s32 fadeFrames);
void *Effect_dtor(Effect *effect, s16 inCharge);
void Effect_SetLoop(Effect *effect, s32 paused);
void *RaceResource_GetCommonEffectHandle(void *self, s32 cardNo);
Effect *EffectManager_CreateEffect(EffectManager *self, void *handle);

/* Starts or ends a boost. level (0 to 2) selects the top speed. Several boosts can run at once, so they are
 * counted; the effects stop when the last one ends. */
void Racer_SetBoost(BoostRacer *self, s32 on, s32 level) {
    s32 i;

    if (on) {
        if (self->raceManager->soundOn && self->soundEnabled) {
            /* Boost sound; in a tunnel it gets reverb. */
            SoundManager_Play3D(gSoundManager, 0x3C5, &self->pos, &self->soundBoost, 0, 0, 0, lbl_803B2FA8, 1.0f);
            if (self->inTunnel) {
                SoundManager_SetFxSend(gSoundManager, &self->soundBoost, 1);
            } else {
                SoundManager_SetFxSend(gSoundManager, &self->soundBoost, 0);
            }
        }
        /* Flag 0x10000 = boost is on. Make the flames only for the first one. */
        if (!(self->flags & 0x10000)) {
            self->flags |= 0x10000;
            for (i = 0; i < 7; i++) {
                if (self->boostEffects[i] != NULL) {
                    Effect_dtor(self->boostEffects[i], 1);
                    self->boostEffects[i] = NULL;
                }
            }
            /* The number of flames depends on the bike: 2, 7 or 1. */
            if (self->bikeParam->thrusterCount == 1) {
                void *handle = RaceResource_GetCommonEffectHandle(self->resource, 5);

                self->boostEffects[0] = EffectManager_CreateEffect(g_effectManager, handle);
                self->boostEffects[1] = EffectManager_CreateEffect(g_effectManager, handle);
                Effect_SetLoop(self->boostEffects[0], 1);
                Effect_SetLoop(self->boostEffects[1], 1);
            } else if (self->bikeParam->thrusterCount == 2) {
                void *handle = RaceResource_GetCommonEffectHandle(self->resource, 5);
                s32 j;

                for (j = 0; j < 7; j++) {
                    self->boostEffects[j] = EffectManager_CreateEffect(g_effectManager, handle);
                    Effect_SetLoop(self->boostEffects[j], 1);
                }
            } else {
                self->boostEffects[0] =
                    EffectManager_CreateEffect(g_effectManager, RaceResource_GetCommonEffectHandle(self->resource, 4));
                Effect_SetLoop(self->boostEffects[0], 1);
            }
        }
        /* Count this boost and raise the speed limit. */
        self->boostCount[level]++;
        self->boostTotal++;
        for (i = 0; i < 3; i++) {
            if (self->boostCount[i] > 0) {
                /* Speed limits in m/s: 83.3, 91.7 and 100, which is 300, 330 and 360 km/h. */
                self->rigidBody->maxSpeed = lbl_80244530[level];
            }
        }
    } else {
        s32 isActive;

        /* End of one boost. */
        self->boostCount[level]--;
        self->boostTotal--;
        /* It was the last one: stop the sound and remove the flames. */
        if (self->boostTotal <= 0) {
            self->flags &= ~0x10000;
            if (self->raceManager->soundOn) {
                SoundManager_Stop(gSoundManager, &self->soundBoost, 0);
            }
            for (i = 0; i < 7; i++) {
                if (self->boostEffects[i] != NULL) {
                    Effect_dtor(self->boostEffects[i], 1);
                    self->boostEffects[i] = NULL;
                }
            }
        }
        /* Set the speed limit again. While other boosts run, the limit of the level that just ended is used. */
        isActive = 0;
        for (i = 0; i < 3; i++) {
            if (self->boostCount[i] > 0) {
                self->rigidBody->maxSpeed = lbl_80244530[level];
                isActive = 1;
            }
        }
        /* No boost left: back to 300 km/h. */
        if (!isActive) {
            self->rigidBody->maxSpeed = lbl_80244530[0];
        }
    }
}

/* 8002B09C size 0x24 tested: starts the spin handled by UpdateSpin | live: yaw spins for 40 frames; with the update off the spin stands */
void Racer_StartSpin(Racer *self) {
    self->spinning = 1;
    self->spinTimer = 0x28;
    self->noAccelTimer = 0;
    self->speedLimit = -1.0f;
}

/* 8002B0C0 size 0x8 proven: forwards to RacerDuel */
void Racer_ReturnMonsterToDeck(Racer *self) {
    RacerDuel_ReturnMonsterToDeck(self->duel);
}
