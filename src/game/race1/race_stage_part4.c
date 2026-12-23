/* game/race1/race_stage_part4.c  0x80050994-0x80050A8C. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void Stage_Reset(Stage *self);
void Stage_UpdatePoints(Stage *self);

/* 80050994 size 0x5C tested: resets draw and action points | live: off: taken points stay taken at restart */
/* Makes all draw points and action points ready again and clears the flags of the course. */
void Stage_Reset(Stage *self) {
    s32 i;

    for (i = 0; i < self->drawPointCount; i++) {
        self->drawPointFlags[i] = 0;
    }
    for (i = 0; i < self->actionPointCount; i++) {
        self->actionPointFlags[i] = 0;
    }
    self->flags = 0;
}

/* 800509F0 size 0x9C tested: counts respawn timers and animates points | live: off: respawn timers frozen */
/* Brings back draw points and action points that were taken. Flag 1 = taken; it is cleared when the timer of
 * the point runs out. */
void Stage_UpdatePoints(Stage *self) {
    s32 i;

    for (i = 0; i < self->drawPointCount; i++) {
        if (self->drawPointFlags[i] & 1) {
            if (--self->drawPointTimer[i] < 0) {
                self->drawPointFlags[i] &= ~1;
            }
        }
    }
    for (i = 0; i < self->actionPointCount; i++) {
        if (self->actionPointFlags[i] & 1) {
            if (--self->actionPointTimer[i] < 0) {
                self->actionPointFlags[i] &= ~1;
            }
        }
    }
}
