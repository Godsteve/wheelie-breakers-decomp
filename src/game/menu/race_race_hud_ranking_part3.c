/* game/menu/race_race_hud_ranking_part3.c  0x800E6694-0x800E6724. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void RaceRankingHud_Command(void *arg0, s32 arg1);
void RaceRankingHud_SetSlotText(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* 800E6694 size 0x14 proven: stores two text pointers of slot */
void RaceRankingHud_SetSlotText(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_r3;

    temp_r3 = arg0 + (arg1 * 4);
    M2C_FIELD(temp_r3, s32 *, 0x40C) = arg2;
    M2C_FIELD(temp_r3, s32 *, 0x42C) = arg3;
}

/* 800E66A8 size 0x7C tested: switch 0..5 sets/clears flags 2cc,37c,380 | live: 1 shows the list, 0 hides it; 2-5 only change the flags +37c and +380 (two name plates used where the list has no rows) */
void RaceRankingHud_Command(void *arg0, s32 arg1) {
    switch (arg1) {                                 /* irregular */
    case 0:
        M2C_FIELD(arg0, s32 *, 0x2CC) = 0;
        return;
    case 1:
        M2C_FIELD(arg0, s32 *, 0x2CC) = 1;
        return;
    case 2:
        M2C_FIELD(arg0, s32 *, 0x37C) = 0;
        return;
    case 3:
        M2C_FIELD(arg0, s32 *, 0x37C) = 1;
        return;
    case 4:
        M2C_FIELD(arg0, s32 *, 0x380) = 0;
        return;
    case 5:
        M2C_FIELD(arg0, s32 *, 0x380) = 1;
        return;
    }
}
