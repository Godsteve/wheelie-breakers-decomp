/* game/menu/tune_dekki_recipe_list__800D5DE8.c: CDekkiRecipeList_Create. Belongs to game/menu/tune_dekki_recipe_list.c, kept apart because its declarations differ from its neighbours'. */
/* 800D5DE8 size 0x130 tested: builds deck view and list, two texts | live: off: deck view missing, list does not open */
#include "wb/menu.h"

CScrollList * CScrollList_ctor(CScrollList *self);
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

extern void *gTextData;
void *operator_new(u32 size, s32 heap);
void *CDeckView_ctor(void *self);
void CDeckView_SetDeck(void *view, s16 *cards, s32 count, void *cardStock, s16 focusCard);
void CDeckView_SelectButton(void *view, u8 row, CDeckRecipe *recipe);
void CScrollList_Set(CScrollList *self, s32 *items, s32 count, s32 visible, s32 emptyValue);
void *TextData_GetText(void *self, s32 file, s32 group, s32 id);

/* Creates the deck view and the scrolling list of the recipe screen and shows the first recipe. Always returns
 * 1. */
s32 CDekkiRecipeList_Create(RecipeList *self) {
    CDeckRecipe *recipe;
    s32 visible;
    void *view;
    CScrollList *list;

    /* deck view: cards of the deck and the recipe buttons */
    view = operator_new(0x33F4, 1);
    if (view != NULL) {
        view = CDeckView_ctor(view);
    }
    self->deckView = view;
    CDeckView_Create(self->deckView);
    list = operator_new(sizeof(CScrollList), 1);
    if (list != NULL) {
        list = CScrollList_ctor(list);
    }
    self->list = list;
    /* show the cards of the first recipe */
    if (self->count != 0) {
        recipe = &self->recipes[0];
        CDeckView_SetDeck(self->deckView, recipe->cards, recipe->count, self->unk318, self->focusCard);
        CDeckView_SelectButton(self->deckView, self->list->cursor, recipe);
    } else {
        CScrollList_Set(self->list, self->used, self->count, 0, 0xFF);
    }
    /* texts for empty places: "No data found." and "Create new file" */
    self->unkB4 = TextData_GetText(gTextData, 0x11, 1, 0x4BC);
    self->unkB0 = TextData_GetText(gTextData, 0x11, 0, 0x4D2);
    self->unk8C = 0;
    /* the cursor starts in the recipe list */
    self->focus = 0;
    self->unk314 = 0;
    visible = 0;
    if (self->count != 0) {
        /* six recipes fit on the screen */
        visible = 6;
    }
    CScrollList_Set(self->list, self->used, self->count, visible, 0xFF);
    self->listMode = 0;
    return 1;
}
