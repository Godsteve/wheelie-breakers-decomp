void OptionSoundView_SetButtonState(void *self, s32 button, s32 state);

/* Shows the row under the cursor (+12C) as selected (0), idle (1) or pressed (2). Other values do nothing. */
void OptionSoundView_SetCursorState(void *self, s32 state) {
    if (state == 0) {
        OptionSoundView_SetButtonState(self, M2C_FIELD(self, s32 *, 0x12C), 0);
    } else if (state == 1) {
        OptionSoundView_SetButtonState(self, M2C_FIELD(self, s32 *, 0x12C), 1);
    } else if (state == 2) {
        OptionSoundView_SetButtonState(self, M2C_FIELD(self, s32 *, 0x12C), 2);
    }
}
