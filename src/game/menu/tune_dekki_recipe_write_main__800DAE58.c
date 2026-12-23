/* game/menu/tune_dekki_recipe_write_main__800DAE58.c: CDekkiRecipeWriteMain_Draw. Belongs to game/menu/tune_dekki_recipe_write_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800DAE58 size 0x9C proven: vtable slot +10 of RTTI class CDekkiRecipeWriteMain */
#include "wb/menu.h"

typedef struct RecipeWriteMain {
    /* 0x00 */ void **vtable;
    /* 0x04 */ u8 unk4[4];
    /* 0x08 */ CDekkiRecipeList *recipeList;
    /* 0x0C */ void *confirmDialog;
    /* 0x10 */ void *messageDialog;
    /* 0x14 */ void *saveTask;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ CKeyboardWindow *keyboard;
} RecipeWriteMain;

void *SceneManager_GetLayer(void *self, s32 index);
extern void *g_sceneManager;
void CDekkiRecipeList_Draw(CDekkiRecipeList *self);
void CKeyboardWindow_Draw(CKeyboardWindow *self, void *layer, s32 visible);
void MenuDialogOk_Draw(void *self, void *layer, s32 visible);
void MenuDialogYesNo_Draw(void *self, void *layer, s32 visible);

/* Draws the "save recipe" screen: recipe list, keyboard, yes/no question or message window. */
void CDekkiRecipeWriteMain_Draw(RecipeWriteMain *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);

    switch (self->state) {
    case 0:
        CDekkiRecipeList_Draw(self->recipeList);
        break;
    case 1:
        CKeyboardWindow_Draw(self->keyboard, layer, 1);
        break;
    case 2:
        MenuDialogYesNo_Draw(self->confirmDialog, layer, 1);
        break;
    case 3:
        MenuDialogOk_Draw(self->messageDialog, layer, 1);
        break;
    }
}
