/* game/menu/tune_dekki_tune_menu__800D76DC.c: CDekkiTuneMenu_StoreToSave. Belongs to game/menu/tune_dekki_tune_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800D76DC size 0xFC proven: writes stock and deck list to save */
#include "wb/menu.h"

typedef struct Deck {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 cards[25];
    /* 0x34 */ s16 count;
    /* 0x36 */ s16 destinyCard;
    /* 0x38 */ s16 unk38;
} Deck; /* size 0x3A */

typedef struct DeckRecipe {
    /* 0x00 */ char name[0x40];
    /* 0x40 */ Deck deck;
} DeckRecipe; /* size 0x7A */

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
    /* 0x18 */ struct TuneMenuView *view;
    /* 0x1C */ s32 menuCursor;
    /* 0x20 */ s32 titles[7];
    /* 0x3C */ void *confirmDialog;
    /* 0x40 */ s32 dialogCursor;
    /* 0x44 */ struct MessageDialog *messageDialog;
    /* 0x48 */ s32 deckErrorText;
    /* 0x4C */ s32 confirmText[2];
};

extern "C" {
typedef struct SaveCards {
    u8 unk0[0x234];
    s16 stock[CARD_COUNT];      /* 0x234 */
    u8 unk330[0x30];
    Deck deck;                  /* 0x360 */
} SaveCards;
typedef struct SaveSlot {
    s32 unk0;
    SaveCards cards;            /* 0x004 */
} SaveSlot;
extern void *gGameData;
SaveSlot *GameData_GetActiveSlot(void *self);
s32 CCardSet_GetStockCount(CCardSet *self, s32 cardId);

/* Writes the edited cards back to the save slot: the number of copies in the trunk for all cards, then the
 * deck. */
void CDekkiTuneMenu_StoreToSave(TuneMenu *self) {
    SaveCards *save = &GameData_GetActiveSlot(gGameData)->cards;
    Deck *deck;
    s32 *deckList;
    s32 i;
    s32 k;

    for (i = 0; i < CARD_COUNT; i++) {
        save->stock[i] = CCardSet_GetStockCount(self->cardSet, i);
    }
    deckList = ((CardSet *)self->cardSet)->deckList;
    deck = &save->deck;
    /* a saved deck has at most 25 cards; empty places are skipped */
    for (k = 0; k < 25; k++) {
        if (deckList[k] != -1) {
            deck->cards[k] = deckList[k];
        }
    }
    deck->count = ((CardSet *)self->cardSet)->deckCount;
}
}
#pragma cplusplus reset
