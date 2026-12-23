/* game/race2/data_game_data__800935FC.c: GameData_SetupGrandPrixRace. Belongs to game/race2/data_game_data.c, kept apart because its declarations differ from its neighbours'. */
/* 800935FC size 0x54C proven: GP table [gp][race] */
#include "wb/race2.h"

#include "wb/lib_r4c.h"
typedef struct DeckCards { s16 id[25]; } DeckCards;
typedef struct RaceDeck {
    s16 id; /* 0x0 */
    DeckCards cards; /* 0x2 */
    s16 cardCount; /* 0x34 */
    u16 unk36; /* 0x36 */
    u16 unk38; /* 0x38 */
} RaceDeck; /* size 0x3A */
typedef struct NamedDeck {
    u16 name[0x20]; /* 0x0 */
    RaceDeck deck; /* 0x40 */
} NamedDeck; /* size 0x7A */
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
extern TextData *gTextData;
NamedDeck *CardInfo_GetPlayerDeck(CardInfo *self, s32 index);
const char *TextData_GetText(TextData *self, s32 group, s32 sub, s32 id);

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
static inline void SetRacerNames(GameDataRace *self, s32 racer, s16 character) {
    TextData *textData = gTextData;
    u32 textId = sCharacterNameTexts[character];

    self->racerName[racer] = TextData_GetText(textData, TEXT_GROUP(textId), TEXT_SUB(textId), TEXT_NUMBER(textId));
    textId = sBikeNameTexts[character];
    self->bikeName[racer] = TextData_GetText(textData, TEXT_GROUP(textId), TEXT_SUB(textId), TEXT_NUMBER(textId));
}
static inline void SetBikeSetting(s16 *param, const s16 *setting) {
    param[0] = setting[0];
    param[1] = setting[1];
    param[2] = setting[2];
    param[3] = setting[3];
    param[4] = setting[4];
}

/* Sets up race `race` of cup `cup` with seven computer racers. */
void GameData_SetupGrandPrixRace(GameDataRace *self, s32 cup, s32 race) {
    s32 i;
    SaveSlot *save;

    self->racerCount = 8;
    self->playerCount = 1;
    self->racerChar[0] = self->activeSlot->character;
    self->racerBike[0] = 0;
    save = self->activeSlot;
    self->racerHelmet[0] = save->helmet;
    self->racerSuit[0] = save->suit;
    for (i = 0; i < 5; i++) {
        self->racerBikeParam[0][i] = save->bikeParam[i];
    }
    CopyDeck(&self->racerDeck[0], (RaceDeck *)save->deck);
    self->mode = 1;
    self->course = sGrandPrixRaces[cup][race].course;
    self->unk3208 = sGrandPrixRaces[cup][race].unk2;
    self->gameMode = 1;
    self->raceIndex = race;
    self->lapCount = 3;
    self->bgm = sCourseBgm[self->course];
    self->startRank[0] = 7;
    self->racerName[0] = self->activeSlot->name;
    if (self->racerChar[0] == 0) {
        self->bikeName[0] = self->activeSlot->bikeName;
    } else {
        SetRacerNames(self, 0, self->racerChar[0]);
    }
    self->racerName[0] = self->activeSlot->name;
    if (race == 0) {
        for (i = 0; i < 8; i++) {
            self->activeSlot->grandPrixPoints[cup][i] = 0;
        }
    }
    for (i = 0; i < self->racerCount - 1; i++) {
        const GrandPrixRacerEntry *racer = &sGrandPrixRacers[cup][i];
        NamedDeck *deck;

        self->racerChar[i + 1] = racer->character;
        self->racerBike[i + 1] = racer->character;
        self->racerHelmet[i + 1] = 0;
        self->racerSuit[i + 1] = 0;
        SetBikeSetting(self->racerBikeParam[i + 1], sBikeSettings[self->racerBike[i + 1]][racer->partSet]);
        deck = CardInfo_GetPlayerDeck(gCardInfo, racer->deck);
        self->racerDeck[i + 1].id = deck->deck.id;
        self->racerDeck[i + 1].cards = deck->deck.cards;
        self->racerDeck[i + 1].cardCount = deck->deck.cardCount;
        self->racerDeck[i + 1].unk36 = deck->deck.unk36;
        self->racerDeck[i + 1].unk38 = deck->deck.unk38;
        self->startRank[i + 1] = i;
        SetRacerNames(self, i + 1, self->racerBike[i + 1]);
    }
    self->playerPad[0] = self->mainPad;
}
