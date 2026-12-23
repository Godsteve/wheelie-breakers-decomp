/* game/menu/menu_keyboard_task.c  0x800EDDEC-0x800EDE78. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *CKeyboardWindow_dtor(CKeyboardWindow *self, s32 arg1);
CKeybord *CKeybord_ctor(CKeybord *self, s8 arg1);
void *CKeybord_dtor(CKeybord *self, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800EDDEC size 0x20 proven: 0x24 object of CKeybordTask */
CKeybord *CKeybord_ctor(CKeybord *self, s8 arg1) {
    self->unk14_[0xE] = (u8) arg1;
    M2C_FIELD(self, s32 *, 0) = 0;
    M2C_FIELD(self, s32 *, 8) = 0;
    self->result = 0;
    self->unk14_[0] = 0;
    self->unk14_[1] = 0;
    return self;
}

/* 800EDE0C size 0x6C proven: frees keyboard window */
void *CKeybord_dtor(CKeybord *self, s32 arg1) {
    CKeyboardWindow *temp_r3;

    if (self != NULL) {
        temp_r3 = M2C_FIELD(self, CKeyboardWindow **, 4);
        if (temp_r3 != NULL) {
            CKeyboardWindow_dtor(temp_r3, 1);
            M2C_FIELD(self, CKeyboardWindow **, 4) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
