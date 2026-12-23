void RacerDuel_ApplyMagic(RacerDuel *self, Racer *source, s16 card);

/* Lets a magic card of another racer act on this one. It only passes the call on to the card game part. */
void Racer_ApplyMagic(Racer *self, Racer *source, s16 card) {
    RacerDuel_ApplyMagic(self->duel, source, card);
}
