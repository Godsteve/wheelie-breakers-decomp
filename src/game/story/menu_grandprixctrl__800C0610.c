/* game/story/menu_grandprixctrl__800C0610.c: GrandprixCtrl_Input. Belongs to game/story/menu_grandprixctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 800C0610 size 0x1B4 tested: reads pad trigger/repeat, moves the cursor, plays 4FB/4FC/4F9; class name invented | live: off: d-pad and buttons ignored */
#include "wb/story.h"

typedef struct GameData {
    u8 unk0[0x7B35];
    u8 modified;                /* 0x7B35 */
    u8 player;                  /* 0x7B36 */
    s32 pad;                    /* 0x7B38 */
} GameData;
extern GameData *gGameData;
extern void *g_padManager;
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
s32 Pad_HasClassic(void *self, s32 pad);
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);

typedef struct GrandprixCtrl {
    void *menuBase;             /* 0x00 */
    void *view;                 /* 0x04 */
    u8 unk8[0xC];
    s32 cursor;                 /* 0x14 */
    u8 unk18[9];
    u8 isDeciding;              /* 0x21 the button animation of the choice runs */
} GrandprixCtrl;
s32 GrandprixView_IsButtonAnimEnd(void *view, s32 button);
void GrandprixView_SetButtonState(void *view, s32 button, s32 state);
s32 GrandprixView_MoveCursor(void *view, s32 buttons);
void GrandprixView_Update(void *view);

/* Reads the controller for the Grand Prix menu. A cup can only be chosen when it is open; then the pressed
 * animation is played to its end and 0 is returned, which closes the screen. Otherwise the result is 1. */
s32 GrandprixCtrl_Input(GrandprixCtrl *self) {
    s32 pad = gGameData->pad;
    void *padManager = g_padManager;
    s32 isOpen = 1;
    s32 moved = 0;

    /* A choice was made: wait until its button animation is over. */
    if (self->isDeciding) {
        if (GrandprixView_IsButtonAnimEnd(self->view, self->cursor)) {
            isOpen = 0;
            self->isDeciding = 0;
            GrandprixView_SetButtonState(self->view, self->cursor, 0);
        }
        return isOpen;
    }
    /* Up and down move the cursor. */
    if (Pad_IsRepeat(padManager, pad, 8)) {
        self->cursor = GrandprixView_MoveCursor(self->view, 8);
        moved = 1;
    } else if (Pad_IsRepeat(padManager, pad, 4)) {
        self->cursor = GrandprixView_MoveCursor(self->view, 4);
        moved = 1;
    } else if (Pad_IsTrig(padManager, pad, 0x800)) {
        /* -1 means that the cup is open and was set for the race. */
        if (GrandprixView_MoveCursor(self->view, 0x800) == -1) {
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            GrandprixView_SetButtonState(self->view, self->cursor, 2);
            self->isDeciding = 1;
        } else {
            /* Closed cup: only the refusal sound. */
            SoundManager_Play(gSoundManager, 0x4FD, 0, 0, 0, lbl_803B2FA8, 1.0f);
        }
    } else if (Pad_IsTrig(padManager, pad, 0x400)) {
    }
    /* Cursor sound. */
    if (moved) {
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
    }
    GrandprixView_Update(self->view);
    return 1;
}
