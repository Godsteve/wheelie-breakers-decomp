/* game/story/menu_menubaseview_part2.c  0x800ABE64-0x800ABEB4. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void MenuBaseView_SetHelpText(void *arg0, s32 arg1);
void MenuBaseView_SetHelpVisible(void *arg0, s8 arg1);
void MenuBaseView_SetTitle(void *arg0, s32 arg1);

/* 800ABE64 size 0x8 tested: stores +B0, drawn in the title bar | live: off/on in the menus: title, help text or bar */
void MenuBaseView_SetTitle(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0xB0) = arg1;
}

/* 800ABE6C size 0x40 tested: stores +B4 and resets the scroll | live: off/on in the menus: title, help text or bar */
void MenuBaseView_SetHelpText(void *arg0, s32 arg1) {
    if (arg1 != 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 1;
        if ((u32) M2C_FIELD(arg0, u32 *, 0xB4) != (u32) arg1) {
            M2C_FIELD(arg0, s8 *, 0xBD) = 0;
            M2C_FIELD(arg0, s8 *, 0xBE) = 0;
            M2C_FIELD(arg0, s32 *, 0xC8) = 0;
            M2C_FIELD(arg0, f32 *, 0xC0) = 0.0f;
            M2C_FIELD(arg0, f32 *, 0xC4) = 0.0f;
        }
    }
    M2C_FIELD(arg0, u32 *, 0xB4) = (u32) arg1;
}

/* 800ABEAC size 0x8 tested: stores +AC | live: off/on in the menus: title, help text or bar */
void MenuBaseView_SetHelpVisible(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0xAC) = arg1;
}
