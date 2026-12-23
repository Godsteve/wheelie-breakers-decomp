/* game/menu/tune_dekki_tune_menu__800D6DC8.c: CDekkiTuneMenu_Exec. Belongs to game/menu/tune_dekki_tune_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800D6DC8 size 0x304 proven: vtable slot +0c of RTTI class CDekkiTuneMenu */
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
    /* 0x05 */ u8 nextProcId;
    /* 0x06 */ u8 procId;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 editTab;
    /* 0x09 */ u8 editCursor;
    /* 0x0C */ TuneProc *proc;
    /* 0x10 */ CCardSet *cardSet;
    /* 0x14 */ void *menuData;
    /* 0x18 */ struct TuneMenuView *view;
    /* 0x1C */ void *res;
    /* 0x20 */ s32 titles[7];
    /* 0x3C */ void *confirmDialog;
    /* 0x40 */ s32 dialogCursor;
    /* 0x44 */ struct MessageDialog *messageDialog;
    /* 0x48 */ s32 deckErrorText;
    /* 0x4C */ s32 confirmText[2];
};

extern "C" {
s32 CDekkiTuneMenuView_IsButtonAnimEnd(struct TuneMenuView *self);
s32 CDekkiTuneMenu_ExecMenu(TuneMenu *self);
void CDekkiTuneMenu_SetProc(TuneMenu *self, s32 procId);
void CDekkiTuneMenu_StoreToSave(TuneMenu *self);
void CCardSet_ClearDeck(CCardSet *self);
void CCardSet_Restore(CCardSet *self);
s32 MenuDialogYesNo_IsButtonAnimEnd(void *self, s32 button);
s32 MenuDialogYesNo_MoveCursor(void *self, s32 direction);
void MenuDialogYesNo_SetButtonState(void *self, s32 button, s32 state);
void MenuDialogYesNo_Update(void *self);

/* Runs one frame of the deck tuning menu. state: 0 the screen is loading, 1 running, 2 waiting for a button
 * animation before the next screen. Returns 0 when the player leaves the menu. */
s32 CDekkiTuneMenu_Exec(TuneMenu *self) {
    void *padManager;

    switch (self->state) {
    case 0:
        /* load the active screen */
        if (self->proc->waitLoad() == 0) {
            break;
        }
        self->state = 1;
        /* fallthrough */
    case 1:
        /* screen 0 is the menu itself, 1 to 4 are own screens, 5 and 6 the yes/no dialog, 8 the message window */
        switch (self->procId) {
        case 0:
            return CDekkiTuneMenu_ExecMenu(self);
        case 1:
        case 2:
        case 3:
        case 4:
            /* the screen was closed: back to the menu */
            if (self->proc->exec() == 0) {
                CDekkiTuneMenu_SetProc(self, 0);
            }
            break;
        case 5:
        case 6:
            /* yes/no dialog: 1 = left, 2 = right, 0x800 = A, 0x400 = B */
            padManager = g_padManager;
            if (Pad_IsRepeat(padManager, gGameData->pad, 1) != 0) {
                self->dialogCursor = MenuDialogYesNo_MoveCursor(self->confirmDialog, 1);
            } else if (Pad_IsRepeat(padManager, gGameData->pad, 2) != 0) {
                self->dialogCursor = MenuDialogYesNo_MoveCursor(self->confirmDialog, 2);
            } else if (Pad_IsTrig(padManager, gGameData->pad, 0x800) != 0) {
                if (self->dialogCursor == 0) {
                    /* Yes: screen 6 empties the deck, screen 5 brings back the deck as it was at the start */
                    if (self->procId == 6) {
                        CCardSet_ClearDeck(self->cardSet);
                        CDekkiTuneMenu_StoreToSave(self);
                        gGameData->modified = 1;
                    } else {
                        CCardSet_Restore(self->cardSet);
                        CDekkiTuneMenu_StoreToSave(self);
                        gGameData->modified = 1;
                    }
                }
                SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
                MenuDialogYesNo_SetButtonState(self->confirmDialog, self->dialogCursor, 2);
                /* let the button animation play, then go to the menu */
                self->state = 2;
                self->nextProcId = 0;
            /* B: close without a change */
            } else if (Pad_IsTrig(padManager, gGameData->pad, 0x400) != 0) {
                self->dialogCursor = 0;
                MenuDialogYesNo_IsButtonAnimEnd(self->confirmDialog, 0);
                SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
                CDekkiTuneMenu_SetProc(self, 0);
            }
            MenuDialogYesNo_Update(self->confirmDialog);
            break;
        case 7:
            break;
        case 8:
            if (Pad_IsTrig(g_padManager, gGameData->pad, 0x800) != 0) {
                CDekkiTuneMenu_SetProc(self, 0);
            }
            break;
        }
        break;
    case 2:
        switch (self->procId) {
        case 0:
            /* menu button has finished: open the chosen screen */
            if (CDekkiTuneMenuView_IsButtonAnimEnd(self->view) != 0) {
                CDekkiTuneMenu_SetProc(self, self->nextProcId);
            }
            break;
        case 5:
        case 6:
            if (MenuDialogYesNo_IsButtonAnimEnd(self->confirmDialog, self->dialogCursor) != 0) {
                self->dialogCursor = 0;
                CDekkiTuneMenu_SetProc(self, self->nextProcId);
            }
            break;
        }
        break;
    }
    return 1;
}
}

#pragma cplusplus reset
