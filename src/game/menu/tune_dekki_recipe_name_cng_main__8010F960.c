/* game/menu/tune_dekki_recipe_name_cng_main__8010F960.c: CDekkiRecipeNameCngMain_Exec. Belongs to game/menu/tune_dekki_recipe_name_cng_main.c, kept apart because its declarations differ from its neighbours'. */
/* 8010F960 size 0x434 proven: vtable slot +0c of RTTI class CDekkiRecipeNameCngMain */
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

/* Runs one frame of the rename screen. States: 0 choose a recipe, 1 type the new name, 2 message that the name
 * was changed. Returns 0 when the player leaves the screen, otherwise 1. */
s32 CDekkiRecipeNameCngMain_Exec(RecipeNameMain *self) {
    void *padManager;

    /* a button animation is running: change to the next state when it has ended */
    if (self->closing == 1) {
        switch (self->state) {
        case 0:
            if (CDekkiRecipeList_IsDecideEnd(self->recipeList) != 0) {
                CDekkiRecipeNameCngMain_SetState(self, self->nextState);
            }
            break;
        case 1:
            CKeyboardWindow_UpdateDialog(self->keyboard);
            if (!self->keyboard->confirmOpen) {
                CDekkiRecipeNameCngMain_SetState(self, self->nextState);
            }
            break;
        case 2:
            if (MenuDialogOk_IsButtonAnimEnd(self->messageDialog, 0) != 0) {
                CDekkiRecipeNameCngMain_SetState(self, self->nextState);
            }
            break;
        }
        return 1;
    }
    padManager = g_padManager;
    switch (self->state) {
    case 0:
        /* state 0: 4 down, 8 up in the list */
        if (Pad_IsRepeat(padManager, gGameData->pad, 4) != 0) {
            CDekkiRecipeList_Down(self->recipeList);
        } else if (Pad_IsRepeat(padManager, gGameData->pad, 8) != 0) {
            CDekkiRecipeList_Up(self->recipeList);
        } else if (Pad_IsTrig(padManager, gGameData->pad, 0x800) != 0) {
            void *soundManager = gSoundManager;

            /* A: open the keyboard, but not for an empty line */
            if (CDekkiRecipeList_IsCursorEmpty(self->recipeList) == 0) {
                SoundManager_Play(soundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
                CDekkiRecipeList_PlayDecide(self->recipeList);
                self->done = 0;
                self->nextState = 1;
                self->closing = 1;
            }
        /* B: leave the screen */
        } else if (Pad_IsTrig(padManager, gGameData->pad, 0x400) != 0) {
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            return 0;
        }
        CDekkiRecipeList_Update(self->recipeList);
        break;
    case 1:
        /* state 1: pass the direction keys to the keyboard */
        if (Pad_IsRepeat(padManager, gGameData->pad, 8) != 0) {
            self->keyResult = CKeyboardWindow_OnKey(self->keyboard, 8);
        } else if (Pad_IsRepeat(padManager, gGameData->pad, 4) != 0) {
            self->keyResult = CKeyboardWindow_OnKey(self->keyboard, 4);
        } else if (Pad_IsRepeat(padManager, gGameData->pad, 1) != 0) {
            self->keyResult = CKeyboardWindow_OnKey(self->keyboard, 1);
        } else if (Pad_IsRepeat(padManager, gGameData->pad, 2) != 0) {
            self->keyResult = CKeyboardWindow_OnKey(self->keyboard, 2);
        } else if (Pad_IsTrig(padManager, gGameData->pad, 0x800) != 0) {
            /* A: if the confirm window was open, the result -1 goes on to saving, any other result back to typing */
            u8 confirmOpen = self->keyboard->confirmOpen;

            self->keyResult = CKeyboardWindow_OnKey(self->keyboard, 0x800);
            if (confirmOpen) {
                if (self->keyResult == -1) {
                    CDekkiRecipeList_PlayDecide(self->recipeList);
                    self->done = 0;
                    self->nextState = 2;
                    self->closing = 1;
                } else {
                    CDekkiRecipeList_PlayDecide(self->recipeList);
                    self->done = 0;
                    self->nextState = 1;
                    self->closing = 1;
                }
            }
        } else if (Pad_IsTrig(padManager, gGameData->pad, 0x400) != 0) {
            /* B: back to the list; while a window is open the keyboard handles the key itself */
            if (!self->keyboard->confirmOpen && !self->keyboard->messageOpen) {
                SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
                CDekkiRecipeNameCngMain_SetState(self, 0);
            } else {
                CKeyboardWindow_OnKey(self->keyboard, 0x400);
            }
        }
        break;
    case 2:
        if (Pad_IsTrig(padManager, gGameData->pad, 0x800) != 0) {
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            /* state 2: A closes the message and goes back to the list */
            MenuDialogOk_SetButtonState(self->messageDialog, 0, 2);
            CDekkiRecipeList_PlayDecide(self->recipeList);
            self->done = 0;
            self->nextState = 0;
            self->closing = 1;
        }
        break;
    }
    return 1;
}
}
#pragma cplusplus reset
