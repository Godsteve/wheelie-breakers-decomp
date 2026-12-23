/* game/race1/race_race_manager_2__800478D0.c: RaceManager_CalcBattlePoints. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800478D0 size 0x2BC tested: fills the battle point lines of the result screen | live: off before the goal: all numbers of the BP Acquired page are empty; on: 10BP and total */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
/* RaceSetup with the two fields that select the reward */
typedef struct RaceSetupEx {
    u8 unk0[0x20];
    s32 rewardMode; /* 0x20 0 story race, 1 grand prix, else versus */
    s32 rewardNo; /* 0x24 number of the story race or of the grand prix race */
} RaceSetupEx;
typedef struct DuelResultView {
    u8 unk0[0x430];
    s32 monstersSummoned;  /* 0x430 */
    s32 unk434;            /* 0x434 */
    s32 unk438;            /* 0x438 */
    s32 unk43C;            /* 0x43C, 500 points from 20000 */
    s32 unk440;            /* 0x440 */
} DuelResultView;
typedef struct SaveSlotView {
    u8 unk0[0x920];
    s16 cupPoints[4][8];   /* 0x920 */
} SaveSlotView;
/* the constant tables of the file, in their original order */
extern const s32 s_countdownFrames[4] = {180, 120, 60, 0};
extern const char sIntroRiderAnimNames[7][0x80] = {
    "w99_c01_Player",
    "w99_c03_Aki",
    "w99_c04_Lua",
    "w99_c05_Luka",
    "w99_c07_Jaguar",
    "w99_c10_Takasu",
    "w99_c12_Jill",
};
extern const char sStartCamNames[17][0x20] = {
    "c01_Start_Cam",
    "c00_Start_Cam",
    "c02_Start_Cam",
    "c06_Start_Cam",
    "c03_Start_Cam",
    "c04_Start_Cam",
    "c05_Start_Cam",
    "c08_Start_Cam",
    "c09_Start_Cam",
    "c10_Start_Cam",
    "c11_Start_Cam",
    "c12_Start_Cam",
    "c07_Start_Cam",
    "c13_Start_Cam",
    "c14_Start_Cam",
    "c15_Start_Cam",
    "c01_Start_Cam_SV",
};
extern const s32 sUnk80244B18[16] = {0, 0, 0, 0, 1, 1, 1, 0, 0, 1, 0, 1, 1, 0, 0, 0};
extern const s32 sRankingPoints[8] = {20, 15, 12, 10, 8, 5, 3, 1};
extern const s32 sStoryRankPoints[8] = {300, 100, 0, 0, 0, 0, 0, 0};
extern const s32 sGrandPrixRankPoints[8] = {500, 200, 100, 80, 60, 40, 20, 10};
extern const s32 sVsRankPoints[8][8] = { /* by number of racers */
    {0, 0, 0, 0, 0, 0, 0, 0},
    {300, 100, 0, 0, 0, 0, 0, 0},
    {300, 100, 80, 0, 0, 0, 0, 0},
    {300, 100, 80, 60, 0, 0, 0, 0},
    {500, 200, 100, 80, 60, 0, 0, 0},
    {500, 200, 100, 80, 60, 40, 0, 0},
    {500, 200, 100, 80, 60, 40, 20, 0},
    {500, 200, 100, 80, 60, 40, 20, 10},
};

extern void *gGameData;
DuelResultView *Racer_GetDuel(void *racer);
s32 Racer_GetRank(void *racer);
s32 RaceRanking_GetLapBonus(void *ranking, s32 racerNo);
s32 GameData_CheckFlag880(void *gameData, s32 flag);
SaveSlotView *GameData_GetActiveSlot(void *gameData);
s32 GameData_GetGrandPrix(void *gameData);
void GameData_AddDp(void *gameData, s32 points);
void RaceResultHud_SetRewardValue(void *hud, s32 row, s32 value);

/* adds up the reward points of player 1 and shows them on the result screen */
void RaceManager_CalcBattlePoints(RaceManager *self) {
    DuelResultView *duel = Racer_GetDuel(self->racers[0]);
    s32 summonPoints = duel->monstersSummoned * 20;
    s32 points434 = duel->unk434 * 10;
    s32 points438 = duel->unk438 * 20;
    s32 damagePoints = 0;
    s32 points440;
    s32 rankPoints;
    s32 lapPoints;
    s32 clearPoints;
    s32 rank;

    if (duel->unk43C >= 20000) {
        damagePoints = 500;
    }
    points440 = duel->unk440 * 50;
    rank = Racer_GetRank(self->racers[0]);
    if (((RaceSetupEx *)self->setup)->rewardMode == 0) {
        rankPoints = sStoryRankPoints[rank];
    } else if (((RaceSetupEx *)self->setup)->rewardMode == 1) {
        rankPoints = sGrandPrixRankPoints[rank];
    } else {
        rankPoints = sVsRankPoints[self->racerCount - 1][rank];
    }
    lapPoints = RaceRanking_GetLapBonus(self->ranking, 0);
    clearPoints = 0;
    if (((RaceSetupEx *)self->setup)->rewardMode == 0) {
        if (((RaceSetupEx *)self->setup)->rewardNo >= 10) {
            s32 flag = 0x400;

            if (((RaceSetupEx *)self->setup)->rewardNo == 11) {
                flag = 0x800;
            }
            if (!GameData_CheckFlag880(gGameData, flag) && Racer_GetRank(self->racers[0]) == 0) {
                clearPoints = 2000;
            }
        }
    } else if (((RaceSetupEx *)self->setup)->rewardMode == 1) {
        SaveSlotView *slot;
        s32 cup;
        s16 total;
        s32 winner;
        s32 i;

        slot = GameData_GetActiveSlot(gGameData);
        cup = GameData_GetGrandPrix(gGameData);
        total = self->points[0] + slot->cupPoints[cup][0];
        winner = 1;
        for (i = 1; i < self->racerCount; i++) {
            if ((s16)(self->points[i] + slot->cupPoints[cup][i]) > total) {
                winner = 0;
                break;
            }
        }
        if (winner) {
            if (((RaceSetupEx *)self->setup)->rewardNo == 3) {
                clearPoints = 500;
            } else if (((RaceSetupEx *)self->setup)->rewardNo == 8) {
                clearPoints = 1000;
            } else if (((RaceSetupEx *)self->setup)->rewardNo == 13) {
                clearPoints = 2000;
            } else if (((RaceSetupEx *)self->setup)->rewardNo == 17) {
                clearPoints = 3000;
            }
        }
    }
    void *hud = self->hud->result;
    s32 total = rankPoints + summonPoints + points434 + points438 + damagePoints + points440 + lapPoints + clearPoints;
    RaceResultHud_SetRewardValue(hud, 0, rankPoints);
    RaceResultHud_SetRewardValue(hud, 1, summonPoints);
    RaceResultHud_SetRewardValue(hud, 2, points434);
    RaceResultHud_SetRewardValue(hud, 3, points438);
    RaceResultHud_SetRewardValue(hud, 4, damagePoints);
    RaceResultHud_SetRewardValue(hud, 5, points440);
    RaceResultHud_SetRewardValue(hud, 6, lapPoints);
    RaceResultHud_SetRewardValue(hud, 7, clearPoints);
    RaceResultHud_SetRewardValue(hud, 8, total);
    GameData_AddDp(gGameData, total);
}
}
#pragma cplusplus reset
