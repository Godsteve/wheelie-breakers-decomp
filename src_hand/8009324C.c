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
extern CardInfo *gCardInfo;
extern TextData *gTextData;
NamedDeck *CardInfo_GetPlayerDeck(CardInfo *self, s32 index);
const char *TextData_GetText(TextData *self, s32 group, s32 sub, s32 id);
void GameData_CalcBikeParam(GameData *self, s16 *param, s16 bike, s16 *partSet, u32 ownedBikes);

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
static inline void SetRacerNames(GameData *self, s32 racer, s16 character) {
    TextData *textData = gTextData;
    u32 textId = sCharacterNameTexts[character];

    self->racerName[racer] = (void *)TextData_GetText(textData, TEXT_GROUP(textId), TEXT_SUB(textId), TEXT_NUMBER(textId));
    textId = sBikeNameTexts[character];
    self->bikeName[racer] = (void *)TextData_GetText(textData, TEXT_GROUP(textId), TEXT_SUB(textId), TEXT_NUMBER(textId));
}
static inline void SetBikeSetting(s16 *param, const s16 *setting) {
    param[0] = setting[0];
    param[1] = setting[1];
    param[2] = setting[2];
    param[3] = setting[3];
    param[4] = setting[4];
}

/* Sets up a race of the story: the player on the first bike against one opponent. */
void GameData_SetupStoryRace(GameData *self, s32 race) {
    self->mode = 0;
    self->unk3208 = 0;
    self->lapCount = 3;
    self->racerCount = 2;
    self->playerCount = 1;
    self->racerChar[0] = 0;
    self->racerChar[1] = sStoryRaces[race].opponent;
    self->racerBike[0] = 0;
    self->racerBike[1] = sStoryRaces[race].opponent;
    self->racerHelmet[0] = self->activeSlot->helmet;
    self->racerSuit[0] = self->activeSlot->suit;
    self->racerHelmet[1] = 0;
    self->racerSuit[1] = 0;
    GameData_CalcBikeParam(self, self->racerBikeParam[0], 0, self->activeSlot->partSets, self->activeSlot->ownedBikes);
    SetBikeSetting(self->racerBikeParam[1], sBikeSettings[self->racerBike[1]][sStoryRaces[race].partSet]);
    self->startRank[0] = 1;
    self->startRank[1] = 0;
    self->course = sStoryRaces[race].course;
    self->bgm = sStoryRaces[race].bgm;
    CopyDeck((RaceDeck *)self->racerDeck[0], (RaceDeck *)self->activeSlot->deck);
    CopyDeck((RaceDeck *)self->racerDeck[1], &CardInfo_GetPlayerDeck(gCardInfo, sStoryRaces[race].deck)->deck);
    self->racerName[0] = self->activeSlot->name;
    self->bikeName[0] = self->activeSlot->bikeName;
    SetRacerNames(self, 1, self->racerBike[1]);
    self->gameMode = 0;
    self->raceIndex = race;
    self->playerPad[0] = self->mainPad;
}
