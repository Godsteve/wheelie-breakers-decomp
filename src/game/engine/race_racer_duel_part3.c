/* game/engine/race_racer_duel_part3.c  0x8003334C-0x80033650. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void RacerDuel_DiscardHandCard(RacerDuel *self, s32 slot);
void RacerDuel_DiscardSelected(RacerDuel *self);
void RacerDuel_MoveHandCursor(RacerDuel *self, s32 left);
void RacerDuel_RemoveHandCard(RacerDuel *self, s32 slot, s32 reason);
void RacerDuel_RequestAttack(RacerDuel *self);
void RacerDuel_UseHandCard(RacerDuel *self, s32 slot, s32 force);
void RacerDuel_UseSelectedCard(RacerDuel *self);
void Racer_ResetTimer5A4(Racer *racer);

/* 8003334C size 0x18 proven: sets 24A when a monster is on the field */
void RacerDuel_RequestAttack(RacerDuel *self) {
    if ((s16) self->fieldMonster >= 0) {
        self->attackRequest = 1;
    }
}

/* 80033364 size 0xEC proven: cursor 23E left or right with wrap */
/* Moves the hand cursor one card to the left or right. It goes around at the ends and skips cards that are
 * moving in or out (state not 0). The cursor becomes -1 when no card can be chosen. */
void RacerDuel_MoveHandCursor(RacerDuel *self, s32 left) {
    s32 tries;

    if (self->handCursor < 0) {
        return;
    }
    tries = self->handCount;
    /* With fewer than two cards there is nowhere to go. */
    if (tries <= 1) {
        return;
    }
    if (self->handState[self->handCursor] != 0) {
        return;
    }
    self->prevHandCursor = self->handCursor;
    /* To the left. */
    if (left) {
        do {
            self->handCursor--;
            if (self->handCursor < 0) {
                self->handCursor = self->handCount - 1;
            }
            if (self->handState[self->handCursor] == 0) {
                break;
            }
            if (--tries < 0) {
                self->handCursor = -1;
                break;
            }
        } while (1);
    } else {
        do {
            /* To the right. */
            self->handCursor++;
            if (self->handCursor >= self->handCount) {
                self->handCursor = 0;
            }
            if (self->handState[self->handCursor] == 0) {
                break;
            }
            if (--tries < 0) {
                self->handCursor = -1;
                break;
            }
        } while (1);
    }
    /* It went all the way round to the same card, so there was no move. */
    if (self->prevHandCursor == self->handCursor) {
        self->prevHandCursor = -1;
    }
}

/* 80033450 size 0x1C proven: UseHandCard at the cursor */
#define RacerDuel_UseHandCard ((void (*)(RacerDuel *self, s16 arg1, s32 arg2))RacerDuel_UseHandCard)
void RacerDuel_UseSelectedCard(RacerDuel *self) {
    if (!(self->flags & 2)) {
        RacerDuel_UseHandCard(self, self->handCursor, 0);
    }
}
#undef RacerDuel_UseHandCard

/* 8003346C size 0xBC proven: cursor card and cooldown */
/* Throws away the card at the hand cursor. This works only with a full hand (flag 8) and while flag 2 is not
 * set. */
void RacerDuel_DiscardSelected(RacerDuel *self) {
    s32 slot;

    if (self->flags & 2) {
        return;
    }
    slot = self->handCursor;
    if ((self->flags & 8) && slot >= 0 && slot < self->handCount) {
        /* Not while the card is moving in or out. */
        if (self->handState[slot] == 0 || self->handState[slot] == 7) {
            s16 card = self->hand[slot];

            if (self->usedCount >= 0 && self->usedCount < 25) {
                /* Keep it in the list of used cards. */
                self->usedCards[self->usedCount++] = card;
            }
            RacerDuel_RemoveHandCard(self, slot, 1);
            /* Event bit 0x10 = a card was thrown away. */
            self->racer->eventBits |= 0x10;
        }
    }
}

/* 80033528 size 0x74 proven: stores pending card and slot */
/* Marks a hand card to be played next. The card itself is played later from pendingCard. force allows it even
 * while the field monster is busy (flag 1). */
void RacerDuel_UseHandCard(RacerDuel *self, s32 slot, s32 force) {
    if (slot < 0 || slot >= self->handCount) {
        return;
    }
    if (!force && (self->flags & 1)) {
        return;
    }
    if (self->handState[slot] == 0 || self->handState[slot] == 7) {
        self->pendingCard = self->hand[slot];
        self->pendingHandSlot = slot;
        /* Event bit 4 = a card was used; the time since the last action starts again. */
        self->racer->eventBits |= 4;
        Racer_ResetTimer5A4(self->racer);
    }
}

/* 8003359C size 0xB4 proven: removes and records a hand card */
/* Throws away the hand card at this place. It works only with a full hand (flag 8). Unlike
 * RacerDuel_DiscardSelected it does not look at the cursor or at flag 2. */
void RacerDuel_DiscardHandCard(RacerDuel *self, s32 slot) {
    if (self->flags & 8) {
        if (slot < 0 || slot >= self->handCount) {
            return;
        }
        if (self->handState[slot] == 0 || self->handState[slot] == 7) {
            s16 card = self->hand[slot];

            if (self->usedCount >= 0 && self->usedCount < 25) {
                /* Keep it in the list of used cards. */
                self->usedCards[self->usedCount++] = card;
            }
            RacerDuel_RemoveHandCard(self, slot, 1);
            /* Event bit 0x10 = a card was thrown away. */
            self->racer->eventBits |= 0x10;
        }
    }
}
