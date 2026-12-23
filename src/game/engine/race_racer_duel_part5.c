/* game/engine/race_racer_duel_part5.c  0x8003526C-0x800352B0. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

s32 RaceMonster_ApplyCardEffects(void *monster, s32 trigger, s32 side, s32 racerNo);
s32 RaceMonster_ApplyEffectsOfCard(void *monster, s32 cardId, s32 trigger, s32 side, s32 racerNo);
void RacerDuel_TriggerMonsterEffect(RacerDuel *self, s32 trigger, s32 side, s32 racerNo);
void RacerDuel_TriggerMonsterEffectEx(RacerDuel *self, s32 cardId, s32 trigger, s32 side, s32 racerNo);

/* 8003526C size 0x28 proven: needs a field monster, calls 8006DC08 */
/* Lets the field monster use its own effects when something happens. trigger is the kind of event, racerNo the
 * other racer. Nothing happens without a monster or when the race is over for this racer. */
void RacerDuel_TriggerMonsterEffect(RacerDuel *self, s32 trigger, s32 side, s32 racerNo) {
    if (self->racer->finishState == 0 && self->fieldMonster >= 0) {
        RaceMonster_ApplyCardEffects(self->monster, trigger, side, racerNo);
    }
}

/* 80035294 size 0x1C likely: calls Monster 8006DEE8 | live: ran only where expected */
/* Lets the monster object carry out the effects of a given card for an event. This also works without a monster
 * on the field. */
void RacerDuel_TriggerMonsterEffectEx(RacerDuel *self, s32 cardId, s32 trigger, s32 side, s32 racerNo) {
    if (self->racer->finishState == 0) {
        RaceMonster_ApplyEffectsOfCard(self->monster, cardId, trigger, side, racerNo);
    }
}
