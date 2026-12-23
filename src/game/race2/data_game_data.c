/* game/race2/data_game_data.c  0x80092E38-0x800935FC. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void GameData_Create(void);
s32 GameData_GetBgm(GameData *self);
s32 GameData_GetBikeName(GameData *self, s32 arg1);
s16 GameData_GetCourse(GameData *self);
s32 GameData_GetLapCount(GameData *self);
s32 GameData_GetMode(GameData *self);
s32 GameData_GetPlayerCount(GameData *self);
s32 GameData_GetPlayerPad(GameData *self, s32 arg1);
void GameData_GetRacerAppearance(GameData *self, s32 arg1, s16 *arg2, s16 *arg3, s16 *arg4, s16 *arg5);
s32 GameData_GetRacerBikeParam(s32 arg0, s32 arg1);
s32 GameData_GetRacerCount(GameData *self);
s32 GameData_GetRacerDeck(s32 arg0, s32 arg1);
s32 GameData_GetRacerName(GameData *self, s32 arg1);
s32 GameData_GetResultRank(GameData *self, s32 arg1);
s32 GameData_GetStartRank(GameData *self, s32 arg1);
s32 GameData_GetUnk3208(GameData *self);
void GameData_InitSlot(GameData *self, SaveSlot *slot);
void GameData_SetBgm(GameData *self, s32 arg1);
void GameData_SetCourse(GameData *self, s16 arg1);
void GameData_SetLapCount(GameData *self, s32 arg1);
void GameData_SetMode(GameData *self, s32 arg1);
void GameData_SetPlayerCount(GameData *self, s32 arg1);
void GameData_SetPlayerPad(GameData *self, s32 arg1, s32 arg2);
void GameData_SetRacerCount(GameData *self, s32 arg1);
void GameData_SetResultRank(GameData *self, s32 arg1, s32 arg2);
void GameData_SetUnk3208(GameData *self, s32 arg1);
void GameData_ctor(GameData *self);
extern s32 gGameData;
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);
s32 operator_new(s32 arg0, s32 arg1);
extern const char sDefaultPlayerName[];
char *strcpy(char *dst, const char *src);

/* 80092E38 size 0x38 proven: allocates 0x7D50 singleton gGameData */
void GameData_Create(void) {
    if ((s32) gGameData == 0) {
        gGameData = operator_new(0x7D50, 0);
    }
}

/* 80092E70 size 0x268 proven: clears slots and defaults */
/* Clears all save slots and makes the default profile of slot 0, which all players use. */
void GameData_ctor(GameData *self) {
    SaveSlot *slot;
    s32 i;

    for (i = 0; i < 5; i++) {
        self->slots[i].id = i;
        GameData_InitSlot(self, &self->slots[i]);
    }
    self->activeSlot = &self->slots[0];
    self->mode = 5;
    self->racerCount = 1;
    memset(self->racerChar, 0, sizeof(self->racerChar));
    memset(self->racerBike, 0, sizeof(self->racerBike));
    memset(self->racerHelmet, 0, sizeof(self->racerHelmet));
    memset(self->racerSuit, 0, sizeof(self->racerSuit));
    memset(self->racerDeck, 0, sizeof(self->racerDeck));
    self->course = 0;
    self->bgm = 17;
    self->grandPrix = 0;
    slot = &self->slots[0];
    strcpy(slot->name, sDefaultPlayerName);
    strcpy(slot->bikeName, sDefaultPlayerName + 9);
    slot->ownedBikes = 0xFFFFF;
    slot->character = 0;
    slot->unk48 = 3;
    slot->unk50 = 1;
    for (i = 0; i < 5; i++) {
        slot->parts[i] = -1;
    }
    slot->bikeParam[0] = 4;
    slot->bikeParam[1] = 4;
    slot->bikeParam[2] = 4;
    slot->bikeParam[3] = 0;
    slot->bikeParam[4] = 1;
    slot->unk234 = 15;
    slot->deck[26] = 15;
    slot->deck[27] = -1;
    slot->deck[28] = -1;
    slot->deck[1] = 1;
    slot->deck[2] = 2;
    slot->deck[3] = 2;
    slot->deck[4] = 43;
    slot->deck[5] = 44;
    slot->deck[6] = 45;
    slot->deck[7] = 45;
    slot->deck[8] = 45;
    slot->deck[9] = 50;
    slot->deck[10] = 68;
    slot->deck[11] = 68;
    slot->deck[12] = 106;
    slot->deck[13] = 114;
    slot->deck[14] = 114;
    slot->deck[15] = 114;
    slot->unk3A0 = 15;
    slot->used = 1;
    for (i = 0; i < 8; i++) {
        self->playerPad[i] = i;
    }
    for (i = 0; i < 10; i++) {
        slot->unk98C[i] = 0;
    }
    slot->unk9A0 = 0;
    slot->unk9A2 = 0;
    slot->unk87C = 0;
    self->playerCount = 1;
    self->unk353C = 1;
    for (i = 0; i < 4; i++) {
        self->menuCursor[i] = 0;
    }
    self->unk3550 = 0;
    for (i = 0; i < 4; i++) {
        self->flag7B34[i] = 0;
    }
    self->mainPad = 0;
    for (i = 0; i < 4; i++) {
        memcpy(self->profile[i], slot->name, sizeof(self->profile[0]));
    }
    self->unk7D4C = 0;
}

/* 800930D8 size 0x10 likely: writes 3204 = arg and 34B0 = 2 | live: ran only where expected */
void GameData_SetMode(GameData *self, s32 arg1) {
    self->mode = arg1;
    self->gameMode = 2;
}

/* 800930E8 size 0x8 guess: setter | live: ran only where expected */
void GameData_SetUnk3208(GameData *self, s32 arg1) {
    self->unk3208 = arg1;
}

/* 800930F0 size 0x8 likely: setter 320C | live: ran only where expected */
void GameData_SetLapCount(GameData *self, s32 arg1) {
    self->lapCount = arg1;
}

/* 800930F8 size 0x8 proven: setter 3210 */
void GameData_SetRacerCount(GameData *self, s32 arg1) {
    self->racerCount = arg1;
}

/* 80093100 size 0x8 proven: setter 3214 */
void GameData_SetPlayerCount(GameData *self, s32 arg1) {
    self->playerCount = arg1;
}

/* 80093108 size 0x8 proven: setter 34A8 */
void GameData_SetCourse(GameData *self, s16 arg1) {
    self->course = arg1;
}

/* 80093110 size 0x8 proven: setter 34AC */
void GameData_SetBgm(GameData *self, s32 arg1) {
    self->bgm = arg1;
}

/* 80093118 size 0x10 proven: setter 34B8[] */
void GameData_SetPlayerPad(GameData *self, s32 arg1, s32 arg2) {
    self->playerPad[arg1] = arg2;
}

/* 80093128 size 0x8 likely: getter 3204 | live: ran only where expected */
s32 GameData_GetMode(GameData *self) {
    return self->mode;
}

/* 80093130 size 0x8 guess: getter | live: ran only where expected */
s32 GameData_GetUnk3208(GameData *self) {
    return self->unk3208;
}

/* 80093138 size 0x8 tested: getter 320C | live: value 3 = laps shown and driven */
s32 GameData_GetLapCount(GameData *self) {
    return self->lapCount;
}

/* 80093140 size 0x8 proven: getter 3210 */
s32 GameData_GetRacerCount(GameData *self) {
    return self->racerCount;
}

/* 80093148 size 0x8 proven: getter 3214 */
s32 GameData_GetPlayerCount(GameData *self) {
    return self->playerCount;
}

/* 80093150 size 0x3C proven: returns char, bike and two gear ids of a racer */
void GameData_GetRacerAppearance(GameData *self, s32 arg1, s16 *arg2, s16 *arg3, s16 *arg4, s16 *arg5) {
    if ((arg1 >= 0) && (arg1 < 8)) {
        *arg2 = self->racerChar[arg1];
        *arg3 = self->racerBike[arg1];
        *arg4 = self->racerSuit[arg1];
        *arg5 = self->racerHelmet[arg1];
    }
}

/* 8009318C size 0x28 proven: returns 3258 + n*3A for n in 0..7 */
s32 GameData_GetRacerDeck(s32 arg0, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < 8)) {
        return arg0 + (arg1 * 0x3A) + 0x3258;
    }
    return 0;
}

/* 800931B4 size 0x28 proven: returns 3428 + n*A for n in 0..7 */
s32 GameData_GetRacerBikeParam(s32 arg0, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < 8)) {
        return arg0 + (arg1 * 0xA) + 0x3428;
    }
    return 0;
}

/* 800931DC size 0x10 likely: getter 3478[] | live: ran only where expected */
s32 GameData_GetStartRank(GameData *self, s32 arg1) {
    return self->startRank[arg1];
}

/* 800931EC size 0x8 proven: getter 34A8 */
s16 GameData_GetCourse(GameData *self) {
    return self->course;
}

/* 800931F4 size 0x8 proven: getter 34AC */
s32 GameData_GetBgm(GameData *self) {
    return self->bgm;
}

/* 800931FC size 0x10 proven: getter 34B8[] */
s32 GameData_GetPlayerPad(GameData *self, s32 arg1) {
    return self->playerPad[arg1];
}

/* 8009320C size 0x10 proven: getter 34D8[] */
s32 GameData_GetRacerName(GameData *self, s32 arg1) {
    return (s32) self->racerName[arg1];
}

/* 8009321C size 0x10 guess: getter 34F8[] | live: ran only where expected */
s32 GameData_GetBikeName(GameData *self, s32 arg1) {
    return (s32) self->bikeName[arg1];
}

/* 8009322C size 0x10 likely: setter 3518[] | live: ran only where expected */
void GameData_SetResultRank(GameData *self, s32 arg1, s32 arg2) {
    self->resultRank[arg1] = arg2;
}

/* 8009323C size 0x10 likely: getter 3518[] | live: not reached */
s32 GameData_GetResultRank(GameData *self, s32 arg1) {
    return self->resultRank[arg1];
}

/* 8009324C size 0x3B0 proven: story opponent table 80251028 */
#pragma push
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
#pragma pop
