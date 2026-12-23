/* game/menu/tune_dekki_recipe_list__800D653C.c: CDekkiRecipeList_Right. Belongs to game/menu/tune_dekki_recipe_list.c, kept apart because its declarations differ from its neighbours'. */
/* 800D653C size 0x48 proven: card cursor +1 */
#include "wb/menu.h"

extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);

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

/* Moves the card cursor one card on when the cursor is in the deck (focus 1). The move sound plays in every
 * case. */
void CDekkiRecipeList_Right(RecipeList *self) {
    switch (self->focus) {
    case 1:
        /* tells the update that the cursor moved; the old place is kept in cardCursorY */
        self->unk314 = 1;
        self->cardCursorY = self->cardCursorX;
        self->cardCursorX++;
        break;
    }
    SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
}
