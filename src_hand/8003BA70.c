extern s16 s_handCardStateTimes[];
typedef struct DuelHistoryView { u8 unk0[0x474]; s32 drawnCount; s16 drawnCards[10]; } DuelHistoryView;

/* Puts a card at the end of the hand; it becomes usable when its arrival (state 1) is over. With instant set it
 * is marked with 0x200000 and not shown as a newly drawn card. */
void RacerDuel_AddHandCard(RacerDuel *self, s16 card, s32 instant) {
    if (self->handCount >= 0 && self->handCount < 6) {
        self->hand[self->handCount] = card;
        /* Bit 0: cannot be played yet. Bit 0x10000: the state has just changed. */
        self->handFlags[self->handCount] = 0x10001;
        self->handState[self->handCount] = 1;
        self->handTimer[self->handCount] = s_handCardStateTimes[1];
        if (instant) {
            self->handFlags[self->handCount] |= 0x200000;
        /* Remember up to ten new cards, so that they can be shown. */
        } else if (self->hudEnabled || !self->raceManager->unkFC) {
            DuelHistoryView *history = (DuelHistoryView *)self;

            if (history->drawnCount < 10) {
                history->drawnCards[history->drawnCount++] = card;
            }
        }
        self->handCount++;
        (*(s16 *)self->unkC8)--;
        if (*(s16 *)self->unkC8 < 0) {
            *(s16 *)self->unkC8 = 0;
        }
    }
}
