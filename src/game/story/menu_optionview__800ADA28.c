/* game/story/menu_optionview__800ADA28.c: OptionTopView_MoveCursor. Belongs to game/story/menu_optionview.c, kept apart because its declarations differ from its neighbours'. */
/* 800ADA28 size 0x128 tested: changes cursor field, refreshes help text; class name invented | live: off: cursor does not move */
#include "wb/story.h"

extern void *gMenuData;
void MenuData_SetHelpText(void *self, void *text);
typedef struct OptionTopView {
    u8 unk0[0x124];
    s32 cursor;      /* 0x124 */
    u8 unk128[0x144];
    void *texts[10]; /* 0x26C: 5-9 are the help lines */
} OptionTopView;
void OptionTopView_SetButtonState(OptionTopView *self, s32 button, s32 state);

/* Reacts to a button on the option list and returns the new cursor (0 to 4), which wraps around. It also
 * refreshes the help line. */
s32 OptionTopView_MoveCursor(OptionTopView *self, s32 button) {
    s32 oldCursor = self->cursor;

    switch (button) {
    /* Up. */
    case 8:
        self->cursor--;
        break;
    /* Down. */
    case 4:
        self->cursor++;
        break;
    /* Decide: show the button as pressed. */
    case 0x800:
        OptionTopView_SetButtonState(self, oldCursor, 2);
        break;
    /* Back from a page: show it as selected again. */
    case 0x400:
        OptionTopView_SetButtonState(self, oldCursor, 0);
        break;
    }
    /* Wrap around. */
    if (self->cursor > 4) {
        self->cursor %= 5;
    } else if (self->cursor < 0) {
        self->cursor += 5;
    }
    if (oldCursor != self->cursor) {
        OptionTopView_SetButtonState(self, oldCursor, 1);
        OptionTopView_SetButtonState(self, self->cursor, 0);
    }
    /* Help lines follow the five button names. */
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 5]);
    return self->cursor;
}
