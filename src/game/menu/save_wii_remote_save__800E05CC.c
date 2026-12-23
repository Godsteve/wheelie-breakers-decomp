/* game/menu/save_wii_remote_save__800E05CC.c: CWiiRemoteSave_SetState. Belongs to game/menu/save_wii_remote_save.c, kept apart because its declarations differ from its neighbours'. */
/* 800E05CC size 0x1B8 proven: state +34 with texts */
#include "wb/menu.h"

s32 CTextPaneSet_GetPane(CTextPaneSet *self, u32 arg1);
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);

typedef struct MessageDialog {
    /* 0x00 */ u8 unk0[0x34];
    /* 0x34 */ Vec3f progressPos;
    /* 0x40 */ u8 unk40[0x28];
    /* 0x68 */ u8 closable;
} MessageDialog;

typedef struct RemoteSlot {
    u8 remote;
    u8 unk1;
} RemoteSlot;

typedef struct RemoteSave {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ const char *overwriteText;
    /* 0x0C */ s32 unkC[3];
    /* 0x18 */ const char *confirmText;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ const char *writingText;
    /* 0x24 */ const char *remoteNames[4];
    /* 0x34 */ u8 state;
    /* 0x38 */ void *menuData;
    /* 0x3C */ void *view;
    /* 0x40 */ void *saveSlot;
    /* 0x44 */ s8 cursor;
    /* 0x48 */ void *slotDialog;
    /* 0x4C */ void *confirmDialog;
    /* 0x50 */ MessageDialog *messageDialog;
    /* 0x54 */ u8 dialogCursor;
    /* 0x58 */ CTextPaneSet *panes;
    /* 0x5C */ RemoteSlot slots[4];
    /* 0x64 */ const char *title;
    /* 0x68 */ s32 unk68;
    /* 0x6C */ const char *helpText;
} RemoteSave;

extern void *gGameData;
void *GameData_GetActiveSlot(void *self);
void CWiiRemoteSave_UpdateConnected(RemoteSave *self);
void MenuData_SetTitle(void *self, const char *title);
void MenuData_SetHelpText(void *self, const char *text);
void CYesNoWindow_SetLine1(void *self, const char *text, s8 color, void *pane, s8 align);
void CYesNoWindow_SetLine2(void *self, const char *text, s8 color, void *pane, s8 align);
void CYesNoWindow_ResetCursor(void *self, u8 cursor);
void MenuDialogYesNo_SetMessage(void *self, const char *message);
void MenuDialogYesNo_SetCursor(void *self, s32 cursor);
void MenuDialogOk_SetMessage(void *self, const char *message);
void MenuDialogOk_SetButtonState(void *self, s32 button, s32 state);
void CWiiRemoteSaveView_ShowProgress(void *self, Vec3f *pos, u8 visible);
void CWiiRemoteSaveView_SetProgressVisible(void *self, s32 visible);

/* Changes the state of the "write to Wii Remote" screen and prepares it: 2 choose a Remote, 3 window for the
 * chosen Remote, 4 yes/no question, 5 message while writing, 6 result. */
void CWiiRemoteSave_SetState(RemoteSave *self, s32 state) {
    RemoteSlot *slot;

    self->state = state;
    self->unk0 = 0;
    self->unk2 = 0;
    switch (state) {
    case 2:
        /* look again which Remotes are connected */
        self->saveSlot = GameData_GetActiveSlot(gGameData);
        CWiiRemoteSave_UpdateConnected(self);
        MenuData_SetTitle(self->menuData, self->title);
        MenuData_SetHelpText(self->menuData, self->helpText);
        break;
    case 3:
        SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
        GameData_GetActiveSlot(gGameData);
        /* window with the name of the Remote and a question */
        slot = &self->slots[self->cursor];
        CYesNoWindow_SetLine1(self->slotDialog, self->remoteNames[slot->remote], 0, CTextPaneSet_GetPane(self->panes, 0), 1);
        CYesNoWindow_SetLine2(self->slotDialog, self->overwriteText, 0, CTextPaneSet_GetPane(self->panes, 1), 1);
        self->dialogCursor = 0;
        CYesNoWindow_ResetCursor(self->slotDialog, 0);
        break;
    case 4:
        /* second question, starts on the first button */
        MenuDialogYesNo_SetMessage(self->confirmDialog, self->confirmText);
        self->dialogCursor = 0;
        MenuDialogYesNo_SetCursor(self->confirmDialog, 0);
        break;
    case 5:
        MenuDialogOk_SetMessage(self->messageDialog, self->writingText);
        /* writing: the window cannot be closed and shows a progress picture */
        self->messageDialog->closable = 0;
        CWiiRemoteSaveView_ShowProgress(self->view, &self->messageDialog->progressPos, 1);
        break;
    case 6:
        /* finished: OK closes the window */
        self->messageDialog->closable = 1;
        MenuDialogOk_SetButtonState(self->messageDialog, 0, 0);
        CWiiRemoteSaveView_SetProgressVisible(self->view, 0);
        break;
    }
}
