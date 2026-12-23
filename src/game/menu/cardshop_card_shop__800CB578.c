/* game/menu/cardshop_card_shop__800CB578.c: CCardShop_SetDialogText. Belongs to game/menu/cardshop_card_shop.c, kept apart because its declarations differ from its neighbours'. */
/* 800CB578 size 0x23C tested: text group 17: price/confirm strings | live: off: buy dialog without texts */
#include "wb/menu.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma cplusplus on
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
    CTextPaneSet *unk2C;        /* 0x2C */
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
typedef struct YesNoWindow {
    u8 unk0[0x9C];
    s8 align;                   /* 0x9C */
    s8 cursor;                  /* 0x9D */
} YesNoWindow;
typedef struct CardRecord {
    u8 unk0[0x28];
    s32 price;                  /* 0x28 */
} CardRecord;
extern void *gCardInfo;
extern void *gTextData;
extern const char lbl_80256BF8[]; /* 0x42 "%s %s %s", 0x4B "%s %d", 0x51 "% 5d" */
void *memset(void *dst, s32 value, u32 size);
s32 sprintf(char *dst, const char *format, ...);
const char *TextData_GetText(void *self, s32 group, s32 sub, s32 id);
CardRecord *CardInfo_GetCard(void *self, s32 card);
const char *CardInfo_GetCardDetailName(void *self, s32 card);
s32 CCardSet_GetStockCount(CCardSet *self, s32 card);
s32 CCardSet_GetDeckCount(CCardSet *self, s32 card);
void CYesNoWindow_SetMessage(YesNoWindow *self, const char *text, CTextPane *pane, s8 align);
void CYesNoWindow_SetLine1(YesNoWindow *self, const char *text, s8 color, CTextPane *pane, s8 align);
void CYesNoWindow_SetLine2(YesNoWindow *self, const char *text, s8 color, CTextPane *pane, s8 align);

static char sLine1[0x80];
static char sLine2[0x80];
static char sMessage[0x80];

/* Fills the dialog of the shop. kind 0: not enough money, 1: message after a card was bought, 2: question
 * before buying. The last two also show the number of owned copies and the price. */
void CCardShop_SetDialogText(CardShop *self, s32 card, s32 kind) {
    void *cardInfo;
    s32 ownedCount;
    char price[0x80];

    memset(sLine1, 0, sizeof(sLine1));
    memset(sLine2, 0, sizeof(sLine2));
    memset(sMessage, 0, sizeof(sMessage));
    cardInfo = gCardInfo;
    switch (kind) {
    case 0:
        self->dialog->align = 0;
        self->dialog->cursor = 0;
        CYesNoWindow_SetMessage(self->dialog, TextData_GetText(gTextData, 0x11, 0, 0x1EF1), NULL, 0);
        break;
    case 1: {
        void *textData = gTextData;
        const char *cardName = CardInfo_GetCardDetailName(cardInfo, card);
        sprintf(sMessage, TextData_GetText(textData, 0x11, 0, 0x602), cardName);
    }
        /* fall through */
    case 2: {
        s32 stockCount = CCardSet_GetStockCount(self->cardSet, card);

        ownedCount = CCardSet_GetDeckCount(self->cardSet, card);
        ownedCount += stockCount;
        sprintf(sLine1, lbl_80256BF8 + 0x4B, TextData_GetText(gTextData, 0x11, 0, 0x5F9), ownedCount);
        CYesNoWindow_SetLine1(self->dialog, sLine1, 1, NULL, 0);
        memset(price, 0, sizeof(price));
        sprintf(price, lbl_80256BF8 + 0x51, CardInfo_GetCard(gCardInfo, card)->price);
        sprintf(sLine2, lbl_80256BF8 + 0x42, self->texts[0], price, self->texts[1]);
        CYesNoWindow_SetLine2(self->dialog, sLine2, 1, NULL, 0);
        if (sMessage[0] == 0) {
            void *textData = gTextData;
            const char *names[1];

            names[0] = CardInfo_GetCardDetailName(cardInfo, card);
            sprintf(sMessage, TextData_GetText(textData, 0x11, 0, 0x5FC), names[0]);
        }
        CYesNoWindow_SetMessage(self->dialog, sMessage, NULL, 0);
        break;
    }
    }
}
}
#pragma cplusplus reset
