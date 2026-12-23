/* game/race2/data_game_data__8009479C.c: GameData_AddCpuRacer. Belongs to game/race2/data_game_data.c, kept apart because its declarations differ from its neighbours'. */
/* 8009479C size 0x348 proven: appends racer at index 3210; avoids colour already used by players */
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
/* the part of SaveSlot from its name on */
typedef struct Profile {
    char name[0x20]; /* 0x0 */
    char bikeName[0x20]; /* 0x20 */
    u8 unk40[0x8];
    u32 ownedBikes; /* 0x48 */
    u8 unk4C[0x820];
} Profile; /* size 0x86C */
typedef struct GameDataRace {
    u8 unk0[0x3210];
    s32 racerCount; /* 0x3210 */
    s32 playerCount; /* 0x3214 */
    s16 racerChar[8]; /* 0x3218 */
    s16 racerBike[8]; /* 0x3228 */
    s16 racerHelmet[8]; /* 0x3238 */
    s16 racerSuit[8]; /* 0x3248 */
    RaceDeck racerDeck[8]; /* 0x3258 */
    s16 racerBikeParam[8][5]; /* 0x3428 */
    s32 startRank[8]; /* 0x3478 */
    u8 unk3498[0x20];
    s32 playerPad[8]; /* 0x34B8 */
    const char *racerName[8]; /* 0x34D8 */
    const char *bikeName[8]; /* 0x34F8 */
    u8 unk3518[0xBC];
    Profile profile[4]; /* 0x35D4 */
} GameDataRace;
extern CardInfo *gCardInfo;
extern TextData *gTextData;
s32 rand(void);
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

/* Adds a computer racer; its deck is drawn from the levels that the bikes of the players stand for. */
void GameData_AddCpuRacer(GameDataRace *self, s32 character) {
    s32 j;
    NamedDeck *deck;
    s32 levels[4];
    s32 levelCount = 0;
    s32 i;

    self->racerChar[self->racerCount] = character;
    self->racerBike[self->racerCount] = character;
    for (i = 0; i < self->playerCount; i++) {
        s32 level = 0;
        s32 isNew;
        u32 ownedBikes = self->profile[self->playerPad[i]].ownedBikes;

        if (ownedBikes & 0x11) {
            level = 2;
        } else if (ownedBikes & 0x10) {
            level = 1;
        }
        isNew = 1;
        for (j = 0; j < levelCount; j++) {
            if (level == levels[j]) {
                isNew = 0;
                break;
            }
        }
        if (isNew) {
            levels[levelCount++] = level;
        }
    }
    i = rand() % levelCount;
    deck = CardInfo_GetPlayerDeck(gCardInfo, sCpuDecks[character][levels[i]]);
    CopyDeck(&self->racerDeck[self->racerCount], &deck->deck);
    SetRacerNames(self, self->racerCount, character);
    SetBikeSetting(self->racerBikeParam[self->racerCount], sBikeSettings[character][0]);
    for (i = 0; i <= self->racerCount; i++) {
        self->startRank[i] = self->racerCount - i;
    }
    self->racerCount++;
}
