/* game/menu/tune_dekki_recipe_write_main__800DAEF4.c: CDekkiRecipeWriteMain_SetState. Belongs to game/menu/tune_dekki_recipe_write_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800DAEF4 size 0x2B4 tested: list, keyboard, confirm, save states | live: off: "a" on a recipe plays the button but no keyboard appears; on: args 1,3,0,2 gave keyboard, save with message, list, overwrite question */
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
    /* 0x38 */ char message[0x80];
} RecipeWriteMain;

typedef struct KeyboardWindow {
    /* 0x0000 */ u8 unk0[0x14D0];
    /* 0x14D0 */ s32 finished;
    /* 0x14D4 */ char text[0x84];
    /* 0x1558 */ u8 messageOpen;
    /* 0x1559 */ u8 confirmOpen;
} KeyboardWindow;

typedef struct SaveData {
    /* 0x000 */ u8 unk0[0x360];
    /* 0x360 */ Deck deck;
    /* 0x39A */ u8 unk39A[0xA];
    /* 0x3A4 */ DeckRecipe recipes[10];
} SaveData;

typedef struct SaveSlot {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ SaveData data;
    /* 0x86C */ u8 unk86C[0x188];
    /* 0x9F4 */ u8 recipeNamed[30];
} SaveSlot;

typedef struct GameDataSave {
    /* 0x0000 */ u8 unk0[0x7B35];
    /* 0x7B35 */ u8 modified;
} GameDataSave;

extern GameDataSave *gGameData;
extern void *gMenuData;
extern void *gTextData;
SaveSlot *GameData_GetActiveSlot(void *self);
char *TextData_GetText(void *self, s32 group, s32 kind, s32 id);
char *CDekkiRecipeList_GetCursorName(CDekkiRecipeList *self);
s32 CDekkiRecipeList_GetCursorIndex(CDekkiRecipeList *self);
void CDekkiRecipeList_RefreshButton(CDekkiRecipeList *self);
void CDekkiRecipeList_UpdateRecipe(CDekkiRecipeList *self, u8 index, DeckRecipe *recipe);
void CKeyboardWindow_Reset(KeyboardWindow *self);
void CKeyboardWindow_SetMaxLength(KeyboardWindow *self, s32 length);
void CKeyboardWindow_SetText(KeyboardWindow *self, char *text);
void MenuData_SetTitle(void *self, const char *title);
void MenuData_SetHelpVisible(void *self, s32 visible);
void MenuData_SetHelpText(void *self, const char *text);
void MenuDialogYesNo_SetCursor(void *self, s32 cursor);
void MenuDialogYesNo_SetMessage(void *self, char *message);
void MenuDialogOk_SetMessage(void *self, char *message);
void MenuDialogOk_SetButtonState(void *self, s32 button, s32 state);
void *operator_new(u32 size, s32 heap);
void *CSaveLoadTask_ctor(void *memory, s32 mode);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
int sprintf(char *dst, const char *format, ...);

/* Changes the state of the "save recipe" screen and prepares it: 0 recipe list, 1 keyboard, 2 question before
 * replacing, 3 store the current deck as a recipe and start the save task. */
void CDekkiRecipeWriteMain_SetState(RecipeWriteMain *self, s32 state) {
    self->done = 0;
    self->closing = 0;
    switch (state) {
    case 0:
        /* list: title and help line */
        MenuData_SetTitle(gMenuData, self->titles[0]);
        MenuData_SetHelpVisible(gMenuData, 1);
        MenuData_SetHelpText(gMenuData, self->helpTexts[0]);
        CDekkiRecipeList_RefreshButton(self->recipeList);
        break;
    case 1:
        /* keyboard already open: keep the typed text */
        if (self->state == state) {
            return;
        }
        MenuData_SetTitle(gMenuData, self->titles[1]);
        CKeyboardWindow_Reset(self->keyboard);
        self->keyboard->messageOpen = 0;
        self->keyboard->finished = 0;
        /* a recipe name has at most 10 letters; start with the old name if there is one */
        CKeyboardWindow_SetMaxLength(self->keyboard, 10);
        if (CDekkiRecipeList_GetCursorName(self->recipeList) != NULL) {
            CKeyboardWindow_SetText(self->keyboard, CDekkiRecipeList_GetCursorName(self->recipeList));
        }
        MenuData_SetHelpText(gMenuData, self->helpTexts[1]);
        break;
    case 2: {
        char *name;
        void *textData;

        /* question with the name of the old recipe */
        self->dialogCursor = 0;
        MenuDialogYesNo_SetCursor(self->confirmDialog, 0);
        memset(self->message, 0, sizeof(self->message));
        textData = gTextData;
        name = CDekkiRecipeList_GetCursorName(self->recipeList);
        sprintf(self->message, TextData_GetText(textData, 0x11, 0, 0x633), name);
        MenuDialogYesNo_SetMessage(self->confirmDialog, self->message);
        break;
    }
    case 3: {
        SaveSlot *slot = GameData_GetActiveSlot(gGameData);
        SaveData *data = &slot->data;
        DeckRecipe recipe;
        DeckRecipe *saved;
        void *task;

        /* build the recipe from the name and the current deck */
        memset(&recipe, 0, sizeof(recipe));
        /* coming from the keyboard: new name, and the recipe gets a NEW mark */
        if (self->state == 1) {
            memcpy(recipe.name, self->keyboard->text, sizeof(recipe.name));
            memcpy(&recipe.deck, &data->deck, sizeof(recipe.deck));
            slot->recipeNamed[CDekkiRecipeList_GetCursorIndex(self->recipeList)] = 1;
        } else {
            memcpy(recipe.name, CDekkiRecipeList_GetCursorName(self->recipeList), sizeof(recipe.name));
            memcpy(&recipe.deck, &data->deck, sizeof(recipe.deck));
        }
        /* store it in the save slot and in the shown list */
        memcpy(&data->recipes[CDekkiRecipeList_GetCursorIndex(self->recipeList)], &recipe, sizeof(recipe));
        gGameData->modified = 1;
        CDekkiRecipeList_UpdateRecipe(self->recipeList, CDekkiRecipeList_GetCursorIndex(self->recipeList),
            &data->recipes[CDekkiRecipeList_GetCursorIndex(self->recipeList)]);
        MenuDialogOk_SetMessage(self->messageDialog, TextData_GetText(gTextData, 0x11, 0, 0x5F1));
        MenuDialogOk_SetButtonState(self->messageDialog, 0, 0);
        self->saving = state;
        /* write the save file; the message is shown when this task has ended */
        task = operator_new(0x34, 0);
        if (task != NULL) {
            task = CSaveLoadTask_ctor(task, 2);
        }
        self->saveTask = task;
        break;
    }
    case 4:
        break;
    }
    /* while saving, the state stays until the task has ended */
    if (self->saving == 0) {
        self->state = state;
    }
}
