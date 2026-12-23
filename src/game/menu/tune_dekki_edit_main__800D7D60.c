/* game/menu/tune_dekki_edit_main__800D7D60.c: CDekkiEditMain_WaitLoad. Belongs to game/menu/tune_dekki_edit_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800D7D60 size 0x354 proven: vtable slot +08 of RTTI class CDekkiEditMain */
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
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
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
    u8 unk0[0xDC];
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
    u8 unk104[4];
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

/* Builds the deck edit screen: card list, view, message window and texts, with the source (deck or trunk) and
 * filter of the last visit. Always returns 1. */
s32 CDekkiEditMain_WaitLoad(EditMain *self) {
    SaveSlot *slot;
    void *object;
    u8 mode;
    s32 i;

    /* already built */
    if (self->list != NULL) {
        return 1;
    }
    object = operator_new(sizeof(CScrollList), 1);
    if (object != NULL) {
        object = CScrollList_ctor(object);
    }
    self->list = object;
    object = operator_new(0x6C, 1);
    if (object != NULL) {
        object = CDekkiEditView_ctor(object);
    }
    self->view = object;
    CDekkiEditView_Create(self->view);
    slot = GameData_GetActiveSlot(gGameData);
    /* the Destiny Draw card is marked in the list */
    CDekkiEditView_SetDestinyCard(self->view, slot->favouriteCard);
    CCardSet_SetSource(self->cardSet, self->source);
    /* source 0 = deck, 1 = trunk; other values count as deck */
    if (self->source >= 2) {
        mode = 0;
    } else {
        u8 modes[2] = {0, 1};

        mode = modes[self->source];
    }
    CDekkiEditView_SetMode(self->view, mode);
    /* fill the list; four rows are visible */
    CCardSet_SetFilter(self->cardSet, self->filter);
    CDekkiEditView_SetTab(self->view, self->filter);
    CScrollList_Set(self->list, self->cardSet->shownIds, *self->cardSet->shownCountA, 4, 0xFF);
    CCardInfoWindow_CreateInstance();
    /* numbers of cards in deck and trunk, shown by the view */
    self->view->deckCount = self->cardSet->deckCount;
    self->view->stockCount = CCardSet_CountStock(self->cardSet);
    /* message window */
    object = operator_new(0xEC, 1);
    if (object != NULL) {
        object = MenuDialogOk_ctor(object);
    }
    self->dialog = object;
    MenuDialogOk_Load(self->dialog, gMenuData);
    MenuDialogOk_Start(self->dialog);
    /* title and help lines */
    self->title = TextData_GetText(gTextData, 17, 0, 1459);
    self->deckHelp[0] = TextData_GetText(gTextData, 17, 0, 7930);
    self->deckHelp[1] = TextData_GetText(gTextData, 17, 0, 7931);
    self->stockHelp[0] = TextData_GetText(gTextData, 17, 0, 7002);
    self->stockHelp[1] = TextData_GetText(gTextData, 17, 0, 7929);
    self->text1C = TextData_GetText(gTextData, 17, 2, 1464);
    self->text20 = TextData_GetText(gTextData, 17, 2, 1464);
    {
        /* four error messages for the message window */
        s32 files[4] = {17, 17, 17, 17};
        s32 groups[4] = {0, 0, 0, 0};
        s32 indices[4] = {7928, 1457, 1455, 7431};

        for (i = 0; i < 4; i++) {
            self->errorTexts[i] = TextData_GetText(gTextData, files[i], groups[i], indices[i]);
        }
    }
    /* the help lines differ for the Classic Controller */
    self->hasClassic = Pad_HasClassic(g_padManager, gGameData->pad);
    self->state = 0;
    self->dialog->isDecided = 0;
    MenuData_SetTitle(gMenuData, self->title);
    MenuData_SetHelpVisible(gMenuData, 1);
    CDekkiEditMain_ShowHelp(self);
    return 1;
}
