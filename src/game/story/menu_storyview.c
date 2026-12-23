/* game/story/menu_storyview.c  0x800B7F4C-0x800B80E8. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void StoryView_ctor(void);

/* 800B7F4C size 0x4 likely: called right after new; class name invented | live: ran only where expected */
void StoryView_ctor(void) {

}

/* 800B7F50 size 0x198 tested: frees models, anims and resource file; class name invented | live: story menu left: deleted, same address */
void Model_dtor(void *self, s32 flag);
void Anm_dtor(void *self, s32 flag);
void G3dResource_dtor(void *self, s32 flag);
void __dl__FPv(void *ptr);
void *CButtonGuide_dtor(void *self, s32 flag);
void __destroy_new_array(void *array, void *dtor);
extern void *CTextPaneSet_dtor(void *, s32);

typedef struct StoryMenuView {
    void *textPanes;            /* 0x000 */
    void *models[3];            /* 0x004 */
    void *layoutModels[3];      /* 0x010 */
    void *anims[12];            /* 0x01C */
    void *guideModels[1];       /* 0x04C */
    void *guideLayouts[1];      /* 0x050 */
    void *charModel;            /* 0x054 */
    void *charLayout;           /* 0x058 */
    void *res;                  /* 0x05C */
    u8 unk60[0x46C];
    void *guide;                /* 0x4CC */
} StoryMenuView;

/* Destructor of the story menu view. Frees everything the view owns; the memory of the view itself is freed
 * only when flag is above 0. */
StoryMenuView *StoryView_dtor(StoryMenuView *self, s32 flag) {
    s32 i;
    s32 j;

    if (self != NULL) {
        /* Two buttons and the window, and the models that were only read for the layout. */
        for (i = 0; i < 3; i++) {
            if (self->models[i] != NULL) {
                Model_dtor(self->models[i], 1);
                self->models[i] = NULL;
            }
            if (self->layoutModels[i] != NULL) {
                Model_dtor(self->layoutModels[i], 1);
                self->layoutModels[i] = NULL;
            }
        }
        for (i = 0; i < 12; i++) {
            if (self->anims[i] != NULL) {
                Anm_dtor(self->anims[i], 1);
                self->anims[i] = NULL;
            }
        }
        /* The button help. */
        for (i = 0; i < 1; i++) {
            if (self->guideModels[i] != NULL) {
                Model_dtor(self->guideModels[i], 1);
                self->guideModels[i] = NULL;
            }
            if (self->guideLayouts[i] != NULL) {
                Model_dtor(self->guideLayouts[i], 1);
                self->guideLayouts[i] = NULL;
            }
        }
        for (j = 0; j < 12; j++) { /* the count of the animations, once is enough */
            if (self->charModel != NULL) {
                Model_dtor(self->charModel, 1);
                self->charModel = NULL;
            }
            if (self->charLayout != NULL) {
                Model_dtor(self->charLayout, 1);
                self->charLayout = NULL;
            }
        }
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        /* The places of the texts, an array made with new[]. */
        if (self->textPanes != NULL) {
            __destroy_new_array(self->textPanes, CTextPaneSet_dtor);
            self->textPanes = NULL;
        }
        if (self->guide != NULL) {
            CButtonGuide_dtor(self->guide, 1);
            self->guide = NULL;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
