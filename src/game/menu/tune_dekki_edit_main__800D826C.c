/* game/menu/tune_dekki_edit_main__800D826C.c: CDekkiEditMain_ExecList. Belongs to game/menu/tune_dekki_edit_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800D826C size 0x94C tested: input: list move, deck/stock switch, filter tab, add/remove card | live: off: right/l/r keys and list do nothing; on: right switches Deck/Trunk, a moves a card (Deck 15 to 14, Trunk 0 to 1), b leaves  */
#include "wb/menu.h"

#define CARD_COUNT 126

typedef struct CardRecord {
    /* 0x0 */ u16 number;
    /* 0x2 */ u16 kind;     /* 0 monster, 1 magic, 2 trap */
    /* 0x4 */ u16 index;
} CardRecord;

typedef struct CardSet {
    /* 0x0000 */ void *cardInfo;
    /* 0x0004 */ CCardSetEntry entries[CARD_COUNT];
    /* 0x05EC */ CCardSetEntry backup[CARD_COUNT];
    /* 0x0BD4 */ s32 unkBD4;
    /* 0x0BD8 */ s32 deckMax;
    /* 0x0BDC */ s32 unkBDC;
    /* 0x0BE0 */ s32 deckCount;
    /* 0x0BE4 */ s32 stockCount;
    /* 0x0BE8 */ s32 backupCounts[3];
    /* 0x0BF4 */ s32 stockList[CARD_COUNT];
    /* 0x0DEC */ s32 deckList[1024];
    /* 0x1DEC */ s32 backupStockList[CARD_COUNT];
    /* 0x1FE4 */ s32 backupDeckList[1024];
    /* 0x2FE4 */ s32 viewIds[CARD_COUNT];
    /* 0x31DC */ s32 viewIndex[CARD_COUNT];     /* place in the source list */
    /* 0x33D4 */ s32 viewCount;
    /* 0x33D8 */ s32 *shownIds;
    /* 0x33DC */ s32 *shownCountA;
    /* 0x33E0 */ s32 *shownCountB;
    /* 0x33E4 */ s32 categoryCount[4];
    /* 0x33F4 */ u8 source;                     /* 0 deck, 1 stock */
    /* 0x33F5 */ u8 filter;
} CardSet; /* size 0x33F8 */

CardRecord *CardInfo_GetCard(void *self, s32 cardId);
void *memset(void *dst, s32 value, u32 size);
typedef struct GameData {
    u8 unk0[0x7B35];
    u8 modified;                /* 0x7B35 */
    u8 player;                  /* 0x7B36 */
    s32 pad;                    /* 0x7B38 */
} GameData;
extern GameData *gGameData;
extern void *g_padManager;
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
s32 Pad_HasClassic(void *self, s32 pad);
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
void SoundManager_Play(void *self, u32 soundId, void *owner, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
void *MenuDialogOk_ctor(void *self);
void MenuDialogOk_Load(void *self, void *menuData);
void MenuDialogOk_Start(void *self);
void *operator_new(u32 size, s32 heap);
typedef struct SaveSlot {
    u8 unk0[0x39A];
    s16 favouriteCard;          /* 0x39A destiny card of the deck */
} SaveSlot;
typedef struct EditView {
    u8 unk0[0x24];
    s32 deckCount;              /* 0x24 */
    s32 stockCount;             /* 0x28 */
} EditView;
typedef struct OkDialog {
    u8 unk0[0x68];
    u8 isVisible;               /* 0x68 */
    u8 unk69[0x73];
    u8 isDecided;               /* 0xDC */
} OkDialog;
typedef struct EditMain {
    void *vtable;               /* 0x000 */
    u8 source;                  /* 0x004 0 deck, 1 stock */
    u8 filter;                  /* 0x005 kind of card */
    const char *title;          /* 0x008 */
    const char *deckHelp[2];    /* 0x00C the second one is for the Classic Controller */
    const char *stockHelp[2];   /* 0x014 */
    const char *text1C;         /* 0x01C */
    const char *text20;         /* 0x020 */
    CardSet *cardSet;           /* 0x024 */
    EditView *view;             /* 0x028 */
    CScrollList *list;          /* 0x02C */
    u8 unk30[0xC0];
    OkDialog *dialog;           /* 0x0F0 */
    const char *errorTexts[4];  /* 0x0F4 */
    s32 message;                /* 0x104 index in errorTexts */
    s32 state;                  /* 0x108 */
    s32 hasClassic;             /* 0x10C */
} EditMain;
extern void *gTextData;
extern void *gMenuData;
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetTitle(void *self, const char *title);
void MenuData_SetHelpText(void *self, const char *text);
void MenuData_SetHelpVisible(void *self, s32 visible);
SaveSlot *GameData_GetActiveSlot(GameData *self);
void *CScrollList_ctor(void *self);
void CScrollList_Set(CScrollList *self, s32 *items, s32 count, s32 visible, s32 emptyValue);
void *CDekkiEditView_ctor(void *self);
void CDekkiEditView_Create(EditView *self);
void CDekkiEditView_SetDestinyCard(EditView *self, s32 cardId);
void CDekkiEditView_SetMode(EditView *self, u8 mode);
void CDekkiEditView_SetTab(EditView *self, u8 tab);
void CCardSet_SetSource(CardSet *self, u8 source);
void CCardSet_SetFilter(CardSet *self, u8 filter);
s32 CCardSet_CountStock(CardSet *self);
void CCardInfoWindow_CreateInstance(void);

extern void *gCardInfo;
extern void *gCardInfoWindow;
void CCardSet_MoveToStock(CardSet *self, s32 viewNo);
void CCardSet_MoveToDeck(CardSet *self, s32 viewNo);
s32 CCardSet_GetStockCount(CardSet *self, s32 cardId);
s32 CCardSet_GetDeckCount(CardSet *self, s32 cardId);
s32 CCardSet_GetCategoryCount(CardSet *self, s32 category);
void CScrollList_Down(CScrollList *self);
void CScrollList_Up(CScrollList *self);
void CScrollList_SetCursor(CScrollList *self, s32 index, s32 cursor);
s32 CScrollList_GetCursorItem(CScrollList *self);
s16 CScrollList_GetCursorIndex(CScrollList *self);
void CDekkiEditView_SetTabCount(EditView *self, s32 tab, s32 count);
void CDekkiEditView_SetScrollRate(EditView *self, s32 index, s32 count);
void CCardInfoWindow_Open(void *self, CardRecord *card, s32 ownedCount, u8 isNew);
void MenuDialogOk_SetMessage(OkDialog *self, const char *text);
void MenuDialogOk_SetButtonState(OkDialog *self, s32 button, s32 state);
s32 Pad_HasNunchuk(void *self, s32 pad);

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
static inline void CDekkiEditMain_ShowHelp(EditMain *self) {
    void *padManager = g_padManager;
    const char *help = NULL;

    switch (self->cardSet->source) {
    case 0:
        help = self->deckHelp[0];
        if (Pad_HasClassic(padManager, gGameData->pad)) {
            help = self->deckHelp[1];
        }
        break;
    case 1:
        help = self->stockHelp[0];
        if (Pad_HasClassic(padManager, gGameData->pad)) {
            help = self->stockHelp[1];
        }
        break;
    }
    MenuData_SetHelpText(gMenuData, help);
}

/* what the main function does in the next frames */
enum { STATE_LIST, STATE_CARD_INFO, STATE_MESSAGE, STATE_MESSAGE_CLOSE, STATE_END };

static inline u8 CDekkiEditMain_GetViewMode(u8 source) {
    if (source >= 2) {
        return 0;
    } else {
        u8 modes[2] = {0, 1};

        return modes[source];
    }
}

static inline u8 CDekkiEditMain_GetViewTab(u8 filter) {
    if (filter >= 4) {
        return 0;
    } else {
        u8 tabs[4] = {0, 1, 2, 3};

        return tabs[filter];
    }
}

static inline void CDekkiEditMain_SetState(EditMain *self, s32 state) {
    self->state = state;
    self->dialog->isDecided = 0;
    switch (state) {
    case STATE_LIST:
        MenuData_SetTitle(gMenuData, self->title);
        MenuData_SetHelpVisible(gMenuData, 1);
        CDekkiEditMain_ShowHelp(self);
        break;
    case STATE_CARD_INFO:
        MenuData_SetHelpVisible(gMenuData, 0);
        break;
    case STATE_MESSAGE:
        self->dialog->isDecided = 1;
        self->dialog->isVisible = 1;
        MenuDialogOk_SetMessage(self->dialog, self->errorTexts[self->message]);
        MenuDialogOk_SetButtonState(self->dialog, 0, 0);
        break;
    }
}

static inline void CDekkiEditMain_FillList(EditMain *self) {
    CScrollList_Set(self->list, self->cardSet->shownIds, *self->cardSet->shownCountB, 4, 0xFF);
}

static inline void CardInfoWindow_ShowCard(void *window, s32 cardId, s32 owned) {
    CCardInfoWindow_Open(window, CardInfo_GetCard(gCardInfo, cardId), owned, 0);
}
/* Reads the pad while the card list is shown: moves the cursor, changes the list or the filter and moves cards between deck and stock. */
void CDekkiEditMain_ExecList(EditMain *self) {
    void *pads = g_padManager;
    s16 cursor = self->list->cursor;
    s32 index = CScrollList_GetCursorIndex(self->list);
    s32 i;

    if (Pad_IsRepeat(pads, gGameData->pad, 4)) {
        CScrollList_Down(self->list);
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (Pad_IsRepeat(pads, gGameData->pad, 8)) {
        CScrollList_Up(self->list);
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
    } else if (Pad_IsTrig(pads, gGameData->pad, 1) || Pad_IsTrig(pads, gGameData->pad, 2)) {
        switch (self->cardSet->source) {
        case 0:
            CCardSet_SetSource(self->cardSet, 1);
            break;
        case 1:
            CCardSet_SetSource(self->cardSet, 0);
            break;
        }
        self->source = self->cardSet->source;
        CDekkiEditView_SetMode(self->view, CDekkiEditMain_GetViewMode(self->cardSet->source));
        CCardSet_SetFilter(self->cardSet, self->filter);
        CDekkiEditMain_FillList(self);
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        CDekkiEditMain_ShowHelp(self);
    } else if (Pad_IsTrig(pads, gGameData->pad, 0x800)) {
        u32 sound = 0x4FA;

        switch (self->cardSet->source) {
        case 0:
            if (*self->cardSet->shownCountB > 0) {
                CCardSet_MoveToStock(self->cardSet, CScrollList_GetCursorIndex(self->list));
                gGameData->modified = 1;
            } else {
                sound = -1;
            }
            break;
        case 1:
            if (CCardSet_GetStockCount(self->cardSet, CScrollList_GetCursorItem(self->list)) <= 0) {
                sound = 0x4FD;
            } else if (self->cardSet->deckCount >= 35) {
                sound = 0x4FD;
                self->message = 0;
                CDekkiEditMain_SetState(self, STATE_MESSAGE);
            } else if (CCardSet_GetDeckCount(self->cardSet, CScrollList_GetCursorItem(self->list)) < 3) {
                CCardSet_MoveToDeck(self->cardSet, CScrollList_GetCursorIndex(self->list));
                gGameData->modified = 1;
            } else {
                sound = 0x4FD;
                self->message = 3;
                CDekkiEditMain_SetState(self, STATE_MESSAGE);
            }
            break;
        }
        CDekkiEditMain_FillList(self);
        CScrollList_SetCursor(self->list, index, cursor);
        if (sound != -1) {
            SoundManager_Play(gSoundManager, sound, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        }
    } else if (Pad_IsTrig(pads, gGameData->pad, 0x4000)) {
        self->filter++;
        if (self->filter >= 4) {
            self->filter = 0;
        }
        CCardSet_SetFilter(self->cardSet, self->filter);
        CDekkiEditView_SetTab(self->view, CDekkiEditMain_GetViewTab(self->filter));
        CDekkiEditMain_FillList(self);
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        CDekkiEditMain_ShowHelp(self);
    } else if (Pad_IsTrig(pads, gGameData->pad, 0x2000)) {
        if (self->list->count != 0) {
            s32 cardId = CScrollList_GetCursorItem(self->list);
            s32 owned = CCardSet_GetDeckCount(self->cardSet, cardId) + CCardSet_GetStockCount(self->cardSet, cardId);

            if (owned != 0) {
                CardInfoWindow_ShowCard(gCardInfoWindow, cardId, owned);
                SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                CDekkiEditMain_SetState(self, STATE_CARD_INFO);
            }
        }
    } else if (Pad_IsTrig(pads, gGameData->pad, 0x400)) {
        u32 sound = 0x4F9;
        s32 state;

        if (self->cardSet->deckCount > 25) {
            self->message = 1;
            state = STATE_MESSAGE;
            sound = 0x4FD;
        } else if (self->cardSet->deckCount < 15) {
            self->message = 2;
            state = STATE_MESSAGE;
            sound = 0x4FD;
        } else {
            state = STATE_END;
        }
        SoundManager_Play(gSoundManager, sound, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        CDekkiEditMain_SetState(self, state);
    }

    self->view->deckCount = self->cardSet->deckCount;
    self->view->stockCount = CCardSet_CountStock(self->cardSet);
    for (i = 0; i < 4; i++) {
        CDekkiEditView_SetTabCount(self->view, CDekkiEditMain_GetViewTab(i), CCardSet_GetCategoryCount(self->cardSet, i));
    }
    {
        CScrollList *list = self->list;

        CDekkiEditView_SetScrollRate(self->view, CScrollList_GetCursorIndex(list), list->count);
    }
    if (Pad_HasClassic(pads, gGameData->pad) || Pad_HasNunchuk(pads, gGameData->pad)) {
        if (self->hasClassic != Pad_HasClassic(pads, gGameData->pad)) {
            CDekkiEditMain_ShowHelp(self);
            self->hasClassic = Pad_HasClassic(pads, gGameData->pad);
        }
    }
}
