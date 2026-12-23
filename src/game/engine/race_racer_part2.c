/* game/engine/race_racer_part2.c  0x800274B0-0x800274C8. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void Racer_SetStage(Racer *self, s32 arg1);

/* 800274B0 size 0x18 proven: stores 20 and gravity source */
void Racer_SetStage(Racer *self, s32 arg1) {
    RacerDuel *temp_r5;

    temp_r5 = self->duel;
    self->stage = (void *) arg1;
    if (temp_r5 != NULL) {
        M2C_FIELD(temp_r5, s32 *, 0x14) = arg1;
    }
}
