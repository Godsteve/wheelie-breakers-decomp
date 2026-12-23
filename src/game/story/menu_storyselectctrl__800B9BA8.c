/* game/story/menu_storyselectctrl__800B9BA8.c: StorySelectCtrl_Input. Belongs to game/story/menu_storyselectctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 800B9BA8 size 0x24C tested: reads pad trigger/repeat, moves the cursor, plays 4FB/4FC/4F9; class name invented | live: off: d-pad and buttons ignored */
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

typedef struct StorySelectCtrl {
    void *menuBase;             /* 0x00 */
    void *view;                 /* 0x04 */
    u8 unk8[0xC];
    s32 cursor;                 /* 0x14 */
    u8 unk18[9];
    u8 isDeciding;              /* 0x21 the button animation of the choice runs */
} StorySelectCtrl;
s32 StorySelectView_IsButtonAnimEnd(void *view, s32 button);
void StorySelectView_SetButtonState(void *view, s32 button, s32 state);
s32 StorySelectView_MoveCursor(void *view, s32 buttons);
void StorySelectView_Update(void *view);
typedef struct SaveSlot {
    u8 unk0[0x988];
    s16 clearCount;             /* 0x988 how often the story was finished */
    s16 stage;                  /* 0x98A */
} SaveSlot;
SaveSlot *GameData_GetActiveSlot(GameData *self);
s32 StorySelectView_GetSelectedStage(void *view);

/* Reads the controller for the stage selection. Decide stores the chosen stage in the save slot and plays the
 * pressed animation to its end; then 0 is returned and the screen closes. Otherwise the result is 1. */
s32 StorySelectCtrl_Input(StorySelectCtrl *self) {
    s32 pad = gGameData->pad;
    void *padManager = g_padManager;
    s32 isOpen = 1;
    s32 moved = 0;

    /* A choice was made: wait until its button animation is over. */
    if (self->isDeciding) {
        if (StorySelectView_IsButtonAnimEnd(self->view, self->cursor)) {
            isOpen = 0;
            self->isDeciding = 0;
            StorySelectView_SetButtonState(self->view, self->cursor, 0);
        }
        return isOpen;
    }
    /* All four directions move through the stages. */
    if (Pad_IsRepeat(padManager, pad, 8)) {
        self->cursor = StorySelectView_MoveCursor(self->view, 8);
        moved = 1;
    } else if (Pad_IsRepeat(padManager, pad, 4)) {
        self->cursor = StorySelectView_MoveCursor(self->view, 4);
        moved = 1;
    } else if (Pad_IsRepeat(padManager, pad, 1)) {
        self->cursor = StorySelectView_MoveCursor(self->view, 1);
        moved = 1;
    } else if (Pad_IsRepeat(padManager, pad, 2)) {
        self->cursor = StorySelectView_MoveCursor(self->view, 2);
        moved = 1;
    } else if (Pad_IsTrig(padManager, pad, 0x800)) {
        /* The table counts stages from 1, the save slot from 0. */
        SaveSlot *slot = GameData_GetActiveSlot(gGameData);

        slot->stage = StorySelectView_GetSelectedStage(self->view) - 1;
        /* chapters with two versions: the way through the story decides which one is played */
        if (slot->stage == 0 || slot->stage == 5 || slot->stage == 7 || slot->stage == 10) {
            /* First version of a chapter that has two versions; the second version sets 3. */
            slot->clearCount = 2;
        } else if (slot->stage == 1 || slot->stage == 6 || slot->stage == 8 || slot->stage == 11) {
            slot->clearCount = 3;
        }
        self->isDeciding = 1;
        StorySelectView_SetButtonState(self->view, self->cursor, 2);
        SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (Pad_IsTrig(padManager, pad, 0x400)) {
    }
    /* Cursor sound. */
    if (moved) {
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
    }
    StorySelectView_Update(self->view);
    return 1;
}
