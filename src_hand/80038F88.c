s32 Random_Get(void);

/* Copies the cards to out in random order. At most 25 cards. */
void RacerDuel_ShuffleCards(RacerDuel *self, s16 *out, const s16 *cards, s16 count) {
    s16 pool[25];
    s32 i;
    s32 left;
    s32 n;
    s16 pick;

    for (i = 0; i < count; i++) {
        pool[i] = cards[i];
    }
    for (n = 0; n < count; n++) {
        left = count - n;
        /* Take a random card from those left and fill its place with the last one. */
        pick = Random_Get() % left;

        out[n] = pool[pick];
        if (pick != left - 1) {
            pool[pick] = pool[left - 1];
        }
    }
}
