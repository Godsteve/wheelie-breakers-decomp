/* game/menu/tune_dekki_recipe_name_cng_main__8010FD94.c: CDekkiRecipeNameCngMain_SetState. Belongs to game/menu/tune_dekki_recipe_name_cng_main.c, kept apart because its declarations differ from its neighbours'. */
/* 8010FD94 size 0x19C proven: 0 list, 1 keyboard with max 10 letters, 2 end */
#include "wb/menu.h"

#pragma cplusplus on
extern "C" {
typedef struct RecipeNameMain {
    void *vtable;
    u8 done;                    /* 0x04 */
    u8 nextState;
    u8 closing;                 /* 0x06 waits for the end of the decide animation */
    CDekkiRecipeList *recipeList; /* 0x08 */
    void *messageDialog;
    s32 unk10;
    s32 state;                  /* 0x14 0 list, 1 keyboard, 2 message */
    const char *title;          /* 0x18 */
    const char *helpTexts[2];   /* 0x1C list, keyboard */
    const char *messageFormat;  /* 0x24 */
    char message[0x80];         /* 0x28 */
    CKeyboardWindow *keyboard;  /* 0xA8 */
    s32 keyResult;              /* 0xAC */
    s32 recipeSlots[10];        /* 0xB0 place in the save data of every shown recipe */
} RecipeNameMain;

typedef struct DeckRecipe {
    char name[0x40];
    s16 cards[26];              /* 0x40 */
    s16 cardCount;              /* 0x74 */
    s16 unk76;
    s16 unk78;
} DeckRecipe;                   /* size 0x7A */

typedef struct DeckRecipeList {
    DeckRecipe recipe[10];
} DeckRecipeList;

typedef struct SaveSlotRecipes {
    u8 unk0[0x106];
    u8 unk106[0x294];
    s16 focusCard;              /* 0x39A */
    u8 unk39C[0xC];
    DeckRecipeList recipes;     /* 0x3A8 */
} SaveSlotRecipes;

typedef struct GameDataPad {
    u8 unk0[0x7B35];
    u8 modified;                /* 0x7B35 */
    u8 player;
    s32 pad;                    /* 0x7B38 */
} GameDataPad;

extern GameDataPad *gGameData;
extern void *g_padManager;
extern void *gSoundManager;
extern void *gMenuData;
extern void *gTextData;
extern const f32 lbl_803B2FA8;  /* 1.0f, default volume */
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
void SoundManager_Play(void *self, u32 soundId, void *owner, s32 a, s32 b, f32 volume, f32 pitch);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetTitle(void *self, const char *text);
void MenuData_SetHelpText(void *self, const char *text);
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);
int sprintf(char *buffer, const char *format, ...);
void *operator_new(u32 size, s32 heap);
void CDekkiRecipeList_PlayDecide(CDekkiRecipeList *self);
s32 CDekkiRecipeList_IsDecideEnd(CDekkiRecipeList *self);
s32 CDekkiRecipeList_IsCursorEmpty(CDekkiRecipeList *self);
s32 CDekkiRecipeList_Update(CDekkiRecipeList *self);
void CDekkiRecipeList_Down(CDekkiRecipeList *self);
void CDekkiRecipeList_Up(CDekkiRecipeList *self);
void CDekkiRecipeList_RefreshButton(CDekkiRecipeList *self);
s32 CDekkiRecipeList_GetCursorIndex(CDekkiRecipeList *self);
const char *CDekkiRecipeList_GetCursorName(CDekkiRecipeList *self);
DeckRecipe *CDekkiRecipeList_GetCursorRecipe(CDekkiRecipeList *self);
s32 CDekkiRecipeList_Create(CDekkiRecipeList *self);
void CDekkiRecipeList_SetRecipes(CDekkiRecipeList *self, DeckRecipe *recipes, s32 count, void *slotData, u8 *b);
void CDekkiRecipeList_SetDestinyCard(CDekkiRecipeList *self, s16 card);
CKeyboardWindow *CKeyboardWindow_ctor(CKeyboardWindow *self);
void CKeyboardWindow_Create(CKeyboardWindow *self, void *menuData);
s32 CKeyboardWindow_OnKey(CKeyboardWindow *self, s32 key);
s32 CKeyboardWindow_UpdateDialog(CKeyboardWindow *self);
void CKeyboardWindow_Reset(CKeyboardWindow *self);
void CKeyboardWindow_SetMaxLength(CKeyboardWindow *self, s32 length);
void CKeyboardWindow_SetText(CKeyboardWindow *self, const char *text);
void CKeyboardWindow_SetHelp(CKeyboardWindow *self, const char *text);
void CCardInfoWindow_CreateInstance(void);
void *MenuDialogOk_ctor(void *self);
void MenuDialogOk_Load(void *self, void *menuData);
void MenuDialogOk_Start(void *self);
s32 MenuDialogOk_IsButtonAnimEnd(void *self, s32 button);
void MenuDialogOk_SetButtonState(void *self, s32 button, s32 state);
void MenuDialogOk_SetMessage(void *self, const char *message);
SaveSlotRecipes *GameData_GetActiveSlot(void *self);
void CDekkiRecipeNameCngMain_SetState(RecipeNameMain *self, s32 state);

/* Changes the state of the rename screen: 0 recipe list, 1 keyboard, 2 save the new name and show a message.
 * Sets the titles, help texts and windows for the new state. */
void CDekkiRecipeNameCngMain_SetState(RecipeNameMain *self, s32 state) {
    self->done = 0;
    self->closing = 0;
    switch (state) {
    case 0: {
        void *menuData = gMenuData;

        MenuData_SetTitle(menuData, TextData_GetText(gTextData, 17, 0, 1306));
        MenuData_SetHelpText(gMenuData, self->helpTexts[0]);
        /* list: normal button again */
        CDekkiRecipeList_RefreshButton(self->recipeList);
        break;
    }
    case 1:
        /* keyboard is already open */
        if (self->state == state) {
            return;
        }
        MenuData_SetTitle(gMenuData, self->title);
        self->keyResult = 0;
        CKeyboardWindow_Reset(self->keyboard);
        self->keyboard->unk1558 = 0;
        /* up to 10 characters; starts with the old name */
        CKeyboardWindow_SetMaxLength(self->keyboard, 10);
        CKeyboardWindow_SetText(self->keyboard, CDekkiRecipeList_GetCursorName(self->recipeList));
        CKeyboardWindow_SetHelp(self->keyboard, self->helpTexts[1]);
        break;
    case 2: {
        SaveSlotRecipes *slot = GameData_GetActiveSlot(gGameData);
        s32 cursor = CDekkiRecipeList_GetCursorIndex(self->recipeList);
        DeckRecipe *recipe = CDekkiRecipeList_GetCursorRecipe(self->recipeList);

        /* write the name into the list and into the save file, at the real place of the recipe */
        memcpy(recipe->name, self->keyboard->text, sizeof(recipe->name));
        memcpy(&slot->recipes.recipe[self->recipeSlots[cursor]], recipe, sizeof(DeckRecipe));
        gGameData->modified = 1;
        memset(self->message, 0, sizeof(self->message));
        /* message with the new name; the last argument (the size) is not used by the text */
        sprintf(self->message, self->messageFormat, recipe->name, sizeof(self->message));
        MenuDialogOk_SetMessage(self->messageDialog, self->message);
        MenuDialogOk_SetButtonState(self->messageDialog, 0, 0);
        break;
    }
    case 3:
        break;
    }
    self->state = state;
}
}
#pragma cplusplus reset
