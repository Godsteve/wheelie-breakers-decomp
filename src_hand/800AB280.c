extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
void SoundManager_Play(void *manager, s32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
typedef struct DialogButtons {
    u8 unk0[0x94];
    s32 cursor; /* 0x94 */
} DialogButtons;
void MenuDialogYesNo_SetButtonState(DialogButtons *self, s32 button, s32 state);

/* Moves the cursor of the yes/no dialog with left (1) or right (2), plays the cursor sound and returns the new
 * cursor, 0 or 1. It wraps around at both ends. */
s32 MenuDialogYesNo_MoveCursor(DialogButtons *self, s32 button) {
    /* The button under the old cursor becomes idle. */
    MenuDialogYesNo_SetButtonState(self, self->cursor, 1);
    switch (button) {
    case 1:
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        self->cursor--;
        break;
    case 2:
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        self->cursor++;
        break;
    }
    /* Wrap around. */
    if (self->cursor > 1) {
        self->cursor %= 2;
    } else if (self->cursor < 0) {
        self->cursor += 2;
    }
    /* The button under the new cursor becomes selected. */
    MenuDialogYesNo_SetButtonState(self, self->cursor, 0);
    return self->cursor;
}
