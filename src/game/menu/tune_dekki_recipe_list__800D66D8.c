/* game/menu/tune_dekki_recipe_list__800D66D8.c: CDekkiRecipeList_SetFocusImpl. Belongs to game/menu/tune_dekki_recipe_list.c, kept apart because its declarations differ from its neighbours'. */
/* 800D66D8 size 0xC0 tested: 0 list, 1 card grid, resets card cursor | live: called 1: cursor goes into the deck with card details, 0: back to the list */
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

void CDeckView_SetCursorCard(void *self, u8 cursor, u8 card);

/* Moves the focus between the recipe list (0) and the cards of the deck (1) and sets the card cursor to the
 * first card. */
void CDekkiRecipeList_SetFocusImpl(RecipeList *self, u8 focus) {
    DeckRecipe *recipe;

    if (self->focus == focus) {
        return;
    }
    self->cardCursorX = 0;
    self->cardCursorY = 0;
    self->focus = focus;
    switch (focus) {
    /* byte 0x33B8 of the deck view: 1 = card cursor is shown */
    case 0:
        *((u8 *)self->deckView + 0x33B8) = 0;
        break;
    case 1:
        /* only for a place that holds a recipe */
        if (CScrollList_GetCursorItem(self->list) == 1) {
            recipe = &((DeckRecipe *)self->recipes)[CScrollList_GetCursorIndex(self->list)];
            CDeckView_SetCursorCard(self->deckView, self->cardCursorX, recipe->deck.cards[(s8)self->cardCursorX]);
            *((u8 *)self->deckView + 0x33B8) = 1;
        }
        break;
    case 2:
        break;
    }
}
