/* game/menu/tune_dekki_recipe_list__800D65E4.c: CDekkiRecipeList_Draw. Belongs to game/menu/tune_dekki_recipe_list.c, kept apart because its declarations differ from its neighbours'. */
/* 800D65E4 size 0xF0 proven: deck view plus row texts */
#include "wb/menu.h"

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

void CDeckView_Draw(void *self);
void CDeckView_DrawButtonText(void *self, u8 button, const char *text, s32 isMarked);
s32 CScrollList_NextVisible(CScrollList *self);

/* Draws the deck view and the names on the visible recipe buttons, with a NEW mark where the recipe is new.
 * Empty places get the text of the list mode. */
void CDekkiRecipeList_Draw(RecipeList *self) {
    CScrollList *list;
    s32 line;
    s32 item;

    CDeckView_Draw(self->deckView);
    list = self->list;
    /* read the visible items from the top row on */
    list->iter = list->top;
    list->unk4 = 0;
    for (line = 0; (item = CScrollList_NextVisible(self->list)) != -1; line++) {
        /* place with a recipe: its name and NEW flag */
        if (item != 0) {
            s32 index = self->list->top + (s16)line;
            u8 *used = self->unk31C;

            CDeckView_DrawButtonText(self->deckView, line, self->recipes[index].name, used == NULL ? 0 : used[index]);
        } else if (item == 0) {
            /* empty place: "Create new file" or "No data found." */
            if (self->listMode == 1) {
                CDeckView_DrawButtonText(self->deckView, line, self->unkB0, 0);
            } else {
                CDeckView_DrawButtonText(self->deckView, line, self->unkB4, 0);
            }
        }
    }
}
