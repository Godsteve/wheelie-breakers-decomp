/* game/menu/save_wii_remote_save__800E0478.c: CWiiRemoteSave_Draw. Belongs to game/menu/save_wii_remote_save.c, kept apart because its declarations differ from its neighbours'. */
/* 800E0478 size 0x154 proven: draws remotes and active dialog */
#include "wb/menu.h"

s32 SceneManager_GetLayer(s32 *arg0, s32 arg1);
typedef struct RemoteSlot {
    /* 0x0 */ u8 remote;
    /* 0x1 */ u8 connected;
} RemoteSlot;

typedef struct RemoteSave {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 overwriteText;
    /* 0x0C */ s32 unkC[3];
    /* 0x18 */ s32 confirmText;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 writingText;
    /* 0x24 */ s32 remoteNames[4];
    /* 0x34 */ u8 state;
    /* 0x38 */ void *menuData;
    /* 0x3C */ void *view;
    /* 0x40 */ void *saveSlot;
    /* 0x44 */ s8 cursor;
    /* 0x48 */ void *slotDialog;
    /* 0x4C */ void *confirmDialog;
    /* 0x50 */ void *messageDialog;
    /* 0x54 */ u8 dialogCursor;
    /* 0x58 */ CTextPaneSet *panes;
    /* 0x5C */ RemoteSlot slots[4];
    /* 0x64 */ s32 title;
    /* 0x68 */ s32 unk68;
    /* 0x6C */ s32 helpText;
} RemoteSave;

extern void *g_sceneManager;
void CWiiRemoteSaveView_SetSlotDisabled(void *self, u8 slot);
void CWiiRemoteSaveView_SetSlotEnabled(void *self, u8 slot);
void CWiiRemoteSaveView_DrawPlayerNumber(void *self, u8 slot, u8 remote, s32 connected);
void MenuDialogYesNo_Draw(void *self, void *layer, s32 visible);
void MenuDialogOk_Draw(void *self, void *layer, s32 visible);

/* Draws the "write to Wii Remote" screen: the four places with player number, then the window that belongs to
 * the state. */
void CWiiRemoteSave_Draw(RemoteSave *self) {
    RemoteSlot *slot;
    s32 i;

    slot = self->slots;
    for (i = 0; i < 4; i++, slot++) {
        CWiiRemoteSaveView_SetSlotDisabled(self->view, i);
        /* places without a Wii Remote are shown as disabled */
        if (slot->connected) {
            CWiiRemoteSaveView_SetSlotEnabled(self->view, i);
            CWiiRemoteSaveView_DrawPlayerNumber(self->view, i, slot->remote, 1);
        } else {
            CWiiRemoteSaveView_DrawPlayerNumber(self->view, i, slot->remote, 0);
        }
    }
    MenuData_Draw(self->menuData);
    CWiiRemoteSaveView_DrawButtons(self->view, 0);
    CWiiRemoteSaveView_Draw(self->view);
    /* 2 choose a Remote, 3 its window, 4 yes/no question, 5 writing (no button), 6 result with OK button */
    switch (self->state) {
    case 2:
        break;
    case 3:
        CYesNoWindow_Draw(self->slotDialog);
        break;
    case 4:
        MenuDialogYesNo_Draw(self->confirmDialog, SceneManager_GetLayer(g_sceneManager, 0x12), 1);
        break;
    case 5:
        MenuDialogOk_Draw(self->messageDialog, SceneManager_GetLayer(g_sceneManager, 0x12), 0);
        break;
    case 6:
        MenuDialogOk_Draw(self->messageDialog, SceneManager_GetLayer(g_sceneManager, 0x12), 1);
        break;
    }
}
