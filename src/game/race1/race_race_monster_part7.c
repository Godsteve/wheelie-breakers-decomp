/* game/race1/race_race_monster_part7.c  0x8006ECE0-0x8006ECFC. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 RaceMonster_IsFlag1D8Clear(RaceMonster *self);
void RaceMonster_SetFlag1D8(RaceMonster *self);

/* 8006ECE0 size 0x10 likely: tests byte +0x1D8 | live: ran only where expected */
s32 RaceMonster_IsFlag1D8Clear(RaceMonster *self) {
    return self->flag1D8 == 0;
}

/* 8006ECF0 size 0xC likely: sets byte +0x1D8 | live: ran only where expected */
void RaceMonster_SetFlag1D8(RaceMonster *self) {
    self->flag1D8 = 1;
}
