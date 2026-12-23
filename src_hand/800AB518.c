s32 Anm_IsEnd(void *anm);

typedef struct ButtonView {
    u8 unk0[0x20];
    void *anims[(0x8C - 0x20) / 4]; /* 6 per button */
    s32 buttonState[1];
} ButtonView;

/* Tells whether the animation for the present state of a button has ended (1) or still runs (0). Each button
 * has six animations, two per state. */
s32 MenuDialogYesNo_IsButtonAnimEnd(ButtonView *self, s32 button) {
    s32 isEnd = 0;

    switch (self->buttonState[button]) {
    case 0:
        isEnd = Anm_IsEnd(self->anims[button * 6]);
        break;
    case 1:
        isEnd = Anm_IsEnd(self->anims[button * 6 + 2]);
        break;
    case 2:
        /* State 2 (pressed): both are asked, but only the second answer counts. */
        Anm_IsEnd(self->anims[button * 6 + 4]);
        isEnd = Anm_IsEnd(self->anims[button * 6 + 5]);
        break;
    }
    return isEnd;
}
