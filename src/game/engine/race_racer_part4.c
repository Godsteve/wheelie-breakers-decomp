/* game/engine/race_racer_part4.c  0x80028294-0x800282FC. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void RaceMonster_StartIdle(void *arg0);
void RaceMonster_Summon(void *arg0, s32 arg1, void *arg2);
void RacerDuel_ApplyTutorialSetup(RacerDuel *self, void *arg1);
void Racer_ApplyTutorialSetup(Racer *self, void *arg1);

/* 80028294 size 0x68 likely: start position and duel setup from tutorial data | live: not reached */
void Racer_ApplyTutorialSetup(Racer *self, void *arg1) {
    s16 temp_r4;

    RacerDuel_ApplyTutorialSetup(self->duel, arg1);
    temp_r4 = M2C_FIELD(arg1, s16 *, 0x44);
    if (temp_r4 >= 0) {
        RaceMonster_Summon(self->monster, (s32) temp_r4, &self->monsterPos);
        RaceMonster_StartIdle(self->monster);
    }
    M2C_FIELD(self->controller, s16 *, 8) = (s16) M2C_FIELD(arg1, s16 *, 0x4A);
}
