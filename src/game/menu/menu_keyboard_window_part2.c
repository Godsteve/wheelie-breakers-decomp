/* game/menu/menu_keyboard_window_part2.c  0x800EED98-0x800EEE50. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CKeyboardWindow_UpdateDialog(CKeyboardWindow *self);
s32 MenuDialogOk_IsButtonAnimEnd(s32 arg0, s32 arg1);
s32 MenuDialogYesNo_IsButtonAnimEnd(s32 arg0, s32 arg1);

/* 800EED98 size 0xB8 tested: steps confirm and message dialogs | live: off: after "Yes" the name question stays for ever with the button lit; on again: it closes and the saving starts */
s32 CKeyboardWindow_UpdateDialog(CKeyboardWindow *self) {
    if ((s32) self->unk15B0 != 0) {
        if ((s32) self->confirmOpen != 0) {
            if (MenuDialogYesNo_IsButtonAnimEnd((s32) self->confirmDialog, self->unk15B4) != 0) {
                self->unk15B0 = 0;
                if ((s32) self->unk15B4 == 0) {
                    self->confirmOpen = 0;
                    self->messageOpen = 1;
                } else {
                    self->confirmOpen = 0;
                }
            }
            goto block_9;
        }
        if (((s32) self->messageOpen != 0) && (MenuDialogOk_IsButtonAnimEnd((s32) self->messageDialog, 0) != 0)) {
            self->unk15B0 = 0;
            self->messageOpen = 0;
            return 1;
        }
        goto block_9;
    }
block_9:
    return 0;
}
