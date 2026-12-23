/* game/menu/option_option_summon_camera_view__80123C30.c: OptionSummonCameraView_SetFocus. Belongs to game/menu/option_option_summon_camera_view.c, kept apart because its declarations differ from its neighbours'. */
/* 80123C30 size 0x40 tested: normal or dimmed anims | live: 0: the chosen line (ON) red as inside the window, 1: dark, 2: blue as when the window is left; off: the line stays blue after A */
#include "wb/menu.h"

void OptionSummonCameraView_SetItemState(void *self, s32 item, s32 state);

typedef struct OptionSummonCameraView {
    u8 unk0[0xA8];
    s32 cursor;
} OptionSummonCameraView;

/* Changes the look of the item under the cursor: focus 0 is under the cursor, 1 normal, 2 chosen. */
void OptionSummonCameraView_SetFocus(OptionSummonCameraView *self, s32 focus) {
    if (focus == 0) {
        OptionSummonCameraView_SetItemState(self, self->cursor, 0);
    } else if (focus == 1) {
        OptionSummonCameraView_SetItemState(self, self->cursor, 1);
    } else if (focus == 2) {
        OptionSummonCameraView_SetItemState(self, self->cursor, 2);
    }
}
