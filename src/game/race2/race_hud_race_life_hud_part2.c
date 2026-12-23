/* game/race2/race_hud_race_life_hud_part2.c  0x80088F2C-0x80088F78. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void RaceLifeHud_Reset(void);
void RaceLifeHud_SetDigits(RaceLifeHud *self, s32 arg1);
void RaceLifeHud_Start(RaceLifeHud *self);

/* 80088F2C size 0x4 guess: empty; container Reset | live: ran only where expected */
void RaceLifeHud_Reset(void) {

}

/* 80088F30 size 0x48 tested: container Start | live: restart with +0xC0 = 0 and function off (9 others off too): stays 0; on: 1 */
void RaceLifeHud_Start(RaceLifeHud *self) {
    self->visible = 1;
    self->state = 0;
    self->digitState[0] = 0;
    self->digitState[1] = 0;
    self->digitState[2] = 0;
    self->digitState[3] = 0;
    self->unkD8 = 0;
    self->targetValue = 0;
    self->startValue = 0;
    self->shownValue = 0;
    self->flag134[0] = 0;
    self->flag134[1] = 0;
    self->flag134[2] = 0;
    self->flag134[3] = 0;
    RaceLifeHud_SetDigits(self, 0);
}
