/* game/menu/story_gp_over_task__800F4818.c: CGPOverView_dtor. Belongs to game/menu/story_gp_over_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F4818 size 0xE8 tested: frees members then delete | live: one call with flag 1 on the same view from the menu dtor when the screen is left */
#include "wb/menu.h"

typedef struct OverView {
    /* 0x0 */ CTextPaneSet *panes;  /* array */
    /* 0x4 */ void *models[3];
    /* 0x10 */ void *posModels[3];
    /* 0x1C */ void *anms[2];
} OverView;

void *CTextPaneSet_dtor(CTextPaneSet *self, s32 destroy);
void __destroy_new_array(void *array, void *dtor);

/* Destructor of the lost race view: frees its three pictures with their layout models, two animations and the
 * text panes. Frees the view too if destroy is above 0. */
void *CGPOverView_dtor(OverView *self, s32 destroy) {
    s32 i;

    if (self != NULL) {
        /* pictures and the layout models that gave their places */
        for (i = 0; i < 3; i++) {
            if (self->models[i] != NULL) {
                Model_dtor(self->models[i], 1);
                self->models[i] = NULL;
            }
            if (self->posModels[i] != NULL) {
                Model_dtor(self->posModels[i], 1);
                self->posModels[i] = NULL;
            }
        }
        /* animations of the window and the character */
        for (i = 0; i < 2; i++) {
            if (self->anms[i] != NULL) {
                Anm_dtor(self->anms[i], 1);
                self->anms[i] = NULL;
            }
        }
        /* text panes */
        if (self->panes != NULL) {
            __destroy_new_array(self->panes, CTextPaneSet_dtor);
            self->panes = NULL;
        }
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
