/* game/engine/race_racer_duel__8003B6B4.c: RacerDuel_UpdatePlayable. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 8003B6B4 size 0x3BC proven: cost and conditions per hand card */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct CardRecord { u16 number; u16 kind; u16 index; } CardRecord;
typedef struct MonsterRecord {
    u8 unk0[4];
    s16 level;
    u8 unk6[0xC];
    s16 summonCost;    /* 0x12 */
    u8 unk14[0x12];
    s16 triggerA;      /* 0x26 */
    s16 triggerB;      /* 0x28 */
    s16 effectType[2]; /* 0x2A */
    s16 effectValue[2]; /* 0x2E */
    s16 effectValueKind[2]; /* 0x32 */
    u8 unk36[6];
    s16 conditionType; /* 0x3C */
    s16 conditionValue; /* 0x3E */
} MonsterRecord;
typedef struct MagicRecord { u8 unk0[6]; s16 targetMode; u8 unk8[0x12]; s16 conditionType; s16 conditionValue; } MagicRecord;
typedef struct DuelPlayView {
    u8 unk0[0x238];
    s16 effect6Level;  /* 0x238 */
    u8 unk23A[0x20];
    u8 checkingMagic;  /* 0x25A */
} DuelPlayView;
extern void *gCardInfo;
CardRecord *CardInfo_GetCard(void *cardInfo, s32 card);
MonsterRecord *CardInfo_GetMonster(void *cardInfo, s32 index);
MagicRecord *CardInfo_GetMagic(void *cardInfo, u16 index);
void Racer_CollectTargets(Racer *racer, s16 *targets, s32 mode);
s32 RacerDuel_CheckCondition(RacerDuel *self, s32 kind, s32 value, s32 racer);
s32 RacerDuel_CalcEffectValue(RacerDuel *self, s32 value, s32 kind, s32 target, s32 source);
s32 RaceMonster_IsIdle(void *monster);

static inline s16 GetSelfCostReduction(RacerDuel *self, u16 index) {
    s32 i;
    s16 reduction;
    MonsterRecord *monster = CardInfo_GetMonster(gCardInfo, index);

    reduction = 0;
    if (monster->triggerA == 0 && monster->triggerB == 0) {
        for (i = 0; i < 2; i++) {
            if (monster->effectType[i] == 6 && RacerDuel_CheckCondition(self, monster->conditionType, monster->conditionValue, self->racerIndex)) {
                reduction = RacerDuel_CalcEffectValue(self, monster->effectValue[i], monster->effectValueKind[i], self->racerIndex, self->racerIndex);
            }
        }
    }
    return reduction;
}

static inline s16 GetSummonCost(RacerDuel *self, u16 index, s16 reduction) {
    MonsterRecord *monster;
    s16 cost;
    s32 reduced;

    monster = CardInfo_GetMonster(gCardInfo, index);
    cost = monster->summonCost - self->costModifierA - reduction;
    reduced = 0;
    if (monster->level == 3 && self->effect6Value > 0 && ((DuelPlayView *)self)->effect6Level <= monster->summonCost) {
        reduced = 1;
    }
    if (reduced) {
        cost -= self->effect6Value;
    }
    return cost;
}

static inline void MarkIfSet(RacerDuel *self, s32 slot, s16 number) {
    s32 j;

    for (j = 0; j < self->setCount; j++) {
        if (number == self->setCards[j]) {
            self->handFlags[slot] |= 0x20000001;
        }
    }
}

/* Works out each frame which hand cards can be played and why not. Bit 0 of handFlags = cannot be played; the
 * upper bits give the reason. */
void RacerDuel_UpdatePlayable(RacerDuel *self) {
    s32 reduction;
    s32 j;
    MagicRecord *magic;
    s16 targets[8];
    s32 i;

    for (i = 0; i < self->handCount; i++) {
        s32 number;
        CardRecord *card;

        /* Clear bit 0 and the three reason bits. */
        self->handFlags[i] &= 0x8FFFFFFE;
        number = self->hand[i];
        card = CardInfo_GetCard(gCardInfo, number);
        switch (card->kind) {
        /* Monster card: there must be enough counters for its cost (reason 0x10000000), and the field monster must be idle (reason 0x20000000). */
        case 0: {

            if (self->fieldMonster >= 0 && !RaceMonster_IsIdle(self->monster)) {
                self->handFlags[i] |= 0x20000001;
            }
            reduction = GetSelfCostReduction(self, card->index);
            if (GetSummonCost(self, card->index, reduction) > self->dCounter) {
                self->handFlags[i] |= 0x10000001;
            }
            break;
        }
        /* Magic card: its condition must be true and it needs at least one target. */
        case 1: {

            if (self->fieldMonster >= 0 && !RaceMonster_IsIdle(self->monster)) {
                self->handFlags[i] |= 0x20000001;
            }
            ((DuelPlayView *)self)->checkingMagic = 1;
            magic = CardInfo_GetMagic(gCardInfo, card->index);
            if (!RacerDuel_CheckCondition(self, magic->conditionType, magic->conditionValue, (s16)self->racer->index)) {
                self->handFlags[i] |= 0x20000001;
            }
            ((DuelPlayView *)self)->checkingMagic = 0;
            Racer_CollectTargets(self->racer, targets, magic->targetMode);
            if (targets[0] < 0) {
                self->handFlags[i] |= 0x20000001;
            }
            break;
        }
        /* Trap card: at most three can be set, and a set card may not be set again. */
        case 2: {

            if (self->fieldMonster >= 0 && !RaceMonster_IsIdle(self->monster)) {
                self->handFlags[i] |= 0x20000001;
            }
            if (self->setCount >= 3) {
                self->handFlags[i] |= 0x20000001;
            }
            MarkIfSet(self, i, number);
            break;
        }
        }
        if (self->fieldMonster >= 0 && !RaceMonster_IsIdle(self->monster)) {
            self->handFlags[i] |= 0x20000001;
        }
        /* Effect 40: the whole hand is blocked (reason 0x40000000). */
        if (self->flags & 0x1000000) {
            self->handFlags[i] |= 0x40000001;
        }
    }
    /* Flag 8 = full hand; only then can cards be thrown away. */
    if (self->handCount == 6) {
        self->flags |= 8;
    } else {
        self->flags &= ~8;
    }
    if (self->fieldMonster >= 0) {
        /* Flag 1 = the field monster is busy, for example attacking. */
        if (RaceMonster_IsIdle(self->monster)) {
            self->flags &= ~1;
        } else {
            self->flags |= 1;
        }
    } else {
        self->flags &= ~1;
    }
}
