/* game/menu/tune_dekki_recipe_list_part4.c  0x800D66D4-0x800D66D8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CDekkiRecipeList_SetFocus(void);
M2C_UNK CDekkiRecipeList_SetFocusImpl();

/* 800D66D4 size 0x4 proven: tail call to SetFocusImpl */
void CDekkiRecipeList_SetFocus(void) {
    CDekkiRecipeList_SetFocusImpl();
}
