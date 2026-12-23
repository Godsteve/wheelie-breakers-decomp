/* game/engine/race_racer_duel_part8.c  0x80038804-0x80038814. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void RacerDuel_AddGaugeRate(RacerDuel *self, s32 arg1);

/* 80038804 size 0x10 proven: 12A += value */
void RacerDuel_AddGaugeRate(RacerDuel *self, s32 arg1) {
    self->gaugeRate += arg1;
}
