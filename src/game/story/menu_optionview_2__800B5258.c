/* game/story/menu_optionview_2__800B5258.c: OptionEditView_SetButtonState. Belongs to game/story/menu_optionview_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800B5258 size 0x194 tested: switches button anim by state; class name invented | live: off: button colour does not change */
#include "wb/story.h"

void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *anmObj);

typedef struct OptionEditButtons {
    void *models[(0x8C - 0x0) / 4]; /* 0x0 one per button first */
    void *anims[(0xF8 - 0x8C) / 4]; /* 0x8C six per button: two each for selected, idle and pressed */
    s32 buttonState[1]; /* 0xF8 */
} OptionEditButtons;

/* Changes the look of a button: 0 selected, 1 idle, 2 pressed. Every button has six animations, two per state;
 * both are restarted and attached to its model. */
void OptionEditView_SetButtonState(OptionEditButtons *self, s32 button, s32 state) {
    void **anim;

    switch (state) {
    /* Selected. */
    case 0:
        self->buttonState[button] = 0;
        anim = &self->anims[button * 6];
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        anim = &self->anims[button * 6 + 1];
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        break;
    /* Idle. */
    case 1:
        anim = &self->anims[button * 6 + 2];
        self->buttonState[button] = 1;
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        anim = &self->anims[button * 6 + 3];
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        break;
    /* Pressed. */
    case 2:
        anim = &self->anims[button * 6 + 4];
        self->buttonState[button] = 2;
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        anim = &self->anims[button * 6 + 5];
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        break;
    }
}
