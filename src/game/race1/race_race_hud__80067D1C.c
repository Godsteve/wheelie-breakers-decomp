/* game/race1/race_race_hud__80067D1C.c: RaceHud_Setup. Belongs to game/race1/race_race_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 80067D1C size 0xE8 likely: second pass over all parts after creation | live: ran only where expected */
#include "wb/race1.h"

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
