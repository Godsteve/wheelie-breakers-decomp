/* game/menu/tune_dekki_recipe_write_main__800DA63C.c: CDekkiRecipeWriteMain_WaitLoad. Belongs to game/menu/tune_dekki_recipe_write_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800DA63C size 0x1C0 proven: vtable slot +08 of RTTI class CDekkiRecipeWriteMain */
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

typedef struct SaveSlot {
    /* 0x000 */ u8 unk0[0x106];
    /* 0x106 */ s16 cardStock[126];
    /* 0x202 */ u8 unk202[0x162];
    /* 0x364 */ Deck deck;
    /* 0x39E */ u8 unk39E[2];
    /* 0x3A0 */ u32 ownedDecks; /* one bit per ready-made deck */
    /* 0x3A4 */ u8 unk3A4[4];
    /* 0x3A8 */ DeckRecipe recipes[10];
    /* 0x86C */ u8 unk86C[0x150];
    /* 0x9BC */ u32 newDecks;
    /* 0x9C0 */ u8 unk9C0[0x34];
    /* 0x9F4 */ u8 recipeNamed[10];
} SaveSlot;
void *operator_new(u32 size, s32 heap);
void *MenuDialogYesNo_ctor(void *self);
void MenuDialogYesNo_Load(void *self, void *menuData);
void MenuDialogYesNo_Start(void *self);
void *MenuDialogOk_ctor(void *self);
void MenuDialogOk_Load(void *self, void *menuData);
void MenuDialogOk_Start(void *self);
typedef struct RecipeWriteMain {
    /* 0x00 */ void **vtable;
    /* 0x04 */ u8 done;
    /* 0x05 */ u8 nextState;
    /* 0x06 */ u8 saving;
    /* 0x07 */ u8 closing;
    /* 0x08 */ CDekkiRecipeList *recipeList;
    /* 0x0C */ void *confirmDialog;
    /* 0x10 */ void *messageDialog;
    /* 0x14 */ void *saveTask;
    /* 0x18 */ s32 dialogCursor;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ struct KeyboardWindow *keyboard;
    /* 0x28 */ const char *titles[2];
    /* 0x30 */ const char *helpTexts[2];
} RecipeWriteMain;

typedef struct KeyboardWindow {
    /* 0x0000 */ u8 unk0[0x14D0];
    /* 0x14D0 */ s32 finished;
    /* 0x14D4 */ char text[0x84];
    /* 0x1558 */ u8 messageOpen;
    /* 0x1559 */ u8 confirmOpen;
    /* 0x155A */ u8 unk155A[0x5E];
} KeyboardWindow; /* size 0x15B8 */

extern void *gMenuData;
extern void *gTextData;
extern void *gGameData;
SaveSlot *GameData_GetActiveSlot(void *self);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
s32 CDekkiRecipeList_Create(CDekkiRecipeList *self);
void CDekkiRecipeList_SetListMode(CDekkiRecipeList *self, s32 mode);
void CDekkiRecipeList_SetDestinyCard(CDekkiRecipeList *self, s16 cardId);
KeyboardWindow *CKeyboardWindow_ctor(KeyboardWindow *self);
void CKeyboardWindow_Create(KeyboardWindow *self, void *menuData);
void CKeyboardWindow_Reset(KeyboardWindow *self);
void CDekkiRecipeWriteMain_SetState(RecipeWriteMain *self, s32 state);

/* Builds the "save recipe" screen: recipe list with "Create new file" on empty places, yes/no dialog, message
 * window, keyboard for the name, and texts. Returns 1 when ready. */
s32 CDekkiRecipeWriteMain_WaitLoad(RecipeWriteMain *self) {
    void *dialog;
    void *message;
    KeyboardWindow *keyboard;
    s32 i;

    if (!CDekkiRecipeList_Create(self->recipeList)) {
        return 0;
    }
    /* already built */
    if (self->confirmDialog != NULL) {
        return 1;
    }
    /* mode 1: empty places can be chosen */
    CDekkiRecipeList_SetListMode(self->recipeList, 1);
    dialog = operator_new(0x134, 1);
    if (dialog != NULL) {
        dialog = MenuDialogYesNo_ctor(dialog);
    }
    self->confirmDialog = dialog;
    MenuDialogYesNo_Load(self->confirmDialog, gMenuData);
    MenuDialogYesNo_Start(self->confirmDialog);
    message = operator_new(0xEC, 1);
    if (message != NULL) {
        message = MenuDialogOk_ctor(message);
    }
    self->messageDialog = message;
    MenuDialogOk_Load(self->messageDialog, gMenuData);
    MenuDialogOk_Start(self->messageDialog);
    /* keyboard to type the recipe name */
    keyboard = operator_new(sizeof(KeyboardWindow), 1);
    if (keyboard != NULL) {
        keyboard = CKeyboardWindow_ctor(keyboard);
    }
    self->keyboard = keyboard;
    CKeyboardWindow_Create(self->keyboard, gMenuData);
    CKeyboardWindow_Reset(self->keyboard);
    self->keyboard->messageOpen = 0;
    self->keyboard->finished = 0;
    /* titles and help lines for list and keyboard */
    self->titles[0] = TextData_GetText(gTextData, 0x11, 1, 0x630);
    self->titles[1] = TextData_GetText(gTextData, 0x11, 0, 0x63C);
    {
        s32 files[2] = {0x11, 0x11};
        s32 groups[2] = {0, 0};
        s32 indices[2] = {0x632, 0x642};

        for (i = 0; i < 2; i++) {
            self->helpTexts[i] = TextData_GetText(gTextData, files[i], groups[i], indices[i]);
        }
    }
    CDekkiRecipeList_SetDestinyCard(self->recipeList, GameData_GetActiveSlot(gGameData)->deck.destinyCard);
    CDekkiRecipeWriteMain_SetState(self, 0);
    return 1;
}
