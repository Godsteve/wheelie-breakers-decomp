/* game/menu/cardshop_card_shop__800C9D98.c: CCardShop_WaitLoad. Belongs to game/menu/cardshop_card_shop.c, kept apart because its declarations differ from its neighbours'. */
/* 800C9D98 size 0x32C proven: polls all loads then creates objects, returns 1 when done */
#include "wb/menu.h"

typedef struct GameDataPad {
    /* 0x0000 */ u8 unk0[0x7B35];
    /* 0x7B35 */ u8 modified;
    /* 0x7B36 */ u8 player;
    /* 0x7B37 */ u8 unk7B37;
    /* 0x7B38 */ s32 pad;
} GameDataPad;

extern GameDataPad *gGameData;
extern void *g_padManager;
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
s32 Pad_HasClassic(void *self, s32 pad);

typedef struct CardShop {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ void *cardSet;
    /* 0x08 */ void *menuData;
    /* 0x0C */ CCardListPanel *listPanel;
    /* 0x10 */ void *dialog;
    /* 0x14 */ void *shopList;
    /* 0x18 */ CScrollList *scrollList;
    /* 0x1C */ u8 category;
    /* 0x1D */ u8 unk1D[0xB];
    /* 0x28 */ u8 *layoutPanes;
    /* 0x2C */ u8 unk2C[0xC];
    /* 0x38 */ s32 money;
    /* 0x3C */ const char *title;
    /* 0x40 */ const char *helpText;
    /* 0x44 */ const char *helpTextClassic;
    /* 0x48 */ CButtonGuide *buttonGuide;
    /* 0x4C */ u8 unk4C[0xC];
    /* 0x58 */ void *res;
    /* 0x5C */ s32 classicHelp;
} CardShop;

typedef struct SaveSlot {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ u8 data[0x874];
    /* 0x878 */ s32 money;
} SaveSlot;

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

extern void *gCardInfo;
extern void *gFontMgr;
extern void *gTextData;
void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *self, s32 group, s32 kind, s32 id);
u32 TextData_IsReady(void *self);
s32 CardInfo_Update(void *self);
void MenuData_Update(void *self);
u32 MenuData_IsReady(void *self);
void MenuData_SetTitle(void *self, const char *title);
void *MenuData_GetFile(void *self, s32 index);
u32 FontMgr_IsFontLoaded(void *self, s32 font);
extern GraphicsSystem *g_graphics;
extern const char lbl_80256BF8[];
SaveSlot *GameData_GetActiveSlot(void *self);
void MenuData_SetHelpText(void *self, const char *text);
void *G3dResource_ctor(void *self, void *file);
void *CYesNoWindow_ctor(void *self);
void CCardInfoWindow_CreateInstance(void);
void *Model_ctorResByName(void *self, void *res, const char *name);
void *CCardSet_ctorDeck(void *self, void *cardInfo, void *saveData, s32 deckSize);
void *CCardShopList_ctor(void *self, void *cardInfo);
void CCardShopList_SetFilter(void *self, u32 category);
s32 *CCardShopList_GetIdArray(void *self);
s32 CCardShopList_GetCount(void *self);
s32 CCardShopList_CountCategory(void *self, u8 category);
void *CScrollList_ctor(void *self);
void CScrollList_Set(CScrollList *self, s32 *items, s32 count, s32 rows, s32 emptyValue);
void CCardShop_CreateLayout(CardShop *self);
void CCardShop_CreateListPanel(CardShop *self, void *model);
void CCardListPanel_SetTabCount(CCardListPanel *self, u8 tab, s32 count);
void CCardShop_SetState(CardShop *self, s32 state);
void *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetPos(CButtonGuide *self, void *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);

/* Waits for the files of the shop. When everything is there it builds the screen (card set, shop list, dialog,
 * layout, panel and button guide) and returns 1; before that it returns 0. */
s32 CCardShop_WaitLoad(CardShop *self) {
    s32 cardCount;
    void *textData = gTextData;
    void *cardInfo = gCardInfo;
    void *fontMgr = gFontMgr;
    s32 ready;

    MenuData_Update(self->menuData);
    ready = 0;
    /* CardInfo_Update returns 0 when the card data is complete. */
    if (TextData_IsReady(textData) == 1 && CardInfo_Update(cardInfo) == 0 && MenuData_IsReady(self->menuData) == 1
        && FontMgr_IsFontLoaded(fontMgr, 1) == 1 && FontMgr_IsFontLoaded(fontMgr, 2) == 1) {
        ready = 1;
    }
    if (ready) {
        SaveSlot *slot;
        void *res;
        void *cardSet;
        void *shopList;
        void *scrollList;
        void *dialog;
        void *buttonGuide;
        void *panelModel;

        res = operator_new(4, 1);
        if (res != NULL) {
            res = G3dResource_ctor(res, MenuData_GetFile(self->menuData, 0));
        }
        self->res = res;
        CCardInfoWindow_CreateInstance();
        /* The cards of the player. */
        slot = GameData_GetActiveSlot(gGameData);
        cardSet = operator_new(0x33F8, 1);
        if (cardSet != NULL) {
            cardSet = CCardSet_ctorDeck(cardSet, gCardInfo, slot->data, 25);
        }
        self->cardSet = cardSet;
        self->money = slot->money;
        /* The shop shows at most 99999. */
        if (self->money >= 99999) {
            self->money = 99999;
        }
        /* The cards on sale. */
        shopList = operator_new(0xC, 1);
        if (shopList != NULL) {
            shopList = CCardShopList_ctor(shopList, gCardInfo);
        }
        self->shopList = shopList;
        CCardShopList_SetFilter(self->shopList, self->category);
        scrollList = operator_new(0x18, 1);
        if (scrollList != NULL) {
            scrollList = CScrollList_ctor(scrollList);
        }
        self->scrollList = scrollList;
        cardCount = CCardShopList_GetCount(self->shopList);
        /* Four rows are visible at a time. */
        CScrollList_Set(self->scrollList, CCardShopList_GetIdArray(self->shopList), cardCount, 4, 0xFF);
        /* Title and help lines. */
        self->title = TextData_GetText(gTextData, 0x11, 1, 0x586);
        self->helpText = TextData_GetText(gTextData, 0x11, 0, 0x5F4);
        self->helpTextClassic = TextData_GetText(gTextData, 0x11, 0, 0x1EFE);
        MenuData_SetTitle(self->menuData, self->title);
        /* The help line depends on the controller in use. */
        self->classicHelp = Pad_HasClassic(g_padManager, gGameData->pad);
        if (self->classicHelp != 0) {
            MenuData_SetHelpText(self->menuData, self->helpTextClassic);
        } else {
            MenuData_SetHelpText(self->menuData, self->helpText);
        }
        /* The dialog that asks before buying. */
        dialog = operator_new(0xC0, 1);
        if (dialog != NULL) {
            dialog = CYesNoWindow_ctor(dialog);
        }
        self->dialog = dialog;
        CCardShop_CreateLayout(self);
        /* This model is only read to place the list; it is freed again below. */
        panelModel = operator_new(0x34, 1);
        if (panelModel != NULL) {
            panelModel = Model_ctorResByName(panelModel, self->res, lbl_80256BF8 + 0x13); /* "e5000" */
        }
        CCardShop_CreateListPanel(self, panelModel);
        CCardListPanel_SetTabCount(self->listPanel, self->category, CCardShopList_CountCategory(self->shopList, self->category));
        if (panelModel != NULL) {
            Model_dtor(panelModel, 1);
        }
        /* State 2: choose a card. */
        CCardShop_SetState(self, 2);
        buttonGuide = operator_new(0x2C, 1);
        if (buttonGuide != NULL) {
            buttonGuide = CButtonGuide_ctor(buttonGuide, 0x13, self->menuData);
        }
        self->buttonGuide = buttonGuide;
        CButtonGuide_SetPos(self->buttonGuide, self->layoutPanes + 0x14);
        CButtonGuide_SetWide(self->buttonGuide, g_graphics->widescreen);
        return 1;
    }
    return 0;
}
