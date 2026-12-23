/* game/menu/save_wii_remote_save__800DFD28.c: CWiiRemoteSave_Exec. Belongs to game/menu/save_wii_remote_save.c, kept apart because its declarations differ from its neighbours'. */
/* 800DFD28 size 0x750 tested: state machine: remote select, confirm, write, result | live: off: A does not open the question */
#include "wb/menu.h"

typedef struct GameData {
    /* 0x0000 */ u8 unk0[0x7B38];
    /* 0x7B38 */ s32 pad;
} GameData;

typedef struct SaveSlot {
    /* 0x000 */ u8 unk0[4];
    /* 0x004 */ u8 profile[0x86C];  /* the part that is written to the remote */
} SaveSlot;

typedef struct OkDialog {
    /* 0x00 */ u8 unk0[0x68];
    /* 0x68 */ u8 isVisible;
} OkDialog;

typedef struct RemoteSlot {
    /* 0x0 */ u8 remote;
    /* 0x1 */ u8 connected;
} RemoteSlot;

typedef struct RemoteSave {
    /* 0x00 */ u8 closingDialog;    /* 1 question, 2 message */
    /* 0x01 */ u8 nextState;        /* follows when the dialog is closed */
    /* 0x02 */ u8 isClosing;
    /* 0x04 */ const char *texts[8];
    /* 0x24 */ const char *remoteNames[4];
    /* 0x34 */ u8 state;
    /* 0x38 */ void *menuData;
    /* 0x3C */ void *view;
    /* 0x40 */ SaveSlot *saveSlot;
    /* 0x44 */ s8 cursor;
    /* 0x45 */ u8 connectedCount;
    /* 0x48 */ void *slotDialog;
    /* 0x4C */ void *confirmDialog;
    /* 0x50 */ OkDialog *messageDialog;
    /* 0x54 */ s8 dialogCursor;
    /* 0x58 */ CTextPaneSet *panes;
    /* 0x5C */ RemoteSlot slots[4];
    /* 0x64 */ const char *title;
    /* 0x68 */ const char *helpTexts[2];
    /* 0x70 */ u16 saveTitle[0x10];
} RemoteSave;

extern GameData *gGameData;
extern void *g_padManager;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
void SoundManager_Play(void *self, u32 soundId, void *owner, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
s32 Pad_WriteGameData(void *self, s32 pad, void *buffer, u16 size, const u16 *title, s32 skipCheck);
s32 Pad_GetGameDataState(void *self, s32 pad);
SaveSlot *GameData_GetActiveSlot(GameData *self);
void Profile_SetChecksum(void *self, u8 *profile);
void CWiiRemoteSave_SetState(RemoteSave *self, u8 state);
void CWiiRemoteSave_UpdateConnected(RemoteSave *self);
void CWiiRemoteSaveView_SetCursor(void *self, u8 slot, u8 visible);
s32 CYesNoWindow_IsDecideEnd(void *self);
void CYesNoWindow_SetCursor(void *self, u8 cursor, s32 playSound);
void CYesNoWindow_PlayDecide(void *self);
s32 MenuDialogYesNo_IsButtonAnimEnd(void *self, s32 button);
s32 MenuDialogYesNo_MoveCursor(void *self, s32 direction);
void MenuDialogYesNo_SetButtonState(void *self, s32 button, s32 state);
s32 MenuDialogOk_IsButtonAnimEnd(OkDialog *self, s32 button);
void MenuDialogOk_SetMessage(OkDialog *self, const char *text);
void MenuDialogOk_SetButtonState(OkDialog *self, s32 button, s32 state);
void MenuDialogOk_Update(OkDialog *self);

enum {
    STATE_SELECT = 2,
    STATE_QUESTION,     /* write to this remote? */
    STATE_OVERWRITE,    /* the remote has other data */
    STATE_WRITING,
    STATE_RESULT,
    STATE_END
};

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
static inline void CWiiRemoteSave_CloseDialog(RemoteSave *self, u8 dialog, u8 nextState) {
    self->closingDialog = dialog;
    self->nextState = nextState;
    self->isClosing = 1;
}

/* One frame of the save on a Wii Remote. Returns 0 when it is finished. */
s32 CWiiRemoteSave_Exec(RemoteSave *self) {
    void *pads;

    if (self->isClosing == 1) {
        switch (self->closingDialog) {
        case 1:
            switch (self->state) {
            case STATE_OVERWRITE:
                if (MenuDialogYesNo_IsButtonAnimEnd(self->confirmDialog, self->dialogCursor)) {
                    CWiiRemoteSave_SetState(self, self->nextState);
                }
                break;
            default:
                if (CYesNoWindow_IsDecideEnd(self->slotDialog)) {
                    CWiiRemoteSave_SetState(self, self->nextState);
                }
                break;
            }
            break;
        case 2:
            if (MenuDialogOk_IsButtonAnimEnd(self->messageDialog, 0)) {
                CWiiRemoteSave_SetState(self, self->nextState);
            }
            break;
        }
        return 1;
    }

    pads = g_padManager;
    switch (self->state) {
    case STATE_SELECT: {
        s32 oldCount = self->connectedCount;

        CWiiRemoteSave_UpdateConnected(self);
        if (oldCount != self->connectedCount && self->cursor >= self->connectedCount) {
            self->cursor = self->connectedCount - 1;
            if (self->cursor < 0) {
                self->cursor = 0;
            }
            CWiiRemoteSaveView_SetCursor(self->view, self->cursor, 1);
        }
        if (self->connectedCount != 0) {
            s32 move = 0;

            if (Pad_IsRepeat(pads, gGameData->pad, 1)) {
                self->cursor--;
                move = -1;
            } else if (Pad_IsRepeat(pads, gGameData->pad, 2)) {
                self->cursor++;
                move = 1;
            } else if (Pad_IsTrig(pads, gGameData->pad, 0x800)) {
                CWiiRemoteSave_SetState(self, STATE_QUESTION);
            } else if (Pad_IsTrig(pads, gGameData->pad, 0x400)) {
                SoundManager_Play(gSoundManager, 0x4F9, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                return 0;
            }
            if (self->cursor >= self->connectedCount) {
                self->cursor = 0;
            } else if (self->cursor < 0) {
                self->cursor = self->connectedCount - 1;
                if (self->cursor < 0) {
                    self->cursor = 0;
                }
            }
            if (move != 0 && self->connectedCount >= 2) {
                SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            }
            CWiiRemoteSaveView_SetCursor(self->view, self->cursor, 1);
        } else {
            CWiiRemoteSaveView_SetCursor(self->view, self->cursor, 0);
            self->cursor = 0;
        }
        break;
    }
    case STATE_QUESTION:
        if (Pad_IsRepeat(pads, gGameData->pad, 1)) {
            self->dialogCursor--;
            if (self->dialogCursor < 0) {
                self->dialogCursor = 1;
            }
            CYesNoWindow_SetCursor(self->slotDialog, self->dialogCursor, 1);
        } else if (Pad_IsRepeat(pads, gGameData->pad, 2)) {
            self->dialogCursor++;
            if (self->dialogCursor >= 2) {
                self->dialogCursor = 0;
            }
            CYesNoWindow_SetCursor(self->slotDialog, self->dialogCursor, 1);
        } else if (Pad_IsTrig(pads, gGameData->pad, 0x800)) {
            s32 nextState = STATE_SELECT;

            if (self->dialogCursor == 0) {
                SaveSlot *slot = self->saveSlot;

                Profile_SetChecksum(gGameData, slot->profile);
                if (Pad_WriteGameData(pads, self->slots[self->cursor].remote, slot->profile, sizeof(slot->profile), self->saveTitle, 0) == -5) {
                    nextState = STATE_OVERWRITE;
                } else {
                    nextState = STATE_WRITING;
                }
            }
            CYesNoWindow_PlayDecide(self->slotDialog);
            CWiiRemoteSave_CloseDialog(self, 1, nextState);
            SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        } else if (Pad_IsTrig(pads, gGameData->pad, 0x400)) {
            CWiiRemoteSave_SetState(self, STATE_SELECT);
            SoundManager_Play(gSoundManager, 0x4F9, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        }
        break;
    case STATE_OVERWRITE:
        if (Pad_IsRepeat(pads, gGameData->pad, 1)) {
            self->dialogCursor = MenuDialogYesNo_MoveCursor(self->confirmDialog, 1);
        } else if (Pad_IsRepeat(pads, gGameData->pad, 2)) {
            self->dialogCursor = MenuDialogYesNo_MoveCursor(self->confirmDialog, 2);
        } else if (Pad_IsTrig(pads, gGameData->pad, 0x800)) {
            s32 nextState = STATE_SELECT;

            if (self->dialogCursor == 0) {
                SaveSlot *slot = GameData_GetActiveSlot(gGameData);

                Profile_SetChecksum(gGameData, slot->profile);
                Pad_WriteGameData(pads, self->slots[self->cursor].remote, slot->profile, sizeof(slot->profile), self->saveTitle, 1);
                nextState = STATE_WRITING;
            }
            MenuDialogYesNo_SetButtonState(self->confirmDialog, self->dialogCursor, 2);
            CYesNoWindow_PlayDecide(self->slotDialog);
            CWiiRemoteSave_CloseDialog(self, 1, nextState);
            SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        } else if (Pad_IsTrig(pads, gGameData->pad, 0x400)) {
            CWiiRemoteSave_SetState(self, STATE_SELECT);
            SoundManager_Play(gSoundManager, 0x4F9, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        }
        break;
    case STATE_WRITING:
        switch (Pad_GetGameDataState(pads, self->slots[self->cursor].remote)) {
        case 0:
            MenuDialogOk_SetMessage(self->messageDialog, self->texts[2]);
            CWiiRemoteSave_SetState(self, STATE_RESULT);
            break;
        case -1:
            MenuDialogOk_SetMessage(self->messageDialog, self->texts[4]);
            CWiiRemoteSave_SetState(self, STATE_RESULT);
            break;
        case -6:
        case -4:
            MenuDialogOk_SetMessage(self->messageDialog, self->texts[3]);
            CWiiRemoteSave_SetState(self, STATE_RESULT);
            break;
        case -3:
        case -2:
            MenuDialogOk_SetMessage(self->messageDialog, self->texts[6]);
            CWiiRemoteSave_SetState(self, STATE_RESULT);
            break;
        }
        break;
    case STATE_RESULT:
        self->messageDialog->isVisible = 1;
        MenuDialogOk_Update(self->messageDialog);
        if (Pad_IsTrig(pads, gGameData->pad, 0x800)) {
            SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            MenuDialogOk_SetButtonState(self->messageDialog, 0, 2);
            CYesNoWindow_PlayDecide(self->slotDialog);
            CWiiRemoteSave_CloseDialog(self, 2, STATE_SELECT);
        }
        break;
    case STATE_END:
        return 0;
    }
    return 1;
}
