s32 StorySelectCtrl_Input(void *self);

/* Runs the controller for one frame. Returns 0 when the screen is to close, else 1. Input is only read in state
 * 1. */
s32 StorySelectCtrl_Update(void *self) {
    s32 result = 1;

    switch (M2C_FIELD(self, s32 *, 0xC)) {
    case 2:
        break;
    case 1:
        result = StorySelectCtrl_Input(self);
        break;
    }
    return result;
}
