/* game/menu/story_gp_inter_task__800F1494.c: CGPInterView_dtor. Belongs to game/menu/story_gp_inter_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F1494 size 0x13C proven: frees models, anims, Res */
#include "wb/menu.h"

typedef struct InterView {
    /* 0x0 */ CTextPaneSet *paneSets;
    /* 0x4 */ void *models[13];
    /* 0x38 */ void *posModels[13];
    /* 0x6C */ void *anms[6];
    /* 0x84 */ void *extraAnm;
    /* 0x88 */ void *res;
    /* 0x8C */ u8 unk8C_[0x190];
    /* 0x21C */ CButtonGuide *buttonGuide;
} InterView;

void *CTextPaneSet_dtor(CTextPaneSet *self, s32 destroy);
void __destroy_new_array(void *array, void *dtor);
void *CButtonGuide_dtor(CButtonGuide *self, s32 destroy);

/* Destructor of the Intermission view: frees all models, animations, the resource, the button help and the text
 * panes. Frees the view itself too if destroy is above 0. */
void *CGPInterView_dtor(InterView *self, s32 destroy) {
    s32 i;

    if (self != NULL) {
        /* 13 pictures, each with a layout model that only gave its position */
        for (i = 0; i < 13; i++) {
            if (self->models[i] != NULL) {
                Model_dtor(self->models[i], 1);
                self->models[i] = NULL;
            }
            if (self->posModels[i] != NULL) {
                Model_dtor(self->posModels[i], 1);
                self->posModels[i] = NULL;
            }
        }
        /* two animations for each of the three menu lines */
        for (i = 0; i < 6; i++) {
            if (self->anms[i] != NULL) {
                Anm_dtor(self->anms[i], 1);
                self->anms[i] = NULL;
            }
        }
        /* shared parts of the view */
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        if (self->buttonGuide != NULL) {
            CButtonGuide_dtor(self->buttonGuide, 1);
            self->buttonGuide = NULL;
        }
        if (self->paneSets != NULL) {
            __destroy_new_array(self->paneSets, CTextPaneSet_dtor);
            self->paneSets = NULL;
        }
        /* animation of the last picture (NEW mark) */
        if (self->extraAnm != NULL) {
            Anm_dtor(self->extraAnm, 1);
            self->extraAnm = NULL;
        }
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
