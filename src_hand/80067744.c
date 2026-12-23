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
