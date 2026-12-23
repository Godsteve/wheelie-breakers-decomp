/* game/story/menu_profileselectview__800A6D94.c: ProfileSelectView_MoveCursor. Belongs to game/story/menu_profileselectview.c, kept apart because its declarations differ from its neighbours'. */
/* 800A6D94 size 0x168 tested: changes cursor field, refreshes help text; class name invented | live: off: down does nothing */
#include "wb/story.h"

extern void *gMenuData;

typedef struct ProfileSelectView {
    void *models[8]; /* 0x000 */
    void *anims[21]; /* 0x020: 2 per profile: off, on */
    s32 buttonState[3]; /* 0x074 */
    s32 cursor; /* 0x080 */
    u8 unk84[0xC4];
    void *texts[6]; /* 0x148: 3-5 are the help lines */
} ProfileSelectView;

#pragma cplusplus on
extern "C" {
void MenuData_SetHelpText(void *self, void *text);
void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *anmObj);

/* Moves the selection on the profile choice page. button is the pad bit: up or left goes back, down or right
 * goes on. Returns the new position. */
s32 ProfileSelectView_MoveCursor(ProfileSelectView *self, s32 button) {
    s32 oldCursor = self->cursor;
    self->buttonState[oldCursor] = 1;
    /* The old button becomes normal. */
    Anm_Restart(self->anims[oldCursor * 2 + 1]);
    Model_SetAnim(self->models[oldCursor], Anm_GetObj(self->anims[oldCursor * 2 + 1]));
    switch (button) {
    case 1:
    case 8:
        self->cursor--;
        break;
    case 2:
    case 4:
        self->cursor++;
        break;
    }
    /* Past the end it comes out at the other side. */
    if (self->cursor > 2) {
        self->cursor %= 3;
    } else if (self->cursor < 0) {
        self->cursor += 3;
    }
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 3]);
    /* The new button is selected. */
    s32 cursor = self->cursor;
    self->buttonState[cursor] = 0;
    Anm_Restart(self->anims[cursor * 2]);
    Model_SetAnim(self->models[cursor], Anm_GetObj(self->anims[cursor * 2]));
    return self->cursor;
}
}
#pragma cplusplus reset
