s32 ProfileSelectCtrl_Input(void *self);

/* Runs the profile choice page for one frame. Returns 0 when a button has been chosen, otherwise 1. */
s32 ProfileSelectCtrl_Update(void *self) {
    s32 result = 1;

    switch (M2C_FIELD(self, s32 *, 0x8)) {
    case 2:
        break;
    case 1:
        result = ProfileSelectCtrl_Input(self);
        break;
    }
    return result;
}
