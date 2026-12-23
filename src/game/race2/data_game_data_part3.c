/* game/race2/data_game_data_part3.c  0x800945EC-0x8009479C. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void GameData_ClearCpuRacers(GameData *self);

/* 800945EC size 0x1A4 likely: per-character test of 3498[] picks 3228[] (jump table 80269108) | live: not reached */
typedef struct BikeView {
    u8 unk0[0x3218];
    s16 racerChar[8]; /* 0x3218 */
    s16 racerBike[8]; /* 0x3228 */
    u8 unk3238[0x260];
    s16 racerDeckIndex[8]; /* 0x3498 */
} BikeView;

/* Gives a racer the bike of his character, but only when his deck is one of that character's own decks.
 * Otherwise the bike stays as it is. */
void GameData_SetBikeFromDeckIndex(BikeView *self, s32 racer) {
    /* Characters 1 to 15; the bike always has the same number as the character. */
    switch (self->racerChar[racer]) {
    case 1:
        /* Characters 1 and 2 have two decks each, all others one. */
        if (self->racerDeckIndex[racer] == 1 || self->racerDeckIndex[racer] == 2) {
            self->racerBike[racer] = 1;
        }
        break;
    case 2:
        if (self->racerDeckIndex[racer] == 3 || self->racerDeckIndex[racer] == 4) {
            self->racerBike[racer] = 2;
        }
        break;
    case 3:
        if (self->racerDeckIndex[racer] == 8) {
            self->racerBike[racer] = 3;
        }
        break;
    case 4:
        if (self->racerDeckIndex[racer] == 5) {
            self->racerBike[racer] = 4;
        }
        break;
    case 5:
        if (self->racerDeckIndex[racer] == 6) {
            self->racerBike[racer] = 5;
        }
        break;
    case 6:
        if (self->racerDeckIndex[racer] == 7) {
            self->racerBike[racer] = 6;
        }
        break;
    case 7:
        if (self->racerDeckIndex[racer] == 12) {
            self->racerBike[racer] = 7;
        }
        break;
    case 8:
        if (self->racerDeckIndex[racer] == 11) {
            self->racerBike[racer] = 8;
        }
        break;
    case 9:
        if (self->racerDeckIndex[racer] == 9) {
            self->racerBike[racer] = 9;
        }
        break;
    case 10:
        if (self->racerDeckIndex[racer] == 10) {
            self->racerBike[racer] = 10;
        }
        break;
    case 11:
        if (self->racerDeckIndex[racer] == 13) {
            self->racerBike[racer] = 11;
        }
        break;
    case 12:
        if (self->racerDeckIndex[racer] == 14) {
            self->racerBike[racer] = 12;
        }
        break;
    case 13:
        if (self->racerDeckIndex[racer] == 15) {
            self->racerBike[racer] = 13;
        }
        break;
    case 14:
        if (self->racerDeckIndex[racer] == 16) {
            self->racerBike[racer] = 14;
        }
        break;
    case 15:
        if (self->racerDeckIndex[racer] == 17) {
            self->racerBike[racer] = 15;
        }
        break;
    }
}

/* 80094790 size 0xC proven: racer count 3210 = player count 3214 */
void GameData_ClearCpuRacers(GameData *self) {
    self->racerCount = self->playerCount;
}
