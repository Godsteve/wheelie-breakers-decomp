/* wb-in-file: only the same behind its real neighbours */
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern s16 s_setCardStateTimes[];

/* Runs the timers of the set traps. When a timer ends, the trap becomes ready or is removed. */
void RacerDuel_UpdateSetCards(RacerDuel *self) {
    s32 i;

    for (i = self->setCount - 1; i >= 0; i--) {
        if (self->setTimer[i] > 0 && --self->setTimer[i] == 0) {
            s32 removed = 0;

            switch (self->setState[i]) {
            /* States 1, 5 and 6 (being set, protected from being destroyed, moving up) end in the ready state 0. */
            case 1:
                self->setState[i] = 0;
                break;
            /* States 2, 3 and 4: the card is gone. */
            case 2:
                removed = 1;
                break;
            case 3:
            case 4:
                removed = 1;
                break;
            case 5:
                self->setState[i] = 0;
                break;
            case 6:
                self->setState[i] = 0;
                break;
            }
            if (removed) {
                s32 j;

                /* Close the gap: the cards after it move up (state 6). */
                for (j = i; j < self->setCount - 1; j++) {
                    s32 state;

                    self->setCards[j] = self->setCards[j + 1];
                    state = self->setState[j] = 6;
                    self->setFlags[j] |= 0x10000;
                    self->setTimer[j] = s_setCardStateTimes[state];
                }
                self->setCards[self->setCount - 1] = -1;
                self->setCount--;
                (*(s16 *)self->unkEC)++;
            }
        }
    }
}
