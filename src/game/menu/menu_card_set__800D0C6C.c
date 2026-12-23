/* game/menu/menu_card_set__800D0C6C.c: CCardSet_SetFilter. Belongs to game/menu/menu_card_set.c, kept apart because its declarations differ from its neighbours'. */
/* 800D0C6C size 0x15C proven: builds visible list +2fe4/+31dc by card type */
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
void CCardSet_CountCategories(CardSet *self);

/* Rebuilds the visible card list from the deck or the trunk. filter: 0 all cards, 1 monsters, 2 magic, 3 traps;
 * other values are ignored. */
void CCardSet_SetFilter(CardSet *self, u8 filter) {
    s32 count;
    s32 *list;
    s32 kind;
    u8 isShown;
    s32 i;

    if (filter < 4) {
        /* card kind that belongs to each filter */
        s32 kinds[4] = {-1, 0, 1, 2};

        count = 0;
        list = NULL;
        self->filter = filter;
        kind = kinds[filter];
        /* source 0 = deck, 1 = trunk */
        switch (self->source) {
        case 0:
            count = self->deckCount;
            list = self->deckList;
            break;
        case 1:
            count = self->stockCount;
            list = self->stockList;
            break;
        }
        /* start with an empty list, then add the cards that fit */
        memset(self->viewIds, -1, sizeof(self->viewIds));
        self->viewCount = 0;
        for (i = 0; i < count; i++) {
            CardRecord *card;

            isShown = 0;
            card = CardInfo_GetCard(self->cardInfo, list[i]);

            if (card != NULL) {
                if (filter == 0) {
                    isShown = 1;
                } else if (card->kind == kind) {
                    isShown = 1;
                }
                if (isShown == 1) {
                    /* keep the card id and its place in the full list */
                    self->viewIds[self->viewCount] = list[i];
                    self->viewIndex[self->viewCount] = i;
                    self->viewCount++;
                }
            }
        }
        /* the screens read the list through these pointers */
        self->shownIds = self->viewIds;
        self->shownCountB = &self->viewCount;
        self->shownCountA = &self->viewCount;
        CCardSet_CountCategories(self);
    }
}
