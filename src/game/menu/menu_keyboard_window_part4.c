/* game/menu/menu_keyboard_window_part4.c  0x800F0F44-0x800F0F54. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CKeyboardWindow_SetHelp(void);
void CKeyboardWindow_SetMaxLength(CKeyboardWindow *self, s32 arg1);
void MenuData_SetHelpText(void *arg0);
extern void *gMenuData;

/* 800F0F44 size 0x8 proven: +159c */
void CKeyboardWindow_SetMaxLength(CKeyboardWindow *self, s32 arg1) {
    self->charWidth[0x10] = arg1;
}

/* 800F0F4C size 0x8 proven: Menu_SetHelp */
void CKeyboardWindow_SetHelp(void) {
    MenuData_SetHelpText(gMenuData);
}
