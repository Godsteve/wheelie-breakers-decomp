/* game/menu/tune_dekki_recipe_name_cng_main.c  0x8010F350-0x8010F45C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardInfoWindow_DeleteInstance(void);
void *CDekkiRecipeList_dtor(CDekkiRecipeList *self, s32 arg1);
void CDekkiRecipeNameCngMain_Release(void *arg0);
void *CKeyboardWindow_dtor(CKeyboardWindow *self, s32 arg1);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);

/* 8010F350 size 0x8C proven: writes RTTI vtable lbl_80274E00 */
extern void *__vt__CDekkiRecipeNameCngMain[];
extern void *gGameData;
void *operator_new(u32 size, s32 heap);
void *CDekkiRecipeList_ctor(void *self, const char *cursor, void *a, s32 b, void *c, void *d);

typedef struct CDekkiRecipeNameCngMain {
    void *vtable;
    s32 unk4;
    CDekkiRecipeList *recipeList;
    void *dialog;
    u8 unk10[8];
    s32 cursor;
    u8 unk1C[0x8C];
    CKeyboardWindow *keyboard;
    void *unkAC;
} CDekkiRecipeNameCngMain;

/* Constructor of the screen for renaming a recipe. Creates the recipe list; the keyboard and the message window
 * are made later in WaitLoad. */
CDekkiRecipeNameCngMain *CDekkiRecipeNameCngMain_ctor(CDekkiRecipeNameCngMain *self) {
    void *list;

    CTuneProcBase_ctor(self);
    self->vtable = __vt__CDekkiRecipeNameCngMain;
    GameData_GetActiveSlot(gGameData);
    /* the list gets this value (0) as its title */
    self->cursor = 0;
    list = operator_new(sizeof(CDekkiRecipeList), 1);
    if (list != NULL) {
        list = CDekkiRecipeList_ctor(list, self->cursor, 0, 0, 0, 0);
    }
    self->recipeList = list;
    self->keyboard = NULL;
    self->unkAC = NULL;
    self->dialog = NULL;
    return self;
}

/* 8010F3DC size 0x80 proven: vtable slot +14 of RTTI class CDekkiRecipeNameCngMain */
void CDekkiRecipeNameCngMain_Release(void *arg0) {
    CDekkiRecipeList *temp_r3;
    CKeyboardWindow *temp_r3_2;
    void *temp_r3_3;

    CCardInfoWindow_DeleteInstance();
    temp_r3 = M2C_FIELD(arg0, CDekkiRecipeList **, 8);
    if (temp_r3 != NULL) {
        CDekkiRecipeList_dtor(temp_r3, 1);
        M2C_FIELD(arg0, CDekkiRecipeList **, 8) = NULL;
    }
    temp_r3_2 = M2C_FIELD(arg0, CKeyboardWindow **, 0xA8);
    if (temp_r3_2 != NULL) {
        CKeyboardWindow_dtor(temp_r3_2, 1);
        M2C_FIELD(arg0, CKeyboardWindow **, 0xA8) = NULL;
    }
    temp_r3_3 = M2C_FIELD(arg0, void **, 0xC);
    if (temp_r3_3 != NULL) {
        MenuDialogOk_dtor(temp_r3_3, 1);
        M2C_FIELD(arg0, void **, 0xC) = NULL;
    }
}
