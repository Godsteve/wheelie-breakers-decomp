/* game/story/menu_optionview_2__800B3A6C.c: OptionDestinyDrawView_MoveCursor. Belongs to game/story/menu_optionview_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800B3A6C size 0x118 tested: changes cursor field, refreshes help text; texts Destiny Draw ON/OFF; class name invented | live: off: cursor does not move */
#include "wb/story.h"

extern void *gMenuData;
void MenuData_SetHelpText(void *self, void *text);
typedef struct DestinyDrawView {
    u8 unk0[0xA8];
    s32 cursor;    /* 0xA8 */
    u8 unkAC[0xA4];
    void *texts[5]; /* 0x150: 3, 4 are the help lines */
} DestinyDrawView;
void OptionDestinyDrawView_SetButtonState(DestinyDrawView *self, s32 button, s32 state);

/* Reacts to a button on the Destiny Draw page and returns the new cursor (0 or 1), which wraps around. The help
 * line is refreshed as well. */
s32 OptionDestinyDrawView_MoveCursor(DestinyDrawView *self, s32 button) {
    s32 oldCursor = self->cursor;

    switch (button) {
    /* Up. */
    case 8:
        OptionDestinyDrawView_SetButtonState(self, oldCursor, 1);
        self->cursor--;
        break;
    /* Down. */
    case 4:
        OptionDestinyDrawView_SetButtonState(self, oldCursor, 1);
        self->cursor++;
        break;
    /* Leaving the page: show the row as pressed. */
    case 0x400:
        OptionDestinyDrawView_SetButtonState(self, oldCursor, 2);
        break;
    case 0x2:
        break;
    }
    /* Wrap around. */
    if (self->cursor > 1) {
        self->cursor %= 2;
    } else if (self->cursor < 0) {
        self->cursor += 2;
    }
    if (oldCursor != self->cursor) {
        OptionDestinyDrawView_SetButtonState(self, self->cursor, 0);
    }
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 3]);
    return self->cursor;
}
