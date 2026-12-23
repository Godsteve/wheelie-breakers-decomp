extern void *gSoundManager;
extern void *g_padManager;
extern const f32 lbl_803B2FA8; /* default volume */
s32 Pad_IsRepeat(void *manager, s32 player, s32 button);
s32 Pad_IsTrig(void *manager, s32 player, s32 button);
void SoundManager_Play(void *manager, s32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
s32 TutorialMenuView_MoveCursor(void *view, s32 direction);
void TutorialMenuView_Update(void *view);

/* Reads the first controller for the tutorial menu. Returns 0 as soon as the player decides, else 1. */
s32 TutorialMenuCtrl_Input(MenuCtrl *self) {
    s32 result = 1;
    s32 moved = 0;
    void *pad = g_padManager;

    /* Up and down move the cursor. */
    if (Pad_IsRepeat(pad, 0, 8)) {
        self->cursor = TutorialMenuView_MoveCursor(self->view, 8);
        moved = 1;
    } else if (Pad_IsRepeat(pad, 0, 4)) {
        self->cursor = TutorialMenuView_MoveCursor(self->view, 4);
        moved = 1;
    } else if (Pad_IsTrig(pad, 0, 0x800)) {
        /* Decide. Cancel is handled by the task. */
        result = 0;
    } else if (Pad_IsTrig(pad, 0, 0x400)) {
    }
    /* Cursor sound. */
    if (moved) {
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
    }
    TutorialMenuView_Update(self->view);
    return result;
}
