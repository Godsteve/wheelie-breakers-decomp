/* game/menu/option_option_summon_camera_view__8012388C.c: OptionSummonCameraView_OnKey. Belongs to game/menu/option_option_summon_camera_view.c, kept apart because its declarations differ from its neighbours'. */
/* 8012388C size 0x118 proven: up/down toggles choice */
#include "wb/menu.h"

extern void *gMenuData;
void MenuData_SetHelpText(void *menuData, const char *text);

typedef struct OptionSummonCameraView {
    u8 unk0[0xA8];
    s32 cursor;             /* 0 or 1 */
    u8 unkAC[0xA4];
    const char *texts[8];   /* 0x150: helps start at 3 */
} OptionSummonCameraView;

/* Handles a button on the "Summoning Camera" option page: up and down move the cursor between the two items, B
 * marks the item as chosen again. Returns the item under the cursor. */
s32 OptionSummonCameraView_OnKey(OptionSummonCameraView *self, s32 key) {
    s32 previous = self->cursor;

    switch (key) {
    /* left and right do nothing */
    case 1:
    case 2:
        break;
    /* up */
    case 8:
        OptionSummonCameraView_SetItemState(self, previous, 1);
        self->cursor--;
        break;
    /* down */
    case 4:
        OptionSummonCameraView_SetItemState(self, previous, 1);
        self->cursor++;
        break;
    /* B */
    case 0x400:
        OptionSummonCameraView_SetItemState(self, previous, 2);
        break;
    }
    /* go round at the ends */
    if (self->cursor > 1) {
        self->cursor %= 2;
    } else if (self->cursor < 0) {
        self->cursor += 2;
    }
    if (previous != self->cursor) {
        OptionSummonCameraView_SetItemState(self, self->cursor, 0);
    }
    /* the help line of item n is text n + 3 */
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 3]);
    return self->cursor;
}
