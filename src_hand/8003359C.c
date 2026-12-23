void RacerDuel_RemoveHandCard(RacerDuel *self, s32 slot, s32 reason);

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
