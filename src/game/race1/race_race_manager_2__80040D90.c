/* game/race1/race_race_manager_2__80040D90.c: RaceManager_TriggerMonsterEffectsOfOthers. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80040D90 size 0x74 tested: loops over all other racers and calls 8003526C on their duel object | live: presum: 3 summons give 3 calls and 21 RacerDuel_TriggerMonsterEffect (7 others each); off: 0, traps unchanged */
#include "wb/race1.h"

void *Racer_GetDuel(void *racer);

/* Lets the monsters of all other racers react to an event caused by racerNo. */
void RaceManager_TriggerMonsterEffectsOfOthers(RaceManager *self, s32 trigger, s32 value, s32 racerNo) {
    s32 i;

    for (i = 0; i < self->racerCount; i++) {
        if (racerNo != i) {
            RacerDuel_TriggerMonsterEffect(Racer_GetDuel(self->racers[i]), trigger, value, racerNo);
        }
    }
}
