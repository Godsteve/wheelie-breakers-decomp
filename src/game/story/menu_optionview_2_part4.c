/* game/story/menu_optionview_2_part4.c  0x800B4564-0x800B4680. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *Anm_dtor(void *arg0, s32 arg1);
s32 CNewMark_dtor(s32 arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void OptionEditView_ctor(void);
void *OptionEditView_dtor(void *self, s32 flag);
void __dl__FPv(s32 arg0);

/* 800B4564 size 0x4 likely: called right after new; class name invented | live: ran only where expected */
void OptionEditView_ctor(void) {

}

/* 800B4568 size 0x118 tested: frees models, anims and resource file; class name invented | live: deleted once with its owner, same address */
/* Destructor of the profile edit page. Frees everything the object owns; the memory of the object itself is
 * freed only when the flag is above 0. */
void *OptionEditView_dtor(void *self, s32 flag) {
    void *newMarkSlot;
    void *animSlot;
    void *modelSlot;
    void *anim;
    void *layoutModel;
    void *model;
    s32 k;
    s32 j;
    s32 i;
    s32 newMark;
    s32 *resource;

    if (self != NULL) {
        /* Free 7 models at +0 and models that only gave the layout at +1C. */
        modelSlot = self;
        i = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0x1C);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0x1C) = NULL;
            }
            i += 1;
            modelSlot += 4;
        } while (i < 7);
        /* Free 24 animations at +8C. */
        animSlot = self;
        j = 0;
        do {
            anim = M2C_FIELD(animSlot, void **, 0x8C);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animSlot, void **, 0x8C) = NULL;
            }
            j += 1;
            animSlot += 4;
        } while (j < 0x18);
        /* Free 2 NEW marks at +268. */
        newMarkSlot = self;
        k = 0;
        do {
            newMark = M2C_FIELD(newMarkSlot, s32 *, 0x268);
            if (newMark != 0) {
                CNewMark_dtor(newMark, 1);
                M2C_FIELD(newMarkSlot, s32 *, 0x268) = 0;
            }
            k += 1;
            newMarkSlot += 4;
        } while (k < 2);
        /* Then the layout file at +EC. */
        resource = M2C_FIELD(self, s32 **, 0xEC);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0xEC) = NULL;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
