/* game/menu/tune_dekki_recipe_list__800D6584.c: CDekkiRecipeList_RefreshButton. Belongs to game/menu/tune_dekki_recipe_list.c, kept apart because its declarations differ from its neighbours'. */
/* 800D6584 size 0x60 tested: reselects button of cursor row | live: off: button keeps its flash after the dialog */
#include "wb/menu.h"

s16 CScrollList_GetCursorIndex(CScrollList *self);
typedef struct RecipeList {
    /* 0x000 */ u8 focus;
    /* 0x001 */ u8 unk1[3];
    /* 0x004 */ CDeckRecipe *recipes;
    /* 0x008 */ CScrollList *list;
    /* 0x00C */ void *deckView;
    /* 0x010 */ u8 cardCursorX;
    /* 0x011 */ u8 cardCursorY;
    /* 0x012 */ u8 count;
    /* 0x013 */ u8 unk13;
    /* 0x014 */ s32 used[30];
    /* 0x08C */ u8 unk8C;
    /* 0x08D */ u8 unk8D[0x23];
    /* 0x0B0 */ void *unkB0;
    /* 0x0B4 */ void *unkB4;
    /* 0x0B8 */ u8 listMode;
    /* 0x0B9 */ u8 unkB9[0x25B];
    /* 0x314 */ u8 unk314;
    /* 0x315 */ u8 unk315[3];
    /* 0x318 */ void *unk318;
    /* 0x31C */ void *unk31C;
    /* 0x320 */ s16 focusCard;
} RecipeList;

void CDeckView_SelectButton(void *view, u8 row, CDeckRecipe *recipe);

/* Highlights the button of the recipe at the cursor again, for example after a dialog was closed. */
void CDekkiRecipeList_RefreshButton(RecipeList *self) {
    CDeckRecipe *recipe;

    if (self->count != 0) {
        recipe = &self->recipes[CScrollList_GetCursorIndex(self->list)];
        CDeckView_SelectButton(self->deckView, self->list->cursor, recipe);
    }
}
