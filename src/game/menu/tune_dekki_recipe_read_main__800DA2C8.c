/* game/menu/tune_dekki_recipe_read_main__800DA2C8.c: CDekkiRecipeReadMain_Draw. Belongs to game/menu/tune_dekki_recipe_read_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800DA2C8 size 0x88 proven: vtable slot +10 of RTTI class CDekkiRecipeReadMain */
#include "wb/menu.h"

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

void *SceneManager_GetLayer(void *self, s32 index);
extern void *g_sceneManager;
void CDekkiRecipeList_Draw(CDekkiRecipeList *self);
void MenuDialogOk_Draw(void *self, void *layer, s32 visible);
void MenuDialogYesNo_Draw(void *self, void *layer, s32 visible);

/* Draws the "load recipe" screen: the recipe list, the yes/no question or the message window. */
void CDekkiRecipeReadMain_Draw(RecipeReadMain *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);

    switch (self->state) {
    case 0:
        CDekkiRecipeList_Draw(self->recipeList);
        break;
    case 1:
        MenuDialogYesNo_Draw(self->confirmDialog, layer, 1);
        break;
    case 2:
    case 3:
        MenuDialogOk_Draw(self->messageDialog, layer, 1);
        break;
    }
}
