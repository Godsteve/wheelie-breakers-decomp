/* game/story/menu_storyview__800B8D80.c: StoryView_MoveCursor. Belongs to game/story/menu_storyview.c, kept apart because its declarations differ from its neighbours'. */
/* 800B8D80 size 0xD8 tested: changes cursor field, refreshes help text; class name invented | live: off: the cursor stays when the d-pad is pressed */
#include "wb/story.h"

extern void *gMenuData;
void MenuData_SetHelpText(void *self, void *text);
typedef struct StoryView {
    u8 unk0[0xB0];
    s32 cursor;     /* 0x0B0 */
    u8 unkB4[0x388];
    void *texts[4]; /* 0x43C: 2, 3 are the help lines */
} StoryView;
void StoryView_SetButtonState(StoryView *self, s32 button, s32 state);

/* Moves the cursor of the story menu up (8) or down (4) and returns it, 0 or 1. It wraps around, and buttons
 * and help line follow. */
s32 StoryView_MoveCursor(StoryView *self, s32 button) {
    s32 oldCursor = self->cursor;

    switch (button) {
    case 8:
        self->cursor--;
        break;
    case 4:
        self->cursor++;
        break;
    }
    /* Wrap around. */
    if (self->cursor > 1) {
        self->cursor %= 2;
    } else if (self->cursor < 0) {
        self->cursor += 2;
    }
    /* The old button becomes idle, the new one selected. */
    if (oldCursor != self->cursor) {
        StoryView_SetButtonState(self, oldCursor, 1);
        StoryView_SetButtonState(self, self->cursor, 0);
    }
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 2]);
    return self->cursor;
}
