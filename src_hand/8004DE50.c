void Racer_DrawCard(void *racer, s32 count, s32 first, s32 show);
void RaceManager_OnRacerFinish(void *race, s32 racerNo, s32 retired);

/* Rules of the normal race: who has done all laps has finished, and every new lap gives a card. */
void RaceRanking_UpdateNormal(RaceRanking *self) {
    s32 racerCount;
    s32 i;

    RaceRanking_UpdatePositions(self);
    racerCount = ((RaceManager *)self->race)->racerCount;
    for (i = 0; i < racerCount; i++) {
        s32 racerNo = self->racerAtPlace[i];

        /* Look at the racers in race order, so that two who finish in the same frame get the right places. Flags: 0x100 retired, 0x200 finished, 0x400 decided. */
        if (self->lap[racerNo] > self->setup->lapCount && self->time[racerNo] == 0 && !(self->flags[racerNo] & 0x400) && !(self->flags[racerNo] & 0x100) && !(self->flags[racerNo] & 0x200)) {
            /* Fix his time and place. */
            self->time[racerNo] = self->frame;
            self->racerAtPlace[self->finishedCount] = racerNo;
            self->place[racerNo] = self->finishedCount;
            self->finishedCount++;
            RaceManager_OnRacerFinish(self->race, racerNo, 0);
            self->flags[racerNo] |= 0x200;
            self->flags[racerNo] &= ~1;
        }
    }
    for (i = 0; i < racerCount; i++) {
        /* Flag 1 = a new lap has begun. */
        if (self->flags[i] & 1) {
            void *racer = RaceManager_GetRacer(self->race, i);

            if (self->setup->lapCount == self->lap[i]) {
                Racer_SetFinalLap(racer);
            }
            self->flags[i] &= ~1;
            if (self->lap[i] <= self->setup->lapCount) {
                s32 first = 0;

                /* The card for the first lap is drawn without the voice line. */
                if (self->lap[i] == 1) {
                    first = 1;
                }
                Racer_DrawCard(racer, 1, first, 1);
            }
        }
    }
}
