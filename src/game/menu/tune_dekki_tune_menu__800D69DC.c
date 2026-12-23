/* game/menu/tune_dekki_tune_menu__800D69DC.c: CDekkiTuneMenu_Load. Belongs to game/menu/tune_dekki_tune_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800D69DC size 0xB8 proven: starts text, card info, fonts, menu loads */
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
    /* 0x1C */ s32 menuCursor;
    /* 0x20 */ s32 titles[7];
    /* 0x3C */ void *confirmDialog;
    /* 0x40 */ s32 dialogCursor;
    /* 0x44 */ struct MessageDialog *messageDialog;
    /* 0x48 */ s32 deckErrorText;
    /* 0x4C */ s32 confirmText[2];
};

extern "C" {
s32 TextData_Create(void);
void CardInfo_Create(void *self);
void CardInfo_Load(void *self, const char *path);
void FontMgr_LoadFont(void *self, s32 font);
void MenuData_Create(void);
void MenuData_Load(void *self);
void LayoutText_CreateInstance(void);
void *memset(void *dst, s32 value, u32 size);
extern void *gCardInfo;
extern void *gFontMgr;
extern void *gMenuData;
extern const char lbl_80257B10[]; /* "/Card/CardInfo.dat" */

/* Clears the deck tuning menu and starts loading what it needs: texts, card data, two fonts and the common menu
 * data. */
void CDekkiTuneMenu_Load(TuneMenu *self) {
    void *fontMgr;

    TextData_Create();
    /* proc is the active screen */
    self->proc = self; /* the menu itself is the first screen */
    self->unk7 = 0;
    self->menuData = NULL;
    self->state = 0;
    self->procId = 0;
    self->editTab = 0;
    self->editCursor = 0;
    self->cardSet = NULL;
    self->confirmDialog = NULL;
    self->menuCursor = 0;
    memset(self->titles, 0, sizeof(self->titles));
    CardInfo_Create(gCardInfo);
    CardInfo_Load(gCardInfo, lbl_80257B10);
    fontMgr = gFontMgr;
    FontMgr_LoadFont(fontMgr, 1);
    FontMgr_LoadFont(fontMgr, 2);
    MenuData_Create();
    self->menuData = gMenuData;
    MenuData_Load(self->menuData);
    LayoutText_CreateInstance();
}
}
#pragma cplusplus reset
