/* game/story/menu_menudialog_2.c  0x800AB37C-0x800AB384. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void MenuDialogYesNo_SetMessage(void *arg0, s32 arg1);

/* 800AB37C size 0x8 tested: stores +124 | live: off: the dialog has no text */
void MenuDialogYesNo_SetMessage(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x124) = arg1;
}
