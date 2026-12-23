/* game/menu/tune_dekki_recipe_read_main__800D9B5C.c: CDekkiRecipeReadMain_WaitLoad. Belongs to game/menu/tune_dekki_recipe_read_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800D9B5C size 0x2FC proven: vtable slot +08 of RTTI class CDekkiRecipeReadMain */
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
typedef struct RecipeReadMain {
    /* 0x000 */ void **vtable;
    /* 0x004 */ u8 done;
    /* 0x005 */ u8 nextState;
    /* 0x006 */ u8 closing;
    /* 0x008 */ CDekkiRecipeList *recipeList;
    /* 0x00C */ void *confirmDialog;
    /* 0x010 */ void *messageDialog;
    /* 0x014 */ CCardSet *cardSet;
    /* 0x018 */ s32 dialogCursor;
    /* 0x01C */ const char *title;
    /* 0x020 */ const char *helpText;
    /* 0x024 */ const char *confirmFormat;
    /* 0x028 */ const char *unk28;
    /* 0x02C */ const char *loadedText;
    /* 0x030 */ const char *invalidText;
    /* 0x034 */ char message[0x100];
    /* 0x134 */ s32 state;
    /* 0x138 */ s32 recipeIds[28]; /* 0-9 own recipe, from 18 on ready-made deck */
    /* 0x1A8 */ u8 recipeIsNew[28];
} RecipeReadMain;

void CDekkiRecipeReadMain_SetState(RecipeReadMain *self, s32 state);
extern void *gMenuData;
extern void *gTextData;
extern void *gGameData;
extern void *gCardInfo;
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
SaveSlot *GameData_GetActiveSlot(void *self);
DeckRecipe *CardInfo_GetPlayerDeck(void *self, s32 deckNo);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
s32 CDekkiRecipeList_Create(CDekkiRecipeList *self);
void CDekkiRecipeList_SetRecipes(CDekkiRecipeList *self, DeckRecipe *recipes, s32 count, s16 *cardStock, u8 *isNew);
void CDekkiRecipeList_SetDestinyCard(CDekkiRecipeList *self, s16 cardId);

/* Builds the "load recipe" screen: dialogs, texts and a list of the 10 own recipes and the 18 ready-made decks,
 * as far as the player has them. Returns 1 when ready. */
s32 CDekkiRecipeReadMain_WaitLoad(RecipeReadMain *self) {
    s32 i;
    s32 i6;
    SaveSlot *slot;
    DeckRecipe ownRecipes[10];
    DeckRecipe *decks[18];
    u32 mask;
    u8 deckIsNew[18];
    void *message;
    DeckRecipe recipes[28];
    void *dialog;
    s32 count;
    s32 deckCount;
    s32 deckNo;
    s32 id;
    s32 deckIds[18];
    DeckRecipe *recipe;
    u8 isNew;
    s32 i8;

    /* recipe list first, then dialogs only once */
    if (!CDekkiRecipeList_Create(self->recipeList)) {
        return 0;
    }
    if (self->confirmDialog != NULL) {
        return 1;
    }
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
    /* texts of the screen and of the messages */
    self->title = TextData_GetText(gTextData, 0x11, 0, 0x630);
    self->confirmFormat = TextData_GetText(gTextData, 0x11, 0, 0x639);
    self->helpText = TextData_GetText(gTextData, 0x11, 0, 0x638);
    self->unk28 = TextData_GetText(gTextData, 0x11, 0, 0x53F);
    self->loadedText = TextData_GetText(gTextData, 0x11, 0, 0x1F02);
    self->invalidText = TextData_GetText(gTextData, 0x11, 0, 0x1F14);
    slot = GameData_GetActiveSlot(gGameData);
    /* collect the ready-made decks that the player owns */
    memset(decks, 0, sizeof(decks));
    memset(deckIsNew, 0, sizeof(deckIsNew));
    memset(deckIds, 0, sizeof(deckIds));
    deckCount = 0;
    for (i6 = 0; i6 < 18; i6++) {
        mask = 1 << i6;

        if (slot->ownedDecks & mask) {
            decks[deckCount] = CardInfo_GetPlayerDeck(gCardInfo, i6);
            /* not looked at yet: gets a NEW mark */
            if (slot->newDecks & mask) {
                deckIsNew[deckCount] = 1;
            }
            deckIds[deckCount] = i6;
            deckCount++;
        }
    }
    /* put both groups in one list: own recipes first */
    memcpy(ownRecipes, slot->recipes, sizeof(ownRecipes));
    memset(recipes, 0, sizeof(recipes));
    count = 0;
    deckNo = 0;
    id = 0;
    for (i8 = 0; i8 < 28; i8++) {
        isNew = 0;
        recipe = NULL;
        if (i8 < 10) {
            /* empty places are left out */
            if (ownRecipes[i8].deck.count != 0) {
                recipe = &ownRecipes[i8];
                isNew = slot->recipeNamed[i8];
                id = i8;
            }
        } else {
            if (deckNo < deckCount) {
                recipe = decks[deckNo];
                isNew = deckIsNew[deckNo];
                /* ids: 0 to 9 own recipes, from 18 on ready-made decks */
                id = deckIds[deckNo] + 18;
            }
            deckNo++;
        }
        if (recipe != NULL) {
            /* id and NEW flag are kept beside the recipe */
            memcpy(&recipes[count], recipe, sizeof(DeckRecipe));
            self->recipeIds[count] = id;
            self->recipeIsNew[count] = isNew;
            count++;
        }
    }
    CDekkiRecipeList_SetRecipes(self->recipeList, recipes, count, slot->cardStock, self->recipeIsNew);
    CDekkiRecipeList_SetDestinyCard(self->recipeList, GameData_GetActiveSlot(gGameData)->deck.destinyCard);
    CDekkiRecipeReadMain_SetState(self, 0);
    return 1;
}
