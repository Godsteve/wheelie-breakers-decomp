/* game/story/menu_optionctrl_part2.c  0x800ACBE8-0x800ACC24. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 OptionCtrl_GetCursor(OptionCtrl *self);
s32 OptionCtrl_GetPage(OptionCtrl *self);
void OptionCtrl_RefreshTop(OptionCtrl *self);
void OptionCtrl_SetCursor(OptionCtrl *self, s32 arg1);
void OptionCtrl_SetPage(OptionCtrl *self, s32 arg1);
void OptionCtrl_ShowEditHelp(OptionCtrl *self);
void OptionCtrl_UpdateNewMarks(OptionCtrl *self);
void OptionEditView_ShowHelp(void *arg0);
void OptionEditView_UpdateNewMarks(void *arg0);
s32 OptionTopView_MoveCursor(void *arg0, s32 arg1);

/* 800ACBE8 size 0x8 tested: one-field accessor or forwarder used by the task | live: off/on on the options screen */
s32 OptionCtrl_GetCursor(OptionCtrl *self) {
    return self->cursor;
}

/* 800ACBF0 size 0x8 tested: one-field accessor or forwarder used by the task | live: off/on on the options screen */
void OptionCtrl_SetCursor(OptionCtrl *self, s32 arg1) {
    self->cursor = arg1;
}

/* 800ACBF8 size 0x8 tested: one-field accessor or forwarder used by the task | live: off: A on Change Player Name does not open Name Entry */
s32 OptionCtrl_GetPage(OptionCtrl *self) {
    return self->page;
}

/* 800ACC00 size 0x8 likely: one-field accessor or forwarder used by the task | live: ran only where expected */
void OptionCtrl_SetPage(OptionCtrl *self, s32 arg1) {
    self->page = arg1;
}

/* 800ACC08 size 0x8 tested: one-field accessor or forwarder used by the task | live: off/on on the options screen */
void OptionCtrl_UpdateNewMarks(OptionCtrl *self) {
    OptionEditView_UpdateNewMarks(self->editView);
}

/* 800ACC10 size 0x8 tested: one-field accessor or forwarder used by the task | live: off/on on the options screen */
void OptionCtrl_ShowEditHelp(OptionCtrl *self) {
    OptionEditView_ShowHelp(self->editView);
}

/* 800ACC18 size 0xC tested: one-field accessor or forwarder used by the task | live: off/on on the options screen */
void OptionCtrl_RefreshTop(OptionCtrl *self) {
    OptionTopView_MoveCursor(self->topView, 0);
}
