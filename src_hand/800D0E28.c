typedef struct CardSet {
    u8 unk0[0x31DC];
    s32 viewIndex[126]; /* 0x31DC */
} CardSet;
void CCardSet_DeckToStock(CardSet *self, u32 index);

/* Puts a shown card of the deck back into the stock. */
void CCardSet_MoveToStock(CardSet *self, s32 viewNo) {
    if (viewNo != -1) {
        CCardSet_DeckToStock(self, self->viewIndex[viewNo]);
    }
}
