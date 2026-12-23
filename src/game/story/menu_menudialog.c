/* game/story/menu_menudialog.c  0x800AA7BC-0x800AA7CC. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void MenuDialogOk_SetMessage(void *arg0, s32 arg1);
void MenuDialogOk_SetMessage2(void *arg0, s32 arg1);

/* 800AA7BC size 0x8 tested: stores +D4 | live: off: the dialog has no text */
void MenuDialogOk_SetMessage(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0xD4) = arg1;
}

/* 800AA7C4 size 0x8 likely: stores +D8 | live: ran only where expected */
void MenuDialogOk_SetMessage2(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0xD8) = arg1;
}
