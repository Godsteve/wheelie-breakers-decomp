typedef struct MainMenuButtonDisp {
    u8 unk0[0x28];
    Anm *buttonAnm[5 * 6]; /* 0x28 six per button */
    u8 unkA0[0x118];
    s32 buttonState[5]; /* 0x1B8 */
} MainMenuButtonDisp;

/* Returns 1 when the animation of a button's current state is over. */
s32 MainMenuDisp_IsButtonAnmEnd(MainMenuButtonDisp *self, s32 button) {
    s32 isEnd = 0;

    switch (self->buttonState[button]) {
    case 0:
        isEnd = Anm_IsEnd(self->buttonAnm[button * 6]);
        break;
    case 1:
        isEnd = Anm_IsEnd(self->buttonAnm[button * 6 + 2]);
        break;
    case 2:
        /* The first answer is thrown away; only the second animation counts. */
        Anm_IsEnd(self->buttonAnm[button * 6 + 4]);
        isEnd = Anm_IsEnd(self->buttonAnm[button * 6 + 5]);
        break;
    }
    return isEnd;
}
