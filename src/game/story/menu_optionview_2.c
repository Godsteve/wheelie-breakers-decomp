/* game/story/menu_optionview_2.c  0x800B31E4-0x800B32CC. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *Anm_dtor(void *arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void OptionDestinyDrawView_ctor(void);
void *OptionDestinyDrawView_dtor(void *self, s32 flag);
void __dl__FPv(s32 arg0);

/* 800B31E4 size 0x4 likely: called right after new; texts Destiny Draw ON/OFF; class name invented | live: ran only where expected */
void OptionDestinyDrawView_ctor(void) {

}

/* 800B31E8 size 0xE4 tested: frees models, anims and resource file; texts Destiny Draw ON/OFF; class name invented | live: deleted once with its owner, same address */
/* Destructor of the Destiny Draw page. Frees everything the object owns; the memory of the object itself is
 * freed only when the flag is above 0. */
void *OptionDestinyDrawView_dtor(void *self, s32 flag) {
    void *animSlot;
    void *modelSlot;
    void *anim;
    void *layoutModel;
    void *model;
    s32 j;
    s32 i;
    s32 *resource;

    if (self != NULL) {
        /* Free 5 models at +0 and models that only gave the layout at +14. */
        modelSlot = self;
        i = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0x14);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0x14) = NULL;
            }
            i += 1;
            modelSlot += 4;
        } while (i < 5);
        /* Free 12 animations at +64. */
        animSlot = self;
        j = 0;
        do {
            anim = M2C_FIELD(animSlot, void **, 0x64);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animSlot, void **, 0x64) = NULL;
            }
            j += 1;
            animSlot += 4;
        } while (j < 0xC);
        /* Then the layout file at +94. */
        resource = M2C_FIELD(self, s32 **, 0x94);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0x94) = NULL;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
