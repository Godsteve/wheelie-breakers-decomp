/* game/race1/race_race_monster__8006CCEC.c: RaceMonster_ctor. Belongs to game/race1/race_race_monster.c, kept apart because its declarations differ from its neighbours'. */
/* 8006CCEC size 0xE4 likely: clears models, animations and effects, card -1 | live: ran only where expected */
#include "wb/race1.h"

/* Constructor of the monster beside a bike. Everything is empty; there are two sets of models, one per detail
 * level. */
void *RaceMonster_ctor(RaceMonster *self) {
    s32 i, j;

    Mtx34_ctor(self->mtx);
    for (i = 0; i < 2; i++) {
        self->modelGroup[i] = NULL;
    }
    for (i = 0; i < 2; i++) {
        self->modelBuffer[i][0] = NULL;
        self->modelBuffer[i][1] = NULL;
        self->bodyModel[i] = NULL;
        self->resource[i] = NULL;
        self->cardModel[i] = NULL;
        /* 4 animations each for the body and the effect model (cardModel). */
        for (j = 0; j < 4; j++) {
            self->bodyMotion[i][j] = NULL;
            self->cardMotion[i][j] = NULL;
        }
        self->bodyBlend[i] = NULL;
        self->cardBlend[i] = NULL;
        self->anmSet[i] = NULL;
    }
    /* -1 = no monster on the field. */
    self->cardId = -1;
    self->actionA = NULL;
    self->actionB = NULL;
    self->action = NULL;
    self->prevAction = NULL;
    *(s32 *)&self->unk1C7[1] = 0;
    self->dt = 1.0f / 60.0f;
    return self;
}
