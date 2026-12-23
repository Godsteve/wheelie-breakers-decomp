/* game/engine/race_racer_duel_part7.c  0x80038528-0x800386B8. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

s32 RaceVoice_Request(void *telop, s16 racerIndex, s16 voice, u8 front);
s32 RacerDuel_DestroyRandomTrap(RacerDuel *self, s32 count, s32 silent);
void RacerDuel_RemoveSetCard(RacerDuel *self, s32 slot, s32 reason);
s32 Random_Get(void);

/* 80038528 size 0x130 proven: random set card */
/* Destroys count random set traps. Returns 1 when at least one was chosen. silent uses reason 2 (returned) and
 * not 1 (destroyed). Traps protected by duel flag 0x200000 stay in place. */
s32 RacerDuel_DestroyRandomTrap(RacerDuel *self, s32 count, s32 silent) {
    s32 slots[3];
    s32 result = 0;
    s32 n;

    for (n = 0; n < count; n++) {
        /* Collect the traps that are not already leaving. */
        s32 slotCount = 0;
        s32 *out = slots;
        s32 setCount = self->setCount;
        s32 i;

        for (i = 0; i < setCount; i++) {
            if (self->setState[i] != 2 && self->setState[i] != 3 && self->setState[i] != 4) {
                *out++ = i;
                slotCount++;
            }
        }
        if (slotCount > 0) {
            /* Pick one of them. */
            s32 pick = Random_Get() % slotCount;

            if (silent) {
                RacerDuel_RemoveSetCard(self, slots[pick], 2);
            } else {
                RacerDuel_RemoveSetCard(self, slots[pick], 1);
            }
            result = 1;
        }
    }
    if (result && self->raceManager->soundEnabled && self->racer->soundEnabled) {
        /* Voice kind 0x12 = 18: set card destroyed. */
        RaceVoice_Request(self->telop, self->racerIndex, 0x12, 0);
    }
    return result;
}

/* 80038658 size 0x60 proven: clamps 0 to 12 */
typedef struct DuelCounterView { u8 unk0[0x256]; s16 activeCard; s16 counterGain; } DuelCounterView;

/* Adds counters or, with a negative amount, takes them away. The result stays between 0 and 12. */
void RacerDuel_AddDCounter(RacerDuel *self, s32 amount, s32 source) {
    self->dCounter += amount;
    if (self->dCounter >= 12) {
        self->dCounter = 12;
        /* At 12 counters the change of the gauge rate is dropped as well. */
        self->gaugeRate = 0;
    }
    if (self->dCounter < 0) {
        self->dCounter = 0;
    }
    /* Count how often this happened while a card was working. */
    if (((DuelCounterView *)self)->activeCard >= 0 && source >= 0) {
        ((DuelCounterView *)self)->counterGain++;
    }
}
