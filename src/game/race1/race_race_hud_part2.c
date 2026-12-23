/* game/race1/race_race_hud_part2.c  0x80067E04-0x800680E0. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void CRaceMapHud_Draw(void *self);
void CRaceMapHud_Start(void *arg0);
void CRaceMapHud_Update(void *self);
void CRacePauseMenu_Draw(void *arg0);
void CRacePauseMenu_Start(void *arg0);
void CRacePauseMenu_Update(void *arg0);
void RaceCardHud_Draw(void *arg0);
void RaceCardHud_Start(void *arg0);
void RaceCardHud_Update(void *self);
void RaceClearedHud_Draw(void *arg0);
void RaceClearedHud_Start(void *arg0);
void RaceClearedHud_Update(void *arg0);
void RaceCutinHud_Draw(void *arg0);
void RaceCutinHud_Start(void *arg0);
void RaceCutinHud_Update(void *arg0);
void RaceDeckHud_Draw(void *arg0);
void RaceDeckHud_Reset(void *arg0);
void RaceDeckHud_Update(void *arg0);
void RaceGaugeHud_Draw(void *self);
void RaceGaugeHud_Start(void *arg0);
void RaceGaugeHud_Update(void *self);
void RaceHud_Draw(RaceHud *self, void *layer);
void RaceHud_Reset(RaceHud *self);
void RaceHud_ResetScale(void);
void RaceHud_Update(RaceHud *self);
void RaceLifeHud_Draw(void *self);
void RaceLifeHud_Start(void *arg0);
void RaceLifeHud_Update(void *arg0);
void RaceMonsterHud_Draw(void *self);
void RaceMonsterHud_Reset(void *arg0);
void RaceMonsterHud_Update(void *self);
void RaceNoticeHud_Draw(void *arg0);
void RaceNoticeHud_Reset(void *arg0);
void RaceNoticeHud_Update(void *arg0);
void RaceRankingHud_Draw(void *arg0);
void RaceRankingHud_Start(void *arg0);
void RaceRankingHud_Update(void *arg0);
void RaceReplayHud_Draw(void *arg0);
void RaceReplayHud_Start(void *arg0);
void RaceReplayHud_Update(void *self);
void RaceResultHud_Draw(void *arg0);
void RaceResultHud_Start(void *arg0);
void RaceStatusHud_Draw(void *arg0);
void RaceStatusHud_Reset(void *arg0);
void RaceStatusHud_Update(void *arg0);
void RaceTimeHud_Draw(void *self);
void RaceTimeHud_Start(void *arg0);
void RaceTimeHud_Update(void *arg0);
void RaceTitleHud_Draw(void *arg0);
void RaceTitleHud_Start(void *arg0);
void RaceTitleHud_Update(void *self);
void RacerStatusHud_Draw(void *arg0);
void RacerStatusHud_Start(void *arg0);
void RacerStatusHud_Update(void *arg0);
extern RaceVec3 gRaceHudScale;

/* 80067E04 size 0xE8 likely: reset pass over all parts, called by RaceManager_ResetRace | live: ran only where expected */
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

/* 80067EEC size 0xE0 likely: update pass over all parts | live: ran only where expected */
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

/* 80067FCC size 0xF8 tested: draw pass over all parts, reduced set when +0x9C is set | live: off: the race HUD is not drawn */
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

/* 800680C4 size 0x1C likely: sets the HUD scale vector to 1 | live: ran only where expected */
/* Sets the shared scale of the race display to 1 on all axes. */
void RaceHud_ResetScale(void) {
    gRaceHudScale.x = 1.0f;
    gRaceHudScale.y = 1.0f;
    gRaceHudScale.z = 1.0f;
}
