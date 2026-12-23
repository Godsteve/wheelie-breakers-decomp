void OptionDestinyDrawView_SetButtonState(void *self, s32 button, s32 state);

/* Shows the row under the cursor (+A8) as selected (0), idle (1) or pressed (2). Other values do nothing. */
void OptionDestinyDrawView_SetCursorState(void *self, s32 state) {
    if (state == 0) {
        OptionDestinyDrawView_SetButtonState(self, M2C_FIELD(self, s32 *, 0xA8), 0);
    } else if (state == 1) {
        OptionDestinyDrawView_SetButtonState(self, M2C_FIELD(self, s32 *, 0xA8), 1);
    } else if (state == 2) {
        OptionDestinyDrawView_SetButtonState(self, M2C_FIELD(self, s32 *, 0xA8), 2);
    }
}
