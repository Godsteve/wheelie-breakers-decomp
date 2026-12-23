/* Returns 1 when the card at the hand cursor can be played now. */
s32 RacerDuel_CanUseSelected(RacerDuel *self) {
    s32 slot = self->handCursor;

    if (slot < 0 || slot >= 6) {
        return 0;
    }
    /* Flag 1: the field monster is busy. Flag 0x1000000: the hand cannot be used (effect 40). */
    if ((self->flags & 1) || (self->flags & 0x1000000)) {
        return 0;
    }
    /* Another card has been chosen already. */
    if (self->busyCard >= 0) {
        return 0;
    }
    if (slot >= 0) {
        /* The card is moving in or out. */
        if (self->handState[slot] != 0) {
            return 0;
        }
        /* Bit 0 = this card cannot be played (cost or condition). */
        if (self->handFlags[slot] & 1) {
            return 0;
        }
    }
    return 1;
}
