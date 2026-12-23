s32 Title_CheckStart(void *self);

/* Runs the title screen for one frame. Returns 0 when the player has started the game, otherwise 1. */
s32 Title_Update(void *self) {
    s32 result = 1;

    switch (M2C_FIELD(self, s32 *, 8)) {
    case 2:
        break;
    case 1:
        result = Title_CheckStart(self);
        break;
    }
    return result;
}
