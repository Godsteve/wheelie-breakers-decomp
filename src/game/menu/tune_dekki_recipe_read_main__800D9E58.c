/* game/menu/tune_dekki_recipe_read_main__800D9E58.c: CDekkiRecipeReadMain_Exec. Belongs to game/menu/tune_dekki_recipe_read_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800D9E58 size 0x470 proven: vtable slot +0c of RTTI class CDekkiRecipeReadMain */
#include "wb/menu.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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
typedef struct GameDataPad {
    /* 0x0000 */ u8 unk0[0x7B35];
    /* 0x7B35 */ u8 modified;
    /* 0x7B36 */ u8 player;
    /* 0x7B37 */ u8 unk7B37;
    /* 0x7B38 */ s32 pad;
} GameDataPad;

extern GameDataPad *gGameData;
extern void *g_padManager;
s32 Pad_IsTrig(void *self, s32 pad, u16 buttons);
s32 Pad_IsRepeat(void *self, s32 pad, u16 buttons);
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
void SoundManager_Play(void *self, u32 soundId, void *owner, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
SaveSlot *GameData_GetActiveSlot(void *self);
void CDekkiRecipeList_PlayDecide(CDekkiRecipeList *self);
s32 CDekkiRecipeList_IsDecideEnd(CDekkiRecipeList *self);
s32 CDekkiRecipeList_IsCursorEmpty(CDekkiRecipeList *self);
s32 CDekkiRecipeList_HasAllCards(CDekkiRecipeList *self);
s32 CDekkiRecipeList_GetCursorIndex(CDekkiRecipeList *self);
s32 CDekkiRecipeList_Update(CDekkiRecipeList *self);
void CDekkiRecipeList_Down(CDekkiRecipeList *self);
void CDekkiRecipeList_Up(CDekkiRecipeList *self);
s32 MenuDialogYesNo_IsButtonAnimEnd(void *self, s32 button);
s32 MenuDialogYesNo_MoveCursor(void *self, s32 direction);
void MenuDialogYesNo_SetButtonState(void *self, s32 button, s32 state);
s32 MenuDialogOk_IsButtonAnimEnd(void *self, s32 button);
void MenuDialogOk_SetButtonState(void *self, s32 button, s32 state);

/* Runs one frame of the "load recipe" screen. state: 0 recipe list, 1 yes/no question, 2 message "loaded", 3
 * message that cards are missing. Returns 0 when the player leaves with B. */
s32 CDekkiRecipeReadMain_Exec(RecipeReadMain *self) {
    void *pads;

    /* a button animation is playing: wait for its end, then change the state */
    if (self->closing == 1) {
        switch (self->state) {
        case 0:
            if (CDekkiRecipeList_IsDecideEnd(self->recipeList)) {
                CDekkiRecipeReadMain_SetState(self, self->nextState);
            }
            break;
        case 1:
            if (MenuDialogYesNo_IsButtonAnimEnd(self->confirmDialog, self->dialogCursor)) {
                CDekkiRecipeReadMain_SetState(self, self->nextState);
            }
            break;
        case 2:
        case 3:
            if (MenuDialogOk_IsButtonAnimEnd(self->messageDialog, 0)) {
                CDekkiRecipeReadMain_SetState(self, self->nextState);
            }
            break;
        }
        return 1;
    }
    /* no animation: read the buttons */
    pads = g_padManager;
    switch (self->state) {
    case 0: {
        s32 soundId;
        u8 id;
        SaveSlot *slot;

        /* list: 4 = down, 8 = up, 0x800 = A, 0x400 = B */
        if (Pad_IsRepeat(pads, gGameData->pad, 4)) {
            CDekkiRecipeList_Down(self->recipeList);
        } else if (Pad_IsRepeat(pads, gGameData->pad, 8)) {
            CDekkiRecipeList_Up(self->recipeList);
        } else if (Pad_IsTrig(pads, gGameData->pad, 0x800)) {
            /* nothing to load: error sound */
            if (CDekkiRecipeList_IsCursorEmpty(self->recipeList)) {
                SoundManager_Play(gSoundManager, 0x4FD, 0, 0, 0, lbl_803B2FA8, 1.0f);
            } else {
                soundId = 0x4FC;
                /* all cards owned: ask first; otherwise show the message */
                if (CDekkiRecipeList_HasAllCards(self->recipeList)) {
                    CDekkiRecipeList_PlayDecide(self->recipeList);
                    self->done = 0;
                    self->nextState = 1;
                    self->closing = 1;
                } else {
                    soundId = 0x4FD;
                    CDekkiRecipeList_PlayDecide(self->recipeList);
                    self->done = 0;
                    self->nextState = 3;
                    self->closing = 1;
                }
                SoundManager_Play(gSoundManager, soundId, 0, 0, 0, lbl_803B2FA8, 1.0f);
            }
        } else if (Pad_IsTrig(pads, gGameData->pad, 0x400)) {
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            return 0;
        }
        /* the recipe at the cursor has been seen: clear its NEW mark in the save */
        id = self->recipeIds[CDekkiRecipeList_GetCursorIndex(self->recipeList)];
        slot = GameData_GetActiveSlot(gGameData);
        if (id < 10) {
            slot->recipeNamed[id] = 0;
        } else {
            s32 bit = id - 18; /* the ids of the ready-made decks start at 18 */

            bit = 1 << (u8)bit;
            slot->newDecks &= ~bit;
        }
        CDekkiRecipeList_Update(self->recipeList);
        break;
    }
    case 1:
        /* question: 1 = left, 2 = right */
        if (Pad_IsRepeat(pads, gGameData->pad, 1)) {
            self->dialogCursor = MenuDialogYesNo_MoveCursor(self->confirmDialog, 1);
        } else if (Pad_IsRepeat(pads, gGameData->pad, 2)) {
            self->dialogCursor = MenuDialogYesNo_MoveCursor(self->confirmDialog, 2);
        } else if (Pad_IsTrig(pads, gGameData->pad, 0x800)) {
            MenuDialogYesNo_SetButtonState(self->confirmDialog, self->dialogCursor, 2);
            /* Yes: load (state 2), No: back to the list */
            if (self->dialogCursor == 0) {
                CDekkiRecipeList_PlayDecide(self->recipeList);
                self->done = 0;
                self->nextState = 2;
                self->closing = 1;
            } else {
                CDekkiRecipeList_PlayDecide(self->recipeList);
                self->done = 0;
                self->nextState = 0;
                self->closing = 1;
            }
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
        } else if (Pad_IsTrig(pads, gGameData->pad, 0x400)) {
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            CDekkiRecipeReadMain_SetState(self, 0);
        }
        break;
    case 2:
    case 3:
        if (Pad_IsTrig(pads, gGameData->pad, 0x800)) {
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            /* A closes the message */
            MenuDialogOk_SetButtonState(self->messageDialog, 0, 2);
            CDekkiRecipeList_PlayDecide(self->recipeList);
            self->done = 0;
            self->nextState = 0;
            self->closing = 1;
        }
        break;
    }
    return 1;
}
