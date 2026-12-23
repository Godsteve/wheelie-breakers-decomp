#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct DuelHandView {
    u8 unk0[0xC4];
    s16 handOverflow;   /* 0xC4 */
    s16 discardCount;   /* 0xC6 */
    s16 pendingDraw;    /* 0xC8 */
} DuelHandView;
extern s16 s_handCardStateTimes[8];
void RacerDuel_ShuffleCards(RacerDuel *self, s16 *out, const s16 *cards, s16 count);
s32 RacerDuel_DrawCard(RacerDuel *self, s32 normalDraw, s32 instant, s32 useBonus);
void RaceManager_SetHudHandFlag(RaceManager *manager, s32 racerIndex, s32 slot, s32 flag);

static inline void ReturnCardToDeck(RacerDuel *self, s16 card) {
    s16 cards[25];
    s32 count;
    s32 i;

    self->deckPos--;
    self->deck[self->deckPos] = card;
    count = self->deckCount - self->deckPos;
    for (i = 0; i < count; i++) {
        cards[i] = self->deck[self->deckPos + i];
    }
    RacerDuel_ShuffleCards(self, &self->deck[self->deckPos], cards, count);
}

static inline void CompactHand(RacerDuel *self, s32 slot) {
    s32 i;

    for (i = slot; i < self->handCount - 1; i++) {
        self->hand[i] = self->hand[i + 1];
        self->handFlags[i] = self->handFlags[i + 1];
        if (self->handState[i + 1] == 0) {
            self->handState[i] = 7;
        } else {
            self->handState[i] = self->handState[i + 1];
        }
        self->handFlags[i] |= 0x10000;
        self->handTimer[i] = s_handCardStateTimes[self->handState[i]];
    }
    self->hand[self->handCount - 1] = -1;
    self->handFlags[self->handCount - 1] = 0;
    self->handState[self->handCount - 1] = 0;
    self->handTimer[self->handCount - 1] = 0;
    self->handCount--;
    ((DuelHandView *)self)->pendingDraw++;
    if (self->handCursor >= self->handCount) {
        self->handCursor = self->handCount - 1;
    }
}

/* Runs the timers of the hand cards. When a card has finished moving, it becomes usable or leaves the hand.
 * Afterwards missing cards are drawn. */
void RacerDuel_UpdateHand(RacerDuel *self) {
    s32 drawAgain = 0;
    s32 busy = 0;
    s32 i;

    for (i = self->handCount - 1; i >= 0; i--) {
        if (self->handTimer[i] > 0) {
            if (--self->handTimer[i] == 0) {
                s32 removed = 0;

                switch (self->handState[i]) {
                /* State 1: the card has arrived. State 0 = ready. */
                case 1:
                    if (self->handCursor < 0) {
                        self->handCursor = 0;
                    }
                    self->handState[i] = 0;
                    break;
                /* States 2, 3, 4 and 6: the card has left the hand. */
                case 2:
                    removed = 1;
                    break;
                case 3:
                    removed = 1;
                    break;
                case 4:
                    removed = 1;
                    break;
                /* State 5: the card goes back to the deck, and new cards are drawn below. */
                case 5:
                    drawAgain = 1;
                    ReturnCardToDeck(self, self->hand[i]);
                    removed = 1;
                    break;
                case 6:
                    removed = 1;
                    break;
                /* State 7: if removing was asked for in the meantime (0x100000), start leaving with state 4. */
                case 7:
                    if (self->handFlags[i] & 0x100000) {
                        self->handFlags[i] &= ~0x100000;
                        self->handState[i] = 4;
                        self->handFlags[i] |= 0x10000;
                        self->handTimer[i] = s_handCardStateTimes[4];
                        RaceManager_SetHudHandFlag(self->raceManager, self->racerIndex, i, 1);
                    } else {
                        self->handState[i] = 0;
                    }
                    break;
                }
                if (removed) {
                    CompactHand(self, i);
                }
            } else {
                switch (self->handState[i]) {
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                    /* At least one card is still on its way out. */
                    busy = 1;
                    break;
                }
            }
        }
    }
    if (!busy) {
        /* Flag 0x4000 = a card is leaving the hand. */
        self->flags &= ~0x4000;
    }
    /* A card that found no room earlier is drawn now. */
    if (self->handCount < 6 && ((DuelHandView *)self)->handOverflow) {
        RacerDuel_DrawCard(self, 0, 0, 0);
        ((DuelHandView *)self)->handOverflow = 0;
    }
    /* Draw as many cards as were put back. */
    if (drawAgain) {
        for (i = 0; i < ((DuelHandView *)self)->discardCount; i++) {
            RacerDuel_DrawCard(self, 0, 0, 0);
        }
    }
}
