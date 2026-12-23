/* game/engine/race_racer_duel_part14.c  0x8003CBC0-0x8003CD28. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"


/* 8003CBC0 size 0x168 proven: clamps 0 to 9999 */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 RaceVoice_Request(void *telop, s16 racerIndex, s16 voice, u8 front);
void RacerDuel_RemoveEffect(RacerDuel *self, s32 slot);
void Racer_OnLifeZero(Racer *racer);
void Racer_StartDown(Racer *racer, s32 type);
s32 RaceManager_GetMode(RaceManager *manager);

static inline void RacerDuel_RemoveTimedEffects(RacerDuel *self) {
    s32 i;
    for (i = 0; i < 20; i++) {
        if (self->effects[i].type != 0 && self->effects[i].time > 0) {
            RacerDuel_RemoveEffect(self, i);
        }
    }
}

/* Changes the life points; a negative amount is damage. The result is at most 9999. At 0 the racer goes down,
 * and in survival mode he is out. */
void RacerDuel_AddLifePoints(RacerDuel *self, s32 amount) {
    s16 oldLife;

    /* Flag 0x1000: life points do not change. */
    if (self->flags & 0x1000) {
        return;
    }
    oldLife = self->lifePoints;
    self->lifePoints += amount;
    if (self->lifePoints > 9999) {
        self->lifePoints = 9999;
    }
    /* Count how often the life fell below 2000 (used after the race). */
    if (oldLife > 2000 && self->lifePoints < 2000) {
        self->stat428++;
    }
    /* No life left: knock the racer down and end his timed effects. */
    if (self->lifePoints <= 0) {
        Racer_StartDown(self->racer, 0);
        RacerDuel_RemoveTimedEffects(self);
        /* Mode 1 = survival. */
        if (RaceManager_GetMode(self->raceManager) != 1) {
            if (self->raceManager->soundEnabled && self->racer->soundEnabled) {
                RaceVoice_Request(self->telop, self->racerIndex, 12, 0);
            }
        } else {
            Racer_OnLifeZero(self->racer);
        }
    /* Voice kind 10: loses life. */
    } else if (self->lifePoints < oldLife) {
        if (self->raceManager->soundEnabled && self->racer->soundEnabled) {
            RaceVoice_Request(self->telop, self->racerIndex, 10, 0);
        }
    }
}
#pragma pop
