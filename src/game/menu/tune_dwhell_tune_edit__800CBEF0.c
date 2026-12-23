/* game/menu/tune_dwhell_tune_edit__800CBEF0.c: CDwhellTuneEditMain_WaitLoad. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CBEF0 size 0x67C proven: vtable slot +08 of RTTI class CDwhellTuneEditMain */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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
    s8 slot;                    /* 0x016 */
    u8 unk17;
    s32 unk18;
    CCardSet *cardSet;          /* 0x01C */
    CScrollList *scrollList;    /* 0x020 */
    u8 tab;                     /* 0x024 */
    CTextPaneSet *panes;        /* 0x028 */
    TuneRecipe recipe;          /* 0x02C */
    const char *title;          /* 0x044 */
    const char *helpText[2];    /* 0x048 */
    const char *helpTextClassic[2]; /* 0x050 */
    CButtonGuide *buttonGuide;  /* 0x058 */
    s8 bikeCursor;              /* 0x05C */
    s32 bikeCount;              /* 0x060 */
    s16 slotCount;              /* 0x064 */
    s16 bikes[16];              /* 0x066 */
    const char *bikeNames[16];  /* 0x088 */
    u32 ownedBikes;             /* 0x0C8 */
    s32 cardCounts[150];        /* 0x0CC cards the player owns */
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
/* The tuning part of a save slot (starts at the name of the player). */
typedef struct TuneProfile {
    char name[0x20];            /* 0x00 */
    char bikeName[0x20];        /* 0x20 */
    s32 bike;                   /* 0x40 */
    u8 unk44[4];
    u32 ownedBikes;             /* 0x48 */
    s16 slotCount;              /* 0x4C */
    s16 parts[5];               /* 0x4E cards of the chosen bike */
    s16 partSets[16][5];        /* 0x58 cards of each bike */
    s16 bikeParam[5];           /* 0xF8 */
    s16 cardCounts[150];        /* 0x102 */
    u8 unk22E[0x172];
    s16 helmet;                 /* 0x3A0 */
    s16 suit;                   /* 0x3A2 */
} TuneProfile;
typedef struct TuneSaveSlot {
    s16 id;
    u8 used;
    TuneProfile profile;        /* 0x4 */
} TuneSaveSlot;
extern void *gTextData;
extern void *gMenuData;
void *operator_new(u32 size, s32 heap);
void *memset(void *dst, s32 value, u32 size);
struct TuneView *CDwhellTuneView_ctor(void *self);
void CDwhellTuneView_Create(struct TuneView *self);
void CDwhellTuneView_SetBike(struct TuneView *self, s32 bike, s16 helmet, s16 suit, const void *bikeParam, const char *name);
void CDwhellTuneView_SetStatusGauge(struct TuneView *self, u32 gauge, s32 value);
void CCardInfoWindow_CreateInstance(void);
CCardSet *CCardSet_ctorArrays(void *self, void *cardInfo, s32 *deckCounts, s32 *stockCounts, s32 deckMax);
void *CardListView_ctor(void *self, s32 kind);
void CCardListPanel_Create(void *self, u8 unkDD0);
void CDwhellTuneEditMain_CreateListPanel(TuneEditMain *self);
void CDwhellTuneEditMain_SetRecipe(TuneEditMain *self, const TuneRecipe *recipe, CCardSet *cardSet);
CScrollList *CScrollList_ctor(void *self);
const char *TextData_GetText(void *self, s32 group, s32 sub, s32 id);
void MenuData_SetTitle(void *self, const char *title);
void GameData_CalcBikeParam(GameDataPad *self, s16 *param, s16 bike, s16 *cards, u32 ownedBikes);
TuneSaveSlot *GameData_GetActiveSlot(GameDataPad *self);

typedef struct TextId {
    s32 group;
    s32 sub;
    s32 id;
} TextId;

static inline void *CardInfo_Get() { return gCardInfo; }
/* Creates the screen once the files are loaded, and shows the bike of the player. */
s32 CDwhellTuneEditMain_WaitLoad(TuneEditMain *self) {

    struct TuneView *view = (struct TuneView *)operator_new(0x220, 1);
    if (view != NULL) {
        view = CDwhellTuneView_ctor(view);
    }
    self->view = view;
    CCardInfoWindow_CreateInstance();
    CDwhellTuneView_Create(self->view);
    self->slot = 0;

    void *cardInfo = CardInfo_Get();
    TuneSaveSlot *slot = GameData_GetActiveSlot(gGameData);
    for (s32 i = 0; i < 150; i++) {
        self->cardCounts[i] = slot->profile.cardCounts[i];
    }
    CCardSet *cardSet = (CCardSet *)operator_new(0x33F8, 1);
    if (cardSet != NULL) {
        cardSet = CCardSet_ctorArrays(cardSet, cardInfo, NULL, self->cardCounts, 25);
    }
    self->cardSet = cardSet;
    void *panel = operator_new(0xDE4, 1);
    if (panel != NULL) {
        panel = CardListView_ctor(panel, 1);
    }
    self->cardListPanel = panel;
    CCardListPanel_Create(self->cardListPanel, 0);
    CDwhellTuneEditMain_CreateListPanel(self);
    CCardListPanel_SetTab(self->cardListPanel, 0);
    CScrollList *list = (CScrollList *)operator_new(sizeof(CScrollList), 1);
    if (list != NULL) {
        list = CScrollList_ctor(list);
    }
    self->scrollList = list;
    self->tab = 0;
    self->title = TextData_GetText(gTextData, 0x11, 1, 0x582);
    MenuData_SetTitle(gMenuData, self->title);

    s32 groups[2] = {0x11, 0x11};
    s32 subs[2] = {1, 0};
    s32 ids[2] = {0x1B59, 0x177B};
    s32 player2Groups[2] = {0x11, 0x11};
    s32 player2Subs[2] = {0, 1};
    s32 player2Ids[2] = {0x1F13, 0x1F13};
    for (s32 i = 0; i < 2; i++) {
        if (i == 0) {
            if (gGameData->player) {
                self->helpText[i] = TextData_GetText(gTextData, player2Groups[0], player2Subs[0], player2Ids[0]);
            } else {
                self->helpText[i] = TextData_GetText(gTextData, groups[i], subs[i], ids[i]);
            }
        } else {
            self->helpText[i] = TextData_GetText(gTextData, groups[i], subs[i], ids[i]);
        }
    }
    s32 classicIds[2] = {0x1EF3, 0x1EFD};
    for (s32 i = 0; i < 2; i++) {
        if (i == 0) {
            if (gGameData->player) {
                self->helpTextClassic[i] = TextData_GetText(gTextData, player2Groups[1], player2Subs[1], player2Ids[1]);
            } else {
                self->helpTextClassic[i] = TextData_GetText(gTextData, groups[i], subs[i], classicIds[i]);
            }
        } else {
            self->helpTextClassic[i] = TextData_GetText(gTextData, groups[i], subs[i], classicIds[i]);
        }
    }
    self->classicHelp = 0;
    if (Pad_HasClassic(g_padManager, gGameData->pad)) {
        MenuData_SetHelpText(gMenuData, self->helpTextClassic[0]);
        self->helpIndex = 0;
        self->classicHelp = 1;
    } else {
        MenuData_SetHelpText(gMenuData, self->helpText[0]);
        self->helpIndex = 0;
        self->classicHelp = 0;
    }

    TextId bikeNameIds[15] = {
        {0x11, 1, 0x73}, {0x11, 1, 0x74}, {0x11, 1, 0x76}, {0x11, 1, 0x75}, {0x11, 1, 0x79}, {0x11, 1, 0x7A}, {0x11, 1, 0x7B}, {0x11, 1, 0x7C},
        {0x11, 1, 0x77}, {0x11, 1, 0x78}, {0x11, 0, 0x5D2}, {0x11, 1, 0x7E}, {0x11, 1, 0x7F}, {0x11, 1, 0x80}, {0x11, 1, 0x81},
    };
    TuneProfile *profile = &slot->profile;
    memset(self->bikes, 0, sizeof(self->bikes));
    self->bikeCount = 0;
    for (s32 i = 0; i < 16; i++) {
        if (profile->ownedBikes & (1 << i)) {
            self->bikes[self->bikeCount] = i;
            if (i == 0) {
                self->bikeNames[self->bikeCount] = profile->bikeName;
            } else {
                self->bikeNames[self->bikeCount] = TextData_GetText(gTextData, bikeNameIds[i - 1].group, bikeNameIds[i - 1].sub, bikeNameIds[i - 1].id);
            }
            if ((u32)profile->bike == (u32)i) {
                if (!gGameData->player) {
                    self->bikeCursor = self->bikeCount;
                } else {
                    self->bikeCursor = 0;
                }
            }
            self->bikeCount++;
        }
    }

    s16 bikeParam[5];
    s16 bike = self->bikes[self->bikeCursor];
    s16 *cards = profile->partSets[bike];
    GameData_CalcBikeParam(gGameData, bikeParam, bike, cards, profile->ownedBikes);
    CDwhellTuneView_SetBike(self->view, bike, profile->helmet, profile->suit, bikeParam, self->bikeNames[self->bikeCursor]);
    self->slotCount = bikeParam[4];
    self->ownedBikes = profile->ownedBikes;
    TuneRecipe *recipe = &self->recipe;
    self->recipe.bike = self->bikes[self->bikeCursor];
    self->recipe.slotCount = self->slotCount;
    self->recipe.bikeParam = profile->bikeParam;
    self->recipe.cards = profile->parts;
    for (s32 i = 0; i < 5; i++) {
        self->recipe.cards[i] = cards[i];
    }
    self->recipe.bike = bike;
    self->recipe.slotCount = self->slotCount;
    self->recipe.name = self->bikeNames[self->bikeCursor];
    self->recipe.ownedBikes = self->ownedBikes;
    CDwhellTuneEditMain_SetRecipe(self, recipe, self->cardSet);
    CDwhellTuneView_SetStatusGauge(self->view, 0, ((s16 *)recipe->bikeParam)[0]);
    CDwhellTuneView_SetStatusGauge(self->view, 1, ((s16 *)recipe->bikeParam)[1]);
    CDwhellTuneView_SetStatusGauge(self->view, 2, ((s16 *)recipe->bikeParam)[2]);
    self->state = 0;
    return 1;
}
}
#pragma cplusplus reset
