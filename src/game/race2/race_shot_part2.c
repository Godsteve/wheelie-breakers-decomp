/* game/race2/race_shot_part2.c  0x8009A42C-0x8009A460. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void Shot_SetDamageInfo(Shot *self, void *arg1);
void Shot_SetTarget(Shot *self, s32 arg1);

/* 8009A42C size 0x2C likely: copies 4 s16 + u32 block later passed to racer damage 80029FAC | live: ran only where expected */
void Shot_SetDamageInfo(Shot *self, void *arg1) {
    self->damage[0] = M2C_FIELD(arg1, s16 *, 0);
    self->damage[1] = M2C_FIELD(arg1, s16 *, 2);
    self->damage[2] = M2C_FIELD(arg1, s16 *, 4);
    self->damage[3] = M2C_FIELD(arg1, s16 *, 6);
    self->damageFlags = M2C_FIELD(arg1, u32 *, 8);
}

/* 8009A458 size 0x8 likely: +10C target racer; when set the homing-to-racer path is used | live: ran only where expected */
void Shot_SetTarget(Shot *self, s32 arg1) {
    self->target = (void *) arg1;
}
