/* game/menu/tune_dekki_tune_menu_view__800D5A64.c: CDekkiTuneMenuView_SetButtonState. Belongs to game/menu/tune_dekki_tune_menu_view.c, kept apart because its declarations differ from its neighbours'. */
/* 800D5A64 size 0x194 proven: 0 normal, 1 selected, 2 decided anim pairs */
#include "wb/menu.h"

void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *anmObj);

typedef struct DekkiTuneMenuButtons {
    void *models[(0x28 - 0x0) / 4]; /* 0x0 one per button first */
    void *anims[(0xEC - 0x28) / 4]; /* 0x28 six per button: two each for the states in, on, off */
    s32 buttonState[1]; /* 0xEC */
} DekkiTuneMenuButtons;

/* Changes the look of a menu button. state: 0 chosen, 1 not chosen, 2 pressed. Each state has two animations,
 * number state and state + 3 of the six animations of the button. */
void CDekkiTuneMenuView_SetButtonState(DekkiTuneMenuButtons *self, s32 button, s32 state) {
    void **anim;

    switch (state) {
    /* chosen */
    case 0:
        self->buttonState[button] = 0;
        anim = &self->anims[button * 6];
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        anim = &self->anims[button * 6 + 3];
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        break;
    /* not chosen */
    case 1:
        anim = &self->anims[button * 6 + 1];
        self->buttonState[button] = 1;
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        anim = &self->anims[button * 6 + 4];
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        break;
    /* pressed */
    case 2:
        anim = &self->anims[button * 6 + 2];
        self->buttonState[button] = 2;
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        anim = &self->anims[button * 6 + 5];
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        break;
    }
}
