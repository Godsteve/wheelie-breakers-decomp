extern void *gMenuData;
void Anm_Restart(void *self);
void *Anm_GetObj(void *self);
void Model_SetAnim(void *model, void *anmObj);
void MenuData_SetHelpText(void *self, const char *text);

typedef struct InterView {
    /* 0x0 */ CTextPaneSet *paneSets;
    /* 0x4 */ void *models[13];
    /* 0x38 */ void *posModels[13];
    /* 0x6C */ void *anms[6];  /* selected, not selected */
    /* 0x84 */ u8 unk84_[0xAC];
    /* 0x130 */ s32 isIdle[3];
    /* 0x13C */ s32 cursor;
    /* 0x140 */ s32 visible;
    /* 0x144 */ u8 unk144_[0xC0];
    /* 0x204 */ const char *text[6];  /* [0..2] names, [3..5] help texts */
} InterView;

/* Moves the cursor of the Intermission menu one line (button 8 = up, 4 = down) and returns the new line. Wraps
 * around the three lines. Any other button leaves the cursor and only sets the help text again. */
s32 CGPInterView_MoveCursor(InterView *self, s32 button) {
    s32 previous = self->cursor;
    s32 cursor;

    switch (button) {
    case 8:
        self->cursor--;
        break;
    case 4:
        self->cursor++;
        break;
    }
    /* wrap around, three lines */
    if (self->cursor > 2) {
        self->cursor %= 3;
    } else if (self->cursor < 0) {
        self->cursor += 3;
    }
    /* old line: play its "cursor leaves" animation */
    if (previous != self->cursor) {
        self->isIdle[previous] = 1;
        Anm_Restart(self->anms[previous * 2 + 1]);
        Model_SetAnim(self->models[previous], Anm_GetObj(self->anms[previous * 2 + 1]));
        /* new line: play its "cursor comes" animation */
        cursor = self->cursor;
        self->isIdle[cursor] = 0;
        Anm_Restart(self->anms[cursor * 2]);
        Model_SetAnim(self->models[cursor], Anm_GetObj(self->anms[cursor * 2]));
    }
    /* texts 3-5 are the help texts of the lines */
    MenuData_SetHelpText(gMenuData, self->text[self->cursor + 3]);
    return self->cursor;
}
