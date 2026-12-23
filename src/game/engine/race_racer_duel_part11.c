/* game/engine/race_racer_duel_part11.c  0x8003B604-0x8003B6B4. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void RacerDuel_UpdateStatusBits(RacerDuel *self);

/* 8003B604 size 0xB0 proven: fills 28C */
/* Collects the harmful effects that are running as bits: 1 speed down, 2 handling down, 4 brakes do not work, 8
 * gauge rate down. The status list of the display uses them. */
void RacerDuel_UpdateStatusBits(RacerDuel *self) {
    s32 i;

    self->statusBits = 0;
    for (i = 0; i < 20; i++) {
        if (self->effects[i].type == 0x1F && self->effects[i].time > 0) {
            self->statusBits |= 1;
        }
        if (self->effects[i].type == 0x21 && self->effects[i].time > 0) {
            self->statusBits |= 2;
        }
        if (self->effects[i].type == 0xB && self->effects[i].time > 0) {
            self->statusBits |= 8;
        }
        if (self->effects[i].type == 0xE && self->effects[i].time > 0) {
            self->statusBits |= 4;
        }
    }
}
