/* game/menu/title_opening__800ED4D0.c: COpening_ReleaseCut. Belongs to game/menu/title_opening.c, kept apart because its declarations differ from its neighbours'. */
/* 800ED4D0 size 0x128 proven: deletes models, anims, effects */
#include "wb/menu.h"

typedef struct Opening {
    /* 0x0 */ u8 unk0_[0x30];
    /* 0x30 */ void *sceneRes;
    /* 0x34 */ void *res[100];
    /* 0x1C4 */ void *models[100];
    /* 0x354 */ void *subModels[100];
    /* 0x4E4 */ void *anmSets[100];
    /* 0x674 */ void *subAnmSets[100];
    /* 0x804 */ u8 unk804_[0x12C0];
    /* 0x1AC4 */ void *skyModel;
    /* 0x1AC8 */ u8 unk1AC8_[0x4];
    /* 0x1ACC */ void *effects[100];
} Opening;

void *AnmSet_dtor(void *self, s32 destroy);
void *Effect_dtor(void *self, s16 destroy);

/* Frees everything that belongs to one cut of the opening demo: scene file, models, animations, effects and
 * sky. */
void COpening_ReleaseCut(Opening *self) {
    s32 i;

    if (self->sceneRes != NULL) {
        G3dResource_dtor(self->sceneRes, 1);
        self->sceneRes = NULL;
    }
    for (i = 0; i < 100; i++) {
        if (self->res[i] != NULL) {
            G3dResource_dtor(self->res[i], 1);
            self->res[i] = NULL;
        }
        if (self->models[i] != NULL) {
            Model_dtor(self->models[i], 1);
            self->models[i] = NULL;
        }
        if (self->subModels[i] != NULL) {
            Model_dtor(self->subModels[i], 1);
            self->subModels[i] = NULL;
        }
        if (self->anmSets[i] != NULL) {
            AnmSet_dtor(self->anmSets[i], 1);
            self->anmSets[i] = NULL;
        }
        if (self->subAnmSets[i] != NULL) {
            AnmSet_dtor(self->subAnmSets[i], 1);
            self->subAnmSets[i] = NULL;
        }
        if (self->effects[i] != NULL) {
            Effect_dtor(self->effects[i], 1);
            self->effects[i] = NULL;
        }
    }
    if (self->skyModel != NULL) {
        Model_dtor(self->skyModel, 1);
        self->skyModel = NULL;
    }
}
