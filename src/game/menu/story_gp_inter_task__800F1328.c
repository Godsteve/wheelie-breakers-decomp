/* game/menu/story_gp_inter_task__800F1328.c: CGPInterMenu_ExecInput. Belongs to game/menu/story_gp_inter_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F1328 size 0x160 tested: pad input to the view | live: off (returns 1): OK does nothing, the screen stays; called from Exec only */
#include "wb/menu.h"

typedef struct PadManager PadManager;
typedef struct InterMenu {
    /* 0x0 */ u8 unk0_[0x4];
    /* 0x4 */ void *view;
    /* 0x8 */ u8 unk8_[0xC];
    /* 0x14 */ s32 result;
} InterMenu;

typedef struct GameDataPad {
    /* 0x0 */ u8 unk0_[0x7B38];
    /* 0x7B38 */ s32 mainPad;
} GameDataPad;

extern GameDataPad *gGameData;
extern void *gSoundManager;
extern PadManager *g_padManager;
extern f32 lbl_803B4968;
s32 CGPInterView_MoveCursor(void *self, s32 button);
void CGPInterView_Update(void *self);
s32 Pad_IsRepeat(PadManager *self, s32 pad, s32 button);
s32 Pad_IsTrig(PadManager *self, s32 pad, s32 button);
void SoundManager_Play(void *self, s32 sound, void *handle, s32 a, s32 b, f32 volume, f32 pitch);

/* Reads the buttons of the main controller for this menu and updates the view. Returns 0 when button 0x800 (A)
 * closes the menu, otherwise 1. The view returns the new cursor line, which is kept as the result of the menu. */
s32 CGPInterMenu_ExecInput(InterMenu *self) {
    const s32 pad = gGameData->mainPad;
    PadManager *const pads = g_padManager;
    s32 running = 1;
    s32 moved = 0;

    /* direction bits: 8 up, 4 down, 1 left, 2 right; the held button repeats */
    if (Pad_IsRepeat(pads, pad, 8)) {
        self->result = CGPInterView_MoveCursor(self->view, 8);
        moved = 1;
    } else if (Pad_IsRepeat(pads, pad, 4)) {
        self->result = CGPInterView_MoveCursor(self->view, 4);
        moved = 1;
    } else if (Pad_IsRepeat(pads, pad, 1)) {
        self->result = CGPInterView_MoveCursor(self->view, 1);
    } else if (Pad_IsRepeat(pads, pad, 2)) {
        self->result = CGPInterView_MoveCursor(self->view, 2);
    /* A ends the menu */
    } else if (Pad_IsTrig(pads, pad, 0x800)) {
        running = 0;
    /* B is read, but nothing is done with it */
    } else if (Pad_IsTrig(pads, pad, 0x400)) {
    }
    /* cursor sound, only for up and down */
    if (moved) {
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, 1.0f, lbl_803B4968);
    }
    CGPInterView_Update(self->view);
    return running;
}
