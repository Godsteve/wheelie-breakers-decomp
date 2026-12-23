/* game/story/menu_optionview_2__800B50FC.c: OptionEditView_MoveCursor. Belongs to game/story/menu_optionview_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800B50FC size 0x15C tested: changes cursor field, refreshes help text; class name invented | live: off: cursor does not move */
#include "wb/story.h"

extern void *gMenuData;
void MenuData_SetHelpText(void *self, const char *text);
extern s32 lbl_80255BC0[4];

typedef struct OptionEditView {
    u8 unk0[0x108];
    s32 cursor;     /* 0x108 */
    u8 unk10C[0x124];
    void *texts[9]; /* 0x230: 5-8 are the help lines */
} OptionEditView;
typedef struct EditPages {
    s32 pages[4];
} EditPages;
void OptionEditView_SetButtonState(OptionEditView *self, s32 button, s32 state);

/* Reacts to a button on the profile edit page and returns the new cursor (0 to 3), which wraps around. The
 * decide button returns a code from a table instead, which tells the task what screen to open. */
s32 OptionEditView_MoveCursor(OptionEditView *self, s32 button) {
    s32 oldCursor = self->cursor;

    switch (button) {
    /* Up. */
    case 8:
        OptionEditView_SetButtonState(self, oldCursor, 1);
        self->cursor--;
        break;
    /* Down. */
    case 4:
        OptionEditView_SetButtonState(self, oldCursor, 1);
        self->cursor++;
        break;
    /* Decide. The codes are negative numbers, so they cannot be mistaken for a cursor. */
    case 0x800: {
        EditPages table = *(EditPages *)lbl_80255BC0;

        return table.pages[oldCursor];
    }
    /* Leaving the page: show the row as pressed. */
    case 0x400:
        OptionEditView_SetButtonState(self, oldCursor, 2);
        break;
    case 2:
        break;
    }
    /* Wrap around. */
    if (self->cursor > 3) {
        self->cursor %= 4;
    } else if (self->cursor < 0) {
        self->cursor += 4;
    }
    if (oldCursor != self->cursor) {
        OptionEditView_SetButtonState(self, self->cursor, 0);
    }
    /* Texts 0 to 4 are on the page, the help lines follow from 5 on. */
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 5]);
    return self->cursor;
}
