/* game/menu/menu_yes_no_window__800E7DB4.c: CYesNoWindow_SetCursor. Belongs to game/menu/menu_yes_no_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800E7DB4 size 0x15C proven: selects button, sound 4fb when a2 */
#include "wb/menu.h"

typedef struct YesNoButton {
    /* 0x0 */ void *model;
    /* 0x4 */ void *posModel;
    /* 0x8 */ void **anms;  /* 0/1: colour selected/not, 3/4: size selected/not */
    /* 0xC */ s32 anmCount;
} YesNoButton;

typedef struct YesNoWindow {
    /* 0x0 */ u8 unk0_[0x18];
    /* 0x18 */ YesNoButton buttons[2];
    /* 0x38 */ u8 unk38_[0x6F];
    /* 0xA7 */ u8 cursor;
} YesNoWindow;

extern void *gSoundManager;
extern f32 lbl_803B4904;
void SoundManager_Play(void *self, u32 sound, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
void Anm_Restart(void *self);
void *Anm_GetObj(void *self);
void Model_SetAnim(void *model, void *anmObj);
void Model_RemoveAnim(void *model, void *anmObj);

/* Moves the cursor to a button and plays the animations of both. playSound switches the cursor sound on; it is
 * only heard when the cursor really moves. */
void CYesNoWindow_SetCursor(YesNoWindow *self, u8 cursor, s32 playSound) {
    YesNoButton *button;
    s32 i;

    /* the cursor has moved */
    if (self->cursor != cursor) {
        self->cursor = cursor;
        if (playSound) {
            SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, 1.0f, lbl_803B4904);
        }
    }
    /* both buttons: not chosen (animations 1 and 4) */
    for (i = 0; i < 2; i++) {
        YesNoButton *button = &self->buttons[i];

        Anm_Restart(button->anms[1]);
        Model_SetAnim(button->model, Anm_GetObj(button->anms[1]));
        Anm_Restart(button->anms[4]);
        Model_SetAnim(button->model, Anm_GetObj(button->anms[4]));
    }
    /* then the button at the cursor: chosen (animations 0 and 3) */
    Model_RemoveAnim(self->buttons[cursor].model, Anm_GetObj(self->buttons[cursor].anms[1]));
    Anm_Restart(self->buttons[cursor].anms[0]);
    Model_SetAnim(self->buttons[cursor].model, Anm_GetObj(self->buttons[cursor].anms[0]));
    Model_RemoveAnim(self->buttons[cursor].model, Anm_GetObj(self->buttons[cursor].anms[4]));
    Anm_Restart(self->buttons[cursor].anms[3]);
    Model_SetAnim(self->buttons[cursor].model, Anm_GetObj(self->buttons[cursor].anms[3]));
}
