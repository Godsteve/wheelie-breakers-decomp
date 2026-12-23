/* game/menu/tune_dekki_recipe_list__800D5F18.c: CDekkiRecipeList_CopyRecipes. Belongs to game/menu/tune_dekki_recipe_list.c, kept apart because its declarations differ from its neighbours'. */
/* 800D5F18 size 0xF8 proven: copies n records of 0x7a bytes, sets used flags when count != 0 */
#include "wb/menu.h"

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

void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
void *operator_new_array(u32 size, s32 heap);
void __dl__FPv(void *ptr);

/* Copies count deck recipes from source into an own array and marks which of them hold cards. The old array is
 * freed first. */
void CDekkiRecipeList_CopyRecipes(RecipeList *self, DeckRecipe *source, s32 count, s16 *cardStock, u8 *isNew) {
    s32 i;

    self->unk318 = cardStock;
    self->unk31C = isNew;
    memset(self->used, 0, sizeof(self->used));
    self->listMode = 0;
    self->count = count;
    if (self->count != 0 && source != NULL) {
        /* free the old copies */
        if (self->recipes != NULL) {
            __dl__FPv(self->recipes);
            self->recipes = NULL;
        }
        self->recipes = operator_new_array(self->count * sizeof(DeckRecipe), 1);
        memset(self->recipes, 0, self->count * sizeof(DeckRecipe));
        for (i = 0; i < self->count; i++) {
            /* used[i] = 1 when the recipe has cards; these flags are the items of the scrolling list */
            if (source->deck.count != 0) {
                self->used[i] = 1;
            }
            memcpy(&self->recipes[i], source, sizeof(DeckRecipe));
            source++;
        }
    }
    self->cardCursorY = 0;
}
