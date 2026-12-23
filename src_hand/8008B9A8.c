s32 MainMenu_UpdateSelect(void *self);

/* Runs the main menu for one frame. Returns 0 when an entry has been chosen, otherwise 1. */
s32 MainMenu_Update(void *self) {
    s32 result = 1;

    switch (M2C_FIELD(self, s32 *, 8)) {
    case 2:
        break;
    case 1:
        result = MainMenu_UpdateSelect(self);
        break;
    }
    return result;
}
