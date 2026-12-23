/* game/race2/data_game_data__80093B48.c: GameData_SetupTutorial. Belongs to game/race2/data_game_data.c, kept apart because its declarations differ from its neighbours'. */
/* 80093B48 size 0x29C likely: mode 3 with fixed values | live: ran only where expected */
#include "wb/race2.h"

extern const s32 sTutorialDecks[]; /* deck per computer racer */
typedef struct DeckCards { s16 id[25]; } DeckCards;
typedef struct RaceDeck {
    s16 id; /* 0x0 */
    DeckCards cards; /* 0x2 */
    s16 cardCount; /* 0x34 */
    u16 unk36; /* 0x36 */
    u16 unk38; /* 0x38 */
} RaceDeck; /* size 0x3A */
typedef struct GameDataRace {
    u8 unk0[0x3200];
    SaveSlot *activeSlot; /* 0x3200 */
    s32 mode; /* 0x3204 */
    s32 unk3208; /* 0x3208 */
    s32 lapCount; /* 0x320C */
    s32 racerCount; /* 0x3210 */
    s32 playerCount; /* 0x3214 */
    s16 racerChar[8]; /* 0x3218 */
    s16 racerBike[8]; /* 0x3228 */
    s16 racerHelmet[8]; /* 0x3238 */
    s16 racerSuit[8]; /* 0x3248 */
    RaceDeck racerDeck[8]; /* 0x3258 */
    s16 racerBikeParam[8][5]; /* 0x3428 */
    s32 startRank[8]; /* 0x3478 */
    s16 unk3498[8]; /* 0x3498 */
    s16 course; /* 0x34A8 */
    s32 bgm; /* 0x34AC */
    s32 gameMode; /* 0x34B0 */
    s32 raceIndex; /* 0x34B4 */
    s32 playerPad[8]; /* 0x34B8 */
    const char *racerName[8]; /* 0x34D8 */
    const char *bikeName[8]; /* 0x34F8 */
    u8 unk3518[0x4620];
    s32 mainPad; /* 0x7B38 */
} GameDataRace;
extern CardInfo *gCardInfo;
s16 *CardInfo_GetDeck(CardInfo *self, s32 index);

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
static inline void CopyDeck(RaceDeck *dst, const RaceDeck *src) {
    dst->id = src->id;
    dst->cards = src->cards;
    dst->cardCount = src->cardCount;
    dst->unk36 = src->unk36;
    dst->unk38 = src->unk38;
}
static inline void SetBikeSetting(s16 *param, const s16 *setting) {
    param[0] = setting[0];
    param[1] = setting[1];
    param[2] = setting[2];
    param[3] = setting[3];
    param[4] = setting[4];
}

/* Sets up a tutorial race against one computer racer. */
void GameData_SetupTutorial(GameDataRace *self, s32 lesson) {
    SaveSlot *save;
    s16 *cards;
    s32 i;

    save = self->activeSlot;
    self->mode = 3;
    self->unk3208 = 2;
    self->racerCount = 2;
    self->playerCount = 1;
    self->racerChar[0] = 0;
    self->racerBike[0] = 0;
    self->racerHelmet[0] = save->helmet;
    self->racerSuit[0] = save->suit;
    SetBikeSetting(self->racerBikeParam[0], save->bikeParam);
    self->startRank[0] = 0;
    CopyDeck(&self->racerDeck[0], (RaceDeck *) save->deck);
    self->racerChar[1] = 15;
    self->racerBike[1] = 15;
    self->racerHelmet[1] = 0;
    self->racerSuit[1] = 0;
    self->startRank[1] = 4;
    self->racerDeck[1].cardCount = 0;
    cards = CardInfo_GetDeck(gCardInfo, sTutorialDecks[15]);
    self->racerDeck[1].id = cards[0];
    for (i = 0; i < 25; i++) {
        s16 card = cards[i + 1];
        self->racerDeck[1].cards.id[i] = card;
        if (card >= 0) {
            self->racerDeck[1].cardCount++;
        }
    }
    *(s16 *) &self->racerDeck[1].unk36 = -1;
    *(s16 *) &self->racerDeck[1].unk38 = -1;
    self->course = 0;
    self->bgm = 0x17;
    self->raceIndex = lesson;
    self->gameMode = 3;
    self->playerPad[0] = self->mainPad;
}
