void CCardSet_SetFilter(CCardSet *self, u8 filter);

typedef struct CardShopList {
    CCardSet *cardSet;
    s32 *ids;
    u8 *isNew;
} CardShopList;

/* Chooses which kind of cards the shop list shows: 0 all, 1 monsters, 2 magic, 3 traps. */
void CCardShopList_SetFilter(CardShopList *self, u32 category) {
    u8 filters[4] = {0, 1, 2, 3};

    CCardSet_SetFilter(self->cardSet, filters[category]);
}
