/* game/menu/menu_yes_no_window__800E7F10.c: CYesNoWindow_SetType. Belongs to game/menu/menu_yes_no_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800E7F10 size 0x64 tested: +a6: 0 yes/no, 1 single button | live: 0: Yes and No buttons with Select/OK/Back; 1: one OK button in the middle with only OK */
#include "wb/menu.h"

typedef struct YesNoWindow {
    /* 0x0 */ u8 unk0_[0xA6];
    /* 0xA6 */ u8 type;
    /* 0xA7 */ u8 cursor;
} YesNoWindow;

void CYesNoWindow_ResetCursor(YesNoWindow *self, u8 cursor);

/* Sets the type of the window: 0 = Yes and No, 1 = only OK. The button at the cursor is shown as chosen again. */
void CYesNoWindow_SetType(YesNoWindow *self, s32 type) {
    switch (type) {
    case 1:
        CYesNoWindow_ResetCursor(self, self->cursor);
        break;
    case 0:
        CYesNoWindow_ResetCursor(self, self->cursor);
        break;
    }
    self->type = type;
}
