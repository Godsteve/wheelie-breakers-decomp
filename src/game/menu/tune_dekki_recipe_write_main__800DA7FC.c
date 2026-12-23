/* game/menu/tune_dekki_recipe_write_main__800DA7FC.c: CDekkiRecipeWriteMain_Exec. Belongs to game/menu/tune_dekki_recipe_write_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800DA7FC size 0x65C proven: vtable slot +0c of RTTI class CDekkiRecipeWriteMain */
#include "wb/menu.h"

typedef struct GameDataPad {
    /* 0x0000 */ u8 unk0[0x7B35];
    /* 0x7B35 */ u8 modified;
    /* 0x7B36 */ u8 player;
    /* 0x7B37 */ u8 unk7B37;
    /* 0x7B38 */ s32 pad;
} GameDataPad;

extern GameDataPad *gGameData;
extern void *g_padManager;
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
s32 Pad_HasClassic(void *self, s32 pad);

extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);

#pragma cplusplus on

class LwTask {
public:
    s32 state;
    s32 priority;
    LwTask *next;
    LwTask *prev;
    virtual ~LwTask();
    virtual void unk0C();
    virtual void resume();
    virtual void startChild();
    virtual void unk18();
    virtual void startExec();
    virtual void unk20();
    virtual void unk24();
    virtual void end();
    virtual s32 isEnded();
};

class RecipeWriteMain {
public:
    /* 0x00 */ void **vtable;
    /* 0x04 */ u8 done;
    /* 0x05 */ u8 nextState;
    /* 0x06 */ u8 saving;
    /* 0x07 */ u8 closing;
    /* 0x08 */ CDekkiRecipeList *recipeList;
    /* 0x0C */ void *confirmDialog;
    /* 0x10 */ void *messageDialog;
    /* 0x14 */ LwTask *saveTask;
    /* 0x18 */ s32 dialogCursor;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ CKeyboardWindow *keyboard;
    /* 0x28 */ const char *title;
};

extern "C" {
extern void *gMenuData;
s32 CSaveLoadTask_GetResult(LwTask *self);
void CDekkiRecipeList_PlayDecide(CDekkiRecipeList *self);
s32 CDekkiRecipeList_IsDecideEnd(CDekkiRecipeList *self);
s32 CDekkiRecipeList_IsCursorEmpty(CDekkiRecipeList *self);
s32 CDekkiRecipeList_Update(CDekkiRecipeList *self);
void CDekkiRecipeList_Down(CDekkiRecipeList *self);
void CDekkiRecipeList_Up(CDekkiRecipeList *self);
void CDekkiRecipeWriteMain_SetState(RecipeWriteMain *self, s32 state);
s32 CKeyboardWindow_OnKey(CKeyboardWindow *self, s32 key);
s32 CKeyboardWindow_UpdateDialog(CKeyboardWindow *self);
void MenuData_SetTitle(void *self, const char *title);
s32 MenuDialogYesNo_IsButtonAnimEnd(void *self, s32 button);
s32 MenuDialogYesNo_MoveCursor(void *self, s32 direction);
void MenuDialogYesNo_SetButtonState(void *self, s32 button, s32 state);
s32 MenuDialogOk_IsButtonAnimEnd(void *self, s32 button);
void MenuDialogOk_SetButtonState(void *self, s32 button, s32 state);

/* Runs one frame of the "save recipe" screen. state: 0 recipe list, 1 keyboard for the name, 2 question before
 * an old recipe is replaced, 3 message after saving. Returns 0 when the player leaves with B. */
s32 CDekkiRecipeWriteMain_Exec(RecipeWriteMain *self) {
    void *padManager;

    /* the save task is running; saving holds the state that follows */
    if (self->saving) {
        if (self->saveTask->isEnded()) {
            /* result not 0: back to the list without the message */
            if (CSaveLoadTask_GetResult(self->saveTask) != 0) {
                CDekkiRecipeList_PlayDecide(self->recipeList);
                self->done = 0;
                self->nextState = 0;
                self->closing = 1;
                self->saving = 0;
            } else {
                self->state = self->saving;
                self->saving = 0;
            }
            self->saveTask = NULL;
        }
        return 1;
    }
    /* a button animation is playing: wait for its end, then change the state */
    if (self->closing == 1) {
        switch (self->state) {
        case 0:
            if (CDekkiRecipeList_IsDecideEnd(self->recipeList) != 0) {
                CDekkiRecipeWriteMain_SetState(self, self->nextState);
            }
            break;
        case 1:
            CKeyboardWindow_UpdateDialog(self->keyboard);
            if (!self->keyboard->confirmOpen) {
                CDekkiRecipeWriteMain_SetState(self, self->nextState);
            }
            break;
        case 2:
            if (MenuDialogYesNo_IsButtonAnimEnd(self->confirmDialog, self->dialogCursor) != 0) {
                CDekkiRecipeWriteMain_SetState(self, self->nextState);
            }
            break;
        case 3:
            if (MenuDialogOk_IsButtonAnimEnd(self->messageDialog, 0) != 0) {
                CDekkiRecipeWriteMain_SetState(self, self->nextState);
            }
            break;
        }
        return 1;
    }
    /* no animation: read the buttons (8 up, 4 down, 1 left, 2 right, 0x800 A, 0x400 B) */
    padManager = g_padManager;
    switch (self->state) {
    case 0:
        if (Pad_IsRepeat(padManager, gGameData->pad, 4) != 0) {
            CDekkiRecipeList_Down(self->recipeList);
        } else if (Pad_IsRepeat(padManager, gGameData->pad, 8) != 0) {
            CDekkiRecipeList_Up(self->recipeList);
        } else if (Pad_IsTrig(padManager, gGameData->pad, 0x800) != 0) {
            /* empty place: type a name; used place: ask first */
            if (CDekkiRecipeList_IsCursorEmpty(self->recipeList) != 0) {
                CDekkiRecipeList_PlayDecide(self->recipeList);
                self->done = 0;
                self->nextState = 1;
                self->closing = 1;
            } else {
                CDekkiRecipeList_PlayDecide(self->recipeList);
                self->done = 0;
                self->nextState = 2;
                self->closing = 1;
            }
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
        } else if (Pad_IsTrig(padManager, gGameData->pad, 0x400) != 0) {
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            return 0;
        }
        CDekkiRecipeList_Update(self->recipeList);
        break;
    case 1:
        if (Pad_IsRepeat(padManager, gGameData->pad, 8) != 0) {
            CKeyboardWindow_OnKey(self->keyboard, 8);
        } else if (Pad_IsRepeat(padManager, gGameData->pad, 4) != 0) {
            CKeyboardWindow_OnKey(self->keyboard, 4);
        } else if (Pad_IsRepeat(padManager, gGameData->pad, 1) != 0) {
            CKeyboardWindow_OnKey(self->keyboard, 1);
        } else if (Pad_IsRepeat(padManager, gGameData->pad, 2) != 0) {
            CKeyboardWindow_OnKey(self->keyboard, 2);
        } else if (Pad_IsTrig(padManager, gGameData->pad, 0x800) != 0) {
            /* A types a letter, or answers the keyboard's own question */
            u8 confirmOpen = self->keyboard->confirmOpen;
            s32 result = CKeyboardWindow_OnKey(self->keyboard, 0x800);
            if (confirmOpen) {
                /* name accepted: save. Otherwise go on typing */
                if (result == -1) {
                    MenuData_SetTitle(gMenuData, self->title);
                    CDekkiRecipeList_PlayDecide(self->recipeList);
                    self->done = 0;
                    self->nextState = 3;
                    self->closing = 1;
                } else {
                    CDekkiRecipeList_PlayDecide(self->recipeList);
                    self->done = 0;
                    self->nextState = 1;
                    self->closing = 1;
                }
            }
        } else if (Pad_IsTrig(padManager, gGameData->pad, 0x400) != 0) {
            /* B leaves the keyboard only when none of its windows is open */
            if (!self->keyboard->confirmOpen && !self->keyboard->messageOpen) {
                SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
                MenuData_SetTitle(gMenuData, self->title);
                CDekkiRecipeWriteMain_SetState(self, 0);
            } else {
                CKeyboardWindow_OnKey(self->keyboard, 0x400);
            }
        }
        break;
    case 2: {
        /* question: Yes saves over the old recipe, No goes back to the list */
        void *soundManager = gSoundManager;
        if (Pad_IsRepeat(padManager, gGameData->pad, 1) != 0) {
            self->dialogCursor = MenuDialogYesNo_MoveCursor(self->confirmDialog, 1);
        } else if (Pad_IsRepeat(padManager, gGameData->pad, 2) != 0) {
            self->dialogCursor = MenuDialogYesNo_MoveCursor(self->confirmDialog, 2);
        } else if (Pad_IsTrig(padManager, gGameData->pad, 0x800) != 0) {
            SoundManager_Play(soundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            MenuDialogYesNo_SetButtonState(self->confirmDialog, self->dialogCursor, 2);
            if (self->dialogCursor == 0) {
                CDekkiRecipeList_PlayDecide(self->recipeList);
                self->done = 0;
                self->nextState = 3;
                self->closing = 1;
            } else {
                CDekkiRecipeList_PlayDecide(self->recipeList);
                self->done = 0;
                self->nextState = 0;
                self->closing = 1;
            }
        } else if (Pad_IsTrig(padManager, gGameData->pad, 0x400) != 0) {
            CDekkiRecipeWriteMain_SetState(self, 0);
            SoundManager_Play(soundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
        }
        break;
    }
    case 3:
        if (Pad_IsTrig(padManager, gGameData->pad, 0x800) != 0) {
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            MenuDialogOk_SetButtonState(self->messageDialog, 0, 2);
            /* A closes the message and sets a flag in the keyboard window */
            *(s32 *)((u8 *)self->keyboard + 0x14D0) = 1;
            CDekkiRecipeList_PlayDecide(self->recipeList);
            self->done = 0;
            self->nextState = 0;
            self->closing = 1;
        }
        break;
    }
    return 1;
}
}

#pragma cplusplus reset
