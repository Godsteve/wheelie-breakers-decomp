/* game/story/menu_storyinterview__800BDD28.c: StoryInterView_MoveCursor. Belongs to game/story/menu_storyinterview.c, kept apart because its declarations differ from its neighbours'. */
/* 800BDD28 size 0x150 tested: changes cursor field, refreshes help text; class name invented | live: off: the cursor stays when the d-pad is pressed */
#include "wb/story.h"

extern void *gMenuData;
void MenuData_SetHelpText(void *self, void *text);
void *Anm_GetObj(void *anm);
void Anm_Restart(void *anm);
void Model_SetAnim(void *model, void *animObj);
typedef struct StoryInterView {
    void *unk0;
    void *buttonModels[4]; /* 0x004 */
    u8 unk14[0x58];
    void *anims[48];       /* 0x06C: two per button, on and off */
    s32 buttonState[3];    /* 0x12C: 0 selected, 1 not */
    s32 cursor;            /* 0x138 */
    u8 unk13C[0xC4];
    void *texts[6];        /* 0x200: 3-5 are the help lines */
} StoryInterView;

/* Moves the cursor of the intermission menu up (8) or down (4) and returns it, 0 to 2. It wraps around, and
 * buttons and help line follow. */
s32 StoryInterView_MoveCursor(StoryInterView *self, s32 button) {
    s32 oldCursor = self->cursor;
    s32 newCursor;

    switch (button) {
    case 8:
        self->cursor--;
        break;
    case 4:
        self->cursor++;
        break;
    }
    /* Wrap around. */
    if (self->cursor > 2) {
        self->cursor %= 3;
    } else if (self->cursor < 0) {
        self->cursor += 3;
    }
    if (oldCursor != self->cursor) {
        /* The old button becomes idle, the new one selected. Each button has two animations: selected, then idle. */
        self->buttonState[oldCursor] = 1;
        Anm_Restart(self->anims[oldCursor * 2 + 1]);
        Model_SetAnim(self->buttonModels[oldCursor], Anm_GetObj(self->anims[oldCursor * 2 + 1]));
        newCursor = self->cursor;
        self->buttonState[newCursor] = 0;
        Anm_Restart(self->anims[newCursor * 2]);
        Model_SetAnim(self->buttonModels[newCursor], Anm_GetObj(self->anims[newCursor * 2]));
    }
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 3]);
    return self->cursor;
}
