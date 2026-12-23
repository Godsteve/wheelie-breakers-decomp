/* game/menu/tune_dwhell_tune_menu__800DC4E0.c: CDwhellTuneMenu_Exec. Belongs to game/menu/tune_dwhell_tune_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800DC4E0 size 0xEC proven: vtable slot +0c of RTTI class CDwhellTuneMenu */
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
    /* 0x08 */ TuneProc *proc;
    /* 0x0C */ void *view;
    /* 0x10 */ void *menuData;
    /* 0x14 */ void *menuView;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 titles[21];
    /* 0x70 */ u8 editDone;
};

extern "C" {
void CDwhellTuneMenu_SetProc(DwhellTuneMenu *self, s32 procState);
void CDwhellTuneMenuView_NopDCDEC(void *self);

/* Runs one frame of the Duel Runner tuning menu. state 0 waits for the active screen to load, state 1 runs it.
 * The menu itself is never shown: it opens the edit screen at once, and returns 0 after that screen was closed. */
s32 CDwhellTuneMenu_Exec(DwhellTuneMenu *self) {
    switch (self->state) {
    case 0:
        if (self->proc->waitLoad() == 0) {
            break;
        }
        self->state = 1;
        /* fallthrough */
    case 1:
        switch (self->procState) {
        case 0:
            /* first time: open the edit screen; afterwards leave */
            if (!self->editDone) {
                CDwhellTuneMenu_SetProc(self, 1);
            } else {
                return 0;
            }
            CDwhellTuneMenuView_NopDCDEC(self->menuView);
            return 1;
        case 1:
        case 2:
            /* the screen was closed */
            if (self->proc->exec() == 0) {
                CDwhellTuneMenu_SetProc(self, 0);
                self->editDone = 1;
            }
            break;
        }
        break;
    }
    return 1;
}
}

#pragma cplusplus reset
