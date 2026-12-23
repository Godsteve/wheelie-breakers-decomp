/* game/engine/race_racer_duel__80034850.c: RacerDuel_ApplyMagic. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 80034850 size 0x670 proven: looks up the magic card and runs its effects */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct CardRecord { u16 number; u16 kind; u16 index; } CardRecord;
typedef struct MagicRecord {
    u8 unk0[6];
    s16 targetMode;         /* 0x06 */
    s16 effectType[2];      /* 0x08 */
    s16 effectValue[2];     /* 0x0C */
    s16 effectValueKind[2]; /* 0x10 */
    s16 effectTarget[2];    /* 0x14 */
    s16 effectTime;         /* 0x18 */
} MagicRecord;
typedef struct DuelResource { u8 unk0[0x548]; void *monsterInfo; } DuelResource;
typedef struct CardMotion { u8 unk0[0x70]; u8 loop; u8 unk71[3]; f32 scale; } CardMotion;
typedef struct RaceMonsterView { u8 unk0[0x19C]; s16 defense; } RaceMonsterView;
typedef struct RacerView { u8 unk0[0x2D0]; f32 effectScale; } RacerView;
typedef struct MagicEffectState { u8 active; u8 onMonster; } MagicEffectState;
typedef struct DuelMagicView {
    u8 unk0[0x254];
    s16 currentMagic;       /* 0x254, -1 none */
    s16 unk256;
    s16 unk258;
    u8 applyingMagic;       /* 0x25A */
    u8 unk25B[0x2B];
    s16 magicHit;           /* 0x286, 1 life points hit, 2 monster hit */
    s16 monsterResult;      /* 0x288 */
    u8 unk28A[6];
    u8 muteVoice;           /* 0x290 */
    u8 unk291[0x5B];
    MagicEffectState modelEffectState;     /* 0x2EC */
    u8 unk2EE[6];
    MagicEffectState magicEffectState[2];  /* 0x2F4 */
} DuelMagicView;
extern void *gCardInfo;
extern s16 lbl_803B11B8;
extern s16 lbl_803B11BA;
extern s16 lbl_80244558[5];
CardRecord *CardInfo_GetCard(void *cardInfo, s16 card);
MagicRecord *CardInfo_GetMagic(void *cardInfo, u16 index);
Racer *RaceManager_GetRacer(RaceManager *manager, s32 index);
RacerDuel *Racer_GetDuel(Racer *racer);
void Racer_ResetTimer5A4(Racer *racer);
void Racer_CheckTraps(Racer *racer, s32 trigger, s32 value, s32 racerNo);
s32 RacerDuel_CalcEffectValue(RacerDuel *self, s32 value, s32 kind, s32 target, s32 source);
void RacerDuel_CheckTraps(RacerDuel *self, s32 trigger, s32 value, s32 racerNo);
s32 RacerDuel_ExecuteEffect(RacerDuel *self, s32 type, s32 value, s32 valueKind, s32 target, s32 time, s32 source, s32 racer);
void RacerDuel_RemoveEffect(RacerDuel *self, s32 slot);
void RaceMonster_ApplyCardEffects(void *monster, s32 trigger, s32 value, s32 racerNo);
void *MonsterInfo_FindRacerEffect(void *monsterInfo, s16 id);
void CRaceCardMotion_Stop(void *motion);
void CRaceCardMotion_SetParam(void *motion, void *param);
void CRaceCardMotion_Start(void *motion);
void RaceVoice_Request(void *telop, s16 racerIndex, s32 voice, s32 front);
void RaceManager_SetHudStatusFlag14C(RaceManager *manager, s16 racerIndex, s32 flag);
void RaceManager_SetHudStatusFlag16C(RaceManager *manager, s16 racerIndex, s32 flag);

#define VIEW(self) ((DuelMagicView *)(self))

static inline f32 GetEffectScale(Racer *racer) {
    return ((RacerView *)racer)->effectScale;
}

static inline void NotifyMagic(RacerDuel *self, s32 trigger, s16 source) {
    if (self->racerIndex != source) {
        RacerDuel_CheckTraps(self, trigger, 1, source);
        if (self->racer->finishState == 0 && self->fieldMonster >= 0) {
            RaceMonster_ApplyCardEffects(self->monster, trigger, 1, source);
        }
    }
}

static inline void SetLoopFlag(RacerDuel *self, s16 card) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (card == lbl_80244558[i]) {
            ((CardMotion *)self->magicEffects[0])->loop = 1;
            break;
        }
    }
}

static inline void AddDuelLog(RacerDuel *self, s16 card, s16 source, s32 type) {
    if (self->logCount < 10) {
        self->logCards[self->logCount] = card;
        self->logSources[self->logCount] = source;
        self->logTypes[self->logCount] = type;
        self->logCount++;
    }
}

static inline void RemoveMagicEffects(RacerDuel *self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type != 0 && self->effects[i].time == -3) {
            RacerDuel_RemoveEffect(self, i);
        }
    }
}

static inline void *GetMonsterInfo(RacerDuel *self) {
    return ((DuelResource *)self->resource)->monsterInfo;
}
/* every racer except the one who played the card may answer with a trap; the loop counter belongs to the caller */
static inline void CheckOtherRacersTraps(RacerDuel *self, s16 sourceNo, s32 *racerNo) {
    s32 racerCount = self->raceManager->racerCount;

    for (*racerNo = 0; *racerNo < racerCount; (*racerNo)++) {
        if (*racerNo != sourceNo) {
            Racer_CheckTraps(RaceManager_GetRacer(self->raceManager, *racerNo), 5, 2, sourceNo);
        }
    }
}

/* Lets a magic card played by source act on this racer. Traps and monster effects may answer first. The card
 * can be ignored, negated, or sent back to the racer who played it. */
void RacerDuel_ApplyMagic(RacerDuel *self, Racer *source, s16 card) {
    s16 sourceNo;
    RacerDuel *sourceDuel;
    void *monsterInfo;
    CardRecord *record = CardInfo_GetCard(gCardInfo, card);
    void *cardParam;
    MagicRecord *magic;
    s16 ownNo;
    s32 logType;
    s32 k;
    void *param;

    /* Only magic cards (kind 1). */
    if (record == NULL || record->kind != 1) {
        return;
    }
    magic = CardInfo_GetMagic(gCardInfo, record->index);
    VIEW(self)->currentMagic = card;
    ownNo = self->racer->index;
    sourceNo = source->index;
    sourceDuel = Racer_GetDuel(source);
    VIEW(self)->magicHit = 0;
    VIEW(sourceDuel)->magicHit = 0;
    /* Work out the value of effects 1 to 5 now, so that traps can use it. */
    for (k = 0; k < 2; k++) {
        if (magic->effectType[k] > 0 && magic->effectType[k] < 6) {
            self->lastValue = RacerDuel_CalcEffectValue(self, magic->effectValue[k], magic->effectValueKind[k], sourceNo, ownNo);
        }
    }
    /* Trigger 4: hit by a magic card. Traps and the monster can react before it works. */
    NotifyMagic(self, 4, sourceNo);
    /* Flag 0x2000000 (effect 45): cannot be hit, so nothing happens. */
    if (!(self->flags & 0x2000000)) {
        /* Flag 0x400000 (effect 44): the card is negated; show only the picture of the trap that did it and of the card. */
        if (self->flags & 0x400000) {
            if (self->lastTrap > 0) {
                monsterInfo = GetMonsterInfo(self);

                param = MonsterInfo_FindRacerEffect(monsterInfo, self->lastTrap);
                if (param != NULL) {
                    CRaceCardMotion_Stop(self->magicEffects[1]);
                    CRaceCardMotion_SetParam(self->magicEffects[1], param);
                    CRaceCardMotion_Start(self->magicEffects[1]);
                    ((CardMotion *)self->magicEffects[1])->scale = 5.0f * GetEffectScale(self->racer);
                    VIEW(self)->magicEffectState[1].active = 1;
                    if (self->fieldMonster >= 0 && magic->effectType[0] == 1) {
                        VIEW(self)->magicEffectState[1].onMonster = 1;
                    } else {
                        VIEW(self)->magicEffectState[1].onMonster = 0;
                    }
                }
                if (card != lbl_803B11B8 && card != lbl_803B11BA) {
                    cardParam = MonsterInfo_FindRacerEffect(monsterInfo, card);

                    if (cardParam != NULL) {
                        /* Start the picture of the card. */
                        CRaceCardMotion_Stop(self->magicEffects[0]);
                        CRaceCardMotion_SetParam(self->magicEffects[0], cardParam);
                        CRaceCardMotion_Start(self->magicEffects[0]);
                        VIEW(self)->magicEffectState[0].active = 1;
                        SetLoopFlag(self, card);
                        if (self->fieldMonster >= 0 && magic->effectType[0] == 1) {
                            VIEW(self)->magicEffectState[0].onMonster = 1;
                        } else {
                            VIEW(self)->magicEffectState[0].onMonster = 0;
                        }
                    }
                    VIEW(self)->modelEffectState.onMonster = 0;
                }
            }
        } else {
            s16 racerNo;
            s32 hasEffect3;
            s32 destroyed;
            s32 i;
            s32 j;
            void *param;

            /* A racer hit by his own card says nothing. */
            if (source == self->racer) {
                VIEW(self)->muteVoice = 1;
            } else {
                VIEW(self)->muteVoice = 0;
            }
            VIEW(self)->applyingMagic = 1;
            racerNo = self->racer->index;
            magic = CardInfo_GetMagic(gCardInfo, record->index);
            hasEffect3 = 0;
            destroyed = 0;
            for (i = 0; i < 2; i++) {
                /* Carry out both effects. magicHit is set on the card's owner: 1 = life was hit, 2 = the monster was hit. */
                RacerDuel_ExecuteEffect(self, magic->effectType[i], magic->effectValue[i], magic->effectValueKind[i], magic->effectTarget[i], magic->effectTime, sourceNo, racerNo);
                if (magic->effectType[i] == 1 && self->fieldMonster >= 0) {
                    destroyed = 1;
                    VIEW(sourceDuel)->magicHit = 2;
                }
                if (magic->effectType[i] == 3) {
                    hasEffect3 = 1;
                    VIEW(sourceDuel)->magicHit = 1;
                }
            }
            VIEW(self)->applyingMagic = 0;
            self->unk290[0] = 0;
            /* Report the hit to the status display. */
            if (hasEffect3) {
                RaceManager_SetHudStatusFlag14C(self->raceManager, self->racerIndex, 2);
            }
            if (destroyed) {
                RaceManager_SetHudStatusFlag16C(self->raceManager, self->racerIndex, 2);
                if (((RaceMonsterView *)self->monster)->defense <= 0) {
                    VIEW(self)->monsterResult = 2;
                }
            }
            /* Mode 0 seems to be a card for its own user; all others show "hit" for 120 frames. */
            if (magic->targetMode != 0) {
                self->activationType = 2;
                self->activationTimer = 120;
                self->timer278 = 0;
            }
            /* Add the card to the list of notices of this player. */
            if (source != self->racer) {
                logType = -1;

                if (self->hudEnabled) {
                    logType = 8;
                }
                AddDuelLog(self, card, sourceNo, logType);
            }
            param = MonsterInfo_FindRacerEffect(((DuelResource *)self->resource)->monsterInfo, card);
            if (param != NULL && card != lbl_803B11B8 && card != lbl_803B11BA) {
                CRaceCardMotion_Stop(self->magicEffects[0]);
                CRaceCardMotion_SetParam(self->magicEffects[0], param);
                CRaceCardMotion_Start(self->magicEffects[0]);
                SetLoopFlag(self, card);
                VIEW(self)->magicEffectState[0].active = 1;
                if (magic->effectType[0] == 1) {
                    VIEW(self)->magicEffectState[0].onMonster = 1;
                } else {
                    VIEW(self)->magicEffectState[0].onMonster = 0;
                }
            }
            /* Trigger 5: after the hit. Other racers may answer as well. */
            NotifyMagic(self, 5, sourceNo);
            CheckOtherRacersTraps(self, sourceNo, &j);
            if (source != self->racer && self->raceManager->soundEnabled && self->racer->soundEnabled) {
                RaceVoice_Request(self->telop, self->racerIndex, 16, 0);
            }
        }
    }
    /* Flag 0x40000 (effect 43): the same effects are carried out on the racer who played the card. */
    if (self->flags & 0x40000) {
        s16 racerNo = self->racer->index;
        MagicRecord *reflected = CardInfo_GetMagic(gCardInfo, record->index);
        s32 i;

        for (i = 0; i < 2; i++) {
            RacerDuel_ExecuteEffect(self, reflected->effectType[i], reflected->effectValue[i], reflected->effectValueKind[i], reflected->effectTarget[i], reflected->effectTime, racerNo, sourceNo);
        }
    }
    /* Effects with time -3 last only for this one card. */
    RemoveMagicEffects(self);
    self->flags &= ~0x2000;
    VIEW(self)->currentMagic = -1;
    Racer_ResetTimer5A4(self->racer);
    VIEW(self)->magicHit = 0;
    VIEW(sourceDuel)->magicHit = 0;
}
