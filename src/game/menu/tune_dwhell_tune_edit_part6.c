/* game/menu/tune_dwhell_tune_edit_part6.c  0x800CEDD4-0x800CEE4C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800CEDD4 size 0x78 proven: deletes 5 thumbs, ids -1 */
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
