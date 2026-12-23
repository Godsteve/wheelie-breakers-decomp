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
