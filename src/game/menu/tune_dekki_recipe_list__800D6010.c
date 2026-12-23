/* game/menu/tune_dekki_recipe_list__800D6010.c: CDekkiRecipeList_SetRecipes. Belongs to game/menu/tune_dekki_recipe_list.c, kept apart because its declarations differ from its neighbours'. */
/* 800D6010 size 0xDC tested: CopyRecipes then resets list and view | live: off: list empty */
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

void CDekkiRecipeList_CopyRecipes(RecipeList *self, void *source, s32 count, s16 *cardStock, u8 *isNew);
void CDeckView_SetDeck(void *view, s16 *cards, s32 count, void *ownedCards, s16 focusCard);
void CDeckView_SelectButton(void *view, u8 row, CDeckRecipe *recipe);
void CScrollList_Set(CScrollList *self, s32 *items, s32 count, s32 visible, s32 emptyValue);

/* Replaces the recipes of the list by new ones, shows the recipe at the cursor and starts again in list mode 0. */
void CDekkiRecipeList_SetRecipes(RecipeList *self, void *source, s32 count, s16 *cardStock, u8 *isNew) {
    CDeckRecipe *recipe;
    s32 visible;

    CDekkiRecipeList_CopyRecipes(self, source, count, cardStock, isNew);
    if (self->count != 0) {
        /* show the cards of the recipe at the cursor */
        recipe = &self->recipes[CScrollList_GetCursorIndex(self->list)];
        CDeckView_SetDeck(self->deckView, recipe->cards, recipe->count, self->unk318, self->focusCard);
        CDeckView_SelectButton(self->deckView, self->list->cursor, recipe);
    } else {
        CScrollList_Set(self->list, self->used, self->count, 0, 0xFF);
    }
    /* cursor back in the recipe list */
    self->unk8C = 0;
    self->focus = 0;
    self->unk314 = 0;
    visible = 0;
    if (self->count != 0) {
        /* six recipes fit on the screen */
        visible = 6;
    }
    CScrollList_Set(self->list, self->used, self->count, visible, 0xFF);
    self->listMode = 0;
}
