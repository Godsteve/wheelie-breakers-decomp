/* game/menu/save_wii_remote_save.c  0x800DF728-0x800DF91C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *CTextPaneSet_dtor(CTextPaneSet *self, s32 arg1);
s32 CWiiRemoteSaveView_dtor(s32 arg0, s32 arg1);
void CWiiRemoteSave_Release(void *arg0);
void *CWiiRemoteSave_ctor(void *arg0);
s32 CWiiRemoteSave_dtor(s32 arg0, s32 arg1);
s32 CYesNoWindow_dtor(s32 arg0, s32 arg1);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);
void *MenuDialogYesNo_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);

/* 800DF728 size 0x64 tested: 0x90 object of CWiiRemoteSaveTask | live: one call when Save to Wii Remote opens; the object goes to WaitLoad, Exec and Draw */
void *CWiiRemoteSave_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    M2C_FIELD(arg0, s8 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s8 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    M2C_FIELD(arg0, s8 *, 0x45) = 0;
    memset(arg0 + 0x5C, 0, 8);
    return arg0;
}

/* 800DF78C size 0x54 proven: Release then delete */
s32 CWiiRemoteSave_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CWiiRemoteSave_Release((void *) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 800DF7E0 size 0xC0 proven: frees view, dialogs, panes */
void CWiiRemoteSave_Release(void *arg0) {
    CTextPaneSet *temp_r3_4;
    s32 temp_r0;
    s32 temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x3C);
    if (temp_r0 != 0) {
        CWiiRemoteSaveView_dtor(temp_r0, 1);
        M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x48);
    if (temp_r3 != 0) {
        CYesNoWindow_dtor(temp_r3, 1);
        M2C_FIELD(arg0, s32 *, 0x48) = 0;
    }
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x4C);
    if (temp_r3_2 != NULL) {
        MenuDialogYesNo_dtor(temp_r3_2, 1);
        M2C_FIELD(arg0, void **, 0x4C) = NULL;
    }
    temp_r3_3 = M2C_FIELD(arg0, void **, 0x50);
    if (temp_r3_3 != NULL) {
        MenuDialogOk_dtor(temp_r3_3, 1);
        M2C_FIELD(arg0, void **, 0x50) = NULL;
    }
    temp_r3_4 = M2C_FIELD(arg0, CTextPaneSet **, 0x58);
    if (temp_r3_4 != NULL) {
        CTextPaneSet_dtor(temp_r3_4, 1);
        M2C_FIELD(arg0, CTextPaneSet **, 0x58) = NULL;
    }
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
}

/* 800DF8A0 size 0x7C proven: starts loads */
typedef struct RemoteSave {
    /* 0x00 */ u8 unk0[0x34];
    /* 0x34 */ u8 state;
    /* 0x38 */ void *menuData;
} RemoteSave;

extern void *gFontMgr;
extern void *gMenuData;
void MenuData_Load(void *self);

/* Starts loading what the "write to Wii Remote" screen needs: texts, two fonts and the common menu data. Does
 * nothing if it was already started. */
void CWiiRemoteSave_Load(RemoteSave *self) {
    void *fontMgr;

    if (self->state == 0) {
        TextData_Create();
        fontMgr = gFontMgr;
        FontMgr_LoadFont(fontMgr, 1);
        FontMgr_LoadFont(fontMgr, 2);
        MenuData_Create();
        self->menuData = gMenuData;
        MenuData_Load(self->menuData);
        LayoutText_CreateInstance();
        CWiiRemoteSave_SetState(self, 1);
    }
}
