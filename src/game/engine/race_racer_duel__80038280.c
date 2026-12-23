/* game/engine/race_racer_duel__80038280.c: RacerDuel_DiscardRandomHand. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 80038280 size 0x2A8 proven: random cards of a type */
#include "wb/engine.h"

typedef struct CardRecord { u16 number; u16 kind; u16 index; } CardRecord;
extern void *gCardInfo;
CardRecord *CardInfo_GetCard(void *cardInfo, s32 card);
s32 Random_Get(void);
void RacerDuel_RemoveHandCard(RacerDuel *self, s32 slot, s32 reason);

/* Takes count random cards out of the hand. kind chooses which: 0 monster, 1 magic, 2 trap, 3 any. Returns 1
 * when at least one was removed. */
s32 RacerDuel_DiscardRandomHand(RacerDuel *self, s32 kind, s32 count) {
    s16 slots[6];
    s32 result = 0;
    s32 slotCount = 0;
    s16 i;
    s32 n;

    for (i = 0; i < self->handCount; i++) {
        /* Collect the places of all fitting cards that are not already leaving. */
        if (self->handState[i] != 2 && self->handState[i] != 3 && self->handState[i] != 4 && self->handState[i] != 5) {
            CardRecord *card = CardInfo_GetCard(gCardInfo, self->hand[i]);

            if (kind == 3 || card == NULL) {
                slots[slotCount++] = i;
            } else if (kind == card->kind) {
                slots[slotCount++] = i;
            }
        }
    }
    for (n = 0; n < count; n++) {
        if (slotCount > 0) {
            /* Pick one of them. */
            s32 pick = Random_Get() % slotCount;
            s32 j;
            s16 card;

            RacerDuel_RemoveHandCard(self, slots[pick], 2);
            card = slots[pick];
            if (self->usedCount >= 0 && self->usedCount < 25) {
                /* This stores the hand place, not the card number as elsewhere; probably a mistake in the game. */
                self->usedCards[self->usedCount++] = card;
            }
            /* Close the gap in the list of places. */
            for (j = pick; j < slotCount - 1; j++) {
                slots[j] = slots[j + 1];
            }
            result = 1;
            slotCount--;
            self->flags |= 0x2000;
        }
    }
    return result;
}
