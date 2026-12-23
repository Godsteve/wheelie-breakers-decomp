/* game/menu/tune_dekki_recipe_list__800D6184.c: CDekkiRecipeList_SetListMode. Belongs to game/menu/tune_dekki_recipe_list.c, kept apart because its declarations differ from its neighbours'. */
/* 800D6184 size 0x94 tested: mode byte +b8 and list reset | live: off: save list says No data found instead of Create new file */
#include "wb/menu.h"

typedef struct RecipeList {
    /* 0x000 */ u8 focus;
    /* 0x001 */ u8 unk1[3];
    /* 0x004 */ CDeckRecipe *recipes;
    /* 0x008 */ CScrollList *list;
    /* 0x00C */ void *deckView;
    /* 0x010 */ u8 cardCursorX;
    /* 0x011 */ u8 cardCursorY;
    /* 0x012 */ u8 count;
    /* 0x013 */ u8 unk13;
    /* 0x014 */ s32 used[30];
    /* 0x08C */ u8 unk8C;
    /* 0x08D */ u8 unk8D[0x23];
    /* 0x0B0 */ void *unkB0;
    /* 0x0B4 */ void *unkB4;
    /* 0x0B8 */ u8 listMode;
    /* 0x0B9 */ u8 unkB9[0x25B];
    /* 0x314 */ u8 unk314;
    /* 0x315 */ u8 unk315[3];
    /* 0x318 */ void *unk318;
    /* 0x31C */ void *unk31C;
    /* 0x320 */ s16 focusCard;
} RecipeList;

void CScrollList_Set(CScrollList *self, s32 *items, s32 count, s32 visible, s32 emptyValue);

/* Sets what is shown for empty places. Mode 0 shows "No data found." (used to load a recipe), mode 1 shows
 * "Create new file" (used to save one). */
void CDekkiRecipeList_SetListMode(RecipeList *self, s32 mode) {
    s32 visible;

    switch (mode) {
    case 0:
        visible = 0;
        if (self->count != 0) {
            /* six rows, or none when there are no recipes */
            visible = 6;
        }
        CScrollList_Set(self->list, self->used, self->count, visible, 0xFF);
        self->listMode = mode;
        break;
    case 1:
        /* all six rows can be chosen, empty ones too */
        CScrollList_Set(self->list, self->used, self->count, 6, 0xFF);
        self->listMode = mode;
        break;
    }
}
