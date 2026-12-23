void RacerDuel_ClearLapUsedCards(RacerDuel *duel);

/* Sets the current lap and remembers the place the racer had at that moment. */
void Racer_SetLap(Racer *self, s32 lap) {
    self->lap = lap;
    self->rankAtLap = self->rank;
    /* A lap reached for the first time: cards that work once per lap may be used again. */
    if (self->lap > self->maxLap) {
        self->maxLap = self->lap;
        RacerDuel_ClearLapUsedCards(self->duel);
    }
}
