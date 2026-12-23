/* game/menu/cardshop_card_shop_part6.c  0x800CB7B4-0x800CB860. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800CB7B4 size 0xAC proven: writes counts and money (+878) to save, sets dirty flag */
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
typedef struct SaveCards {
    u8 unk0[0x102];
    s16 owned[CARD_COUNT];      /* 0x102 stock and deck together */
    u8 unk1FE[0x32];
    s32 kindCount;              /* 0x230 how many different cards are owned */
    s16 stock[CARD_COUNT];      /* 0x234 */
} SaveCards;
typedef struct SaveSlot {
    s32 unk0;
    SaveCards cards;            /* 0x004 */
    u8 unk334[0x544];
    s32 points;                 /* 0x878 */
} SaveSlot;
typedef struct GameData {
    u8 unk0[0x7B35];
    u8 modified;                /* 0x7B35 */
    u8 player;                  /* 0x7B36 */
    s32 pad;                    /* 0x7B38 */
} GameData;
extern GameData *gGameData;
extern void *g_padManager;
extern void *gMenuData;
SaveSlot *GameData_GetActiveSlot(GameData *self);
typedef struct Shop {
    u8 state;                   /* 0x00 */
    u8 unk1[3];
    CCardSet *cardSet;          /* 0x04 */
    u8 unk8[0x30];
    s32 points;                 /* 0x38 */
} Shop;
s32 CCardSet_GetStockCount(CCardSet *self, s32 cardId);
s32 CCardSet_GetDeckCount(CCardSet *self, s32 cardId);

/* Writes the result of shopping into the save slot: for each card the copies outside the deck and all owned
 * copies, how many different cards are owned, and the money left. The game is marked as not saved. */
void CCardShop_StoreToSave(Shop *self) {
    SaveSlot *slot = GameData_GetActiveSlot(gGameData);
    SaveCards *save = &slot->cards;
    s32 kindCount = 0;
    s32 i;

    for (i = 0; i < CARD_COUNT; i++) {
        save->stock[i] = CCardSet_GetStockCount(self->cardSet, i);
        save->owned[i] = CCardSet_GetStockCount(self->cardSet, i) + CCardSet_GetDeckCount(self->cardSet, i);
        if (save->owned[i] > 0) {
            kindCount++;
        }
    }
    save->kindCount = kindCount;
    slot->points = self->points;
    gGameData->modified = 1;
}
