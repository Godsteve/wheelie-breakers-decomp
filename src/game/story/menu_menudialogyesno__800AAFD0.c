/* game/story/menu_menudialogyesno__800AAFD0.c: MenuDialogYesNo_Start. Belongs to game/story/menu_menudialogyesno.c, kept apart because its declarations differ from its neighbours'. */
/* 800AAFD0 size 0x130 tested: binds texts by message id and starts the open anims; class name invented | live: Start off: the dialog is not visible although Load ran */
#include "wb/story.h"

extern void *gTextData;
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
extern s32 lbl_803B1370[2];
extern s32 lbl_803B1F90[2];
extern s32 lbl_803B1378[2];
void Anm_SetFrame(void *anm, f32 frame);
void *memset(void *dst, s32 value, u32 size);

typedef struct AnmObj {
    u8 unk0[0x20];
    s32 lastFrame; /* 0x20 */
} AnmObj;

typedef struct MenuDialogYesNo {
    void *models[8];
    AnmObj *anims[27];  /* 0x020: 6 per button */
    s32 buttonState[2]; /* 0x08C */
    s32 cursor;         /* 0x094 */
    s32 ready;          /* 0x098 */
    u8 unk9C[0x80];
    void *texts[4];     /* 0x11C: yes, no, message */
} MenuDialogYesNo;
void MenuDialogYesNo_SetButtonState(MenuDialogYesNo *self, s32 button, s32 state);

/* Brings the yes/no dialog to its starting state: cursor on the second button, animations at their end, the two
 * button texts loaded. */
void MenuDialogYesNo_Start(MenuDialogYesNo *self) {
    void *textData;

    memset(self->texts, 0, sizeof(self->texts));
    /* The second button is the default answer. */
    self->cursor = 1;
    {
        s32 i;
    for (i = 0; i < 2; i++) {
        /* All buttons start idle (1). */
        self->buttonState[i] = 1;
        MenuDialogYesNo_SetButtonState(self, i, 1);
    }
    }
    MenuDialogYesNo_SetButtonState(self, self->cursor, 0);
    {
    s32 i;
    for (i = 0; i < 12; i++) {
        /* Jump to the last frame, so no change of state is seen when the screen opens. */
        Anm_SetFrame(self->anims[i], self->anims[i]->lastFrame);
    }
    }
    textData = gTextData;
    if (textData != NULL) {
        s32 i;

        for (i = 0; i < 2; i++) {
            /* Look up the texts: file, group and index come from three tables. */
            self->texts[i] = TextData_GetText(textData, lbl_803B1370[i], lbl_803B1F90[i], lbl_803B1378[i]);
        }
    }
    self->ready = 1;
}
