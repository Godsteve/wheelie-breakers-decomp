/* game/menu/tune_dekki_recipe_write_main.c  0x800DA4D8-0x800DA574. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800DA4D8 size 0x9C proven: writes RTTI vtable lbl_8026F778 */
typedef struct RecipeWriteMain {
    /* 0x00 */ void **vtable;
    /* 0x04 */ u8 unk4[2];
    /* 0x06 */ u8 unk6;
    /* 0x08 */ CDekkiRecipeList *recipeList;
    /* 0x0C */ void *confirmDialog;
    /* 0x10 */ void *messageDialog;
    /* 0x14 */ void *saveTask;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ CKeyboardWindow *keyboard;
    /* 0x28 */ s32 unk28;
} RecipeWriteMain;

extern void *__vt__CDekkiRecipeWriteMain[];
extern void *gGameData;
void *CTuneProcBase_ctor(RecipeWriteMain *self);
u8 *GameData_GetActiveSlot(void *gameData);
void *operator_new(u32 size, s32 heap);
CDekkiRecipeList *CDekkiRecipeList_ctor(CDekkiRecipeList *self, const char *title, void *recipes, s32 count, void *deck, void *isNew);

/* Constructor of the "save recipe" screen: creates the recipe list from the 10 own recipes of the save slot. */
RecipeWriteMain *CDekkiRecipeWriteMain_ctor(RecipeWriteMain *self) {
    u8 *slot;
    CDekkiRecipeList *list;

    CTuneProcBase_ctor(self);
    self->vtable = __vt__CDekkiRecipeWriteMain;
    slot = GameData_GetActiveSlot(gGameData);
    self->unk28 = 0;
    self->confirmDialog = NULL;
    self->messageDialog = NULL;
    self->keyboard = NULL;
    self->saveTask = NULL;
    self->unk6 = 0;
    list = operator_new(sizeof(CDekkiRecipeList), 1);
    if (list != NULL) {
        /* 0x3A8 = own recipes, 0x106 = owned copies of each card in the save slot */
        list = CDekkiRecipeList_ctor(list, self->unk28, slot + 0x3A8, 10, slot + 0x106, 0);
    }
    self->recipeList = list;
    return self;
}
