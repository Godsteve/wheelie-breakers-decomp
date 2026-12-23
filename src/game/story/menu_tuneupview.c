/* game/story/menu_tuneupview.c  0x800B702C-0x800B7164. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *Anm_dtor(void *arg0, s32 arg1);
s32 *CButtonGuide_dtor(s32 *arg0, s32 arg1);
s32 CNewMark_dtor(s32 arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void TuneUpView_ctor(void);
void *TuneUpView_dtor(TuneUpView *self, s32 flag);
void __dl__FPv(s32 arg0);

/* 800B702C size 0x4 likely: called right after new; class name invented | live: ran only where expected */
void TuneUpView_ctor(void) {

}

/* 800B7030 size 0x134 tested: frees models, anims and resource file; class name invented | live: deleted once with its owner, same address */
/* Destructor of the tune-up menu view. Frees everything the object owns; the memory of the object itself is
 * freed only when the flag is above 0. */
void *TuneUpView_dtor(TuneUpView *self, s32 flag) {
    TuneUpView *modelSlot;
    TuneUpView *animSlot;
    TuneUpView *newMarkSlot;
    s32 i;
    s32 j;
    s32 k;
    void *model;
    void *layoutModel;
    void *anim;
    void *resource;
    void *guide;
    void *newMark;

    if (self != NULL) {
        /* Free 7 models and the models that were only read for the layout. */
        modelSlot = self;
        i = 0;
        do {
            model = modelSlot->models[0];
            if (model != NULL) {
                Model_dtor(model, 1);
                modelSlot->models[0] = NULL;
            }
            layoutModel = modelSlot->dummyModels[0];
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                modelSlot->dummyModels[0] = NULL;
            }
            i += 1;
            modelSlot = (TuneUpView *)((s8 *)modelSlot + 4);
        } while (i < 7);
        /* Free 36 animations. */
        animSlot = self;
        j = 0;
        do {
            anim = animSlot->anims[0];
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                animSlot->anims[0] = NULL;
            }
            j += 1;
            animSlot = (TuneUpView *)((s8 *)animSlot + 4);
        } while (j < 0x24);
        /* Then the layout file, the button guide. */
        resource = self->res;
        if (resource != NULL) {
            G3dResource_dtor((s32 *) resource, 1);
            self->res = NULL;
        }
        guide = self->buttonGuide;
        if (guide != NULL) {
            CButtonGuide_dtor((s32 *) guide, 1);
            self->buttonGuide = NULL;
        }
        /* Free 3 NEW marks. */
        newMarkSlot = self;
        k = 0;
        do {
            newMark = newMarkSlot->newMarks[0];
            if (newMark != NULL) {
                CNewMark_dtor((s32) newMark, 1);
                newMarkSlot->newMarks[0] = NULL;
            }
            k += 1;
            newMarkSlot = (TuneUpView *)((s8 *)newMarkSlot + 4);
        } while (k < 3);
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
