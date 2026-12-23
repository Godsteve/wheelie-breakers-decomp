void Anm_SetFrame(void *anm, f32 frame);

#ifndef ANMOBJ_STRUCT
#define ANMOBJ_STRUCT
typedef struct AnmObj {
    u8 unk0[0x20];
    s32 lastFrame; /* 0x20 */
} AnmObj;
#endif
typedef struct MenuDialogYesNo {
    void *models[8];
    AnmObj *anims[27];  /* 0x020: 6 per button */
    s32 buttonState[2]; /* 0x08C */
    s32 cursor;         /* 0x094 */
} MenuDialogYesNo;
void MenuDialogYesNo_SetButtonState(MenuDialogYesNo *self, s32 button, s32 state);

/* Puts the cursor of the yes/no dialog on the given button without a visible transition. */
void MenuDialogYesNo_SetCursor(MenuDialogYesNo *self, s32 cursor) {
    s32 i;

    MenuDialogYesNo_SetButtonState(self, self->cursor, 1);
    self->cursor = cursor;
    for (i = 0; i < 2; i++) {
        self->buttonState[i] = 1;
    }
    MenuDialogYesNo_SetButtonState(self, self->cursor, 0);
    for (i = 0; i < 12; i++) {
        /* Jump to the end of all animations. */
        Anm_SetFrame(self->anims[i], self->anims[i]->lastFrame);
    }
}
