/* game/menu/tune_dekki_tune_menu__800D70CC.c: CDekkiTuneMenu_Draw. Belongs to game/menu/tune_dekki_tune_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800D70CC size 0x19C proven: vtable slot +10 of RTTI class CDekkiTuneMenu */
#include "wb/menu.h"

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
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void MenuData_Draw(void *self);
void CDekkiTuneMenuView_Draw(struct TuneMenuView *self, void *layer, s32 visible);
void MenuDialogYesNo_Draw(void *self, void *layer, s32 visible);
void MenuDialogOk_Draw(struct MessageDialog *self, void *layer, s32 visible);

/* Draws the active screen of the deck tuning menu: the menu itself, the running screen, the yes/no dialog or
 * the message window. */
void CDekkiTuneMenu_Draw(TuneMenu *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);

    switch (self->state) {
    case 0:
        /* while a screen is loading, keep showing the menu */
        if (self->procId != 0) {
            MenuData_Draw(self->menuData);
            CDekkiTuneMenuView_Draw(self->view, SceneManager_GetLayer(g_sceneManager, 0x12), 1);
        }
        break;
    case 1:
        MenuData_Draw(self->menuData);
        /* 0 menu, 1 to 4 own screens, 5 and 6 yes/no dialog, 8 message */
        switch (self->procId) {
        case 0:
            CDekkiTuneMenuView_Draw(self->view, SceneManager_GetLayer(g_sceneManager, 0x12), 1);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            self->proc->draw();
            break;
        case 5:
        case 6:
            MenuDialogYesNo_Draw(self->confirmDialog, layer, 1);
            break;
        case 7:
            break;
        case 8:
            MenuDialogOk_Draw(self->messageDialog, layer, 1);
            break;
        }
        break;
    /* a button animation is playing */
    case 2:
        switch (self->procId) {
        case 0:
            MenuData_Draw(self->menuData);
            CDekkiTuneMenuView_Draw(self->view, SceneManager_GetLayer(g_sceneManager, 0x12), 1);
            break;
        case 5:
        case 6:
            MenuDialogYesNo_Draw(self->confirmDialog, layer, 1);
            MenuData_Draw(self->menuData);
            break;
        }
        break;
    }
}
}

#pragma cplusplus reset
