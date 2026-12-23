s32 RacerDuel_TryDestinyDraw(RacerDuel *self);
void RacerDuel_AddHandCard(RacerDuel *self, s16 card, s32 instant);
s32 RaceVoice_Request(void *telop, s16 racerIndex, s16 voice, u8 front);

/* Draws cards from the deck into the hand. normalDraw allows a Destiny Draw and a voice line; useBonus draws as
 * many extra cards as effect 49 allows. Returns 1 when a card was drawn or the
 * draw is remembered for later. */
s32 RacerDuel_DrawCard(RacerDuel *self, s32 normalDraw, s32 instant, s32 useBonus) {
    s32 result = 0;
    s32 count = 1;
    s32 i;

    if (useBonus) {
        count = self->effect49Value + 1;
    }
    for (i = 0; i < count; i++) {
        if (self->deckPos < self->deckCount) {
            if (self->handCount < 6) {
                result = 0;
                if (normalDraw) {
                    /* The Destiny Draw is tried first; if it works, this round draws no card from the top of the deck. */
                    result = RacerDuel_TryDestinyDraw(self);
                }
                if (!result) {
                    s32 instantAdd = instant;

                    if (normalDraw) {
                        instantAdd = 0;
                    }
                    RacerDuel_AddHandCard(self, self->deck[self->deckPos++], instantAdd);
                    result = 1;
                    if (normalDraw && !instant) {
                        if (self->raceManager->soundEnabled && self->racer->soundEnabled) {
                            RaceVoice_Request(self->telop, self->racerIndex, 1, 0);
                        }
                    }
                }
            /* The hand is full, but a card is just leaving it: remember to draw as soon as there is room. */
            } else if (self->flags & 0x4000) {
                *(s16 *)self->unkC4 = 1;
                result = 1;
            }
        }
    }
    return result;
}
