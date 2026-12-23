/* game/story/menu_optionview__800AEA00.c: OptionSoundView_SetButtonState. Belongs to game/story/menu_optionview.c, kept apart because its declarations differ from its neighbours'. */
/* 800AEA00 size 0x194 tested: switches button anim by state; class name invented | live: off: button colour does not change */
#include "wb/story.h"

typedef struct Anm Anm;
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *anmObj);
void Anm_Restart(Anm *anm);

typedef struct OptionSoundViewButtons {
    void *models[30]; /* 0x00 the first ones are the buttons */
    Anm *anims[39]; /* 0x78 six per button: two each for selected, idle and decided */
    s32 buttonState[6]; /* 0x114 */
} OptionSoundViewButtons;

/* attaches the two animations that belong to the state and starts them */
void OptionSoundView_SetButtonState(OptionSoundViewButtons *self, s32 button, s32 state) {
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
