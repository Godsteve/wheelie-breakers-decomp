/* game/race1/race_race_manager_2__80043C08.c: RaceManager_SetupResultRanking. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80043C08 size 0x360 tested: builds the final order and points with the ranking point table 80244B58 | live: off: racers that finish after the result opened show ---- */
#include "wb/race1.h"

/* wb-flags: -ipa file */
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct SaveSlotView {
    u8 unk0[0x920];
    s16 cupPoints[4][8]; /* 0x920 [cup][racer] */
} SaveSlotView;
typedef struct RacerSetupView {
    s32 unk0;
    s32 characterId;  /* 0x30 in RaceSetup */
    u8 unk8[0x24];
    const char *name; /* 0x58 in RaceSetup */
    s32 unk30;
} RacerSetupView;
typedef struct RaceSetupView {
    s32 mode;
    u8 unk4[0x1C];
    s32 raceMode;     /* 0x20 */
    u8 unk24[8];
    RacerSetupView racers[8]; /* 0x2C */
} RaceSetupView;
typedef struct RacerView { u8 unk0[0x579]; u8 retired; } RacerView;
typedef struct RaceManagerView { u8 unk0[0x11C]; s32 finishPlace[8]; } RaceManagerView;
#define VIEW(self) ((RaceManagerView *)(self))
#define SETUP(self) ((RaceSetupView *)(self)->setup)

extern void *gGameData;
extern s32 sRankingPoints[8];
s32 RaceResultHud_IsRankingOpen(void *hud);
void RaceResultHud_SetEntry(void *hud, s32 row, s32 characterId, s32 place, s32 mark, s32 playerIcon, s32 retired, s32 a, f32 time, f32 points, f32 total);
void RaceResultHud_SetEntryName(void *hud, s32 row, const char *name);
SaveSlotView *GameData_GetActiveSlot(void *gameData);
s32 GameData_GetGrandPrix(void *gameData);
s32 RaceRanking_GetRacerAtPlace(void *ranking, s32 place);
u32 RaceRanking_GetFinishTime(void *ranking, s32 racerNo);
s32 RaceRanking_GetPlace(void *ranking, s32 racerNo);
u32 Racer_GetFlags(void *racer);

static inline void *GetResultHud(RaceManager *self) {
    return self->hud->result;
}

/* Fills the ranking list after a race: one line for each place with name, time and points. The points of this
 * race are remembered here; for a Grand Prix they are added to the save data later. */
void RaceManager_SetupResultRanking(RaceManager *self) {
    void *hud = GetResultHud(self);
    SaveSlotView *slot;
    s32 cup;

    if (!RaceResultHud_IsRankingOpen(hud)) {
        return;
    }
    slot = GameData_GetActiveSlot(gGameData);
    cup = GameData_GetGrandPrix(gGameData);
    /* Mode 0 = normal race. */
    if (self->setup->mode == 0) {
        s32 i;

        for (i = 0; i < self->racerCount; i++) {
            s32 racerNo = RaceRanking_GetRacerAtPlace(self->ranking, i);
            u32 time = RaceRanking_GetFinishTime(self->ranking, racerNo);
            s32 characterId = SETUP(self)->racers[racerNo].characterId;
            s32 mark = 0;
            /* Points for places 1 to 8: 20, 15, 12, 10, 8, 5, 3, 1. */
            f32 points = sRankingPoints[i];
            f32 total = slot->cupPoints[cup][racerNo];
            s32 playerIcon = racerNo;
            s32 retired;

            self->points[racerNo] = points;
            if (racerNo >= self->humanCount) {
                /* Icons 0 to 3 are the human players, 4 is the computer. */
                playerIcon = 4;
            }
            retired = 0;
            if (((RacerView *)self->racers[racerNo])->retired) {
                retired = 1;
            }
            /* Race mode 0 (story): the first place gets mark 1, all others mark 2. */
            if (SETUP(self)->raceMode == 0) {
                if (i == 0) {
                    mark = 1;
                } else if (i != 0) {
                    mark = 2;
                }
            }
            RaceResultHud_SetEntry(hud, i, characterId, i, mark, playerIcon, retired, 0, time, points, total);
            RaceResultHud_SetEntryName(hud, i, SETUP(self)->racers[racerNo].name);
        }
    /* Mode 1 = survival. */
    } else if (self->setup->mode == 1) {
        s32 i;

        for (i = 0; i < self->racerCount; i++) {
            s32 racerNo = RaceRanking_GetRacerAtPlace(self->ranking, i);
            f32 time = RaceRanking_GetFinishTime(self->ranking, racerNo);
            s32 characterId = SETUP(self)->racers[racerNo].characterId;
            s32 mark = 0;
            s32 playerIcon;
            s32 retired;
            f32 points;
            f32 total;

            if (Racer_GetFlags(self->racers[racerNo]) & 0x400) {
                /* Mark 3 = retired (racer flag 0x400). */
                mark = 3;
            }
            points = sRankingPoints[i];
            total = slot->cupPoints[cup][racerNo];
            playerIcon = racerNo;
            self->points[racerNo] = points;
            if (racerNo >= self->humanCount) {
                playerIcon = 4;
            }
            retired = 0;
            if (((RacerView *)self->racers[racerNo])->retired) {
                retired = 1;
            }
            RaceResultHud_SetEntry(hud, i, characterId, i, mark, playerIcon, retired, 0, time, points, total);
            RaceResultHud_SetEntryName(hud, i, SETUP(self)->racers[racerNo].name);
        }
    }
    /* Remember the places, but not in a replay. */
    if (!self->replayMode) {
        s32 i;

        for (i = 0; i < self->racerCount; i++) {
            VIEW(self)->finishPlace[i] = RaceRanking_GetPlace(self->ranking, i);
        }
    }
}
