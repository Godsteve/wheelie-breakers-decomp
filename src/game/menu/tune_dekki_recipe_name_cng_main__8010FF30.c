/* game/menu/tune_dekki_recipe_name_cng_main__8010FF30.c: CDekkiRecipeNameCngMain_Draw. Belongs to game/menu/tune_dekki_recipe_name_cng_main.c, kept apart because its declarations differ from its neighbours'. */
/* 8010FF30 size 0x88 proven: vtable slot +10 of RTTI class CDekkiRecipeNameCngMain */
#include "wb/menu.h"

void *SceneManager_GetLayer(void *self, s32 index);
extern void *g_sceneManager;
void CDekkiRecipeList_Draw(void *list);
void CKeyboardWindow_Draw(void *window, void *layer, s32 mode);
void MenuDialogOk_Draw(void *dialog, void *layer, s32 mode);

typedef struct CDekkiRecipeNameCngMain {
    u8 unk0[8];
    CDekkiRecipeList *recipeList;
    void *dialog;
    u8 unk10[4];
    s32 state; /* 0 list, 1 keyboard, 2 dialog */
    u8 unk18[0x90];
    CKeyboardWindow *keyboard;
} CDekkiRecipeNameCngMain;

/* Draws the rename screen: recipe list, keyboard or message window, depending on the state. */
void CDekkiRecipeNameCngMain_Draw(CDekkiRecipeNameCngMain *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 18);

    switch (self->state) {
    case 0:
        CDekkiRecipeList_Draw(self->recipeList);
        break;
    case 1:
        CKeyboardWindow_Draw(self->keyboard, layer, 0);
        break;
    case 2:
        MenuDialogOk_Draw(self->dialog, layer, 1);
        break;
    }
}
