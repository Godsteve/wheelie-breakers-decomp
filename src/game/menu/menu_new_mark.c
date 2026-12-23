/* game/menu/menu_new_mark.c  0x8011B3C0-0x8011B444. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

M2C_UNK CNewMark_Create();
void CNewMark_Release(CNewMark *self);
s32 CNewMark_ctor(s32 arg0);
s32 CNewMark_dtor(CNewMark *self, s32 arg1);
void __dl__FPv(s32 arg0);

/* 8011B3C0 size 0x30 proven: calls Create, 0x34 object */
s32 CNewMark_ctor(s32 arg0) {
    CNewMark_Create();
    return arg0;
}

/* 8011B3F0 size 0x54 proven: Release then delete */
s32 CNewMark_dtor(CNewMark *self, s32 arg1) {
    if (self != NULL) {
        CNewMark_Release(self);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return (s32) self;
}
