/* game/menu/tune_dwhell_tune_menu__800DC5CC.c: CDwhellTuneMenu_Draw. Belongs to game/menu/tune_dwhell_tune_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800DC5CC size 0xB0 proven: vtable slot +10 of RTTI class CDwhellTuneMenu */
#include "wb/menu.h"

#pragma cplusplus on

class TuneProc {
public:
    virtual s32 waitLoad();
    virtual s32 exec();
    virtual void draw();
    virtual void release();
};

class DwhellTuneMenu : public TuneProc {
public:
    /* 0x04 */ u8 state;
    /* 0x05 */ u8 procState;
    /* 0x06 */ u8 procId;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ TuneProc *proc;
    /* 0x0C */ void *view;
    /* 0x10 */ void *menuData;
};

extern "C" {
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void MenuData_Draw(void *self);

/* Draws the common menu parts and the active screen of the Duel Runner tuning menu. Nothing is drawn for the
 * menu itself. */
void CDwhellTuneMenu_Draw(DwhellTuneMenu *self) {
    switch (self->state) {
    case 0:
        if (self->procState != 0) {
            MenuData_Draw(self->menuData);
            SceneManager_GetLayer(g_sceneManager, 0x12);
        }
        break;
    case 1:
        MenuData_Draw(self->menuData);
        switch (self->procState) {
        case 0:
            SceneManager_GetLayer(g_sceneManager, 0x12);
            break;
        case 1:
        case 2:
            self->proc->draw();
            break;
        }
        break;
    }
}
}

#pragma cplusplus reset
