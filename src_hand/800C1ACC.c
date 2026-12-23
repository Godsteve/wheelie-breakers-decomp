void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *anmObj);

typedef struct GrandprixButtons {
    void *models[(0x1A8 - 0x0) / 4]; /* 0x0 one per button first */
    void *anims[(0x490 - 0x1A8) / 4]; /* 0x1A8 six per button: two each for selected, idle and pressed */
    s32 buttonState[1]; /* 0x490 */
} GrandprixButtons;

/* Changes the look of a button: 0 selected, 1 idle, 2 pressed. Every button has six animations, two per state;
 * both are restarted and attached to its model. */
void GrandprixView_SetButtonState(GrandprixButtons *self, s32 button, s32 state) {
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
