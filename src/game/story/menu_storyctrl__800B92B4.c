/* game/story/menu_storyctrl__800B92B4.c: StoryCtrl_Input. Belongs to game/story/menu_storyctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 800B92B4 size 0x168 tested: reads pad trigger/repeat, moves the cursor, plays 4FB/4FC/4F9; class name invented | live: off: d-pad and buttons ignored */
#include "wb/story.h"

extern void *gGameData;
extern void *g_padManager;
s32 Pad_IsRepeat(void *manager, s32 player, s32 button);
s32 Pad_IsTrig(void *manager, s32 player, s32 button);
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
void SoundManager_Play(void *manager, s32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
typedef struct StoryMenuCtrl {
    void *menuBase; /* 0x00 */
    void *loader;   /* 0x04 */
    void *view;     /* 0x08 */
    s32 state;      /* 0x0C */
    s32 cursor;     /* 0x10 */
    u8 unk14;       /* 0x14 */
    u8 unk15[3];
    void *title;    /* 0x18 */
    u8 deciding;    /* 0x1C */
} StoryMenuCtrl;
s32 StoryView_IsButtonAnimEnd(void *view, s32 button);
void StoryView_SetButtonState(void *view, s32 button, s32 state);
s32 StoryView_MoveCursor(void *view, s32 button);
void StoryView_Update(void *view);

/* Reads the controller for the story menu. Up and down move the cursor; after decide the pressed animation is
 * played to its end and then 0 is returned, which means that the choice is final. Otherwise the result is 1. */
s32 StoryCtrl_Input(StoryMenuCtrl *self) {
    s32 player = M2C_FIELD(gGameData, s32 *, 0x7B38);
    void *pad = g_padManager;
    s32 running = 1;
    s32 moved = 0;

    /* A choice was made: wait until its button animation is over. */
    if (self->deciding != 0) {
        if (StoryView_IsButtonAnimEnd(self->view, self->cursor)) {
            self->deciding = running = 0;
            StoryView_SetButtonState(self->view, self->cursor, 0);
        }
        return running;
    }
    /* Up and down repeat while held. */
    if (Pad_IsRepeat(pad, player, 8)) {
        self->cursor = StoryView_MoveCursor(self->view, 8);
        moved = 1;
    } else if (Pad_IsRepeat(pad, player, 4)) {
        self->cursor = StoryView_MoveCursor(self->view, 4);
        moved = 1;
    } else if (Pad_IsTrig(pad, player, 0x800)) {
        /* Decide. */
        self->deciding = 1;
        StoryView_SetButtonState(self->view, self->cursor, 2);
        SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
    }
    /* Cursor sound. */
    if (moved) {
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
    }
    StoryView_Update(self->view);
    return 1;
}
