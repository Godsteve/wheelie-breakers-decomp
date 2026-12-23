typedef struct YesNoWindow {
    /* 0x0 */ u8 unk0_[0xA6];
    /* 0xA6 */ u8 type;
    /* 0xA7 */ u8 cursor;
} YesNoWindow;

void CYesNoWindow_ResetCursor(YesNoWindow *self, u8 cursor);

/* Sets the type of the window: 0 = Yes and No, 1 = only OK. The button at the cursor is shown as chosen again. */
void CYesNoWindow_SetType(YesNoWindow *self, s32 type) {
    switch (type) {
    case 1:
        CYesNoWindow_ResetCursor(self, self->cursor);
        break;
    case 0:
        CYesNoWindow_ResetCursor(self, self->cursor);
        break;
    }
    self->type = type;
}
