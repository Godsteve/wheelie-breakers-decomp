void OptionEditView_SetButtonState(void *self, s32 button, s32 state);

/* Shows the row under the cursor (+108) as selected (0), idle (1) or pressed (2). Other values do nothing. */
void OptionEditView_SetCursorState(void *self, s32 state) {
    if (state == 0) {
        OptionEditView_SetButtonState(self, M2C_FIELD(self, s32 *, 0x108), 0);
    } else if (state == 1) {
        OptionEditView_SetButtonState(self, M2C_FIELD(self, s32 *, 0x108), 1);
    } else if (state == 2) {
        OptionEditView_SetButtonState(self, M2C_FIELD(self, s32 *, 0x108), 2);
    }
}
