/* game/engine/race_racer_duel__8003BDE0.c: RacerDuel_SummonMonster. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 8003BDE0 size 0x270 proven: field monster, cost and effects */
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
typedef struct DuelSummonView {
    u8 unk0[0x238];
    s16 effect6Level; /* 0x238 */
    u8 unk23A[0x4E];
    s16 unk288;       /* 0x288 */
    u8 unk28A[0x162];
    s32 unk3EC;       /* 0x3EC */
    u8 unk3F0[0x40];
    s32 statMonstersSummoned; /* 0x430 */
} DuelSummonView;
extern void *gCardInfo;
CardRecord *CardInfo_GetCard(void *cardInfo, s32 card);
MonsterRecord *CardInfo_GetMonster(void *cardInfo, s32 index);
void Racer_SummonMonster(Racer *racer, s32 monster);
s32 RacerDuel_CheckCondition(RacerDuel *self, s32 kind, s32 value, s32 racer);
s32 RacerDuel_CalcEffectValue(RacerDuel *self, s32 value, s32 kind, s32 target, s32 source);
s32 RaceMonster_GetCardSummonCost(void *monster);
s32 RaceMonster_IsSynchro(void *monster);
void RacerDuel_RemoveHandCard(RacerDuel *self, s32 slot, s32 reason);
void RacerDuel_RemoveEffect(RacerDuel *self, s32 slot);
s32 RaceVoice_Request(void *telop, s16 racerIndex, s16 voice, u8 front);
void RaceManager_SetHudStatusFlag14C(RaceManager *manager, s16 racerIndex, s32 flag);
void RaceManager_SetHudCardNo(RaceManager *manager, s16 racerIndex, s32 value);

static inline s16 GetSelfCostReduction(RacerDuel *self, u16 index) {
    MonsterRecord *monster = CardInfo_GetMonster(gCardInfo, index);
    s16 reduction = 0;
    s32 i;

    if (monster->triggerA == 0 && monster->triggerB == 0) {
        for (i = 0; i < 2; i++) {
            if (monster->effectType[i] == 6 && RacerDuel_CheckCondition(self, monster->conditionType, monster->conditionValue, self->racerIndex)) {
                reduction = RacerDuel_CalcEffectValue(self, monster->effectValue[i], monster->effectValueKind[i], self->racerIndex, self->racerIndex);
            }
        }
    }
    return reduction;
}

static inline s32 IsEffect6Target(RacerDuel *self, u16 index) {
    MonsterRecord *monster = CardInfo_GetMonster(gCardInfo, index);
    s32 result = 0;

    if (monster->level == 3 && self->effect6Value > 0 && ((DuelSummonView *)self)->effect6Level <= monster->summonCost) {
        result = 1;
    }
    return result;
}

static inline void RemoveSummonEffects(RacerDuel *self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type != 0 && self->effects[i].time == -2) {
            RacerDuel_RemoveEffect(self, i);
        }
    }
}

/* Summons the monster of the pending hand card and pays its cost with counters. */
void RacerDuel_SummonMonster(RacerDuel *self) {
    CardRecord *card;
    s16 number;
    s16 effect6Value;
    s16 reduction;
    s32 cost;

    if (self->pendingCard >= 0) {
        card = CardInfo_GetCard(gCardInfo, self->pendingCard);
        if (card != NULL && card->kind == 0) {
            number = self->pendingCard;
            effect6Value = self->effect6Value;
            /* Bring the monster onto the field. */
            Racer_SummonMonster(self->racer, card->index);
            reduction = GetSelfCostReduction(self, card->index);
            /* Cost after all reductions: effect 7, the card's own rule and effect 6 for certain monsters. */
            cost = RaceMonster_GetCardSummonCost(self->monster) - self->costModifierA - reduction;
            if (IsEffect6Target(self, card->index)) {
                cost -= effect6Value;
            }
            /* Flag 0x10000: the next summon is free. It is used up here. */
            if (self->flags & 0x10000) {
                self->flags &= ~0x10000;
                cost = 0;
            }
            if (cost < 0) {
                cost = 0;
            }
            self->dCounter -= cost;
            /* The card moves from the hand to the field. */
            self->fieldMonster = self->pendingCard;
            ((DuelSummonView *)self)->unk3EC = 0;
            ((DuelSummonView *)self)->unk288 = 3;
            self->pendingCard = -1;
            ((DuelSummonView *)self)->statMonstersSummoned++;
            RacerDuel_RemoveHandCard(self, self->pendingHandSlot, 0);
            if (self->raceManager->soundEnabled && self->racer->soundEnabled) {
                if (RaceMonster_IsSynchro(self->monster)) {
                    /* Voice kind 5: synchro summon, 4: normal summon. */
                    RaceVoice_Request(self->telop, self->racerIndex, 5, 0);
                } else {
                    RaceVoice_Request(self->telop, self->racerIndex, 4, 0);
                }
            }
            /* Effects that lasted only until this summon end now; the display shows the used card. */
            RemoveSummonEffects(self);
            RaceManager_SetHudStatusFlag14C(self->raceManager, self->racerIndex, 0x18);
            RaceManager_SetHudCardNo(self->raceManager, self->racerIndex, number);
        }
    }
}
