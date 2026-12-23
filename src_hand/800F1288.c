typedef struct InterMenu {
    /* 0x0 */ u8 unk0_[0xC];
    /* 0xC */ s32 state;  /* 1 input, 2 closed */
} InterMenu;

s32 CGPInterMenu_ExecInput(InterMenu *self);

/* Runs one frame of the menu between two Grand Prix races. Only state 1 reads the buttons. Returns 0 when an
 * entry was chosen, otherwise 1. */
s32 CGPInterMenu_Exec(InterMenu *self) {
    s32 running = 1;

    switch (self->state) {
    case 2:
        break;
    case 1:
        running = CGPInterMenu_ExecInput(self);
        break;
    }
    return running;
}
