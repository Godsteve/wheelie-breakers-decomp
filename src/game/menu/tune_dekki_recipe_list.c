/* game/menu/tune_dekki_recipe_list.c  0x800D5CEC-0x800D5DE8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *CDeckView_dtor(void *arg0, s32 arg1);
void *CDekkiRecipeList_dtor(CDekkiRecipeList *self, s32 arg1);
s32 CScrollList_dtor(CScrollList *self, s32 arg1);
void __dl__FPv(s32 arg0);
void operator_delete_array(s32 arg0);

/* 800D5CEC size 0x5C tested: 0x324 object: recipe list plus deck view | live: called on junk: pointers 0, destiny card -1 */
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

/* Constructor of the recipe list: clears its pointers and copies the given deck recipes. cardStock is the
 * number of owned copies for each card, isNew one flag for each recipe. The parameter title is not used. */
RecipeList *CDekkiRecipeList_ctor(RecipeList *self, const char *title, void *source, s32 count, s16 *cardStock, u8 *isNew) {
    self->recipes = NULL;
    self->deckView = NULL;
    /* -1 = no Destiny Draw card */
    self->focusCard = -1;
    self->unkB4 = NULL;
    self->unkB0 = NULL;
    CDekkiRecipeList_CopyRecipes(self, source, count, cardStock, isNew);
    return self;
}

/* 800D5D48 size 0xA0 tested: frees deck view, scroll list, recipe copies | live: off: object not taken apart */
void *CDekkiRecipeList_dtor(CDekkiRecipeList *self, s32 arg1) {
    CDeckRecipe *temp_r3_3;
    void *temp_r3;
    void *temp_r3_2;

    if (self != NULL) {
        temp_r3 = self->deckView;
        if (temp_r3 != NULL) {
            CDeckView_dtor(temp_r3, 1);
            self->deckView = NULL;
        }
        temp_r3_2 = self->list;
        if (temp_r3_2 != NULL) {
            CScrollList_dtor((CScrollList *) temp_r3_2, 1);
            self->list = NULL;
        }
        temp_r3_3 = self->recipes;
        if (temp_r3_3 != NULL) {
            operator_delete_array((s32) temp_r3_3);
            self->recipes = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
