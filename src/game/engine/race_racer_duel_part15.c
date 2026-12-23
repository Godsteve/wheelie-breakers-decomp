/* game/engine/race_racer_duel_part15.c  0x8003CFEC-0x8003D064. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void RaceManager_SetHudStatusFlag14C(RaceManager *self, s32 arg1, s32 arg2);
void RacerDuel_SendStatusToHud(RacerDuel *self);

/* 8003CFEC size 0x78 likely: status 1, 2 or none to manager event 800482C0 | live: ran only where expected */
void RacerDuel_SendStatusToHud(RacerDuel *self) {
    s32 var_r4;

    var_r4 = 0;
    if ((s32) self->barrierTypes[0] != 0) {
        var_r4 = 1;
    }
    if ((s32) self->barrierTypes[1] != 0) {
        var_r4 = 1;
    }
    if ((s32) self->statusBits != 0) {
        var_r4 = 2;
    }
    if (var_r4 == 1) {
        RaceManager_SetHudStatusFlag14C(self->raceManager, (s32) self->racerIndex, 5);
        return;
    }
    if (var_r4 == 2) {
        RaceManager_SetHudStatusFlag14C(self->raceManager, (s32) self->racerIndex, 7);
        return;
    }
    RaceManager_SetHudStatusFlag14C(self->raceManager, (s32) self->racerIndex, 4);
}
