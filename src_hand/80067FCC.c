void RaceLifeHud_Draw(void *self);
void RaceGaugeHud_Draw(void *self);
void RaceMonsterHud_Draw(void *self);
void RaceTimeHud_Draw(void *self);
void CRaceMapHud_Draw(void *self);

/* Draws the race display. In result mode only the result and the time part are drawn. layer is not used. */
void RaceHud_Draw(RaceHud *self, void *layer) {
    s32 view;

    /* Normal race display. */
    if (self->resultMode == 0) {
        for (view = 0; view < self->viewCount; view++) {
            RaceCardHud_Draw(self->card[view]);
            RaceLifeHud_Draw(self->life[view]);
            RaceGaugeHud_Draw(self->gauge[view]);
            RaceMonsterHud_Draw(self->monster[view]);
            RaceNoticeHud_Draw(self->notice[view]);
            RaceDeckHud_Draw(self->deck[view]);
            RaceStatusHud_Draw(self->status[view]);
        }
        RaceTitleHud_Draw(self->part74);
        RaceRankingHud_Draw(self->part78);
        RaceTimeHud_Draw(self->part7C);
        RaceClearedHud_Draw(self->part80);
        RaceReplayHud_Draw(self->part84);
        RacerStatusHud_Draw(self->racerStatus);
        CRaceMapHud_Draw(self->part8C);
        CRacePauseMenu_Draw(self->part90);
        RaceCutinHud_Draw(self->message);
    } else {
        RaceResultHud_Draw(self->result);
        RaceTimeHud_Draw(self->part7C);
    }
}
