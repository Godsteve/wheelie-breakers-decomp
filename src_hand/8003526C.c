s32 RaceMonster_ApplyCardEffects(void *monster, s32 trigger, s32 side, s32 racerNo);

/* Lets the field monster use its own effects when something happens. trigger is the kind of event, racerNo the
 * other racer. Nothing happens without a monster or when the race is over for this racer. */
void RacerDuel_TriggerMonsterEffect(RacerDuel *self, s32 trigger, s32 side, s32 racerNo) {
    if (self->racer->finishState == 0 && self->fieldMonster >= 0) {
        RaceMonster_ApplyCardEffects(self->monster, trigger, side, racerNo);
    }
}
