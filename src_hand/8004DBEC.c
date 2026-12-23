void RaceRanking_UpdateTutorialGoal(RaceRanking *self);
void Racer_DrawCard(void *racer, s32 count, s32 a, s32 b);
void *RaceManager_GetRacer(void *race, s32 racerNo);

/* Updates laps, places and finish once per frame with the rules of the game mode: 0 race, 1 survival, 2
 * tutorial, 3 time attack, 4 test ride. */
void RaceRanking_Update(RaceRanking *self) {
    void *racer;

    switch (self->setup->mode) {
    case 0:
        RaceRanking_UpdateNormal(self);
        break;
    case 1:
        RaceRanking_UpdateSurvival(self);
        break;
    case 2:
        RaceRanking_UpdateTutorialGoal(self);
        break;
    case 3:
        RaceRanking_UpdateTimeAttack(self);
        break;
    case 4:
        RaceRanking_UpdatePositions(self);
        /* Mode 4: only laps count. Flag 1 = a new lap has begun, which gives a card. */
        if (self->flags[0] & 1) {
            self->flags[0] &= ~1;
            racer = RaceManager_GetRacer(self->race, 0);
            if (self->lap[0] <= self->setup->lapCount) {
                Racer_DrawCard(racer, 1, 0, 1);
            }
        }
        break;
    }
    self->frame++;
}
