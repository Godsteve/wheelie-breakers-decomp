/* game/race1/race_race_hud__80067968.c: RaceHud_Init. Belongs to game/race1/race_race_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 80067968 size 0x3B4 likely: creates all HUD parts, sets the 0.75 wide screen scale | live: ran only where expected */
#include "wb/race1.h"

#pragma use_lmw_stmw off

typedef struct GraphicsView {
    u8 unk0[0x18];
    u8 wide; /* 0x18 16:9 picture */
} GraphicsView;
typedef struct RaceHudParts {
    s32 playerCount; /* 0x0 */
    void *cardHud[4]; /* 0x4 RaceCardHud */
    void *lifeHud[4]; /* 0x14 RaceLifeHud */
    void *gaugeHud[4]; /* 0x24 RaceGaugeHud */
    void *monsterHud[4]; /* 0x34 RaceMonsterHud */
    void *noticeHud[4]; /* 0x44 RaceNoticeHud */
    void *deckHud[4]; /* 0x54 RaceDeckHud */
    void *statusHud[4]; /* 0x64 RaceStatusHud */
    void *titleHud; /* 0x74 RaceTitleHud */
    void *rankingHud; /* 0x78 RaceRankingHud */
    void *timeHud; /* 0x7C RaceTimeHud */
    void *clearedHud; /* 0x80 RaceClearedHud */
    void *replayHud; /* 0x84 RaceReplayHud */
    void *racerStatusHud; /* 0x88 RacerStatusHud */
    void *mapHud; /* 0x8C CRaceMapHud */
    void *pauseMenu; /* 0x90 CRacePauseMenu */
    void *resultHud; /* 0x94 RaceResultHud */
    void *cutinHud; /* 0x98 RaceCutinHud */
} RaceHudParts; /* size not known, at least 0x9C */

extern GraphicsView *g_graphics;
extern RaceVec3 gRaceHudScale;
extern s32 gRaceHudWideOffset;

void *operator_new(u32 size, s32 heap);
void *RaceCardHud_ctor(void *self);
void RaceCardHud_Load(void *self, void *file, s32 player);
void RaceCardHud_Reset(void *self);
void *RaceLifeHud_ctor(void *self);
void RaceLifeHud_Load(void *self, void *file, s32 player);
void RaceLifeHud_Reset(void *self);
void *RaceGaugeHud_ctor(void *self);
void RaceGaugeHud_Load(void *self, void *file, s32 player);
void RaceGaugeHud_Reset(void *self);
void *RaceMonsterHud_ctor(void *self);
void RaceMonsterHud_Load(void *self, void *file);
void RaceMonsterHud_Empty(void *self);
void *RaceNoticeHud_ctor(void *self);
void RaceNoticeHud_Load(void *self, void *file, s32 player);
void RaceNoticeHud_Empty(void *self);
void *RaceDeckHud_ctor(void *self);
void RaceDeckHud_Load(void *self, void *file, s32 player);
void RaceDeckHud_Empty(void *self);
void *RaceStatusHud_ctor(void *self);
void RaceStatusHud_Load(void *self, void *file, s32 player);
void RaceStatusHud_Empty(void *self);
void *RaceTitleHud_ctor(void *self);
void RaceTitleHud_Create(void *self, void *file);
void RaceTitleHud_Reset(void *self);
void *RaceRankingHud_ctor(void *self);
void RaceRankingHud_Create(void *self, void *file);
void RaceRankingHud_Reset(void *self);
void *RaceTimeHud_ctor(void *self);
void RaceTimeHud_Create(void *self, void *file);
void RaceTimeHud_Reset(void *self);
void *RaceClearedHud_ctor(void *self);
void RaceClearedHud_Create(void *self, void *file);
void RaceClearedHud_Reset(void *self);
void *RaceReplayHud_ctor(void *self);
void RaceReplayHud_Create(void *self, void *file);
void RaceReplayHud_Reset(void *self);
void *RacerStatusHud_ctor(void *self);
void RacerStatusHud_Load(void *self, void *file);
void RacerStatusHud_Reset(void *self);
void *CRaceMapHud_ctor(void *self);
void CRaceMapHud_Create(void *self, void *file);
void CRaceMapHud_Reset(void *self);
void *CRacePauseMenu_ctor(void *self);
void CRacePauseMenu_Create(void *self, void *file);
void CRacePauseMenu_Reset(void *self);
void *RaceResultHud_ctor(void *self);
void RaceResultHud_Load(void *self, void *files); /* files: RaceResource */
void RaceResultHud_Reset(void *self);
void *RaceCutinHud_ctor(void *self);
void RaceCutinHud_Create(void *self, void *file);
void RaceCutinHud_Reset(void *self);

/* makes all parts of the picture in the race; a wide picture squeezes them */
void RaceHud_Init(RaceHudParts *self, void *file, s32 playerCount) {
    void *part;
    s32 i;

    if (g_graphics->wide) {
        gRaceHudScale.x = 0.75f;
        gRaceHudScale.y = gRaceHudScale.z = 1.0f;
        gRaceHudWideOffset = 30;
    } else {
        gRaceHudScale.x = gRaceHudScale.y = gRaceHudScale.z = 1.0f;
        gRaceHudWideOffset = 0;
    }
    for (i = 0; i < playerCount; i++) {
        part = operator_new(0x834, 1);
        if (part != NULL) {
            part = RaceCardHud_ctor(part);
        }
        self->cardHud[i] = part;
        RaceCardHud_Load(self->cardHud[i], file, i);
        RaceCardHud_Reset(self->cardHud[i]);
        part = operator_new(0x138, 1);
        if (part != NULL) {
            part = RaceLifeHud_ctor(part);
        }
        self->lifeHud[i] = part;
        RaceLifeHud_Load(self->lifeHud[i], file, i);
        RaceLifeHud_Reset(self->lifeHud[i]);
        part = operator_new(0x2A4, 1);
        if (part != NULL) {
            part = RaceGaugeHud_ctor(part);
        }
        self->gaugeHud[i] = part;
        RaceGaugeHud_Load(self->gaugeHud[i], file, i);
        RaceGaugeHud_Reset(self->gaugeHud[i]);
        part = operator_new(0x13C, 1);
        if (part != NULL) {
            part = RaceMonsterHud_ctor(part);
        }
        self->monsterHud[i] = part;
        RaceMonsterHud_Load(self->monsterHud[i], file);
        RaceMonsterHud_Empty(self->monsterHud[i]);
        part = operator_new(0x1DC, 1);
        if (part != NULL) {
            part = RaceNoticeHud_ctor(part);
        }
        self->noticeHud[i] = part;
        RaceNoticeHud_Load(self->noticeHud[i], file, i);
        RaceNoticeHud_Empty(self->noticeHud[i]);
        part = operator_new(0x90, 1);
        if (part != NULL) {
            part = RaceDeckHud_ctor(part);
        }
        self->deckHud[i] = part;
        RaceDeckHud_Load(self->deckHud[i], file, i);
        RaceDeckHud_Empty(self->deckHud[i]);
        part = operator_new(0x50, 1);
        if (part != NULL) {
            part = RaceStatusHud_ctor(part);
        }
        self->statusHud[i] = part;
        RaceStatusHud_Load(self->statusHud[i], file, i);
        RaceStatusHud_Empty(self->statusHud[i]);
    }
    part = operator_new(0x38, 1);
    if (part != NULL) {
        part = RaceTitleHud_ctor(part);
    }
    self->titleHud = part;
    RaceTitleHud_Create(self->titleHud, file);
    RaceTitleHud_Reset(self->titleHud);
    part = operator_new(0x4F4, 1);
    if (part != NULL) {
        part = RaceRankingHud_ctor(part);
    }
    self->rankingHud = part;
    RaceRankingHud_Create(self->rankingHud, file);
    RaceRankingHud_Reset(self->rankingHud);
    part = operator_new(0x130, 1);
    if (part != NULL) {
        part = RaceTimeHud_ctor(part);
    }
    self->timeHud = part;
    RaceTimeHud_Create(self->timeHud, file);
    RaceTimeHud_Reset(self->timeHud);
    part = operator_new(0x24, 1);
    if (part != NULL) {
        part = RaceClearedHud_ctor(part);
    }
    self->clearedHud = part;
    RaceClearedHud_Create(self->clearedHud, file);
    RaceClearedHud_Reset(self->clearedHud);
    part = operator_new(0x1C, 1);
    if (part != NULL) {
        part = RaceReplayHud_ctor(part);
    }
    self->replayHud = part;
    RaceReplayHud_Create(self->replayHud, file);
    RaceReplayHud_Reset(self->replayHud);
    part = operator_new(0x8, 1);
    if (part != NULL) {
        part = RacerStatusHud_ctor(part);
    }
    self->racerStatusHud = part;
    RacerStatusHud_Load(self->racerStatusHud, file);
    RacerStatusHud_Reset(self->racerStatusHud);
    part = operator_new(0x258, 1);
    if (part != NULL) {
        part = CRaceMapHud_ctor(part);
    }
    self->mapHud = part;
    CRaceMapHud_Create(self->mapHud, file);
    CRaceMapHud_Reset(self->mapHud);
    part = operator_new(0x20C, 1);
    if (part != NULL) {
        part = CRacePauseMenu_ctor(part);
    }
    self->pauseMenu = part;
    CRacePauseMenu_Create(self->pauseMenu, file);
    CRacePauseMenu_Reset(self->pauseMenu);
    part = operator_new(0x9B8, 1);
    if (part != NULL) {
        part = RaceResultHud_ctor(part);
    }
    self->resultHud = part;
    RaceResultHud_Load(self->resultHud, file);
    RaceResultHud_Reset(self->resultHud);
    part = operator_new(0x9C, 1);
    if (part != NULL) {
        part = RaceCutinHud_ctor(part);
    }
    self->cutinHud = part;
    RaceCutinHud_Create(self->cutinHud, file);
    RaceCutinHud_Reset(self->cutinHud);
    self->playerCount = playerCount;
}
