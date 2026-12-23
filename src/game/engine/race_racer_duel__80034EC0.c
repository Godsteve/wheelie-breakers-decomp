/* game/engine/race_racer_duel__80034EC0.c: RacerDuel_CheckTraps. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 80034EC0 size 0x3AC proven: compares set cards with the event, runs three effects */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct CardRecord { u16 number; u16 kind; u16 index; } CardRecord;
typedef struct TrapRecord {
    u8 unk0[4];
    s16 trigger;          /* 0x04 */
    s16 triggerValue;     /* 0x06 */
    s16 effectType[3];    /* 0x08 */
    s16 effectValue[3];   /* 0x0E */
    s16 effectValueKind[3]; /* 0x14 */
    s16 effectTarget[3];  /* 0x1A */
    s16 effectTime;       /* 0x20 */
    s16 conditionType[2]; /* 0x22 */
    s16 conditionValue[2]; /* 0x26 */
    s16 flags;            /* 0x2A, 1 = once per lap */
} TrapRecord;
extern void *gCardInfo;
CardRecord *CardInfo_GetCard(void *cardInfo, s16 card);
TrapRecord *CardInfo_GetTrap(void *cardInfo, u16 index);
u32 Racer_GetFlags(Racer *racer);
Racer *RaceManager_GetRacer(RaceManager *manager, s32 index);
RacerDuel *Racer_GetDuel(Racer *racer);
void Racer_AddDuelLog(Racer *racer, s16 card, s16 source, s32 type);
void Racer_ResetTimer5A4(Racer *racer);
s32 RacerDuel_CheckCondition(RacerDuel *self, s32 kind, s32 value, s32 racer);
s32 RacerDuel_ExecuteEffect(RacerDuel *self, s32 type, s32 value, s32 valueKind, s32 target, s32 time, s32 source, s32 racer);
void RacerDuel_RemoveSetCard(RacerDuel *self, s32 slot, s32 reason);
void RaceVoice_Request(void *telop, s16 racerIndex, s32 voice, s32 front);
void RaceManager_SetHudStatusFlag14C(RaceManager *manager, s16 racerIndex, s32 flag);
void RaceManager_SetHudStatusFlag16C(RaceManager *manager, s16 racerIndex, s32 flag);
void RaceManager_SetHudCardNo(RaceManager *manager, s16 racerIndex, s32 value);

static inline void AddUsedCard(RacerDuel *self, s16 card) {
    if (self->usedCount >= 0 && self->usedCount < 25) {
        self->usedCards[self->usedCount++] = card;
    }
}

/* Looks for a set trap that fits the event and starts the first usable one. trigger and value describe the
 * event, racerNo is the other racer. A racer who has finished or is ending his race has no traps. */
void RacerDuel_CheckTraps(RacerDuel *self, s16 trigger, s16 value, s16 racerNo) {
    CardRecord *card;
    RacerDuel *targetDuel;
    s16 source;
    s32 slot;

    if (self->racer->finishState != 0) {
        return;
    }
    if (Racer_GetFlags(self->racer) & 2) {
        return;
    }
    for (slot = 0; slot < self->setCount; slot++) {
        s32 usable;
        s32 k;
        TrapRecord *trap;
        card = CardInfo_GetCard(gCardInfo, self->setCards[slot]);

        if (card == NULL) {
            continue;
        }
        trap = CardInfo_GetTrap(gCardInfo, card->index);
        /* Flag 1 = the trap works only once per lap. */
        if ((trap->flags & 1) && (self->usedTrapBits[self->setCards[slot] / 32] & (1 << (self->setCards[slot] % 32)))) {
            continue;
        }
        if (trap->trigger != trigger || trap->triggerValue != value) {
            continue;
        }
        usable = 1;
        /* Both conditions must be true. */
        for (k = 0; k < 2; k++) {
            if (!RacerDuel_CheckCondition(self, trap->conditionType[k], trap->conditionValue[k], racerNo)) {
                usable = 0;
                break;
            }
        }
        if (usable) {
            s32 result;
            s16 ownIndex;
            s32 hasEffect3;
            s32 i;
            s32 destroyed;
            s32 logType;
            s32 hitHuman;

            /* from here on the parameter only says whether an effect had a target racer */
            trigger = 0;
            hasEffect3 = 0;
            ownIndex = self->racer->index;
            destroyed = 0;

            /* Carry out the three effects of the trap. */
            for (i = 0; i < 3; i++) {
                result = RacerDuel_ExecuteEffect(self, trap->effectType[i], trap->effectValue[i], trap->effectValueKind[i], trap->effectTarget[i], trap->effectTime, ownIndex, racerNo);
                if (trap->effectTarget[i] != 0) {
                    trigger = 1;
                }
                if (trap->effectType[i] == 1 && result) {
                    destroyed = 1;
                }
                if (trap->effectType[i] == 3) {
                    hasEffect3 = 1;
                }
            }
            /* Show the trap for 120 frames and count it for the points after the race. */
            self->activationType = 1;
            self->activationTimer = 120;
            self->lastTrap = self->setCards[slot];
            self->statTrapsUsed++;
            /* Report hits on life or monster to the display of the other racer. */
            if (hasEffect3) {
                RaceManager_SetHudStatusFlag14C(self->raceManager, racerNo, 3);
            }
            if (destroyed) {
                RaceManager_SetHudStatusFlag16C(self->raceManager, racerNo, 3);
            }
            hitHuman = 0;
            /* Tell the other racer which trap has hit him. */
            if (trigger) {
                Racer *target;
                target = RaceManager_GetRacer(self->raceManager, racerNo);

                source = self->racer->index;
                logType = -1;

                if (self->racerIndex < 2 && self->hudEnabled) {
                    logType = 9;
                }
                if (!self->raceManager->unkFC) {
                    Racer_AddDuelLog(target, self->setCards[slot], source, logType);
                }
                if (target->isHuman) {
                    hitHuman = 1;
                }
                targetDuel = Racer_GetDuel(target);
                /* Type 2 = this racer was hit. */
                targetDuel->activationType = 2;
                targetDuel->activationTimer = 120;
            }
            /* The trap is used up. */
            RacerDuel_RemoveSetCard(self, slot, 0);
            AddUsedCard(self, self->setCards[slot]);
            if (self->raceManager->soundEnabled && self->racer->soundEnabled) {
                RaceVoice_Request(self->telop, self->racerIndex, 9, hitHuman);
            }
            /* Event bit 8 = a trap was used. Mark the card as used in this lap. */
            self->racer->eventBits |= 8;
            self->usedTrapBits[self->setCards[slot] / 32] |= 1 << (self->setCards[slot] % 32);
            RaceManager_SetHudStatusFlag14C(self->raceManager, self->racerIndex, 0x1A);
            RaceManager_SetHudStatusFlag14C(self->raceManager, self->racerIndex, 0x14);
            RaceManager_SetHudCardNo(self->raceManager, self->racerIndex, self->setCards[slot]);
            break;
        }
    }
    Racer_ResetTimer5A4(self->racer);
}
