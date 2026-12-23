void RacerDuel_RemoveHandCard(RacerDuel *self, s32 slot, s32 reason);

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
