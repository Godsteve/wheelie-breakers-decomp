/* game/menu/tune_dwhell_tune_menu__800DC2B0.c: CDwhellTuneMenu_WaitLoad. Belongs to game/menu/tune_dwhell_tune_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800DC2B0 size 0x230 proven: vtable slot +08 of RTTI class CDwhellTuneMenu */
#include "wb/menu.h"

#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct TextRef {
    /* 0x0 */ s32 file;
    /* 0x4 */ s32 group;
    /* 0x8 */ s32 index;
} TextRef; /* size 0xC */
typedef struct DwhellTuneMenu {
    /* 0x00 */ void **vtable;
    /* 0x04 */ u8 state;
    /* 0x05 */ u8 procState;
    /* 0x06 */ u8 loaded;
    /* 0x08 */ struct DwhellTuneMenu *proc;
    /* 0x0C */ void *view;
    /* 0x10 */ void *menuData;
    /* 0x14 */ void *menuView;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ const char *titles[3];
    /* 0x28 */ const char *partTexts[18];
    /* 0x70 */ u8 editDone;
} DwhellTuneMenu;

typedef struct TitleTextTable {
    TextRef refs[3];
} TitleTextTable;

typedef struct PartTextTable {
    TextRef refs[18];
} PartTextTable;

extern const TitleTextTable lbl_80257CA0;
extern const PartTextTable lbl_80257CC8;
extern void *gTextData;
extern void *gCardInfo;
extern void *gFontMgr;
extern void *gGameData;
void MenuData_Update(void *self);
u32 TextData_IsReady(void *self);
s32 CardInfo_Update(void *self);
u32 MenuData_IsReady(void *self);
u32 FontMgr_IsFontLoaded(void *self, s32 font);
void *GameData_GetActiveSlot(void *self);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetTitle(void *self, const char *title);
void MenuData_SetHelpText(void *self, const char *text);
void *operator_new(u32 size, s32 heap);
void *CDwhellTuneMenuView_ctor(void *self);
void CDwhellTuneMenuView_Create(void *self, void *menuData);
void CDwhellTuneMenuView_Init(void *self);
void CDwhellTuneMenuView_UpdateHelp(void *self);
void CDwhellTuneMenuView_SetF8(void *self, s32 value);

static inline s32 CDwhellTuneMenu_IsLoaded(DwhellTuneMenu *self) {
    void *textData = gTextData;
    void *fontMgr;
    void *cardInfo = gCardInfo;
    s32 ready;

    fontMgr = gFontMgr;
    MenuData_Update(self->menuData);
    ready = 0;
    if (TextData_IsReady(textData) == 1 && CardInfo_Update(cardInfo) == 0 && MenuData_IsReady(self->menuData) == 1
        && FontMgr_IsFontLoaded(fontMgr, 1) == 1 && FontMgr_IsFontLoaded(fontMgr, 2) == 1) {
        ready = 1;
    }
    return ready;
}

/* Waits for the files of the Duel Runner tuning menu and then builds it: titles, menu view and the names of the
 * Duel Runners. Returns 1 when ready. */
s32 CDwhellTuneMenu_WaitLoad(DwhellTuneMenu *self) {
    void *textData = gTextData;
    void *view;
    s32 i;

    if (CDwhellTuneMenu_IsLoaded(self)) {
        /* everything was already built */
        if (self->loaded == 1) {
            return 1;
        }
        self->proc = self;
        GameData_GetActiveSlot(gGameData);
        {
            TitleTextTable table = lbl_80257CA0;

            /* title of each screen, -1 = no title */
            for (i = 0; i < 3; i++) {
                if (table.refs[i].file != -1) {
                    self->titles[i] = TextData_GetText(textData, table.refs[i].file, table.refs[i].group, table.refs[i].index);
                }
            }
        }
        if (self->titles[self->procState] != NULL) {
            MenuData_SetTitle(self->menuData, self->titles[self->procState]);
        }
        MenuData_SetHelpText(self->menuData, NULL);
        /* view with the menu buttons */
        view = operator_new(0x108, 0);
        if (view != NULL) {
            view = CDwhellTuneMenuView_ctor(view);
        }
        self->menuView = view;
        CDwhellTuneMenuView_Create(self->menuView, self->menuData);
        CDwhellTuneMenuView_Init(self->menuView);
        CDwhellTuneMenuView_UpdateHelp(self->menuView);
        CDwhellTuneMenuView_SetF8(self->menuView, 2);
        self->loaded = 1;
        {
            PartTextTable table;
            /* names of the Duel Runners; -1 = no fixed name */
            table = lbl_80257CC8;

            for (i = 0; i < 18; i++) {
                self->partTexts[i] = TextData_GetText(gTextData, table.refs[i].file, table.refs[i].group, table.refs[i].index);
            }
        }
        return 1;
    }
    return 0;
}
#pragma pop
