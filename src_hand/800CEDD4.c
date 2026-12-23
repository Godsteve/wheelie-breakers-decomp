typedef struct TuneCardView {
    /* 0x000 */ u8 unk0[0xEC];
    /* 0x0EC */ CCardThumb *thumbs[5];
    /* 0x100 */ s32 unk100;
    /* 0x104 */ s32 status[5];
} TuneCardView;

/* Deletes the five small card pictures of the Duel Runner tuning screen and sets the card id of each slot to -1
 * (no card). The field status holds the card ids. */
void CDwhellTuneView_ClearCards(TuneCardView *self) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (self->thumbs[i] != NULL) {
            CCardThumb_dtor(self->thumbs[i], 1);
            self->thumbs[i] = NULL;
        }
        self->status[i] = -1;
    }
}
