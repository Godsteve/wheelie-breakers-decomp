/* game/menu/tune_dekki_recipe_name_cng_main__8010F45C.c: CDekkiRecipeNameCngMain_WaitLoad. Belongs to game/menu/tune_dekki_recipe_name_cng_main.c, kept apart because its declarations differ from its neighbours'. */
/* 8010F45C size 0x504 proven: vtable slot +08 of RTTI class CDekkiRecipeNameCngMain */
#include "wb/menu.h"

#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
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

enum { RECIPE_CARD_COUNT = 26 };

typedef struct DeckRecipe {
    char name[0x40];
    s16 values[29];             /* 0x40 id, 25 cards, card count, two unknown */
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
s16 CDekkiRecipeList_GetCursorIndex(CDekkiRecipeList *self);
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

/* Waits for the recipe list, then builds the rest of the rename screen: keyboard, message window and texts, and
 * fills the list with all recipes that contain cards. Returns 0 while loading, 1 when the screen is ready. */
s32 CDekkiRecipeNameCngMain_WaitLoad(RecipeNameMain *self) {
    if (!CDekkiRecipeList_Create(self->recipeList)) {
        return 0;
    }
    /* already built */
    if (self->messageDialog != NULL) {
        return 1;
    }
    CCardInfoWindow_CreateInstance();
    /* title, message for a finished rename, and two help texts */
    self->title = TextData_GetText(gTextData, 17, 0, 1596);
    self->messageFormat = TextData_GetText(gTextData, 17, 0, 7939);

    s32 files[2] = {17, 17};
    s32 groups[2] = {0, 0};
    s32 indices[2] = {7905, 1602};
    for (s32 i = 0; i < 2; i++) {
        self->helpTexts[i] = TextData_GetText(gTextData, files[i], groups[i], indices[i]);
    }

    /* on-screen keyboard */
    CKeyboardWindow *keyboard = (CKeyboardWindow *)operator_new(0x15B8, 1);
    if (keyboard != NULL) {
        keyboard = CKeyboardWindow_ctor(keyboard);
    }
    self->keyboard = keyboard;
    CKeyboardWindow_Create(self->keyboard, gMenuData);
    CKeyboardWindow_Reset(self->keyboard);
    self->keyboard->unk1558 = 0;

    /* message window with an OK button */
    void *dialog = operator_new(0xEC, 1);
    if (dialog != NULL) {
        dialog = MenuDialogOk_ctor(dialog);
    }
    self->messageDialog = dialog;
    MenuDialogOk_Load(self->messageDialog, gMenuData);
    MenuDialogOk_Start(self->messageDialog);

    /* only the recipes that hold cards are shown */
    SaveSlotRecipes *slot = GameData_GetActiveSlot(gGameData);
    DeckRecipeList saved;
    DeckRecipe recipes[10];
    /* work on a copy of the ten recipes in the save file */
    memcpy(&saved, &slot->recipes, sizeof(DeckRecipeList));
    memset(self->recipeSlots, 0, sizeof(self->recipeSlots));
    s32 count = 0;
    DeckRecipe *recipe;
    for (s32 i = 0; i < 10; i++) {
        recipe = NULL;
        /* skip empty places, but remember the real place of each recipe */
        if (saved.recipe[i].values[RECIPE_CARD_COUNT] != 0) {
            recipe = &saved.recipe[i];
        }
        if (recipe != NULL) {
            recipes[count] = *recipe;
            self->recipeSlots[count] = i;
            count++;
        }
    }
    CDekkiRecipeList_SetRecipes(self->recipeList, recipes, count, slot->unk106, 0);
    slot = GameData_GetActiveSlot(gGameData);
    /* mark the Destiny Draw card and start with the list (state 0) */
    CDekkiRecipeList_SetDestinyCard(self->recipeList, slot->focusCard);
    CDekkiRecipeNameCngMain_SetState(self, 0);
    return 1;
}
}
#pragma cplusplus reset
