/* game/menu/tune_dekki_select_main_cpu__800F7420.c: CDekkiSelectMainCpu_Exec. Belongs to game/menu/tune_dekki_select_main_cpu.c, kept apart because its declarations differ from its neighbours'. */
/* 800F7420 size 0x308 proven: vtable slot +0c of RTTI class CDekkiSelectMainCpu */
#include "wb/menu.h"

typedef struct DeckRecipe {
    /* 0x00 */ u8 unk0[0x74];
    /* 0x74 */ s16 cardCount;
    /* 0x76 */ u8 unk76[4];
} DeckRecipe;

typedef struct PlayerProfile {
    /* 0x000 */ u8 unk0[0x102];
    /* 0x102 */ s16 cardStock[0x14D];
    /* 0x39C */ u32 ownedDecks;  /* one bit for each ready-made deck */
    /* 0x3A0 */ u8 unk3A0[4];
    /* 0x3A4 */ DeckRecipe recipes[10];
} PlayerProfile;

typedef struct RecipeList {
    /* 0x0 */ u8 focus;  /* 0: recipe names, 1: cards */
} RecipeList;

typedef struct DekkiSelectMainCpu {
    /* 0x00 */ void **vtable;
    /* 0x04 */ RecipeList *recipeList;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ const char *title;
    /* 0x10 */ const char *helpText;
    /* 0x14 */ u8 isDecided;
    /* 0x15 */ u8 unk15[3];
    /* 0x18 */ s32 state;        /* 0: list, 1: card window */
    /* 0x1C */ s32 recipeCount;  /* own recipes, shown before the ready-made decks */
    /* 0x20 */ s32 deckIds[18];
} DekkiSelectMainCpu;

RecipeList *CDekkiRecipeList_ctor(RecipeList *self, const char *title, void *recipes, s32 count, void *deck, u8 *newFlags);
s32 CDekkiRecipeList_Create(RecipeList *self);
void CDekkiRecipeList_SetRecipes(RecipeList *self, DeckRecipe *recipes, s32 count, s16 *cardStock, u8 *isNew);
void CDekkiRecipeList_UpdateRecipe(RecipeList *self, u8 index, DeckRecipe *recipe);
PlayerProfile *GameData_GetPlayerProfile(void *self, s32 player);
DeckRecipe *CardInfo_GetPlayerDeck(void *self, s32 deckNo);
extern void *gMenuData;
extern void *gFontMgr;
extern void *gTextData;
extern void *gCardInfo;
extern void *gGameData;
typedef struct PadManager PadManager;
s32 Pad_IsRepeat(PadManager *pads, s32 pad, s32 button);
s32 Pad_IsTrig(PadManager *pads, s32 pad, s32 button);
void CDekkiRecipeList_Down(RecipeList *self);
void CDekkiRecipeList_Up(RecipeList *self);
void CDekkiRecipeList_Left(RecipeList *self);
void CDekkiRecipeList_Right(RecipeList *self);
s32 CDekkiRecipeList_Update(RecipeList *self);
void CDekkiRecipeList_SetFocus(RecipeList *self, u8 focus);
s32 CDekkiRecipeList_GetCursorIndex(RecipeList *self);
s32 CDekkiRecipeList_GetCursorCard(RecipeList *self);
void GameData_SetPlayerDeck(void *self, s32 player, s32 deckIndex, s32 fromProfile);
void SoundManager_Play(void *self, u32 soundId, void *owner, s32 a, s32 b, f32 volume, f32 pitch);
void *CardInfo_GetCard(void *self, s32 cardId);
void CCardInfoWindow_Open(void *self, void *card, s32 mode, u8 isNew);
extern PadManager *g_padManager;
extern void *gSoundManager;
extern void *gCardInfoWindow;
extern const f32 lbl_803B2FA8; /* 1.0f, the default volume */

/* Runs one frame of the one player recipe select screen. Returns 1 while the screen stays open and 0 when it is
 * finished; isDecided then tells whether a deck was chosen (1) or the player went back (0). */
s32 CDekkiSelectMainCpu_Exec(DekkiSelectMainCpu *self) {
    PadManager *pads = g_padManager;

    switch (self->state) {
        /* state 0: the lists have control */
        case 0:
            switch (self->recipeList->focus) {
                case 0:
                    /* focus 0, list of recipes: 4 down, 8 up, 0x2000 (Z) goes to the cards */
                    if (Pad_IsRepeat(pads, 0, 4)) {
                        CDekkiRecipeList_Down(self->recipeList);
                    } else if (Pad_IsRepeat(pads, 0, 8)) {
                        CDekkiRecipeList_Up(self->recipeList);
                    } else if (Pad_IsRepeat(pads, 0, 0x2000)) {
                        CDekkiRecipeList_SetFocus(self->recipeList, 1);
                    } else if (Pad_IsTrig(pads, 0, 0x800)) {
                        /* A: own recipes come first in the list, ready-made decks after them */
                        s32 index = CDekkiRecipeList_GetCursorIndex(self->recipeList);
                        s32 deckIndex = index;
                        s32 isRecipe = 0;

                        if (index < self->recipeCount) {
                            isRecipe = 1;
                        }
                        if (index >= self->recipeCount) {
                            deckIndex = self->deckIds[index - self->recipeCount];
                        }
                        GameData_SetPlayerDeck(gGameData, 0, deckIndex, isRecipe);
                        self->isDecided = 1;
                        SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                        return 0;
                    /* B: go back without a choice */
                    } else if (Pad_IsRepeat(pads, 0, 0x400)) {
                        self->isDecided = 0;
                        SoundManager_Play(gSoundManager, 0x4F9, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                        return 0;
                    }
                    break;
                case 1:
                    if (Pad_IsRepeat(pads, 0, 4)) {
                        CDekkiRecipeList_Down(self->recipeList);
                    } else if (Pad_IsRepeat(pads, 0, 8)) {
                        CDekkiRecipeList_Up(self->recipeList);
                    /* focus 1, cards of the deck: left and right are used too */
                    } else if (Pad_IsRepeat(pads, 0, 1)) {
                        CDekkiRecipeList_Left(self->recipeList);
                    } else if (Pad_IsRepeat(pads, 0, 2)) {
                        CDekkiRecipeList_Right(self->recipeList);
                    } else if (Pad_IsTrig(pads, 0, 0x800)) {
                        /* A: open the details of the card at the cursor; Z goes back to the recipes */
                        u8 cardId = CDekkiRecipeList_GetCursorCard(self->recipeList);
                        void *window = gCardInfoWindow;

                        CCardInfoWindow_Open(window, CardInfo_GetCard(gCardInfo, cardId), 1, 0);
                        self->state = 1;
                    } else if (Pad_IsTrig(pads, 0, 0x2000)) {
                        CDekkiRecipeList_SetFocus(self->recipeList, 0);
                        SoundManager_Play(gSoundManager, 0x4F9, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                    }
                    break;
            }
            /* move the list; state 1 below only waits for A to leave the card details */
            CDekkiRecipeList_Update(self->recipeList);
            break;
        case 1:
            if (Pad_IsRepeat(pads, 0, 0x800)) {
                self->state = 0;
            }
            break;
    }
    return 1;
}
