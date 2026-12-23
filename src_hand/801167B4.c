s32 CDWhellEditMenu_ExecInput(MenuObject *self);

/* Runs one frame of the menu. State 1 reads the buttons; other states do nothing. Returns 0 when the menu is
 * finished, else 1. */
s32 CDWhellEditMenu_Exec(MenuObject *self) {
    s32 result = 1;

    switch (self->state) {
    case 1:
        result = CDWhellEditMenu_ExecInput(self);
        break;
    case 2:
        break;
    }
    return result;
}
