/* game/menu/tune_dwhell_tune_menu__800DC67C.c: CDwhellTuneMenu_SetProc. Belongs to game/menu/tune_dwhell_tune_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800DC67C size 0x184 proven: deletes sub screen, creates select or edit main */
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
    /* 0x1C */ const char *titles[3];
};

extern "C" {
typedef struct TuneCngMain {
    /* 0x00 */ void **vtable;
    /* 0x04 */ u8 unk4[0xC];
    /* 0x10 */ s8 cursor;
    /* 0x11 */ u8 unk11[0xF];
    /* 0x20 */ s16 bikeIds[16];
} TuneCngMain;

typedef struct SaveSlot {
    /* 0x00 */ u8 unk0[0x44];
    /* 0x44 */ s32 bikeId;
} SaveSlot;

extern void *gGameData;
extern void *gMenuData;
SaveSlot *GameData_GetActiveSlot(void *self);
void *operator_new(u32 size, s32 heap);
TuneProc *CDwhellTuneEditMain_ctor(void *memory);
TuneProc *CDwhellTuneCngMain_ctor(void *memory);
void dtor_800C96C8(TuneProc *self, s32 flag);
void CDwhellTuneMenuView_UpdateHelp(void *self);
void MenuData_SetTitle(void *self, const char *title);
void MenuData_SetHelpVisible(void *self, s32 visible);

/* Changes the active screen of the Duel Runner tuning menu: 0 the menu, 1 edit parts, 2 change the Duel Runner.
 * The old screen is deleted. */
void CDwhellTuneMenu_SetProc(DwhellTuneMenu *self, s32 procState) {
    if (procState != self->procState && procState < 3) {
    switch (self->procState) {
    case 0:
    case 1:
        break;
    case 2: {
        /* leaving the change screen: store the chosen Duel Runner in the save slot */
        TuneCngMain *change = (TuneCngMain *)self->proc;
        SaveSlot *slot = GameData_GetActiveSlot(gGameData);
        slot->bikeId = change->bikeIds[change->cursor];
        break;
    }
    }
    /* delete the old screen */
    if (self->procState != 0) {
        self->proc->release();
        if (self->proc != NULL) {
            dtor_800C96C8(self->proc, 1);
            self->proc = NULL;
        }
    }
    MenuData_SetTitle(self->menuData, self->titles[self->state]);
    MenuData_SetHelpVisible(gMenuData, 1);
    switch (procState) {
    case 0:
        self->proc = self;
        CDwhellTuneMenuView_UpdateHelp(self->menuView);
        break;
    default:
        self->proc = NULL;
        self->state = 0;
        /* create the new screen */
        switch (procState) {
        case 1: {
            TuneProc *proc = (TuneProc *)operator_new(0x32C, 1);
            if (proc != NULL) {
                proc = CDwhellTuneEditMain_ctor(proc);
            }
            self->proc = proc;
            break;
        }
        case 2: {
            TuneProc *proc = (TuneProc *)operator_new(0x40, 1);
            if (proc != NULL) {
                proc = CDwhellTuneCngMain_ctor(proc);
            }
            self->proc = proc;
            /* the change screen has no help line */
            MenuData_SetHelpVisible(gMenuData, 0);
            break;
        }
        }
        /* creating it failed: stay in the menu */
        if (self->proc == NULL) {
            self->proc = self;
            procState = 0;
        }
        break;
    }
    self->procState = procState;
    }
}
}

#pragma cplusplus reset
