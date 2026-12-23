void RacerDuel_AddLog(RacerDuel *duel, s32 card, s16 source, s32 type);

/* Adds a card that hit this racer to the list of notices. It only passes the call on to the card game part. */
void Racer_AddDuelLog(Racer *self, s32 card, s16 source, s32 type) {
    RacerDuel_AddLog(self->duel, card, source, type);
}
