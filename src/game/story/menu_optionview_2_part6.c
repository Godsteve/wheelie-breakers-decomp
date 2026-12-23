/* game/story/menu_optionview_2_part6.c  0x800B570C-0x800B5820. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *AnmSet_dtor(void *arg0, s32 arg1);
s32 DsLink_dtor(s32 arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
s32 OptionDsLinkView_ctor(void *arg0);
s32 *OptionDsLinkView_dtor(s32 *self, s32 flag);
void __dl__FPv(s32 arg0);

/* 800B570C size 0x14 tested: called right after new; texts "WCS 2009" Link-up, waiting for a Nintendo DS; class name invented | live: created once per screen, fields set in fresh memory */
s32 OptionDsLinkView_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x13C) = 0;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
    return (s32) arg0;
}

/* 800B5720 size 0x100 tested: frees models, anims and resource file; texts "WCS 2009" Link-up, waiting for a Nintendo DS; class name invented | live: deleted once with its owner, same address */
/* Destructor of the DS link page. Frees everything the object owns; the memory of the object itself is freed
 * only when the flag is above 0. */
s32 *OptionDsLinkView_dtor(s32 *self, s32 flag) {
    s32 *modelSlot;
    s32 *modelSlot2;
    s32 *anmSetSlot;
    s32 model;
    s32 link;
    s32 i;
    s32 j;
    s32 k;
    void *layoutModel;
    void *anmSet;

    if (self != NULL) {
        /* Free 7 models (+0). */
        modelSlot = self;
        i = 0;
        do {
            model = *modelSlot;
            if (model != 0) {
                Model_dtor((void *) model, 1);
                *modelSlot = 0;
            }
            i += 1;
            modelSlot = (s32 *)((s8 *)modelSlot + 4);
        } while (i < 7);
        /* Free 2 models (+1C). */
        modelSlot2 = self;
        j = 0;
        do {
            layoutModel = M2C_FIELD(modelSlot2, void **, 0x1C);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot2, void **, 0x1C) = NULL;
            }
            j += 1;
            modelSlot2 = (s32 *)((s8 *)modelSlot2 + 4);
        } while (j < 2);
        /* Free 2 AnmSet objects (+78). */
        anmSetSlot = self;
        k = 0;
        do {
            anmSet = M2C_FIELD(anmSetSlot, void **, 0x78);
            if (anmSet != NULL) {
                AnmSet_dtor(anmSet, 1);
                M2C_FIELD(anmSetSlot, void **, 0x78) = NULL;
            }
            k += 1;
            anmSetSlot = (s32 *)((s8 *)anmSetSlot + 4);
        } while (k < 2);
        /* Then DsLink objects (+13C). */
        link = M2C_FIELD(self, s32 *, 0x13C);
        if (link != 0) {
            DsLink_dtor(link, 1);
            M2C_FIELD(self, s32 *, 0x13C) = 0;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
