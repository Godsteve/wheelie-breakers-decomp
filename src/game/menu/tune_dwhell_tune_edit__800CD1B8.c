/* game/menu/tune_dwhell_tune_edit__800CD1B8.c: CDwhellTuneEditMain_ExecCardList. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CD1B8 size 0x440 tested: input state 1: card list cursor, tabs, set card (sound 4f5) | live: off: d-pad ignored in the card list */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
extern "C" {
typedef struct TuneRecipe {
    s32 bike;                   /* 0x00 */
    s32 slotCount;              /* 0x04 */
    s16 *cards;                 /* 0x08 -1: empty slot */
    void *bikeParam;            /* 0x0C receives the result of GameData_CalcBikeParam */
    u32 ownedBikes;             /* 0x10 */
    const char *name;           /* 0x14 */
} TuneRecipe; /* size 0x18 */
typedef struct TuneEditMain {
    void **vtable;              /* 0x000 */
    CTextPaneSet *cardPanes;    /* 0x004 */
    struct TuneView *view;      /* 0x008 */
    void *cardListPanel;        /* 0x00C */
    CCardDetailPanel *detail;   /* 0x010 */
    u8 state;                   /* 0x014 */
    u8 unk15;
    u8 slot;                    /* 0x016 */
    u8 unk17;
    s32 unk18;
    CCardSet *cardSet;          /* 0x01C */
    CScrollList *scrollList;    /* 0x020 */
    u8 tab;                     /* 0x024 */
    CTextPaneSet *panes;        /* 0x028 */
    TuneRecipe recipe;          /* 0x02C */
    s32 unk44;
    const char *helpText[2];    /* 0x048 */
    const char *helpTextClassic[2]; /* 0x050 */
    CButtonGuide *buttonGuide;  /* 0x058 */
    u8 unk5C;
    u8 unk5D[0x2C7];
    u8 classicHelp;             /* 0x324 */
    s32 helpIndex;              /* 0x328 */
} TuneEditMain;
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
void SoundManager_Play(void *self, u32 soundId, void **handle, s32 loop, s32 a, f32 volume, f32 pitch);
void MenuData_SetHelpText(void *self, const char *text);
void *CardInfo_GetCard(void *self, s32 card);
s32 CCardSet_GetStockCount(CCardSet *self, s32 card);
s32 CCardSet_GetDeckCount(CCardSet *self, s32 card);
void CCardInfoWindow_Open(void *self, void *card, s32 ownedCount, u8 isNew);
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
typedef struct TuneView {
    u8 unk0[0x104];
    s32 cards[5];               /* 0x104 */
} TuneView;
typedef struct CardSetView {
    u8 unk0[0x33D8];
    s32 *shownIds;              /* 0x33D8 */
    s32 *shownCountA;           /* 0x33DC */
    s32 *shownCount;            /* 0x33E0 */
} CardSetView;
void CCardSet_SetFilter(CCardSet *self, u8 filter);
s32 CCardSet_GetCategoryCount(CCardSet *self, u8 category);
void CDwhellTuneView_StartSetEffect(TuneView *self, u8 card);
void CDwhellTuneEditMain_SetState(TuneEditMain *self, u8 state);

static inline void CScrollList_Rewind(CScrollList *self) {
    self->iter = self->top;
    self->unk4 = 0;
}
/* How many slots of the bike hold this card */
static inline s32 TuneView_CountCard(TuneView *self, s32 card) {
    s32 count = 0;

    for (s32 i = 0; i < 5; i++) {
        if (card == self->cards[i]) {
            count++;
        }
    }
    return count;
}

static inline void TuneEdit_ShowCard(s32 card, s32 ownedCount) { void *window = gCardInfoWindow; void *record = CardInfo_GetCard(gCardInfo, card); CCardInfoWindow_Open(window, record, ownedCount, 0); }
static inline s32 GetPad(GameDataPad *g) { return g->pad; }
static inline void TuneEdit_ShowCursor(TuneEditMain *self) {
    s32 value; CScrollList *list;    value = self->scrollList->cursor;
    CCardListPanel_SetCursor(self->cardListPanel, value, CScrollList_GetCursorItem(self->scrollList));
    {
        list = self->scrollList; CCardListPanel_SetScrollRate(self->cardListPanel, CScrollList_GetCursorIndex(list), list->count);
    }
}
static inline void TuneEdit_SetSlot(TuneEditMain *self, s32 slot, s32 card) { s32 value = CCardSet_GetStockCount(self->cardSet, card); CCardListPanel_SetSlotCard(self->cardListPanel, slot, card, CCardSet_GetDeckCount(self->cardSet, card), value, 0, 0, 0); }
/* Input while the player chooses a card for the slot. */
void CDwhellTuneEditMain_ExecCardList(TuneEditMain *self) {
void *pads = g_padManager; s32 pad = GetPad(gGameData); u8 oldTab = self->tab; s32 value;

    if (Pad_IsRepeat(pads, pad, PAD_DOWN)) {
        CScrollList_Down(self->scrollList);
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (Pad_IsRepeat(pads, pad, PAD_UP)) {
        CScrollList_Up(self->scrollList);
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (Pad_IsRepeat(pads, pad, PAD_TAB)) {
        self->tab++;
        if (self->tab >= 4) {
            self->tab = 0;
        }
        SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (Pad_IsTrig(pads, pad, PAD_A)) {
        s32 cursorCard = CScrollList_GetCursorItem(self->scrollList);
        s32 usedCount = TuneView_CountCard(self->view, cursorCard);

        s32 stockCount = CCardSet_GetStockCount(self->cardSet, cursorCard);
        void *soundManager = gSoundManager;

        if (usedCount < stockCount) {
            CDwhellTuneView_StartSetEffect(self->view, cursorCard);
            SoundManager_Play(soundManager, 0x4F5, 0, 0, 0, lbl_803B2FA8, 1.0f);
            CDwhellTuneEditMain_SetState(self, 3);
        } else {
            SoundManager_Play(soundManager, 0x4FD, 0, 0, 0, lbl_803B2FA8, 1.0f);
        }
    } else if (Pad_IsTrig(pads, pad, PAD_INFO)) {
        if (self->scrollList->count != 0) {
            s32 cursorCard = CScrollList_GetCursorItem(self->scrollList);
            s32 stockCount = CCardSet_GetStockCount(self->cardSet, cursorCard);
            s32 deckCount = CCardSet_GetDeckCount(self->cardSet, cursorCard);
            s32 ownedCount = deckCount + stockCount;

            if (ownedCount != 0) {
                TuneEdit_ShowCard(cursorCard, ownedCount);
                CDwhellTuneEditMain_SetState(self, 2);
            }
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
        }
    } else if (Pad_IsTrig(pads, pad, PAD_B)) {
        CDwhellTuneEditMain_SetState(self, 0);
        SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
    }

    CCardListPanel_ClearSlots(self->cardListPanel);
    if (oldTab != self->tab) {
        CCardSet_SetFilter(self->cardSet, self->tab);
        CCardListPanel_SetTab(self->cardListPanel, self->tab);
        CCardListPanel_SetTabCount(self->cardListPanel, self->tab, CCardSet_GetCategoryCount(self->cardSet, self->tab));
        CScrollList_Set(self->scrollList, ((CardSetView *)self->cardSet)->shownIds, *((CardSetView *)self->cardSet)->shownCount, 4, 0xFF);
    }
    for (u32 tab = 0; tab < 4; tab++) {
        CCardListPanel_SetTabCount(self->cardListPanel, tab, CCardSet_GetCategoryCount(self->cardSet, tab));
    }
    CScrollList_Rewind(self->scrollList);
    s32 card;
    for (s32 slot = 0; (card = CScrollList_NextVisible(self->scrollList)) != -1; slot++) {
        TuneEdit_SetSlot(self, slot, card);
    }
    TuneEdit_ShowCursor(self);
}
}
#pragma cplusplus reset
