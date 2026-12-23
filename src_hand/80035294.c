s32 RaceMonster_ApplyEffectsOfCard(void *monster, s32 cardId, s32 trigger, s32 side, s32 racerNo);

/* Lets the monster object carry out the effects of a given card for an event. This also works without a monster
 * on the field. */
void RacerDuel_TriggerMonsterEffectEx(RacerDuel *self, s32 cardId, s32 trigger, s32 side, s32 racerNo) {
    if (self->racer->finishState == 0) {
        RaceMonster_ApplyEffectsOfCard(self->monster, cardId, trigger, side, racerNo);
    }
}
