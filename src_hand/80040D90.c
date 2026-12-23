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
