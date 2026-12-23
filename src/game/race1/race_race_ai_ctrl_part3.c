/* game/race1/race_race_ai_ctrl_part3.c  0x80059FF4-0x8005A294. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"


/* 80059FF4 size 0xFC tested: sets speed and accel levels from the difficulty set | live: lap 2: levels +4; off: unchanged */
typedef struct AILevelTune {
    s16 speed;
    s16 accel;
    s16 handling;
} AILevelTune;
typedef struct AIDifficultySet {
    u8 unk0[0x24];
    AILevelTune tune[1][8]; /* [phase][tier] */
} AIDifficultySet;

/* Changes the tuning levels of a computer racer to those of another phase and tier of the difficulty table. A
 * phase of -1 means no change to the levels. The caller stores the new phase and tier. */
void CRaceAICtrl_ApplyDifficultyTune(CRaceAICtrl *self, void *racer, s32 phase, s32 tier) {
    AILevelTune *oldTune;
    AILevelTune *newTune;

    if (self->difficultySet != NULL) {
        /* First take back what the old entry had added. */
        if (self->phase != -1 && (self->phase != phase || self->tier != tier)) {
            oldTune = &((AIDifficultySet *)self->difficultySet)->tune[self->phase][self->tier];
            Racer_AddSpeedLevel(racer, -oldTune->speed);
            Racer_AddAccelLevel(racer, -oldTune->accel);
            Racer_AddHandlingLevel(racer, -oldTune->handling);
        }
        /* Then add the values of the new entry. */
        if (phase != -1 && (self->phase != phase || self->tier != tier)) {
            newTune = &((AIDifficultySet *)self->difficultySet)->tune[phase][tier];
            Racer_AddSpeedLevel(racer, newTune->speed);
            Racer_AddAccelLevel(racer, newTune->accel);
            Racer_AddHandlingLevel(racer, newTune->handling);
        }
    }
}

/* 8005A0F0 size 0x1A4 tested: chooses attack, play or discard | live: off: timers run but no card is played */
typedef struct AICtrl {
    /* 0x000 */ void **vtable;
    /* 0x004 */ RaceManager *race;
    u8 unk8[0x18];
    /* 0x020 */ u8 autoDrive;
    /* 0x021 */ u8 temporary;
    u8 unk22[0xD2];
    /* 0x0F4 */ s32 segment;
    /* 0x0F8 */ f32 distanceAhead;
    /* 0x0FC */ f32 distanceBehind;
    /* 0x100 */ f32 coursePos;
    u8 unk104[0x38];
    /* 0x13C */ f32 delay;
    u8 unk140[0x8];
    /* 0x148 */ u8 attacking;
    u8 unk149[0x1B];
    /* 0x164 */ void *racerByRank[8];
    /* 0x184 */ s32 rank;
    /* 0x188 */ f32 framesSinceCard;
    /* 0x18C */ u8 cardUsed;
    u8 unk18D[0xB];
    /* 0x198 */ void *aiCard;
    u8 unk19C[0x10];
    /* 0x1AC */ f32 cardCooldown;
} AICtrl;
/* one entry of racerByRank seen from the start of CRaceAICtrl */
typedef struct AIRankView {
    u8 unk0[0x164];
    /* 0x164 */ void *racer;
} AIRankView;
typedef struct RacerView { u8 unk0[0x14]; /* 0x14 */ RaceMonster *monster; } RacerView;
typedef struct DuelView { u8 unk0[0x86]; /* 0x86 */ s16 handCount; } DuelView;
s32 RacerDuel_HasFieldMonster(DuelView *duel);
s32 CRaceAICtrl_TryPlayCard(AICtrl *self, DuelView *duel);
s32 CRaceAICtrl_TryDiscardForDraw(AICtrl *self, DuelView *duel);
s32 CRaceAICtrl_TryMonsterAttack(AICtrl *self, RacerView *racer, DuelView *duel);
void *RaceManager_GetRacerByRank(RaceManager *race, s32 rank);
void AIPriority_SetContext(void *aiCard, void *racer, void *duel, void **racerByRank, s32 racerCount, s32 rank, s32 segment, f32 coursePos, f32 ahead, f32 behind, f32 framesSinceCard);

/* Decides what a computer racer does with his cards in this frame: play a card, throw one away before a draw,
 * or attack with the monster. Only one of them happens. */
void CRaceAICtrl_SelectCardAction(AICtrl *self, RacerView *racer, DuelView *duel, s32 canPlayCard) {
    s32 i;
    s32 racerCount;
    AIRankView *entry;

    /* No card play after the goal (autoDrive) or while the computer only stands in for a player (temporary). */
    if (self->autoDrive) {
        return;
    }
    switch (self->temporary) {
    case 0:
        break;
    default:
        return;
    }
    if (self->cardCooldown > 0.0f) {
        return;
    }
    if (!Racer_IsControllable(racer)) {
        return;
    }
    /* Wait for the delay. */
    if (self->delay > 0.0f) {
        self->delay -= 1.0f;
        return;
    }
    if (!RacerDuel_HasFieldMonster(duel)) {
        /* The attack is over when the monster is idle again or gone. */
        self->attacking = 0;
    } else if (RaceMonster_IsIdle(racer->monster)) {
        self->attacking = 0;
    }
    if (!canPlayCard) {
        return;
    }
    if (duel->handCount > 0 && self->aiCard != NULL) {
        racerCount = self->race->racerCount;
        /* List of all racers in race order; it helps to judge the cards. */
        for (i = 0, entry = (AIRankView *)self; i < racerCount; entry = (AIRankView *)((u8 *)entry + 4), i++) {
            entry->racer = RaceManager_GetRacerByRank(self->race, i);
        }
        self->rank = Racer_GetRank(racer);
        /* Give the situation of the race to the card rating. */
        AIPriority_SetContext(self->aiCard, racer, duel, self->racerByRank, racerCount, self->rank, self->segment, self->coursePos, self->distanceAhead, self->distanceBehind, self->framesSinceCard);
        /* Try the actions in this order; the first one that works ends the turn. */
        if (CRaceAICtrl_TryPlayCard(self, duel)) {
            self->cardUsed = 1;
            return;
        }
        if (CRaceAICtrl_TryDiscardForDraw(self, duel)) {
            return;
        }
    }
    if (CRaceAICtrl_TryMonsterAttack(self, racer, duel)) {
        return;
    }
}
