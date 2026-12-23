/* game/story/menu_storyinterview.c  0x800BD13C-0x800BD260. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void StoryInterView_ctor(void);

/* 800BD13C size 0x4 likely: called right after new; class name invented | live: ran only where expected */
void StoryInterView_ctor(void) {

}

/* 800BD140 size 0x120 tested: frees models, anims and resource file; class name invented | live: off: the object is not taken apart when the screen is left (members and memory stay) */
void Model_dtor(void *self, s32 flag);
void Anm_dtor(void *self, s32 flag);
void G3dResource_dtor(void *self, s32 flag);
void *CButtonGuide_dtor(void *self, s32 flag);
void __destroy_new_array(void *array, void *dtor);
extern void *CTextPaneSet_dtor(void *, s32);
void __dl__FPv(void *ptr);

typedef struct StoryInterView {
    void *textPanes;       /* 0x000 */
    void *models[13];      /* 0x004 */
    void *dummyModels[13]; /* 0x038 */
    void *anims[6];        /* 0x06C */
    void *resource;        /* 0x084 */
    u8 unk88[0x190];
    void *buttonGuide;     /* 0x218 */
} StoryInterView;

/* Destructor of the intermission menu view. Frees everything the view owns; the memory of the view itself is
 * freed only when flag is above 0. */
StoryInterView *StoryInterView_dtor(StoryInterView *self, s32 flag) {
    s32 i;

    if (self != NULL) {
        /* The models, and the models that were only read for the layout. */
        for (i = 0; i < 13; i++) {
            if (self->models[i] != NULL) {
                Model_dtor(self->models[i], 1);
                self->models[i] = NULL;
            }
            if (self->dummyModels[i] != NULL) {
                Model_dtor(self->dummyModels[i], 1);
                self->dummyModels[i] = NULL;
            }
        }
        for (i = 0; i < 6; i++) {
            if (self->anims[i] != NULL) {
                Anm_dtor(self->anims[i], 1);
                self->anims[i] = NULL;
            }
        }
        if (self->resource != NULL) {
            G3dResource_dtor(self->resource, 1);
            self->resource = NULL;
        }
        if (self->buttonGuide != NULL) {
            CButtonGuide_dtor(self->buttonGuide, 1);
            self->buttonGuide = NULL;
        }
        /* The places of the texts, an array made with new[]. */
        if (self->textPanes != NULL) {
            __destroy_new_array(self->textPanes, CTextPaneSet_dtor);
            self->textPanes = NULL;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
