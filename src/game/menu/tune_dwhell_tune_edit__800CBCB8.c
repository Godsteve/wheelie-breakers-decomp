/* game/menu/tune_dwhell_tune_edit__800CBCB8.c: CDwhellTuneEditMain_SetRecipe. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CBCB8 size 0x238 likely: copies 0x18 recipe descriptor, fills 5 card slots and name of the view, resets list | live: ran only where expected */
#include "wb/menu.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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
typedef struct TuneView {
    u8 unk0[0x104];
    s32 cards[5];               /* 0x104 */
} TuneView;
typedef struct CardSetView {
    u8 unk0[0x33D8];
    s32 *shownIds;              /* 0x33D8 */
    s32 *shownCount;            /* 0x33DC */
} CardSetView;
extern void *gGameData;
void *memcpy(void *dst, const void *src, u32 size);
void CDwhellTuneView_ClearCards(TuneView *self);
void CDwhellTuneView_SetCard(TuneView *self, u8 slot, u8 card);
void CDwhellTuneView_SetSlotCount(TuneView *self, u8 count);
void CDwhellTuneView_SetName(TuneView *self, const char *name);
void GameData_CalcBikeParam(void *self, void *param, s16 bike, s16 *cards, u32 ownedBikes);
void CCardListPanel_SetTab(void *self, u8 tab);
void CCardListPanel_SetTabCount(void *self, u8 tab, s32 count);
void CCardListPanel_ClearSlots(void *self);
void CCardListPanel_SetSlotCard(void *self, u8 slot, s32 card, s32 deckCount, s32 stockCount, s32 showLock, s32 isNew, s32 isSelected);
void CCardSet_SetSource(CCardSet *self, u8 source);
void CCardSet_SetFilter(CCardSet *self, u8 filter);
s32 CCardSet_GetCategoryCount(CCardSet *self, u8 category);
s32 CCardSet_GetStockCount(CCardSet *self, s32 card);
s32 CCardSet_GetDeckCount(CCardSet *self, s32 card);
void CScrollList_Set(CScrollList *self, s32 *items, s32 count, s32 visible, s32 emptyValue);
s32 CScrollList_NextVisible(CScrollList *self);

static inline void CScrollList_Rewind(CScrollList *self) {
    self->iter = self->top;
    self->unk4 = 0;
}

/* Shows a tuning recipe; cardSet, when given, becomes the source of the card list. */
void CDwhellTuneEditMain_SetRecipe(TuneEditMain *self, const TuneRecipe *recipe, CCardSet *cardSet) {
    memcpy(&self->recipe, recipe, sizeof(self->recipe));
    CDwhellTuneView_ClearCards(self->view);
    if (recipe->cards != NULL) {
        s32 i;

        for (i = 0; i < recipe->slotCount; i++) {
            if (recipe->cards[i] != -1) {
                CDwhellTuneView_SetCard(self->view, i, recipe->cards[i]);
            }
        }
    }
    CDwhellTuneView_SetSlotCount(self->view, recipe->slotCount);
    CDwhellTuneView_SetName(self->view, recipe->name);
    if (self->recipe.cards != NULL && self->recipe.bikeParam != NULL) {
        TuneView *view = self->view;

        self->recipe.cards[0] = view->cards[0];
        self->recipe.cards[1] = view->cards[1];
        self->recipe.cards[2] = view->cards[2];
        self->recipe.cards[3] = view->cards[3];
        self->recipe.cards[4] = view->cards[4];
        GameData_CalcBikeParam(gGameData, self->recipe.bikeParam, self->recipe.bike, self->recipe.cards, self->recipe.ownedBikes);
    }
    if (cardSet != NULL) {
        u32 tab;
        s32 card;
        s32 slot;

        CCardListPanel_SetTab(self->cardListPanel, 0);
        self->cardSet = cardSet;
        self->tab = 0;
        CCardSet_SetSource(cardSet, 2);
        CCardSet_SetFilter(self->cardSet, self->tab);
        CScrollList_Set(self->scrollList, ((CardSetView *)self->cardSet)->shownIds, *((CardSetView *)self->cardSet)->shownCount, 4, 0xFF);
        CCardListPanel_ClearSlots(self->cardListPanel);
        for (tab = 0; tab < 4; tab++) {
            CCardListPanel_SetTabCount(self->cardListPanel, tab, CCardSet_GetCategoryCount(self->cardSet, tab));
        }
        CScrollList_Rewind(self->scrollList);
        slot = 0;
        while ((card = CScrollList_NextVisible(self->scrollList)) != -1) {
            s32 stockCount = CCardSet_GetStockCount(self->cardSet, card);
            s32 deckCount = CCardSet_GetDeckCount(self->cardSet, card);

            CCardListPanel_SetSlotCard(self->cardListPanel, (u8)slot, card, deckCount, stockCount, 0, 0, 0);
            slot++;
        }
        CCardListPanel_SetTabCount(self->cardListPanel, self->tab, CCardSet_GetCategoryCount(self->cardSet, self->tab));
    }
}
