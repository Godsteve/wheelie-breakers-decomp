typedef struct CardSet {
    u8 unk0[0x31DC];
    s32 viewIndex[126]; /* 0x31DC */
} CardSet;
void CCardSet_StockToDeck(CardSet *self, u32 index);

/* Puts a shown card of the stock into the deck. */
void CCardSet_MoveToDeck(CardSet *self, s32 viewNo) {
    if (viewNo != -1) {
        CCardSet_StockToDeck(self, self->viewIndex[viewNo]);
    }
}
