/* game/story/menu_menudialogyesno_2.c  0x800AB384-0x800AB5EC. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"


/* 800AB384 size 0x194 tested: switches button anim by state; class name invented | live: off: button colour does not change */
typedef struct Anm Anm;
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *anmObj);
void Anm_Restart(Anm *anm);

typedef struct MenuDialogYesNoButtons {
    void *models[8]; /* 0x00 the first ones are the buttons */
    Anm *anims[27]; /* 0x20 six per button: two each for selected, idle and decided */
    s32 buttonState[4]; /* 0x8C */
} MenuDialogYesNoButtons;

/* attaches the two animations that belong to the state and starts them */
void MenuDialogYesNo_SetButtonState(MenuDialogYesNoButtons *self, s32 button, s32 state) {
    Anm **anm;

    switch (state) {
    case 0:
        self->buttonState[button] = 0;
        anm = &self->anims[button * 6];
        Anm_Restart(*anm);
        Model_SetAnim(self->models[button], Anm_GetObj(*anm));
        anm = &self->anims[button * 6 + 1];
        Anm_Restart(*anm);
        Model_SetAnim(self->models[button], Anm_GetObj(*anm));
        break;
    case 1:
        anm = &self->anims[button * 6 + 2];
        self->buttonState[button] = 1;
        Anm_Restart(*anm);
        Model_SetAnim(self->models[button], Anm_GetObj(*anm));
        anm = &self->anims[button * 6 + 3];
        Anm_Restart(*anm);
        Model_SetAnim(self->models[button], Anm_GetObj(*anm));
        break;
    case 2:
        anm = &self->anims[button * 6 + 4];
        self->buttonState[button] = 2;
        Anm_Restart(*anm);
        Model_SetAnim(self->models[button], Anm_GetObj(*anm));
        anm = &self->anims[button * 6 + 5];
        Anm_Restart(*anm);
        Model_SetAnim(self->models[button], Anm_GetObj(*anm));
        break;
    }
}

/* 800AB518 size 0xD4 tested: tests end of the current button anim; class name invented | live: off: after A the dialog stays for ever */
s32 Anm_IsEnd(void *anm);

typedef struct ButtonView {
    u8 unk0[0x20];
    void *anims[(0x8C - 0x20) / 4]; /* 6 per button */
    s32 buttonState[1];
} ButtonView;

/* Tells whether the animation for the present state of a button has ended (1) or still runs (0). Each button
 * has six animations, two per state. */
s32 MenuDialogYesNo_IsButtonAnimEnd(ButtonView *self, s32 button) {
    s32 isEnd = 0;

    switch (self->buttonState[button]) {
    case 0:
        isEnd = Anm_IsEnd(self->anims[button * 6]);
        break;
    case 1:
        isEnd = Anm_IsEnd(self->anims[button * 6 + 2]);
        break;
    case 2:
        /* State 2 (pressed): both are asked, but only the second answer counts. */
        Anm_IsEnd(self->anims[button * 6 + 4]);
        isEnd = Anm_IsEnd(self->anims[button * 6 + 5]);
        break;
    }
    return isEnd;
}
