/* game/race2/data_game_data__80094AF4.c: GameData_SetupTestRiding. Belongs to game/race2/data_game_data.c, kept apart because its declarations differ from its neighbours'. */
/* 80094AF4 size 0x1D4 tested: mode 4: one racer, one player, 3 laps, active slot deck | live: ran once, when a course was chosen in Tune-up / Test Ride: mode 5 to 4, +0x3208 = 3, laps 3, racers 1; the pause menu says "Return to th */
#include "wb/race2.h"

typedef struct DeckCards { s16 id[25]; } DeckCards;
typedef struct RaceDeck {
    s16 id; /* 0x0 */
    DeckCards cards; /* 0x2 */
    s16 cardCount; /* 0x34 */
    u16 unk36; /* 0x36 */
    u16 unk38; /* 0x38 */
} RaceDeck; /* size 0x3A */
void GameData_CalcBikeParam(GameData *self, s16 *param, s16 character, s16 *partSets, u32 ownedBikes);

/* Prepares a test ride: 3 laps, one racer, no opponents. The rider and the bike values come from the save. With
 * useAllParts the rider is character 0 and the values are calculated from the part sets and the owned bikes. */
void GameData_SetupTestRiding(GameData *self, s32 course, s32 useAllParts) {
    SaveSlot *save;
    RaceDeck *deck;
    RaceDeck *saveDeck;

    /* Mode 4 = test ride. */
    self->mode = 4;
    save = self->activeSlot;
    self->unk3208 = 3;
    self->lapCount = 3;
    self->racerCount = 1;
    self->playerCount = 1;
    self->racerBike[0] = 0;
    self->racerHelmet[0] = save->helmet;
    self->racerSuit[0] = save->suit;
    /* Copy the deck of the save. */
    ((RaceDeck *) self->racerDeck[0])->id = ((RaceDeck *) save->deck)->id;
    ((RaceDeck *) self->racerDeck[0])->cards = ((RaceDeck *) save->deck)->cards;
    ((RaceDeck *) self->racerDeck[0])->cardCount = ((RaceDeck *) save->deck)->cardCount;
    ((RaceDeck *) self->racerDeck[0])->unk36 = ((RaceDeck *) save->deck)->unk36;
    ((RaceDeck *) self->racerDeck[0])->unk38 = ((RaceDeck *) save->deck)->unk38;
    /* Calculate the bike values for character 0 (the player's own rider), or copy rider and values from the save. */
    if (useAllParts != 0) {
        self->racerChar[0] = 0;
        GameData_CalcBikeParam(self, self->racerBikeParam[0], 0, save->partSets, save->ownedBikes);
    } else {
        self->racerChar[0] = save->character;
        self->racerBikeParam[0][0] = save->bikeParam[0];
        self->racerBikeParam[0][1] = save->bikeParam[1];
        self->racerBikeParam[0][2] = save->bikeParam[2];
        self->racerBikeParam[0][3] = save->bikeParam[3];
        self->racerBikeParam[0][4] = save->bikeParam[4];
    }
    self->startRank[0] = 0;
    self->course = course;
    /* Fixed music for the test ride. */
    self->bgm = 0x1D;
    self->gameMode = 5;
    self->raceIndex = 0;
    self->playerPad[0] = self->mainPad;
}
