/* game/menu/menu_button_guide.c  0x801189BC-0x80118A84. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

M2C_UNK CButtonGuide_Create();
s32 CButtonGuide_ctor(s32 arg0);
s32 *CButtonGuide_dtor(s32 *self, s32 mode);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 801189BC size 0x30 proven: calls Create, 0x2c object */
s32 CButtonGuide_ctor(s32 arg0) {
    CButtonGuide_Create();
    return arg0;
}

/* 801189EC size 0x98 proven: frees two models and Res */
/* Frees the button help: its model file at +0x1C and its two models. The object itself is freed only when mode
 * is above 0. Returns the object. */
s32 *CButtonGuide_dtor(s32 *self, s32 mode) {
    s32 i;
    s32 model;
    s32 *entry;
    s32 *res;

    if (self != NULL) {
        res = M2C_FIELD(self, s32 **, 0x1C);
        if (res != NULL) {
            G3dResource_dtor(res, 1);
            M2C_FIELD(self, s32 **, 0x1C) = NULL;
        }
        entry = self;
        i = 0;
        do {
            model = *entry;
            if (model != 0) {
                Model_dtor((void *) model, 1);
                *entry = 0;
            }
            i += 1;
            entry = (s32 *)((s8 *)entry + 4);
        } while (i < 2);
        if (mode > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
