void Racer_ResetTimer5A4(Racer *racer);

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
