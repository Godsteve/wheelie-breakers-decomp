/* game/menu/cardshop_card_shop__800CA9F0.c: CCardShop_ExecSelect. Belongs to game/menu/cardshop_card_shop.c, kept apart because its declarations differ from its neighbours'. */
/* 800CA9F0 size 0x450 tested: up/down/tab/A/B input of the list state | live: off: input ignored */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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
typedef struct GameDataPad {
    u8 unk0[0x7B35];
    u8 modified;                /* 0x7B35 */
    u8 player;                  /* 0x7B36 0: first player */
    s32 pad;                    /* 0x7B38 */
} GameDataPad;
extern GameDataPad *gGameData;
extern void *g_padManager;
extern void *gSoundManager;
extern void *gCardInfo;
extern void *gCardInfoWindow;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 Pad_HasClassic(void *self, s32 pad);
s32 Pad_HasNunchuk(void *self, s32 pad);
void SoundManager_Play(void *self, u32 soundId, void *owner, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
void MenuData_SetHelpText(void *self, const char *text);
void *CardInfo_GetCard(void *self, s32 card);
s32 CCardSet_GetStockCount(CCardSet *self, s32 card);
s32 CCardSet_GetDeckCount(CCardSet *self, s32 card);
void CCardInfoWindow_Open(void *self, void *card, s32 ownedCount, s32 isNew);
void CScrollList_Down(CScrollList *self);
void CScrollList_Up(CScrollList *self);
void CScrollList_Set(CScrollList *self, s32 *items, s32 count, s32 visible, s32 emptyValue);
s32 CScrollList_NextVisible(CScrollList *self);
s32 CScrollList_GetCursorItem(CScrollList *self);
s16 CScrollList_GetCursorIndex(CScrollList *self);
void CCardListPanel_SetTab(void *self, u8 tab);
void CCardListPanel_SetTabCount(void *self, u8 tab, s32 count);
void CCardListPanel_ClearSlots(void *self);
void CCardListPanel_SetSlotCard(void *self, u8 slot, s32 card, s32 deckCount, s32 stockCount, s32 showLock, s32 isNew, s32 isLocked);
s32 CCardListPanel_SetCursor(void *self, u8 slot, s32 card);
void CCardListPanel_SetScrollRate(void *self, s32 position, s32 count);
s32 CCardListPanel_GetSlotLock(void *self, u8 slot);
#define PAD_LEFT 0x1
#define PAD_RIGHT 0x2
#define PAD_DOWN 0x4
#define PAD_UP 0x8
#define PAD_B 0x400
#define PAD_A 0x800
#define PAD_INFO 0x2000
#define PAD_TAB 0x4000
s32 CCardShopList_IsNew(void *self, u8 card);
void CCardShopList_SetFilter(void *self, s32 category);
s32 CCardShopList_CountCategory(void *self, u8 category);
s32 CCardShopList_GetCount(void *self);
s32 *CCardShopList_GetIdArray(void *self);
void CCardShop_SetState(CardShop *self, s32 state);

typedef struct CardRecord {
    u8 unk0[0x28];
    s32 price;                  /* 0x28 */
} CardRecord;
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
    CardRecord *record = (CardRecord *)CardInfo_GetCard(gCardInfo, card);
    return (u32)self->money < (u32)record->price ? 1 : 3;
}

static inline void *CardInfo_Get() { return gCardInfo; }
static inline void *InfoWindow_Get() { return gCardInfoWindow; }
/* Input while the player looks through the cards on sale. */
void CCardShop_ExecSelect(CardShop *self) {
    void *pads = g_padManager;
    u8 oldCategory = self->category;

    if (Pad_IsRepeat(pads, gGameData->pad, PAD_DOWN)) {
        CScrollList_Down(self->scrollList);
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (Pad_IsRepeat(pads, gGameData->pad, PAD_UP)) {
        CScrollList_Up(self->scrollList);
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (Pad_IsTrig(pads, gGameData->pad, PAD_TAB)) {
        self->category++;
        if ((s8)self->category >= 4) {
            self->category = 0;
        }
    } else if (Pad_IsTrig(pads, gGameData->pad, PAD_A)) {
        u8 state = CardShop_GetState(self, CScrollList_GetCursorItem(self->scrollList));

        if (state == 3) {
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            CCardShop_SetState(self, 4);
        } else {
            switch (state) {
            case 0:
                break;
            case 1:
                CCardShop_SetState(self, 6);
                break;
            case 2:
                break;
            }
            SoundManager_Play(gSoundManager, 0x4FD, 0, 0, 0, lbl_803B2FA8, 1.0f);
        }
    } else if (Pad_IsTrig(pads, gGameData->pad, PAD_INFO)) {
        if (!CCardListPanel_GetSlotLock(self->listPanel, self->scrollList->cursor)) {
            s32 card = CScrollList_GetCursorItem(self->scrollList);

            if (card != -1) {
                s32 ownedCount = CCardSet_GetDeckCount(self->cardSet, card) + CCardSet_GetStockCount(self->cardSet, card);
                CCardInfoWindow_Open(InfoWindow_Get(), CardInfo_GetCard(CardInfo_Get(), card), ownedCount, CCardShopList_IsNew(self->shopList, card));
                CCardShop_SetState(self, 3);
                SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            }
        }
    } else if (Pad_IsTrig(pads, gGameData->pad, PAD_B)) {
        CCardShop_SetState(self, 7);
        SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
    }

    if ((s8)oldCategory != (s8)self->category) {
        CCardShopList_SetFilter(self->shopList, self->category);
        CCardListPanel_SetTab(self->listPanel, self->category);
        CCardListPanel_SetTabCount(self->listPanel, self->category, CCardShopList_CountCategory(self->shopList, self->category));
        CScrollList_Set(self->scrollList, CCardShopList_GetIdArray(self->shopList), CCardShopList_GetCount(self->shopList), 4, 0xFF);

        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
    }
    if ((Pad_HasClassic(pads, gGameData->pad) || Pad_HasNunchuk(pads, gGameData->pad)) && self->classicHelp != Pad_HasClassic(pads, gGameData->pad)) {
        const char *help = self->helpText;

        if (Pad_HasClassic(pads, gGameData->pad)) {
            help = self->helpTextClassic;
        }
        MenuData_SetHelpText(self->menuData, help);
        self->classicHelp = Pad_HasClassic(pads, gGameData->pad);
    }
}
}
#pragma cplusplus reset
