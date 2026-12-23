/* game/menu/cardshop_card_shop_list_part2.c  0x800C998C-0x800C99FC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

M2C_UNK CCardSet_GetCategoryCount(s32);
void CCardShopList_CountCategory(s32 *arg0);
s32 CCardShopList_GetCount(void **arg0);
s32 CCardShopList_GetIdArray(void **arg0);

/* 800C998C size 0x4C tested: live test: Repeated live: the tabs give 9, 2 and 5 cards; with the function off the Trap tab still showed the 5 spell cards. It only forwards to CCardSet_SetFilter. | was CCardShopList_SetSort */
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

/* 800C99D8 size 0xC tested: returns set->33d8 | live: called: returns the ids 1,2,43,... of the rows shown */
s32 CCardShopList_GetIdArray(void **arg0) {
    return M2C_FIELD(*arg0, s32 *, 0x33D8);
}

/* 800C99E4 size 0x10 tested: returns first list pointer of set->33e0 | live: returns 9 for ALL (9); =1 shows one row only */
s32 CCardShopList_GetCount(void **arg0) {
    return *M2C_FIELD(*arg0, s32 **, 0x33E0);
}

/* 800C99F4 size 0x8 tested: forwards to CCardSet at 800D0E08 | live: returns 9,2,5,2 = numbers on the tabs; =77 shows Monster (77) */
void CCardShopList_CountCategory(s32 *arg0) {
    CCardSet_GetCategoryCount(*arg0);
}
