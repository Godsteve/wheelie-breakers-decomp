typedef struct Anm Anm;
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *anmObj);
void Anm_Restart(Anm *anm);

typedef struct OptionDestinyDrawViewButtons {
    void *models[25]; /* 0x00 the first ones are the buttons */
    Anm *anims[15]; /* 0x64 six per button: two each for selected, idle and decided */
    s32 buttonState[2]; /* 0xA0 */
} OptionDestinyDrawViewButtons;

/* attaches the two animations that belong to the state and starts them */
void OptionDestinyDrawView_SetButtonState(OptionDestinyDrawViewButtons *self, s32 button, s32 state) {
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
