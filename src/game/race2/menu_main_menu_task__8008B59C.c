/* game/race2/menu_main_menu_task__8008B59C.c: MainMenuDisp_SetButtonState. Belongs to game/race2/menu_main_menu_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8008B59C size 0x194 proven: attaches the anim of a state */
#include "wb/race2.h"

void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Model_SetAnim(void *model, void *anmObj);
void Anm_Restart(Anm *anm);
typedef struct MenuButtons {
    void *buttonModel[10]; /* 0x0 */
    Anm *buttonAnm[100]; /* 0x28 six per button: two each for in, on and off */
    s32 buttonState[10]; /* 0x1B8 */
} MenuButtons;

/* Sets the state of a menu button: 0 selected, 1 not selected, 2 pressed. Each state plays its own pair out of
 * the 6 animations of a button. */
void MainMenuDisp_SetButtonState(MenuButtons *self, s32 button, s32 state) {
    Anm **anm;

    switch (state) {
    case 0:
        self->buttonState[button] = 0;
        anm = &self->buttonAnm[button * 6];
        Anm_Restart(*anm);
        Model_SetAnim(self->buttonModel[button], Anm_GetObj(*anm));
        anm = &self->buttonAnm[button * 6 + 1];
        Anm_Restart(*anm);
        Model_SetAnim(self->buttonModel[button], Anm_GetObj(*anm));
        break;
    case 1:
        anm = &self->buttonAnm[button * 6 + 2];
        self->buttonState[button] = 1;
        Anm_Restart(*anm);
        Model_SetAnim(self->buttonModel[button], Anm_GetObj(*anm));
        anm = &self->buttonAnm[button * 6 + 3];
        Anm_Restart(*anm);
        Model_SetAnim(self->buttonModel[button], Anm_GetObj(*anm));
        break;
    case 2:
        anm = &self->buttonAnm[button * 6 + 4];
        self->buttonState[button] = 2;
        Anm_Restart(*anm);
        Model_SetAnim(self->buttonModel[button], Anm_GetObj(*anm));
        anm = &self->buttonAnm[button * 6 + 5];
        Anm_Restart(*anm);
        Model_SetAnim(self->buttonModel[button], Anm_GetObj(*anm));
        break;
    }
}
