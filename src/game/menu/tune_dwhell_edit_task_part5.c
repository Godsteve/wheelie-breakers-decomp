/* game/menu/tune_dwhell_edit_task_part5.c  0x80116E1C-0x80116F54. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *Anm_dtor(void *arg0, s32 arg1);
s32 *CButtonGuide_dtor(s32 *arg0, s32 arg1);
void CDWhellEditView_ctor(void);
void *CDWhellEditView_dtor(void *self, s32 mode);
s32 CNewMark_dtor(CNewMark *self, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 80116E1C size 0x4 proven: empty */
void CDWhellEditView_ctor(void) {

}

/* 80116E20 size 0x134 proven: frees models, anims, NEW marks */
/* Frees the Duel Runner design list. The view itself is freed only when mode is above 0. Returns the view. */
void *CDWhellEditView_dtor(void *self, s32 mode) {
    void *markEntry;
    void *animEntry;
    void *modelEntry;
    void *anim;
    void *layoutModel;
    void *model;
    s32 markIndex;
    s32 animIndex;
    s32 modelIndex;
    s32 *guide;
    s32 *res;
    CNewMark *mark;

    if (self != NULL) {
        /* 8 models at +0 and 8 layout models at +0x20 */
        modelEntry = self;
        modelIndex = 0;
        do {
            model = M2C_FIELD(modelEntry, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelEntry, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelEntry, void **, 0x20);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelEntry, void **, 0x20) = NULL;
            }
            modelIndex += 1;
            modelEntry += 4;
        } while (modelIndex < 8);
        /* 9 animations at +0x40 */
        animEntry = self;
        animIndex = 0;
        do {
            anim = M2C_FIELD(animEntry, void **, 0x40);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animEntry, void **, 0x40) = NULL;
            }
            animIndex += 1;
            animEntry += 4;
        } while (animIndex < 9);
        /* model file at +0x64 */
        res = M2C_FIELD(self, s32 **, 0x64);
        if (res != NULL) {
            G3dResource_dtor(res, 1);
            M2C_FIELD(self, s32 **, 0x64) = NULL;
        }
        /* button help at +0xF04 */
        guide = M2C_FIELD(self, s32 **, 0xF04);
        if (guide != NULL) {
            CButtonGuide_dtor(guide, 1);
            M2C_FIELD(self, s32 **, 0xF04) = NULL;
        }
        /* 4 NEW marks at +0xF10, one for each row */
        markEntry = self;
        markIndex = 0;
        do {
            mark = M2C_FIELD(markEntry, CNewMark **, 0xF10);
            if (mark != NULL) {
                CNewMark_dtor(mark, 1);
                M2C_FIELD(markEntry, CNewMark **, 0xF10) = NULL;
            }
            markIndex += 1;
            markEntry += 4;
        } while (markIndex < 4);
        if (mode > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
