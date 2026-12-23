/* game/menu/tune_dekki_recipe_list_part2.c  0x800D60EC-0x800D6184. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

M2C_UNK CDeckView_MoveButton(s32, u8, void *);
M2C_UNK CDeckView_SetDeck(s32, void *, s16, M2C_UNK, s16);
void CDekkiRecipeList_UpdateRecipe(void *arg0, s32 arg1, void *arg2);
M2C_UNK memcpy(s32, void *, M2C_UNK);

/* 800D60EC size 0x98 proven: overwrites one 0x7a record and refreshes view */
void CDekkiRecipeList_UpdateRecipe(void *arg0, s32 arg1, void *arg2) {
    memcpy(M2C_FIELD(arg0, s32 *, 4) + (arg1 * 0x7A), arg2, 0x7A);
    M2C_FIELD((arg0 + ((arg1 * 4) & 0x3FC)), s32 *, 0x14) = 1;
    CDeckView_SetDeck(M2C_FIELD(arg0, s32 *, 0xC), arg2 + 0x42, M2C_FIELD(arg2, s16 *, 0x74), 0, M2C_FIELD(arg0, s16 *, 0x320));
    CDeckView_MoveButton(M2C_FIELD(arg0, s32 *, 0xC), (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 8), s16 *, 6), arg2);
}
