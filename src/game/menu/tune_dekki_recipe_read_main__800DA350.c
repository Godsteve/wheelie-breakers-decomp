/* game/menu/tune_dekki_recipe_read_main__800DA350.c: CDekkiRecipeReadMain_SetState. Belongs to game/menu/tune_dekki_recipe_read_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800DA350 size 0x188 proven: state +134, dialog texts; applies the recipe */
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

typedef struct RecipeReadMain {
    /* 0x000 */ void **vtable;
    /* 0x004 */ u8 done;
    /* 0x005 */ u8 unk5;
    /* 0x006 */ u8 busy;
    /* 0x008 */ CDekkiRecipeList *recipeList;
    /* 0x00C */ void *confirmDialog;
    /* 0x010 */ void *messageDialog;
    /* 0x014 */ CCardSet *cardSet;
    /* 0x018 */ s32 dialogCursor;
    /* 0x01C */ const char *title;
    /* 0x020 */ const char *helpText;
    /* 0x024 */ const char *confirmFormat;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ const char *loadedText;
    /* 0x030 */ const char *emptyText;
    /* 0x034 */ char message[0x100];
    /* 0x134 */ s32 state;
} RecipeReadMain;

typedef struct GameDataDirty {
    /* 0x0000 */ u8 unk0[0x7B35];
    /* 0x7B35 */ u8 modified;
} GameDataDirty;

extern GameDataDirty *gGameData;
extern void *gMenuData;
void *memset(void *dst, s32 value, u32 size);
int sprintf(char *dst, const char *format, ...);
void MenuData_SetTitle(void *self, const char *title);
void MenuData_SetHelpVisible(void *self, s32 visible);
void MenuData_SetHelpText(void *self, const char *text);
const char *CDekkiRecipeList_GetCursorName(CDekkiRecipeList *self);
DeckRecipe *CDekkiRecipeList_GetCursorRecipe(CDekkiRecipeList *self);
void MenuDialogYesNo_SetMessage(void *self, const char *message);
void MenuDialogYesNo_SetCursor(void *self, s32 cursor);
void MenuDialogOk_SetMessage(void *self, const char *message);
void CCardSet_AddCardToDeck(CCardSet *self, u32 cardId);

/* Changes the state of the "load recipe" screen and prepares it: 0 recipe list, 1 yes/no question, 2 load the
 * recipe and say so, 3 message that the recipe cannot be loaded. */
void CDekkiRecipeReadMain_SetState(RecipeReadMain *self, s32 state) {
    Deck *deck;
    s32 i;

    self->state = state;
    self->done = 0;
    self->busy = 0;
    switch (state) {
    case 0:
        self->dialogCursor = 0;
        /* list: title, help line and highlighted button */
        MenuData_SetTitle(gMenuData, self->title);
        MenuData_SetHelpVisible(gMenuData, 1);
        MenuData_SetHelpText(gMenuData, self->helpText);
        CDekkiRecipeList_RefreshButton(self->recipeList);
        break;
    case 1:
        memset(self->message, 0, sizeof(self->message));
        /* question with the name of the recipe */
        sprintf(self->message, self->confirmFormat, CDekkiRecipeList_GetCursorName(self->recipeList));
        MenuDialogYesNo_SetMessage(self->confirmDialog, self->message);
        self->dialogCursor = 0;
        MenuDialogYesNo_SetCursor(self->confirmDialog, 0);
        break;
    case 2:
        MenuDialogOk_SetMessage(self->messageDialog, self->loadedText);
        MenuDialogOk_SetButtonState(self->messageDialog, 0, 0);
        /* put the old deck back in the trunk, then add the cards of the recipe one by one */
        CCardSet_ClearDeck(self->cardSet);
        deck = &CDekkiRecipeList_GetCursorRecipe(self->recipeList)->deck;
        for (i = 0; i < deck->count; i++) {
            /* valid card ids are 0 to 125 */
            if ((u32)deck->cards[i] < 126) {
                CCardSet_AddCardToDeck(self->cardSet, deck->cards[i]);
            }
        }
        gGameData->modified = 1;
        break;
    case 3:
        MenuDialogOk_SetMessage(self->messageDialog, self->emptyText);
        MenuDialogOk_SetButtonState(self->messageDialog, 0, 0);
        break;
    }
}
