/* game/engine/race_racer_duel__8003C900.c: RacerDuel_RemoveEffect. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 8003C900 size 0x2C0 proven: undoes the effect by id */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
void Racer_SetBoost(Racer *racer, s32 kind, s32 level);
void Racer_ClearFlags(Racer *racer, u32 flags);
void CRaceCardMotion_Stop(void *motion);
void RaceMonster_AddAttack(void *monster, s32 amount);
void RaceMonster_AddDefense(void *monster, s32 amount);
void Racer_AddSpeedLevel(Racer *racer, s32 amount);
void Racer_AddHandlingLevel(Racer *racer, s32 amount);
void Racer_AddAccelLevel(Racer *racer, s32 amount);

static inline void StopBarriers(RacerDuel *self, s32 type) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (self->barrierTypes[i] == type) {
            self->barrierTypes[i] = 0;
            CRaceCardMotion_Stop(self->barrierModels[i]);
        }
    }
}

static inline void RemoveBarrier(RacerDuel *self) {
    self->barrierCount--;
    if (self->barrierCount <= 0) {
        self->barrierCount = 0;
        self->flags &= ~0x800000;
        StopBarriers(self, 2);
    }
}

static inline void AddGaugeRate(RacerDuel *self, s16 amount) {
    self->gaugeRate += amount;
}

static inline void HideMessage(RacerDuel *self, s32 message) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->hideMessages[i] == -1) {
            self->hideMessages[i] = message;
            break;
        }
    }
}

/* Ends one running effect and undoes what it had changed. slot is its place in the list of 20. */
void RacerDuel_RemoveEffect(RacerDuel *self, s32 slot) {
    DuelEffect *effect = &self->effects[slot];

    switch (effect->type) {
    /* 6 and 7: lower card costs. 10 and 11: rate of the D-Gauge. */
    case 6:
        self->effect6Value = 0;
        break;
    case 7:
        self->costModifierA -= effect->value;
        self->costModifierB -= effect->value;
        break;
    case 10:
    case 11:
        AddGaugeRate(self, -effect->value);
        break;
    /* 12: boost; its level is value - 1. */
    case 12:
        Racer_SetBoost(self->racer, 0, effect->value - 1);
        break;
    /* 14: the brakes work again. */
    case 14:
        Racer_ClearFlags(self->racer, 0x40000);
        break;
    case 15:
        self->flags &= ~0x200000;
        break;
    /* 21: barrier that stops attacks. 23: free attack. */
    case 21:
        RemoveBarrier(self);
        break;
    case 23:
        self->flags &= ~0x80000;
        break;
    case 24:
    case 25:
        self->flags &= ~0x100000;
        break;
    /* 26 to 29: attack and defense of the monster. */
    case 26:
    case 27:
        RaceMonster_AddAttack(self->monster, -effect->value);
        break;
    case 28:
    case 29:
        RaceMonster_AddDefense(self->monster, -effect->value);
        break;
    /* 30 to 35: speed, handling and acceleration level of the bike. */
    case 30:
    case 31:
        Racer_AddSpeedLevel(self->racer, -effect->value);
        break;
    case 32:
    case 33:
        Racer_AddHandlingLevel(self->racer, -effect->value);
        break;
    case 34:
    case 35:
        Racer_AddAccelLevel(self->racer, -effect->value);
        break;
    /* 36: black fog. Several can overlap, so it goes away only with the last one. */
    case 36:
        self->effect36Count--;
        if (self->effect36Count <= 0) {
            self->flags &= ~0x10000000;
            HideMessage(self, 5);
            StopBarriers(self, 1);
            self->effect36Count = 0;
        }
        break;
    /* 40: hand blocked. 43: magic sent back. 44: magic negated. 45: cannot be hit. */
    case 40:
        self->flags &= ~0x1000000;
        break;
    case 43:
        self->flags &= ~0x40000;
        break;
    case 44:
        self->flags &= ~0x400000;
        break;
    case 45:
        self->flags &= ~0x2000000;
        break;
    /* 48: points needed for a Destiny Draw. 49: extra cards per draw. */
    case 48:
        self->effect48Value -= effect->value;
        break;
    case 49:
        self->effect49Value -= effect->value;
        break;
    }
    /* The place is free again. */
    effect->type = 0;
}
