/* game/engine/race_racer_part8.c  0x8002A330-0x8002A3EC. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

s32 RacerDuel_CanBeTargeted(RacerDuel *self);
s16 RacerDuel_GetMonsterAttack(RacerDuel *self);
M2C_UNK RacerDuel_SetLifePoints(s32, s16);
s32 Racer_CanBeTargeted(Racer *self);
s16 Racer_GetDCounter(Racer *self);
s16 Racer_GetLap(Racer *self);
s16 Racer_GetLifePoints(Racer *self);
s32 Racer_GetModel(Racer *self, s32 arg1);
s16 Racer_GetMonsterAttack(Racer *self);
u8 Racer_GetWheelContact(Racer *self, s32 arg1);
s32 Racer_IsFinalLap(Racer *self);
void Racer_SetLifePoints(void *arg0, s16 arg1);

/* 8002A330 size 0x50 tested: parts 0-3 are 80, 84, 40, 44 | live: returned the four model pointers in the stated order */
s32 Racer_GetModel(Racer *self, s32 arg1) {
    Model *var_r0;

    var_r0 = NULL;
    switch (arg1) {                                 /* irregular */
    case 0:
        var_r0 = self->models80[0];
        break;
    case 1:
        var_r0 = self->models80[1];
        break;
    case 2:
        var_r0 = self->models40[0];
        break;
    case 3:
        var_r0 = self->models40[1];
        break;
    }
    return (s32) var_r0;
}

/* 8002A380 size 0xC likely: byte 500[index] | live: ran only where expected */
u8 Racer_GetWheelContact(Racer *self, s32 arg1) {
    return self->wheelContact[arg1];
}

/* 8002A38C size 0xC proven: RacerDuel lifePoints */
s16 Racer_GetLifePoints(Racer *self) {
    return self->duel->lifePoints;
}

/* 8002A398 size 0xC proven: forwards to RacerDuel */
void Racer_SetLifePoints(void *arg0, s16 arg1) {
    RacerDuel_SetLifePoints(M2C_FIELD(arg0, s32 *, 0x10), arg1);
}

/* 8002A3A4 size 0xC proven: RacerDuel dCounter */
s16 Racer_GetDCounter(Racer *self) {
    return self->duel->dCounter;
}

/* 8002A3B0 size 0x8 proven: forwards to RacerDuel */
s16 Racer_GetMonsterAttack(Racer *self) {
    return RacerDuel_GetMonsterAttack(self->duel);
}

/* 8002A3B8 size 0x8 tested: field 512, written by SetLap | live: lap value and 0 to 1 in the last lap / after the call */
s16 Racer_GetLap(Racer *self) {
    return self->lap;
}

/* 8002A3C0 size 0xC tested: flag 0x1000000 | live: lap value and 0 to 1 in the last lap / after the call */
s32 Racer_IsFinalLap(Racer *self) {
    return ((u32) self->flags >> 0x18U) & 1;
}

/* 8002A3CC size 0x20 proven: false with flag 0x100, else RacerDuel_CanBeTargeted */
s32 Racer_CanBeTargeted(Racer *self) {
    if (self->flags & 0x100) {
        return 0;
    }
    return RacerDuel_CanBeTargeted(self->duel);
}
