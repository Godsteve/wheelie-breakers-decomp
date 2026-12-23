/* game/menu/tune_dekki_recipe_read_main.c  0x800D9A4C-0x800D9B5C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *CDekkiRecipeList_dtor(CDekkiRecipeList *self, s32 arg1);
void CDekkiRecipeReadMain_Release(void *arg0);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);
void *MenuDialogYesNo_dtor(void *arg0, s32 arg1);

/* 800D9A4C size 0x90 proven: writes RTTI vtable lbl_8026F750 */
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
    /* 0x01C */ s32 title;
    /* 0x020 */ s32 helpText;
    /* 0x024 */ const char *confirmFormat;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 loadedText;
    /* 0x030 */ s32 emptyText;
    /* 0x034 */ char message[0x100];
    /* 0x134 */ s32 state;
} RecipeReadMain;

extern void *__vt__CDekkiRecipeReadMain[];
void *CTuneProcBase_ctor(RecipeReadMain *self);
void *operator_new(u32 size, s32 heap);
CDekkiRecipeList *CDekkiRecipeList_ctor(CDekkiRecipeList *self, const char *listTitle, void *recipes, s32 count, void *deck, void *isNew);

/* Constructor of the "load recipe" screen: creates an empty recipe list, which is filled later. */
RecipeReadMain *CDekkiRecipeReadMain_ctor(RecipeReadMain *self, CCardSet *cardSet) {
    CDekkiRecipeList *list;

    CTuneProcBase_ctor(self);
    self->vtable = __vt__CDekkiRecipeReadMain;
    self->confirmDialog = NULL;
    self->messageDialog = NULL;
    self->title = 0;
    self->cardSet = cardSet;
    self->unk28 = 0;
    list = operator_new(sizeof(CDekkiRecipeList), 1);
    if (list != NULL) {
        list = CDekkiRecipeList_ctor(list, self->title, NULL, 0, NULL, 0);
    }
    self->recipeList = list;
    return self;
}

/* 800D9ADC size 0x80 proven: vtable slot +14 of RTTI class CDekkiRecipeReadMain */
void CDekkiRecipeReadMain_Release(void *arg0) {
    CDekkiRecipeList *temp_r0;
    void *temp_r3;
    void *temp_r3_2;

    temp_r0 = M2C_FIELD(arg0, CDekkiRecipeList **, 8);
    if (temp_r0 != NULL) {
        CDekkiRecipeList_dtor(temp_r0, 1);
        M2C_FIELD(arg0, CDekkiRecipeList **, 8) = NULL;
    }
    temp_r3 = M2C_FIELD(arg0, void **, 0xC);
    if (temp_r3 != NULL) {
        MenuDialogYesNo_dtor(temp_r3, 1);
        M2C_FIELD(arg0, void **, 0xC) = NULL;
    }
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x10);
    if (temp_r3_2 != NULL) {
        MenuDialogOk_dtor(temp_r3_2, 1);
        M2C_FIELD(arg0, void **, 0x10) = NULL;
    }
}
