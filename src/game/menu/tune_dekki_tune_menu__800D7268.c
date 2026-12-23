/* game/menu/tune_dekki_tune_menu__800D7268.c: CDekkiTuneMenu_SetProc. Belongs to game/menu/tune_dekki_tune_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800D7268 size 0x2D0 proven: deletes current sub screen and creates edit/read/write/name objects */
#include "wb/menu.h"

extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);

#pragma cplusplus on

class TuneProc {
public:
    virtual s32 waitLoad();
    virtual s32 exec();
    virtual void draw();
    virtual void release();
};

class TuneMenu : public TuneProc {
public:
    /* 0x04 */ u8 state;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 procId;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 editTab;
    /* 0x09 */ u8 editCursor;
    /* 0x0C */ TuneProc *proc;
    /* 0x10 */ CCardSet *cardSet;
    /* 0x14 */ void *menuData;
    /* 0x18 */ struct TuneMenuView *view;
    /* 0x1C */ void *res;
    /* 0x20 */ const char *titles[7];
    /* 0x3C */ void *confirmDialog;
    /* 0x40 */ s32 dialogCursor;
    /* 0x44 */ struct MessageDialog *messageDialog;
    /* 0x48 */ const char *deckErrorText;
    /* 0x4C */ const char *confirmText[2];
};

struct TuneMenuView {
    /* 0x000 */ u8 unk0[0x284];
    /* 0x284 */ u8 hasNewCard;
};

struct MessageDialog {
    /* 0x00 */ u8 unk0[0x68];
    /* 0x68 */ u8 closable;
};

class DekkiEditMain : public TuneProc {
public:
    /* 0x04 */ u8 tab;
    /* 0x05 */ u8 cursor;
};

extern "C" {
s32 CDekkiTuneMenu_HasNewRecipe(TuneMenu *self);
void CDekkiTuneMenu_StoreToSave(TuneMenu *self);
void CDekkiTuneMenuView_SetCurrentState(TuneMenuView *self, s32 state);
void CDekkiTuneMenuView_UpdateHelp(TuneMenuView *self);
void dtor_800C96C8(TuneProc *self, s32 flag);
void *operator_new(u32 size, s32 heap);
TuneProc *CDekkiEditMain_ctor(void *memory, CCardSet *cardSet, u8 tab, u8 cursor);
TuneProc *CDekkiRecipeReadMain_ctor(void *memory, CCardSet *cardSet);
TuneProc *CDekkiRecipeWriteMain_ctor(void *memory);
TuneProc *CDekkiRecipeNameCngMain_ctor(void *memory);
void MenuData_SetTitle(void *self, const char *title);
void MenuDialogYesNo_SetMessage(void *self, const char *message);
void MenuDialogYesNo_SetCursor(void *self, s32 cursor);
void MenuDialogOk_SetMessage(MessageDialog *self, const char *message);
void MenuDialogOk_SetMessage2(MessageDialog *self, const char *message);

/* Changes the active screen of the deck tuning menu: stores the work of the old screen, deletes it and creates
 * the new one. procId: 0 menu, 1 edit deck, 2 load recipe, 3 save recipe, 4 rename recipe, 5 undo changes
 * (dialog), 6 remove all cards (dialog), 8 message about too few cards. */
void CDekkiTuneMenu_SetProc(TuneMenu *self, s32 procId) {
    if (procId != self->procId && procId < 9) {
        /* leaving a screen: write the cards to the save slot */
        switch (self->procId) {
        case 1:
            CDekkiTuneMenu_StoreToSave(self);
            /* remember source (deck or trunk) and filter for the next visit */
            self->editTab = ((DekkiEditMain *)self->proc)->tab;
            self->editCursor = ((DekkiEditMain *)self->proc)->cursor;
            break;
        case 2:
        case 3:
            CDekkiTuneMenu_StoreToSave(self);
            /* the NEW mark goes away when all recipes have been seen */
            if (CDekkiTuneMenu_HasNewRecipe(self)) {
                self->view->hasNewCard = 1;
            } else {
                self->view->hasNewCard = 0;
            }
            break;
        }
        /* delete the old screen; the menu itself stays */
        if (self->proc != self) {
            self->proc->release();
            if (self->proc != NULL) {
                dtor_800C96C8(self->proc, 1);
                self->proc = NULL;
            }
        }
        /* title of the new screen */
        if (procId < 7 && self->titles[procId] != 0) {
            MenuData_SetTitle(self->menuData, self->titles[procId]);
        }
        self->proc = NULL;
        switch (procId) {
        case 5:
            /* the dialog starts on No */
            self->dialogCursor = 1;
            MenuDialogYesNo_SetCursor(self->confirmDialog, 1);
            MenuDialogYesNo_SetMessage(self->confirmDialog, self->confirmText[0]);
            break;
        case 6:
            self->dialogCursor = 1;
            MenuDialogYesNo_SetCursor(self->confirmDialog, 1);
            MenuDialogYesNo_SetMessage(self->confirmDialog, self->confirmText[1]);
            break;
        case 8:
            /* error sound and message */
            SoundManager_Play(gSoundManager, 0x4FD, 0, 0, 0, lbl_803B2FA8, 1.0f);
            self->messageDialog->closable = 1;
            MenuDialogOk_SetMessage(self->messageDialog, self->deckErrorText);
            MenuDialogOk_SetMessage2(self->messageDialog, self->deckErrorText);
            break;
        case 0:
            /* back in the menu */
            CDekkiTuneMenuView_SetCurrentState(self->view, 0);
            CDekkiTuneMenuView_UpdateHelp(self->view);
            break;
        default:
            /* real screens must load first */
            self->state = 0;
            switch (procId) {
            case 1: {
                void *proc = operator_new(0x110, 1);
                if (proc != NULL) {
                    proc = CDekkiEditMain_ctor(proc, self->cardSet, self->editTab, self->editCursor);
                }
                self->proc = (TuneProc *)proc;
                break;
            }
            case 2: {
                void *proc = operator_new(0x1C4, 1);
                if (proc != NULL) {
                    proc = CDekkiRecipeReadMain_ctor(proc, self->cardSet);
                }
                self->proc = (TuneProc *)proc;
                break;
            }
            case 3: {
                void *proc = operator_new(0xB8, 1);
                if (proc != NULL) {
                    proc = CDekkiRecipeWriteMain_ctor(proc);
                }
                self->proc = (TuneProc *)proc;
                break;
            }
            case 4: {
                void *proc = operator_new(0xD8, 1);
                if (proc != NULL) {
                    proc = CDekkiRecipeNameCngMain_ctor(proc);
                }
                self->proc = (TuneProc *)proc;
                break;
            }
            }
            if (self->proc == NULL) {
                procId = 0;
            }
            break;
        }
        /* dialogs and the menu have no own object: the menu runs them itself */
        if (self->proc == NULL) {
            self->proc = self;
            self->state = 1;
        }
        self->procId = procId;
    }
}
}

#pragma cplusplus reset
