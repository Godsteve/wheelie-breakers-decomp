/* game/menu/race_race_hud_ranking_part2.c  0x800E60C0-0x800E6194. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void RaceRankingHud_Reset(void *arg0);
void RaceRankingHud_Start(void *arg0);

/* 800E60C0 size 0xB4 tested: clears 8 slot arrays | live: called with the list shown: list gone and all slot arrays cleared, a later Command 1 shows nothing. Runs only once at HUD setup */
void RaceRankingHud_Reset(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x2D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x2F4) = 0;
    M2C_FIELD(arg0, s32 *, 0x314) = 1;
    M2C_FIELD(arg0, s32 *, 0x334) = 0;
    M2C_FIELD(arg0, s32 *, 0x354) = 0;
    M2C_FIELD(arg0, s32 *, 0x2D8) = 0;
    M2C_FIELD(arg0, s32 *, 0x2F8) = 0;
    M2C_FIELD(arg0, s32 *, 0x318) = 1;
    M2C_FIELD(arg0, s32 *, 0x338) = 0;
    M2C_FIELD(arg0, s32 *, 0x358) = 0;
    M2C_FIELD(arg0, s32 *, 0x2DC) = 0;
    M2C_FIELD(arg0, s32 *, 0x2FC) = 0;
    M2C_FIELD(arg0, s32 *, 0x31C) = 1;
    M2C_FIELD(arg0, s32 *, 0x33C) = 0;
    M2C_FIELD(arg0, s32 *, 0x35C) = 0;
    M2C_FIELD(arg0, s32 *, 0x2E0) = 0;
    M2C_FIELD(arg0, s32 *, 0x300) = 0;
    M2C_FIELD(arg0, s32 *, 0x320) = 1;
    M2C_FIELD(arg0, s32 *, 0x340) = 0;
    M2C_FIELD(arg0, s32 *, 0x360) = 0;
    M2C_FIELD(arg0, s32 *, 0x2E4) = 0;
    M2C_FIELD(arg0, s32 *, 0x304) = 0;
    M2C_FIELD(arg0, s32 *, 0x324) = 1;
    M2C_FIELD(arg0, s32 *, 0x344) = 0;
    M2C_FIELD(arg0, s32 *, 0x364) = 0;
    M2C_FIELD(arg0, s32 *, 0x2E8) = 0;
    M2C_FIELD(arg0, s32 *, 0x308) = 0;
    M2C_FIELD(arg0, s32 *, 0x328) = 1;
    M2C_FIELD(arg0, s32 *, 0x348) = 0;
    M2C_FIELD(arg0, s32 *, 0x368) = 0;
    M2C_FIELD(arg0, s32 *, 0x2EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x30C) = 0;
    M2C_FIELD(arg0, s32 *, 0x32C) = 1;
    M2C_FIELD(arg0, s32 *, 0x34C) = 0;
    M2C_FIELD(arg0, s32 *, 0x36C) = 0;
    M2C_FIELD(arg0, s32 *, 0x2F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x310) = 0;
    M2C_FIELD(arg0, s32 *, 0x330) = 1;
    M2C_FIELD(arg0, s32 *, 0x350) = 0;
    M2C_FIELD(arg0, s32 *, 0x370) = 0;
    M2C_FIELD(arg0, s32 *, 0x384) = 2;
}

/* 800E6174 size 0x20 tested: active flags | live: runs at each restart; called with the list shown: list gone, slot data stay */
void RaceRankingHud_Start(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x378) = 1;
    M2C_FIELD(arg0, s32 *, 0x2D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x2CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x37C) = 0;
    M2C_FIELD(arg0, s32 *, 0x380) = 0;
}
