/* game/race1/race_race_monster_part3.c  0x8006DBB4-0x8006DC08. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void MonsterAction_DrawEffects(void *arg0);
void RaceMonster_DrawEffects(RaceMonster *self);

/* 8006DBB4 size 0x54 tested: calls 80099F1C on both effect objects | live: off: attack rays missing */
void RaceMonster_DrawEffects(RaceMonster *self) {
    void *temp_r3;
    void *temp_r3_2;

    if ((s32) self->state != 0) {
        temp_r3 = self->action;
        if (temp_r3 != NULL) {
            MonsterAction_DrawEffects(temp_r3);
        }
        temp_r3_2 = self->prevAction;
        if (temp_r3_2 != NULL) {
            MonsterAction_DrawEffects(temp_r3_2);
        }
    }
}
