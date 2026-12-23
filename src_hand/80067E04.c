/* Puts every part of the race display into its start state and switches from the result back to the normal
 * display. */
void RaceHud_Reset(RaceHud *self) {
    s32 view;

    for (view = 0; view < self->viewCount; view++) {
        RaceCardHud_Start(self->card[view]);
        RaceLifeHud_Start(self->life[view]);
        RaceGaugeHud_Start(self->gauge[view]);
        RaceMonsterHud_Reset(self->monster[view]);
        RaceNoticeHud_Reset(self->notice[view]);
        RaceDeckHud_Reset(self->deck[view]);
        RaceStatusHud_Reset(self->status[view]);
    }
    RaceTitleHud_Start(self->part74);
    RaceRankingHud_Start(self->part78);
    RaceTimeHud_Start(self->part7C);
    RaceClearedHud_Start(self->part80);
    RaceReplayHud_Start(self->part84);
    RacerStatusHud_Start(self->racerStatus);
    CRaceMapHud_Start(self->part8C);
    CRacePauseMenu_Start(self->part90);
    RaceResultHud_Start(self->result);
    RaceCutinHud_Start(self->message);
    self->resultMode = 0;
}
