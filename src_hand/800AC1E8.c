s32 OptionCtrl_Input(void *self);

/* Runs the options screen for one frame. Returns 0 when the screen is to close, else 1. Only state 1 does
 * something: it reads the input. */
s32 OptionCtrl_Update(void *self) {
    s32 result = 1;

    switch (M2C_FIELD(self, s32 *, 0x24)) {
    case 2:
        break;
    case 1:
        result = OptionCtrl_Input(self);
        break;
    }
    return result;
}
