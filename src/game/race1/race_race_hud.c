/* game/race1/race_race_hud.c  0x800676A4-0x80067968. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void *CRaceMapHud_dtor(void *arg0, s32 arg1);
void *CRacePauseMenu_dtor(void *arg0, s32 arg1);
void *RaceCardHud_dtor(void *arg0, s32 arg1);
void *RaceClearedHud_dtor(void *arg0, s32 arg1);
void *RaceCutinHud_dtor(void *arg0, s32 arg1);
void *RaceDeckHud_dtor(void *arg0, s32 arg1);
void *RaceGaugeHud_dtor(void *arg0, s32 arg1);
RaceHud *RaceHud_ctor(RaceHud *self);
void *RaceHud_dtor(RaceHud *self, s32 freeMemory);
void *RaceLifeHud_dtor(void *arg0, s32 arg1);
void *RaceMonsterHud_dtor(void *arg0, s32 arg1);
void *RaceNoticeHud_dtor(void *arg0, s32 arg1);
void *RaceRankingHud_dtor(void *arg0, s32 arg1);
void *RaceReplayHud_dtor(void *arg0, s32 arg1);
void *RaceResultHud_dtor(void *arg0, s32 arg1);
s32 *RaceStatusHud_dtor(s32 *arg0, s32 arg1);
void *RaceTimeHud_dtor(void *arg0, s32 arg1);
void *RaceTitleHud_dtor(void *arg0, s32 arg1);
void *RacerStatusHud_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800676A4 size 0xA0 likely: clears seven per-view and ten shared part pointers | live: ran only where expected */
RaceHud *RaceHud_ctor(RaceHud *self) {
    self->card[0] = NULL;
    self->life[0] = NULL;
    self->gauge[0] = NULL;
    self->monster[0] = NULL;
    self->notice[0] = NULL;
    self->deck[0] = NULL;
    self->status[0] = NULL;
    self->card[1] = NULL;
    self->life[1] = NULL;
    self->gauge[1] = NULL;
    self->monster[1] = NULL;
    self->notice[1] = NULL;
    self->deck[1] = NULL;
    self->status[1] = NULL;
    self->card[2] = NULL;
    self->life[2] = NULL;
    self->gauge[2] = NULL;
    self->monster[2] = NULL;
    self->notice[2] = NULL;
    self->deck[2] = NULL;
    self->status[2] = NULL;
    self->card[3] = NULL;
    self->life[3] = NULL;
    self->gauge[3] = NULL;
    self->monster[3] = NULL;
    self->notice[3] = NULL;
    self->deck[3] = NULL;
    self->status[3] = NULL;
    self->part74 = NULL;
    self->part78 = NULL;
    self->part7C = NULL;
    self->part80 = NULL;
    self->part84 = NULL;
    self->racerStatus = NULL;
    self->part8C = NULL;
    self->part90 = NULL;
    self->result = NULL;
    self->message = NULL;
    return self;
}

/* 80067744 size 0x224 likely: deletes every HUD part | live: ran only where expected */
/* Destructor of the race screen display. Deletes the parts of each of the 4 views, then the shared parts. Frees
 * the object itself when freeMemory is above 0. */
void *RaceHud_dtor(RaceHud *self, s32 freeMemory) {
    RaceHud *viewParts;
    s32 viewNo;
    void *cardHud;
    void *timeHud;
    void *clearedHud;
    void *replayHud;
    void *racerStatusHud;
    void *mapHud;
    void *pauseMenu;
    void *resultHud;
    void *cutinHud;
    void *lifeHud;
    void *gaugeHud;
    void *monsterHud;
    void *noticeHud;
    void *deckHud;
    void *statusHud;
    void *titleHud;
    void *rankingHud;

    if (self != NULL) {
        viewParts = self;
        viewNo = 0;
        do {
            /* Parts that exist once per view. The pointer moves on by 4 bytes each round, so index 0 is always the current view. */
            cardHud = viewParts->card[0];
            if (cardHud != NULL) {
                RaceCardHud_dtor(cardHud, 1);
                viewParts->card[0] = NULL;
            }
            lifeHud = viewParts->life[0];
            if (lifeHud != NULL) {
                RaceLifeHud_dtor(lifeHud, 1);
                viewParts->life[0] = NULL;
            }
            gaugeHud = viewParts->gauge[0];
            if (gaugeHud != NULL) {
                RaceGaugeHud_dtor(gaugeHud, 1);
                viewParts->gauge[0] = NULL;
            }
            monsterHud = viewParts->monster[0];
            if (monsterHud != NULL) {
                RaceMonsterHud_dtor(monsterHud, 1);
                viewParts->monster[0] = NULL;
            }
            noticeHud = viewParts->notice[0];
            if (noticeHud != NULL) {
                RaceNoticeHud_dtor(noticeHud, 1);
                viewParts->notice[0] = NULL;
            }
            deckHud = viewParts->deck[0];
            if (deckHud != NULL) {
                RaceDeckHud_dtor(deckHud, 1);
                viewParts->deck[0] = NULL;
            }
            statusHud = viewParts->status[0];
            if (statusHud != NULL) {
                RaceStatusHud_dtor((s32 *) statusHud, 1);
                viewParts->status[0] = NULL;
            }
            viewNo += 1;
            viewParts = (RaceHud *)((s8 *)viewParts + 4);
        } while (viewNo < 4);
        /* Parts that exist only once. */
        titleHud = self->part74;
        if (titleHud != NULL) {
            RaceTitleHud_dtor(titleHud, 1);
            self->part74 = NULL;
        }
        rankingHud = self->part78;
        if (rankingHud != NULL) {
            RaceRankingHud_dtor(rankingHud, 1);
            self->part78 = NULL;
        }
        timeHud = self->part7C;
        if (timeHud != NULL) {
            RaceTimeHud_dtor(timeHud, 1);
            self->part7C = NULL;
        }
        clearedHud = self->part80;
        if (clearedHud != NULL) {
            RaceClearedHud_dtor(clearedHud, 1);
            self->part80 = NULL;
        }
        replayHud = self->part84;
        if (replayHud != NULL) {
            RaceReplayHud_dtor(replayHud, 1);
            self->part84 = NULL;
        }
        racerStatusHud = self->racerStatus;
        if (racerStatusHud != NULL) {
            RacerStatusHud_dtor(racerStatusHud, 1);
            self->racerStatus = NULL;
        }
        mapHud = self->part8C;
        if (mapHud != NULL) {
            CRaceMapHud_dtor(mapHud, 1);
            self->part8C = NULL;
        }
        pauseMenu = self->part90;
        if (pauseMenu != NULL) {
            CRacePauseMenu_dtor(pauseMenu, 1);
            self->part90 = NULL;
        }
        resultHud = self->result;
        if (resultHud != NULL) {
            RaceResultHud_dtor(resultHud, 1);
            self->result = NULL;
        }
        cutinHud = self->message;
        if (cutinHud != NULL) {
            RaceCutinHud_dtor(cutinHud, 1);
            self->message = NULL;
        }
        if (freeMemory > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
