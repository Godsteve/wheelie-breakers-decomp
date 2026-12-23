/* game/menu/tune_dekki_tune_menu__800D6B48.c: CDekkiTuneMenu_WaitLoad. Belongs to game/menu/tune_dekki_tune_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800D6B48 size 0x280 proven: vtable slot +08 of RTTI class CDekkiTuneMenu */
#include "wb/menu.h"

typedef struct TuneMenuView {
    u8 unk0[0x284];
    u8 isRecipeNew;             /* 0x284 */
} TuneMenuView;
typedef struct TextId {
    s32 file;                   /* -1: no text */
    s32 group;
    s32 index;
} TextId;
typedef struct SaveSlot {
    s32 unk0;
    s32 cards[1];               /* 0x4 */
} SaveSlot;
extern void *gGameData;
extern void *gTextData;
extern void *gCardInfo;
extern void *gFontMgr;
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
    /* 0x18 */ TuneMenuView *view;
    /* 0x1C */ s32 menuCursor;
    /* 0x20 */ const char *titles[7];
    /* 0x3C */ void *confirmDialog;
    /* 0x40 */ s32 dialogCursor;
    /* 0x44 */ void *messageDialog;
    /* 0x48 */ const char *deckErrorText;
    /* 0x4C */ const char *confirmText[2];
};


extern "C" {
void *MenuDialogOk_ctor(void *self);
void MenuDialogOk_Load(void *self, void *menuData);
void MenuDialogOk_Start(void *self);
void *operator_new(u32 size, s32 heap);
void *MenuDialogYesNo_ctor(void *self);
void MenuDialogYesNo_Load(void *self, void *menuData);
void MenuDialogYesNo_Start(void *self);
SaveSlot *GameData_GetActiveSlot(void *self);
void MenuData_Update(void *self);
u32 MenuData_IsReady(void *self);
void MenuData_SetTitle(void *self, const char *title);
u32 TextData_IsReady(void *self);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
s32 CardInfo_Update(void *self);
u32 FontMgr_IsFontLoaded(void *self, s32 font);
void *CCardSet_ctorDeck(void *self, void *cardInfo, void *saveCards, s32 deckMax);
void *CDekkiTuneMenuView_ctor(void *self);
void CDekkiTuneMenuView_Create(TuneMenuView *self, void *menuData);
void CDekkiTuneMenuView_Init(TuneMenuView *self);
s32 CDekkiTuneMenu_HasNewRecipe(TuneMenu *self);

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
static inline s32 CDekkiTuneMenu_IsLoaded(TuneMenu *self, void *textData) {
    void *fontMgr;
    void *cardInfo;
    s32 isReady;

    cardInfo = gCardInfo;
    fontMgr = gFontMgr;
    MenuData_Update(self->menuData);
    isReady = 0;
    if (TextData_IsReady(textData) == 1 && CardInfo_Update(cardInfo) == 0 && MenuData_IsReady(self->menuData) == 1
        && FontMgr_IsFontLoaded(fontMgr, 1) == 1 && FontMgr_IsFontLoaded(fontMgr, 2) == 1) {
        isReady = 1;
    }
    return isReady;
}

/* Waits for the files of the deck tuning menu and then builds it: card set from the save, screen titles, menu
 * view, yes/no dialog and message window. Returns 1 when ready. */
s32 CDekkiTuneMenu_WaitLoad(TuneMenu *self) {
    void *textData = gTextData;
    s32 i;

    if (CDekkiTuneMenu_IsLoaded(self, textData)) {
        /* everything was already built */
        if (self->unk7 == 1) {
            return 1;
        }
        self->proc = self; /* the menu itself is the first screen */
        {
            /* deck and trunk of the player; a deck may hold 35 cards here */
            SaveSlot *slot = GameData_GetActiveSlot(gGameData);
            void *cardSet = operator_new(0x33F8, 1);

            if (cardSet != NULL) {
                cardSet = CCardSet_ctorDeck(cardSet, gCardInfo, slot->cards, 35);
            }
            self->cardSet = (CCardSet *)cardSet;
        }
        {
            /* title of each screen, -1 = no title */
            TextId titleIds[7] = {
                {17, 0, 1461}, {17, 0, 1411}, {17, 0, 1584}, {17, 0, 1584}, {17, 0, 1306}, {-1, 0, -1}, {-1, 0, -1},
            };

            for (i = 0; i < 7; i++) {
                if (titleIds[i].file != -1) {
                    self->titles[i] = TextData_GetText(textData, titleIds[i].file, titleIds[i].group, titleIds[i].index);
                }
            }
        }
        if (self->titles[self->procId] != NULL) {
            MenuData_SetTitle(self->menuData, self->titles[self->procId]);
        }
        {
            /* view with the menu buttons */
            void *view = operator_new(0x288, 1);

            if (view != NULL) {
                view = CDekkiTuneMenuView_ctor(view);
            }
            self->view = (TuneMenuView *)view;
        }
        CDekkiTuneMenuView_Create(self->view, self->menuData);
        CDekkiTuneMenuView_Init(self->view);
        /* NEW mark on the entry for loading a recipe */
        if (CDekkiTuneMenu_HasNewRecipe(self)) {
            self->view->isRecipeNew = 1;
        }
        {
            /* yes/no dialog for "undo changes" and "remove all cards" */
            void *dialog = operator_new(0x134, 1);

            if (dialog != NULL) {
                dialog = MenuDialogYesNo_ctor(dialog);
            }
            self->confirmDialog = dialog;
        }
        MenuDialogYesNo_Load(self->confirmDialog, self->menuData);
        MenuDialogYesNo_Start(self->confirmDialog);
        self->confirmText[0] = TextData_GetText(gTextData, 17, 0, 1606);
        self->confirmText[1] = TextData_GetText(gTextData, 17, 0, 1609);
        /* remember that the menu is built */
        self->unk7 = 1;
        {
            /* window for the message that the deck has too few cards */
            void *dialog = operator_new(0xEC, 1);

            if (dialog != NULL) {
                dialog = MenuDialogOk_ctor(dialog);
            }
            self->messageDialog = dialog;
        }
        MenuDialogOk_Load(self->messageDialog, self->menuData);
        MenuDialogOk_Start(self->messageDialog);
        self->deckErrorText = TextData_GetText(gTextData, 17, 0, 1455);
        return 1;
    }
    return 0;
}
}
#pragma cplusplus reset
