/* Returns 1 when the hand card at this place can be played now. A negative slot tests only the general
 * conditions. */
s32 RacerDuel_CanUseHandCard(RacerDuel *self, s32 slot) {
    /* Flag 1: the field monster is busy. Flag 0x1000000: the hand cannot be used (effect 40). */
    if ((self->flags & 1) || (self->flags & 0x1000000)) {
        return 0;
    }
    if (self->busyCard >= 0) {
        return 0;
    }
    if (slot >= 0) {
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
