/* game/story/menu_storyinterctrl__800BCA24.c: StoryInterCtrl_Input. Belongs to game/story/menu_storyinterctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 800BCA24 size 0x180 tested: reads pad trigger/repeat, moves the cursor, plays 4FB/4FC/4F9; class name invented | live: off: d-pad and buttons ignored */
#include "wb/story.h"

#pragma push
#pragma dont_inline off /* the original build inlines small helpers */
#pragma always_inline on
#pragma inline_depth(8)
extern void *gGameData;
extern void *g_padManager;
s32 Pad_IsRepeat(void *manager, s32 player, s32 button);
s32 Pad_IsTrig(void *manager, s32 player, s32 button);
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
void SoundManager_Play(void *manager, s32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
s32 StoryInterView_MoveCursor(void *view, s32 button);
void StoryInterView_Update(void *view);

static inline s32 GameData_GetPlayer(void *gameData) {
    return M2C_FIELD(gameData, s32 *, 0x7B38);
}

/* Reads the controller for the intermission menu. Returns 0 as soon as the player decides, else 1. */
s32 StoryInterCtrl_Input(MenuCtrl *self) {
    s32 running = 1;
    s32 moved = 0;
    void *pad = g_padManager;
    /* The controller that runs the menus. */
    s32 player = GameData_GetPlayer(gGameData);

    /* Up and down move the cursor. */
    if (Pad_IsRepeat(pad, player, 8)) {
        self->cursor = StoryInterView_MoveCursor(self->view, 8);
        moved = 1;
    } else if (Pad_IsRepeat(pad, player, 4)) {
        self->cursor = StoryInterView_MoveCursor(self->view, 4);
        moved = 1;
    } else if (Pad_IsRepeat(pad, player, 1)) {
        self->cursor = StoryInterView_MoveCursor(self->view, 1);
    } else if (Pad_IsRepeat(pad, player, 2)) {
        self->cursor = StoryInterView_MoveCursor(self->view, 2);
    } else if (Pad_IsTrig(pad, player, 0x800)) {
        /* Decide. */
        running = 0;
        SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (Pad_IsTrig(pad, player, 0x400)) {
    }
    /* Cursor sound. */
    if (moved) {
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
    }
    StoryInterView_Update(self->view);
    return running;
}
#pragma pop
