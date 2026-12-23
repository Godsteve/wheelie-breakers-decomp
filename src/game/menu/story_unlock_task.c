/* game/menu/story_unlock_task.c  0x80118D58-0x80118E2C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 *CButtonGuide_dtor(s32 *arg0, s32 arg1);
s32 CUnLockView_ctor(void *arg0, s32 arg1);
void *CUnLockView_dtor(void *self, s32 mode);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 80118D58 size 0x8 proven: stores category +5c */
s32 CUnLockView_ctor(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x5C) = arg1;
    return (s32) arg0;
}

/* 80118D60 size 0xCC proven: frees models, button */
/* Frees the unlock message window. The view itself is freed only when mode is above 0. Returns the view. */
void *CUnLockView_dtor(void *self, s32 mode) {
    void *entry;
    void *layoutModel;
    void *model;
    s32 i;
    s32 *guide;
    s32 *res;

    if (self != NULL) {
        /* 2 models at +0 and 2 layout models at +8 */
        entry = self;
        i = 0;
        do {
            model = M2C_FIELD(entry, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(entry, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(entry, void **, 8);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(entry, void **, 8) = NULL;
            }
            i += 1;
            entry += 4;
        } while (i < 2);
        /* model file at +0x10 */
        res = M2C_FIELD(self, s32 **, 0x10);
        if (res != NULL) {
            G3dResource_dtor(res, 1);
            M2C_FIELD(self, s32 **, 0x10) = NULL;
        }
        /* button help at +0x68 */
        guide = M2C_FIELD(self, s32 **, 0x68);
        if (guide != NULL) {
            CButtonGuide_dtor(guide, 1);
            M2C_FIELD(self, s32 **, 0x68) = NULL;
        }
        if (mode > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
