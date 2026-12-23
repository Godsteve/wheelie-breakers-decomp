/* Calls the first set-up step (Reset or Empty) of every part of the race display: the parts of each view first,
 * then the shared ones. The normal display is switched on, not the result. */
void RaceHud_Setup(RaceHud *self) {
    s32 i;

    for (i = 0; i < self->viewCount; i++) {
        RaceCardHud_Reset(self->card[i]);
        RaceLifeHud_Reset(self->life[i]);
        RaceGaugeHud_Reset(self->gauge[i]);
        RaceMonsterHud_Empty(self->monster[i]);
        RaceNoticeHud_Empty(self->notice[i]);
        RaceDeckHud_Empty(self->deck[i]);
        RaceStatusHud_Empty(self->status[i]);
    }
    RaceTitleHud_Reset(self->part74);
    RaceRankingHud_Reset(self->part78);
    RaceTimeHud_Reset(self->part7C);
    RaceClearedHud_Reset(self->part80);
    RaceReplayHud_Reset(self->part84);
    RacerStatusHud_Reset(self->racerStatus);
    CRaceMapHud_Reset(self->part8C);
    CRacePauseMenu_Reset(self->part90);
    RaceResultHud_Reset(self->result);
    RaceCutinHud_Reset(self->message);
    self->resultMode = 0;
}
