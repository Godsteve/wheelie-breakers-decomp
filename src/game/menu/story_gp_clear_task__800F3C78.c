/* game/menu/story_gp_clear_task__800F3C78.c: CGPClearView_dtor. Belongs to game/menu/story_gp_clear_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F3C78 size 0xE4 tested: frees members then delete | live: one call with flag 1 on the same view from the menu dtor when the screen is left */
#include "wb/menu.h"

typedef struct ClearView {
    /* 0x0 */ void *models[5];
    /* 0x14 */ void *posModels[5];
    /* 0x28 */ void *res;
    /* 0x2C */ void *anms[4];
} ClearView;

/* Destructor of the view for a won cup: frees five pictures with their layout models, the resource and four
 * animations. Frees the view too if destroy is above 0. */
void *CGPClearView_dtor(ClearView *self, s32 destroy) {
    s32 i;

    if (self != NULL) {
        /* picture 0 is the background, 1-4 belong to the four cups */
        for (i = 0; i < 5; i++) {
            if (self->models[i] != NULL) {
                Model_dtor(self->models[i], 1);
                self->models[i] = NULL;
            }
            if (self->posModels[i] != NULL) {
                Model_dtor(self->posModels[i], 1);
                self->posModels[i] = NULL;
            }
        }
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        /* one animation per cup picture */
        for (i = 0; i < 4; i++) {
            if (self->anms[i] != NULL) {
                Anm_dtor(self->anms[i], 1);
                self->anms[i] = NULL;
            }
        }
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
