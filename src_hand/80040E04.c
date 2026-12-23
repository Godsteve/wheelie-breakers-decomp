void RacerDuel_CheckTraps(void *duel, s32 trigger, s32 value, s32 racerNo);

/* Lets the set traps of all other racers react to an event caused by racerNo. */
void RaceManager_CheckTrapsOfOthers(RaceManager *self, s32 trigger, s32 value, s32 racerNo) {
    s32 i;

    for (i = 0; i < self->racerCount; i++) {
        if (racerNo != i) {
            RacerDuel_CheckTraps(Racer_GetDuel(self->racers[i]), trigger, value, racerNo);
        }
    }
}
