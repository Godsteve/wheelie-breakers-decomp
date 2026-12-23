/* game/menu/tune_dekki_recipe_list__800D6218.c: CDekkiRecipeList_Update. Belongs to game/menu/tune_dekki_recipe_list.c, kept apart because its declarations differ from its neighbours'. */
/* 800D6218 size 0x18C tested: refreshes deck view after cursor move | live: off: highlight and deck stay while the cursor moves */
#include "wb/menu.h"

s16 CScrollList_GetCursorIndex(CScrollList *self);
s32 CScrollList_GetCursorItem(CScrollList *self);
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

void CDeckView_ClearDeck(void *self);
void CDeckView_MoveButton(void *self, u8 index, void *recipe);
void CDeckView_SetDeck(void *self, s16 *cards, s32 count, void *res, s16 focusCard);
void CDeckView_SetScrollRate(void *self, s32 index, s32 count);
void CDeckView_SetCursorCard(void *self, u8 cursor, u8 card);
typedef struct Deck {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 cards[25];
    /* 0x34 */ s16 count;
    /* 0x36 */ s16 destinyCard;
    /* 0x38 */ s16 unk38;
} Deck; /* size 0x3A */

typedef struct DeckRecipe {
    /* 0x00 */ char name[0x40];
    /* 0x40 */ Deck deck;
} DeckRecipe; /* size 0x7A */


/* Updates the recipe screen after a cursor move (unk314 is 1 then). focus 0: the recipe list, focus 1: the
 * cards of the deck. Returns 0 only for focus 2, otherwise 1. */
s32 CDekkiRecipeList_Update(RecipeList *self) {
    CDeckRecipe *recipe;
    CScrollList *list;
    DeckRecipe *deckRecipe;
    Deck *deck;

    self->unk8C = 0;
    switch (self->focus) {
    case 0:
        if (self->unk314 == 1) {
            recipe = NULL;
            /* show the cards of the new recipe, or an empty deck */
            if (CScrollList_GetCursorItem(self->list) != 0) {
                recipe = &self->recipes[CScrollList_GetCursorIndex(self->list)];
                CDeckView_SetDeck(self->deckView, recipe->cards, recipe->count, self->unk318, self->focusCard);
            } else {
                CDeckView_ClearDeck(self->deckView);
            }
            CDeckView_MoveButton(self->deckView, self->list->cursor, recipe);
        }
        list = self->list;
        /* scroll bar */
        CDeckView_SetScrollRate(self->deckView, CScrollList_GetCursorIndex(list), list->count);
        break;
    case 1:
        if (self->unk314 == 1) {
            /* cardCursorX is the chosen card, cardCursorY the card before the move; both count through the whole deck */
            deckRecipe = &((DeckRecipe *)self->recipes)[CScrollList_GetCursorIndex(self->list)];
            deck = &deckRecipe->deck;
            /* outside the deck: take the move back */
            if ((s8)self->cardCursorX >= deckRecipe->deck.count) {
                self->cardCursorX = self->cardCursorY;
            } else if ((s8)self->cardCursorX < 0) {
                self->cardCursorX = self->cardCursorY;
            }
            CDeckView_SetCursorCard(self->deckView, self->cardCursorX, deck->cards[(s8)self->cardCursorX]);
        }
        break;
    case 2:
        self->unk8C = 2;
        return 0;
    }
    self->unk314 = 0;
    return 1;
}
