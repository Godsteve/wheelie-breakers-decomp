/* game/race2/race_hud_race_result_hud_part7.c  0x80091DC4-0x80091E0C. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 RaceResultHud_IsRankingOpen(RaceResultHud *self);
void RaceResultHud_SetRewardValue(RaceResultHud *self, s32 row, s32 value);
extern const char lbl_80250FB0[];
s32 sprintf(char *dst, const char *format, ...);

/* 80091DC4 size 0x24 proven: sprintf %d%s into reward string */
/* Writes a number with its unit into one line of the reward list. */
void RaceResultHud_SetRewardValue(RaceResultHud *self, s32 row, s32 value) {
    sprintf(self->rewardText[row], &lbl_80250FB0[0x28], value, self->unitText);
}

/* 80091DE8 size 0x24 likely: state range test | live: ran only where expected */
/* Returns 1 while the first ranking is moving in or being shown (states 1 and 2). */
s32 RaceResultHud_IsRankingOpen(RaceResultHud *self) {
    return (u32) (self->state - 1) <= 1;
}
