/* game/race1/race_race_monster_part9.c  0x8006FED8-0x80070034. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void *AnmBlend_dtor(void *self, s32 mode);
void *AnmSet_dtor(void *self, s32 mode);
void *G3dResource_dtor(G3dResource *self, s32 mode);
void *ModelGroup_dtor(void *self, s32 mode);
void *Model_dtor(void *self, s32 mode);
void *Motion_dtor(void *self, s32 mode);
void RaceMonster_DestroyModels(RaceMonster *self);

/* 8006FED8 size 0x15C likely: deletes models, animations and effects | live: ran only where expected */
/* Deletes all models, motions, blends and resources of the current monster, so that another one can be loaded.
 * The monster object itself stays. */
void RaceMonster_DestroyModels(RaceMonster *self) {
    s32 i;
    s32 j;

    /* Both detail levels. */
    for (i = 0; i < 2; i++) {
        if (self->bodyModel[i] != NULL) {
            Model_dtor(self->bodyModel[i], 1);
            self->bodyModel[i] = NULL;
        }
        if (self->cardModel[i] != NULL) {
            Model_dtor(self->cardModel[i], 1);
            self->cardModel[i] = NULL;
        }
        /* The 4 animations of the body and the effect model (cardModel). */
        for (j = 0; j < 4; j++) {
            if (self->bodyMotion[i][j] != NULL) {
                Motion_dtor(self->bodyMotion[i][j], 1);
                self->bodyMotion[i][j] = NULL;
            }
            if (self->cardMotion[i][j] != NULL) {
                Motion_dtor(self->cardMotion[i][j], 1);
                self->cardMotion[i][j] = NULL;
            }
        }
        if (self->bodyBlend[i] != NULL) {
            AnmBlend_dtor(self->bodyBlend[i], 1);
            self->bodyBlend[i] = NULL;
        }
        if (self->cardBlend[i] != NULL) {
            AnmBlend_dtor(self->cardBlend[i], 1);
            self->cardBlend[i] = NULL;
        }
        if (self->anmSet[i] != NULL) {
            AnmSet_dtor(self->anmSet[i], 1);
            self->anmSet[i] = NULL;
        }
        if (self->resource[i] != NULL) {
            G3dResource_dtor(self->resource[i], 1);
            self->resource[i] = NULL;
        }
    }
    /* The two model groups. */
    if (self->modelGroup[0] != NULL) {
        ModelGroup_dtor(self->modelGroup[0], 1);
        self->modelGroup[0] = NULL;
    }
    if (self->modelGroup[1] != NULL) {
        ModelGroup_dtor(self->modelGroup[1], 1);
        self->modelGroup[1] = NULL;
    }
}
