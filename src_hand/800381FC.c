s32 RaceMonster_ReduceLife(void *monster, s32 damage);
s32 RaceVoice_Request(void *telop, s16 racerIndex, s16 voice, u8 front);

/* Damages the field monster. Returns 1 when there was a monster to hit. */
s32 RacerDuel_DamageMonster(RacerDuel *self, s32 damage) {
    s32 result = 0;

    if (self->fieldMonster >= 0) {
        if (RaceMonster_ReduceLife(self->monster, damage)) {
            if (self->raceManager->soundEnabled && self->racer->soundEnabled) {
                /* Voice kind 11: monster damaged. */
                RaceVoice_Request(self->telop, self->racerIndex, 11, 0);
            }
        }
        result = 1;
    }
    return result;
}
