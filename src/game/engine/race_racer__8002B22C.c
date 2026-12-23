/* game/engine/race_racer__8002B22C.c: Racer_ApplyStatus. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002B22C size 0x198 proven: switch over card effect ids, then RacerDuel_AddEffect */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
void Racer_SetBoost(Racer *self, s32 on, s32 level);
void RacerDuel_AddGaugeRate(RacerDuel *self, s32 amount);
void RacerDuel_SetBarrier(RacerDuel *self, s32 enable);
void RacerDuel_SetFlag80000(RacerDuel *self, s32 enable);
void RacerDuel_SetFlag1000000(RacerDuel *self, s32 enable);
void RacerDuel_StartBarrierEffect(RacerDuel *self, s16 effectId);
void RacerDuel_AddEffect(RacerDuel *self, s32 id, s16 type, s16 value, s16 value2, s16 time);
void RaceMonster_AddAttack(void *monster, s32 amount);
void RaceMonster_AddDefense(void *monster, s32 amount);
void BikeEngine_SetSpeedLevel(void *engine, s32 level);
void BikeEngine_SetAccelLevel(void *engine, s32 level);
void BikeWheel_SetHandlingLevel(void *wheel, s32 level);

static inline void AddHandlingLevel(Racer *self, s32 amount) {
    s32 i;

    self->handlingLevel += amount;
    for (i = 0; i < 2; i++) {
        BikeWheel_SetHandlingLevel(self->wheels[i], self->handlingLevel);
    }
}

/* starts the lasting effect of a card; effect ids are listed in docs/regions/engine.md */
void Racer_ApplyStatus(Racer *self, s32 id, s16 type, s16 value, s16 value2, s16 time) {
    switch (type) {
    case 10:
    case 11:
        RacerDuel_AddGaugeRate(self->duel, value);
        break;
    case 12:
        Racer_SetBoost(self, 1, value - 1);
        break;
    case 13:
        self->spinning = 1;
        self->spinTimer = 40;
        self->noAccelTimer = 0;
        self->speedLimit = -1.0f;
        break;
    case 14:
        self->flags |= 0x40000;
        break;
    case 21:
        RacerDuel_SetBarrier(self->duel, 1);
        break;
    case 23:
        RacerDuel_SetFlag80000(self->duel, 1);
        break;
    case 26:
    case 27:
        RaceMonster_AddAttack(self->monster, value);
        break;
    case 28:
    case 29:
        RaceMonster_AddDefense(self->monster, value);
        break;
    case 30:
    case 31:
        self->speedLevel += value;
        BikeEngine_SetSpeedLevel(self->engine, self->speedLevel);
        break;
    case 32:
    case 33:
        AddHandlingLevel(self, value);
        break;
    case 34:
    case 35:
        self->accelLevel += value;
        BikeEngine_SetAccelLevel(self->engine, self->accelLevel);
        break;
    case 36:
        RacerDuel_StartBarrierEffect(self->duel, 43);
        break;
    case 40:
        RacerDuel_SetFlag1000000(self->duel, 1);
        break;
    case 6:
    case 46:
        break;
    }
    RacerDuel_AddEffect(self->duel, id, type, value, value2, time);
}
