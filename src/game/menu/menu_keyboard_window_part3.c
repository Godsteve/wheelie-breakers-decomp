/* game/menu/menu_keyboard_window_part3.c  0x800F0E30-0x800F0E38. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CKeyboardWindow_GetText(CKeyboardWindow *self);

/* 800F0E30 size 0x8 proven: returns buffer +14d4 */
s32 CKeyboardWindow_GetText(CKeyboardWindow *self) {
    return (s32) self->text;
}
