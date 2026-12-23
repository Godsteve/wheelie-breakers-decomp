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
