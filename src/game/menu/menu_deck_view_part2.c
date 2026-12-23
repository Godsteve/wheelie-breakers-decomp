/* game/menu/menu_deck_view_part2.c  0x800D34D4-0x800D368C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 Anm_GetObj(s32);
s32 Anm_IsEnd(void *arg0);
M2C_UNK Anm_Restart(s32);
void CDeckView_IsDecideEnd(void *arg0);
void CDeckView_PlayDecide(void *arg0);
void CDeckView_SetCursorCard(void *arg0, s8 arg1, s8 arg2);
M2C_UNK Model_SetAnim(s32, s32);
void __sinit_deck_view(void);
extern Vec3f lbl_802A6C98;
extern Vec3f lbl_802A6CA4;

/* 800D34D4 size 0xC tested: live test: Code: all three callers pass the cursor place and the card at that place. CDeckView draws the second value in the card detail panel. | was CDeckView_SetMode33B9 */
void CDeckView_SetCursorCard(void *arg0, s8 arg1, s8 arg2) {
    M2C_FIELD(arg0, s8 *, 0x33B9) = arg1;
    M2C_FIELD(arg0, s8 *, 0x33BA) = arg2;
}

/* 800D34E0 size 0x70 proven: deletes 25 thumbs */
void *CCardThumb_dtor(CCardThumb *self, s32 flag);

typedef struct DeckViewCard {
    u8 unk0[0x1FC];
    CCardThumb *thumb;      /* 0x1FC */
} DeckViewCard;

typedef struct DeckViewCards {
    void *menuData;
    DeckViewCard cards[25]; /* 0x004 */
} DeckViewCards;

/* Deletes all 25 card pictures of the deck view, so an empty deck is shown. */
void CDeckView_ClearDeck(DeckViewCards *self) {
    DeckViewCard *card = self->cards;
    s32 i;

    for (i = 0; i < 25; i++, card++) {
        if (card->thumb != NULL) {
            if (card->thumb != NULL) {
                CCardThumb_dtor(card->thumb, 1);
                card->thumb = NULL;
            }
        }
        card->thumb = NULL;
    }
}

/* 800D3550 size 0x84 tested: scroll bar frame = 99*pos/max | live: called 0/5/9 of 10: knob top, middle, bottom */
typedef struct DeckViewScroll {
    u8 unk0[0x3334];
    void *scrollAnim;       /* 0x3334 */
} DeckViewScroll;
void Anm_SetFrame(void *anm, f32 frame);

/* Moves the scroll bar of the deck view. The scroll bar is an animation with frames 0 to 99; position is the
 * chosen line and count the number of lines. */
void CDeckView_SetScrollRate(DeckViewScroll *self, s32 position, s32 count) {
    if (position == 0 || count == 0) {
        Anm_SetFrame(self->scrollAnim, 0.0f);
    } else {
        Anm_SetFrame(self->scrollAnim, 99.0f * ((f32)position / (f32)(count - 1)));
    }
}

/* 800D35D4 size 0x68 tested: decide anim of current button | live: off: no flash of the chosen button */
void CDeckView_PlayDecide(void *arg0) {
    void *temp_r31;

    temp_r31 = arg0 + (M2C_FIELD(arg0, u8 *, 0x33BB) * 0x28);
    Anm_Restart(M2C_FIELD(temp_r31, s32 *, 0x321C));
    Model_SetAnim(M2C_FIELD(temp_r31, s32 *, 0x3204), Anm_GetObj(M2C_FIELD(temp_r31, s32 *, 0x321C)));
    Anm_Restart(M2C_FIELD(temp_r31, s32 *, 0x3228));
    Model_SetAnim(M2C_FIELD(temp_r31, s32 *, 0x3204), Anm_GetObj(M2C_FIELD(temp_r31, s32 *, 0x3228)));
}

/* 800D363C size 0x14 tested: steps decide anim | live: =0: waits on the flashing button; on: goes on */
void CDeckView_IsDecideEnd(void *arg0) {
    Anm_IsEnd(M2C_FIELD((arg0 + (M2C_FIELD(arg0, u8 *, 0x33BB) * 0x28)), void **, 0x321C));
}

/* 800D3650 size 0x3C guess: static init, no callers | live: ran only where expected */
/* Start-up code of this source file: fills two constant position offsets for the deck view, for the Destiny
 * Draw mark (0, 3, 0) and the NEW mark on the buttons (-120, 2, 0). */
void __sinit_deck_view(void) {
    lbl_802A6C98.x = 0.0f;
    lbl_802A6C98.y = 3.0f;
    lbl_802A6C98.z = 0.0f;
    lbl_802A6CA4.x = -120.0f;
    lbl_802A6CA4.y = 2.0f;
    lbl_802A6CA4.z = 0.0f;
}
