extern void *gTextData;
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
extern s32 lbl_803B1358[1];
extern s32 lbl_803B135C[1];
extern s32 lbl_803B1360[1];
void Anm_SetFrame(void *anm, f32 frame);
void *memset(void *dst, s32 value, u32 size);

typedef struct AnmObj {
    u8 unk0[0x20];
    s32 lastFrame; /* 0x20 */
} AnmObj;

typedef struct MenuDialogOk {
    void *models[6];
    AnmObj *anims[18];   /* 0x18: 6 per button */
    s32 buttonState[1];  /* 0x60 */
    s32 cursor;          /* 0x64 */
    u8 visible;          /* 0x68 */
    s32 ready;           /* 0x6C */
    u8 unk70[0x60];
    void *texts[3];      /* 0xD0 */
    u8 unkDC;            /* 0xDC */
    void *message;       /* 0xE0 */
} MenuDialogOk;
void MenuDialogOk_SetButtonState(MenuDialogOk *self, s32 button, s32 state);

/* Brings the one-button dialog to its starting state: button selected, animations at their end, standard texts
 * loaded, button visible. */
void MenuDialogOk_Start(MenuDialogOk *self) {
    s32 i;

    memset(self->texts, 0, sizeof(self->texts));
    self->unkDC = 0;
    for (i = 0; i < 1; i++) {
        /* All buttons start idle (1). */
        self->buttonState[i] = 1;
        MenuDialogOk_SetButtonState(self, i, 1);
    }
    /* There is only one button, so it is selected at once. */
    self->cursor = 0;
    MenuDialogOk_SetButtonState(self, self->cursor, 0);
    for (i = 0; i < 6; i++) {
        /* Jump to the last frame, so no change of state is seen when the screen opens. */
        Anm_SetFrame(self->anims[i], self->anims[i]->lastFrame);
    }
    if (gTextData != NULL) {
        for (i = 0; i < 1; i++) {
            /* Look up the texts: file, group and index come from three tables. */
            self->texts[i] = TextData_GetText(gTextData, lbl_803B1358[i], lbl_803B135C[i], lbl_803B1360[i]);
        }
    }
    self->visible = 1;
    /* The text of the button. MenuDialogOk_SetMessage does not change it; it sets +D4. */
    self->message = self->texts[0];
    self->ready = 1;
}
