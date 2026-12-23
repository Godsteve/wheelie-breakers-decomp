/* game/menu/cardshop_card_shop__800CAEB4.c: CCardShop_DrawList. Belongs to game/menu/cardshop_card_shop.c, kept apart because its declarations differ from its neighbours'. */
/* 800CAEB4 size 0x56C tested: fills 4 slots, draws panel, money | live: off: list, detail and money gone */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
#pragma use_lmw_stmw off
extern "C" {
typedef struct CardShop {
    s32 unk0;
    CCardSet *cardSet;          /* 0x04 */
    void *menuData;             /* 0x08 */
    void *listPanel;            /* 0x0C CCardListPanel */
    struct YesNoWindow *dialog; /* 0x10 */
    void *shopList;             /* 0x14 */
    CScrollList *scrollList;    /* 0x18 */
    u8 category;                /* 0x1C */
    struct {
        void *model;
        CTextPaneSet *pos;
    } windows[1];               /* 0x20 */
    CTextPaneSet *layoutPanes;  /* 0x28 */
    CCardDetailPanel *detail;   /* 0x2C */
    const char *texts[2];       /* 0x30 word before a price, unit of money */
    s32 money;                  /* 0x38 */
    const char *title;          /* 0x3C */
    const char *helpText;       /* 0x40 */
    const char *helpTextClassic; /* 0x44 */
    CButtonGuide *buttonGuide;  /* 0x48 */
    Vec3f scale;                /* 0x4C */
    void *res;                  /* 0x58 */
    s32 classicHelp;            /* 0x5C */
} CardShop;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;                  /* 0x18 */
} Graphics;
extern Graphics *g_graphics;
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flag);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *trans);
void Mtx34_Scale(Mtx34 *self, const VEC3 *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, VEC3 *scale);
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
typedef struct CardRecord {
    u8 unk0[0x28];
    s32 price;                  /* 0x28 */
} CardRecord;
extern void *gCardInfo;
extern const char lbl_80256BF8[]; /* 0x19, 0x24, 0x2D, 0x34, 0x39: "%d" with leading spaces, 0x3C "%s %s", 0x42 "%s %s %s" */
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
s32 sprintf(char *dst, const char *format, ...);
CardRecord *CardInfo_GetCard(void *self, s32 card);
s32 CCardSet_GetStockCount(CCardSet *self, s32 card);
s32 CCardSet_GetDeckCount(CCardSet *self, s32 card);
s32 CCardShopList_IsNew(void *self, u8 card);
void CCardShopList_ClearNew(void *self, u32 card, s32 isNew);
s32 CScrollList_NextVisible(CScrollList *self);
s32 CScrollList_GetCursorItem(CScrollList *self);
s16 CScrollList_GetCursorIndex(CScrollList *self);
void CCardListPanel_ClearSlots(void *self);
void CCardListPanel_SetSlotCard(void *self, u8 slot, s32 card, s32 deckCount, s32 stockCount, s32 showLock, s32 isNew, s32 isLocked);
s32 CCardListPanel_SetCursor(void *self, u8 slot, s32 card);
void CCardListPanel_SetScrollRate(void *self, s32 position, s32 count);
void CCardListPanel_Draw(void *self);
s32 CCardListPanel_GetSlotLock(void *self, u8 slot);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);
void CCardDetailPanel_DrawCard(CCardDetailPanel *self, u8 card, const VEC3 *pos, s32 isNew);
void CCardDetailPanel_DrawFrame(CCardDetailPanel *self);
void CButtonGuide_Draw(CButtonGuide *self);

/* 0: five copies are owned already, 1: too expensive, 2: no card, 3: can be bought */
static inline u8 CardShop_GetState(CardShop *self, s32 card) {
    if (card == -1) {
        return 2;
    }
    s32 deckCount = CCardSet_GetDeckCount(self->cardSet, card);
    s32 stockCount = CCardSet_GetStockCount(self->cardSet, card);
    if (stockCount + deckCount >= 5) {
        return 0;
    }
    CardRecord *record = CardInfo_GetCard(gCardInfo, card);
    return (u32)self->money < (u32)record->price ? 1 : 3;

}

/* Writes a price with leading spaces, so that all prices end at the same place. */
static inline void PrintPrice(char *text, s32 price) {
    if (price <= 9) {
        sprintf(text, lbl_80256BF8 + 0x19, price);
    } else if (price <= 99) {
        sprintf(text, lbl_80256BF8 + 0x24, price);
    } else if (price <= 999) {
        sprintf(text, lbl_80256BF8 + 0x2D, price);
    } else if (price <= 9999) {
        sprintf(text, lbl_80256BF8 + 0x34, price);
    } else {
        sprintf(text, lbl_80256BF8 + 0x39, price);
    }
}

static inline void CScrollList_Rewind(CScrollList *list) {
    list->iter = list->top;
    list->unk4 = 0;
}

/* Draws the list of the cards on sale, the money, the price and the data of the chosen card. */
void CCardShop_DrawList(CardShop *self) {
    s32 card; s32 value;

    CCardListPanel_ClearSlots(self->listPanel);
    CScrollList_Rewind(self->scrollList);
    for (s32 slot = 0; (card = CScrollList_NextVisible(self->scrollList)) != -1; slot++) {
        s32 isLocked = 0;

        if (CardShop_GetState(self, card) == 0) {
            isLocked = 1;
        }
        s32 isNew = CCardShopList_IsNew(self->shopList, card);
        value = CCardSet_GetStockCount(self->cardSet, card);
        CCardListPanel_SetSlotCard(self->listPanel, slot, card, CCardSet_GetDeckCount(self->cardSet, card), value, 0, isNew, isLocked);
    }
    CCardShopList_ClearNew(self->shopList, (u8)CScrollList_GetCursorItem(self->scrollList), 0);
    {
        value = self->scrollList->cursor;
        CCardListPanel_SetCursor(self->listPanel, value, CScrollList_GetCursorItem(self->scrollList));
    }
    {
        s32 count = self->scrollList->count; CCardListPanel_SetScrollRate(self->listPanel, CScrollList_GetCursorIndex(self->scrollList), count);
    }
    CCardListPanel_Draw(self->listPanel);

    void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);
    Mtx34 mtx; VEC3 pos;
    Mtx34_ctor(&mtx);
    for (s32 i = 0; i < 1; i++) {
        if (self->windows[i].pos != NULL) {
            memcpy(&pos, &self->windows[i].pos->pos, sizeof(pos));
            if (g_graphics->isWide) {
                pos.x = (pos.x - 320.0f) * self->scale.x + 320.0f;
            }
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, (VEC3 *)&self->scale);
            Model_DrawMtx(self->windows[i].model, layer, &mtx, NULL);
        }
    }

    char text[0x80];
    memset(text, 0, sizeof(text));
    {
        char money[0x80];

        memset(money, 0, sizeof(money));
        PrintPrice(money, self->money);
        sprintf(text, lbl_80256BF8 + 0x3C, money, self->texts[1]);
    }
    CTextPane_DrawText(CTextPaneSet_GetPane(self->layoutPanes, 1), text, 0, 0xFFFFFFFF);
    if (!CCardListPanel_GetSlotLock(self->listPanel, self->scrollList->cursor)) {
        char number[0x80];

        memset(text, 0, 0x20);
        s32 price = 0; u8 c = CScrollList_GetCursorItem(self->scrollList); if (c < 126) price = CardInfo_GetCard(gCardInfo, c)->price;
        memset(number, 0, sizeof(number));
        PrintPrice(number, price);
        sprintf(text, lbl_80256BF8 + 0x42, self->texts[0], number, self->texts[1]);
        CTextPane_DrawText(CTextPaneSet_GetPane(self->layoutPanes, 0), text, 0, 0xFFFFFFFF);
    }

    s32 isDrawn = 0;
    if (CScrollList_GetCursorItem(self->scrollList) != -1) {
        s32 cursorCard = (u8)CScrollList_GetCursorItem(self->scrollList);

        if (CardShop_GetState(self, cursorCard) != 2) {
            memcpy(&pos, &self->layoutPanes[2].pos, sizeof(pos));
            CCardDetailPanel_DrawCard(self->detail, cursorCard, &pos, CCardShopList_IsNew(self->shopList, cursorCard));
            isDrawn = 1;
        }
    }
    if (!isDrawn) {
        CCardDetailPanel_DrawFrame(self->detail);
    }
    CButtonGuide_Draw(self->buttonGuide);
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
