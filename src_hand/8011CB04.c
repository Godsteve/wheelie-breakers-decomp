typedef struct CMatchUpTopView {
    u8 unk0[0x38];
    void *anims[9 * 6];     /* six per item */
    s32 itemState[9];       /* 0x110 */
} CMatchUpTopView;

/* Tells whether the animation of the item's present state has ended. Every item has six animations in a row. */
s32 CMatchUpTopView_UpdateItem(CMatchUpTopView *self, s32 item) {
    s32 ended = 0;

    switch (self->itemState[item]) {
    /* under the cursor */
    case 0:
        ended = Anm_IsEnd(self->anims[item * 6]);
        break;
    /* normal */
    case 1:
        ended = Anm_IsEnd(self->anims[item * 6 + 2]);
        break;
    /* decided: two animations run, the second one counts */
    case 2:
        Anm_IsEnd(self->anims[item * 6 + 4]);
        ended = Anm_IsEnd(self->anims[item * 6 + 5]);
        break;
    }
    return ended;
}
