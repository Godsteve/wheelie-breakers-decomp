/* game/menu/tune_dekki_select_main_cpu__800F70A8.c: CDekkiSelectMainCpu_WaitLoad. Belongs to game/menu/tune_dekki_select_main_cpu.c, kept apart because its declarations differ from its neighbours'. */
/* 800F70A8 size 0x378 proven: vtable slot +08 of RTTI class CDekkiSelectMainCpu */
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
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
s32 TextData_IsReady(void *self);
s32 CardInfo_Update(void *self);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void *operator_new(u32 size, s32 heap);
void CCardInfoWindow_CreateInstance(void);
void MenuData_SetTitle(void *self, const char *title);
void MenuData_SetHelpText(void *self, const char *text);

/* Waits for the files of the one player recipe select screen, then builds the recipe list. The list shows the
 * player's own recipes first and the owned ready-made decks after them. Returns 0 while loading, 1 when the
 * screen is ready. */
s32 CDekkiSelectMainCpu_WaitLoad(DekkiSelectMainCpu *self) {
    PlayerProfile *profile;
    s32 count;
    s32 ownCount;
    s32 recipeNo;
    s32 ownedNo;
    s32 ownedNo2;

    MenuData_Update(gMenuData);
    if (!MenuData_IsReady(gMenuData)) {
        return 0;
    }
    if (!FontMgr_IsFontLoaded(gFontMgr, 1)) {
        return 0;
    }
    if (!FontMgr_IsFontLoaded(gFontMgr, 2)) {
        return 0;
    }
    if (!TextData_IsReady(gTextData)) {
        return 0;
    }
    if ((u32)CardInfo_Update(gCardInfo) == 1) {
        return 0;
    }
    /* all files are here: make the recipe list once */
    if (self->recipeList == NULL) {
        RecipeList *list;

        self->title = TextData_GetText(gTextData, 15, 0, 1306);
        self->helpText = TextData_GetText(gTextData, 15, 0, 1307);
        list = operator_new(0x324, 1);
        if (list != NULL) {
            list = CDekkiRecipeList_ctor(list, self->title, NULL, 0, NULL, 0);
        }
        self->recipeList = list;
    }
    /* the list may need more frames for its own files */
    if (!CDekkiRecipeList_Create(self->recipeList)) {
        return 0;
    }
    /* count the recipes of player 0 that contain cards (10 places) */
    profile = GameData_GetPlayerProfile(gGameData, 0);
    count = 0;
    for (recipeNo = 0; recipeNo < 10; recipeNo++) {
        if (profile->recipes[recipeNo].cardCount > 0) {
            count++;
        }
    }
    self->recipeCount = count;
    ownCount = count;
    /* add the ready-made decks the player owns; remember their ids for the choice later */
    for (ownedNo = 0; ownedNo < 18; ownedNo++) {
        if (profile->ownedDecks & (1 << ownedNo)) {
            self->deckIds[count - ownCount] = ownedNo;
            count++;
        }
    }
    /* give the list the recipes, then fill in the ready-made decks behind them */
    CDekkiRecipeList_SetRecipes(self->recipeList, profile->recipes, count, profile->cardStock, NULL);
    for (ownedNo2 = 0; ownedNo2 < 18; ownedNo2++) {
        if (profile->ownedDecks & (1 << ownedNo2)) {
            CDekkiRecipeList_UpdateRecipe(self->recipeList, ownCount, CardInfo_GetPlayerDeck(gCardInfo, ownedNo2));
            ownCount++;
        }
    }
    /* window for card details, and the texts in the menu frame */
    CCardInfoWindow_CreateInstance();
    MenuData_SetTitle(gMenuData, self->title);
    MenuData_SetHelpText(gMenuData, self->helpText);
    self->isDecided = 0;
    self->state = 0;
    return 1;
}
