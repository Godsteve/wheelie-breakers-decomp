/* game/menu/menu_yes_no_window__800E7C6C.c: CYesNoWindow_ResetCursor. Belongs to game/menu/menu_yes_no_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800E7C6C size 0x148 tested: button a1 selected without move sound | live: called with 0 after the cursor was on No: Yes is red again, No dark */
#include "wb/menu.h"

typedef struct Anm {
    /* 0x0 */ u8 unk0_[0x20];
    /* 0x20 */ s32 endFrame;
} Anm;

typedef struct YesNoButton {
    /* 0x0 */ void *model;
    /* 0x4 */ void *posModel;
    /* 0x8 */ Anm **anms;  /* 0/1: colour selected/not, 3/4: size selected/not */
    /* 0xC */ s32 anmCount;
} YesNoButton;

typedef struct YesNoWindow {
    /* 0x0 */ u8 unk0_[0x18];
    /* 0x18 */ YesNoButton buttons[2];
    /* 0x38 */ u8 unk38_[0x6F];
    /* 0xA7 */ u8 cursor;
} YesNoWindow;

void Anm_Restart(Anm *self);
void *Anm_GetObj(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
void Model_SetAnim(void *model, void *anmObj);
void Model_RemoveAnim(void *model, void *anmObj);

/* Puts the cursor on a button without a sound. The other button is shown at rest at once. cursor 0 = first
 * button (Yes), 1 = second button (No). */
void CYesNoWindow_ResetCursor(YesNoWindow *self, u8 cursor) {
    YesNoButton *button;
    s32 i;

    /* both buttons: not chosen (animations 1 and 4) */
    for (i = 0; i < 2; i++) {
        YesNoButton *button = &self->buttons[i];

        Anm_Restart(button->anms[1]);
        Model_SetAnim(button->model, Anm_GetObj(button->anms[1]));
        Anm_SetFrame(button->anms[4], button->anms[4]->endFrame);
        Model_SetAnim(button->model, Anm_GetObj(button->anms[4]));
    }
    /* then the button at the cursor: chosen (animations 0 and 3) */
    Model_RemoveAnim(self->buttons[cursor].model, Anm_GetObj(self->buttons[cursor].anms[1]));
    Anm_Restart(self->buttons[cursor].anms[0]);
    Model_SetAnim(self->buttons[cursor].model, Anm_GetObj(self->buttons[cursor].anms[0]));
    Model_RemoveAnim(self->buttons[cursor].model, Anm_GetObj(self->buttons[cursor].anms[4]));
    Anm_Restart(self->buttons[cursor].anms[3]);
    Model_SetAnim(self->buttons[cursor].model, Anm_GetObj(self->buttons[cursor].anms[3]));
    self->cursor = cursor;
}
