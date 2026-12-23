s32 CPlayerEditMenu_ExecInput(MenuObject *self);

/* Runs one frame of the "Character Design" menu. Returns 1 while it stays open and 0 when the player has
 * chosen. Only state 1 does something. */
s32 CPlayerEditMenu_Exec(MenuObject *self) {
    s32 result = 1;

    switch (self->state) {
    case 1:
        result = CPlayerEditMenu_ExecInput(self);
        break;
    case 2:
        break;
    }
    return result;
}
