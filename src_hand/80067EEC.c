void RaceGaugeHud_Update(void *self);
void RaceMonsterHud_Update(void *self);
void RaceTitleHud_Update(void *self);
void RaceReplayHud_Update(void *self);
void CRaceMapHud_Update(void *self);
void RaceCardHud_Update(void *self);

/* Updates every part of the race display once per frame. */
void RaceHud_Update(RaceHud *self) {
    s32 view;

    for (view = 0; view < self->viewCount; view++) {
        RaceCardHud_Update(self->card[view]);
        RaceLifeHud_Update(self->life[view]);
        RaceGaugeHud_Update(self->gauge[view]);
        RaceMonsterHud_Update(self->monster[view]);
        RaceNoticeHud_Update(self->notice[view]);
        RaceDeckHud_Update(self->deck[view]);
        RaceStatusHud_Update(self->status[view]);
    }
    RaceTitleHud_Update(self->part74);
    RaceRankingHud_Update(self->part78);
    RaceTimeHud_Update(self->part7C);
    RaceClearedHud_Update(self->part80);
    RaceReplayHud_Update(self->part84);
    RacerStatusHud_Update(self->racerStatus);
    CRaceMapHud_Update(self->part8C);
    CRacePauseMenu_Update(self->part90);
    RaceResultHud_Update(self->result);
    RaceCutinHud_Update(self->message);
}
