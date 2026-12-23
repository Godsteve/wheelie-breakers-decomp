/* game/menu/race_ai_difficulty_part2.c  0x8011FC44-0x801207F8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 AIDifficulty_GetRecord(s32 arg0, s32 arg1);

/* 8011FC44 size 0xB74 proven: difficulty id per racer from story chapter or cup (switch over 12) */
/* stand-in with the size of the constants that the functions before this one leave in .rodata */
const u8 sEarlierConstants[0x1ED0] = {1};

typedef struct AIDifficultyData {
    u8 records[8][0x9C];
    s32 levels[8];              /* 0x4E0 difficulty of each racer, -1 for none */
    s32 recordIndex[8];         /* 0x500 */
} AIDifficultyData;

typedef struct RacerEntry {
    s32 character;
    u8 unk4[0x18];
    s32 kind;                   /* 0x1C 1: driven by the computer */
    u8 unk20[0x14];
} RacerEntry;

typedef struct RaceSetup {
    u8 unk0[0x10];
    s32 racerCount;             /* 0x10 */
    u8 unk14[0xC];
    s32 mode;                   /* 0x20 0 story, 1 grand prix */
    u32 stage;                  /* 0x24 */
    s32 unk28;
    RacerEntry racers[8];       /* 0x2C */
} RaceSetup;

typedef struct PlayerProfile {
    u8 unk0[0x48];
    u32 flags;                  /* 0x48 */
} PlayerProfile;

extern void *gGameData;
s32 GameData_CheckFlag880(void *self, s32 flag);
s32 GameData_GetGrandPrix(void *self);
s32 GameData_GetPlayerCount(void *self);
PlayerProfile *GameData_GetPlayerProfile(void *self, s32 player);
int rand(void);

/* Chooses a difficulty level number for each computer rider. In story mode it depends on the stage, in a Grand
 * Prix on the character and the cup, and in other races on the character and on how far the human players have
 * come. */
void AIDifficulty_SelectLevels(AIDifficultyData *self, RaceSetup *race) {
    if (race->mode == 0) {
        /* another set of levels is used when flag 0x400 is set (probably: stage 10 of the story was won) */
        s32 isCleared = GameData_CheckFlag880(gGameData, 0x400);
        s32 level;
        s32 i;

        /* levels 0 to 11 for the first time, 12 to 23 when flag 0x400 is set */
        switch (race->stage) {
        case 0:
            if (isCleared) {
                level = 12;
            } else {
                level = 0;
            }
            break;
        case 1:
            if (isCleared) {
                level = 13;
            } else {
                level = 1;
            }
            break;
        case 2:
            if (isCleared) {
                level = 14;
            } else {
                level = 2;
            }
            break;
        case 3:
            if (isCleared) {
                level = 15;
            } else {
                level = 3;
            }
            break;
        case 4:
            if (isCleared) {
                level = 16;
            } else {
                level = 4;
            }
            break;
        case 5:
            if (isCleared) {
                level = 17;
            } else {
                level = 5;
            }
            break;
        case 6:
            if (isCleared) {
                level = 18;
            } else {
                level = 6;
            }
            break;
        case 7:
            if (isCleared) {
                level = 19;
            } else {
                level = 7;
            }
            break;
        case 8:
            if (isCleared) {
                level = 20;
            } else {
                level = 8;
            }
            break;
        case 9:
            if (isCleared) {
                level = 21;
            } else {
                level = 9;
            }
            break;
        case 10:
            if (isCleared) {
                level = 22;
            } else {
                level = 10;
            }
            break;
        case 11:
            if (isCleared) {
                level = 23;
            } else {
                level = 11;
            }
            break;
        default:
            level = -1;
            break;
        }
        for (i = 0; i < 8; i++) {
            self->levels[i] = level;
        }
    } else if (race->mode == 1) {
        s32 cup = GameData_GetGrandPrix(gGameData);
        /* one row for each character, one column for each cup */
        s32 cupLevels[16][4] = {
            {24, 39, 54, 69},
            {24, 39, 54, 69},
            {25, 40, 55, 70},
            {26, 41, 56, 71},
            {27, 42, 57, 72},
            {28, 43, 58, 73},
            {29, 44, 59, 74},
            {30, 45, 60, 75},
            {31, 46, 61, 76},
            {32, 47, 62, 77},
            {33, 48, 63, 78},
            {34, 49, 64, 79},
            {35, 50, 65, 80},
            {36, 51, 66, 81},
            {37, 52, 67, 82},
            {38, 53, 68, 83},
        };
        s32 racerCount = race->racerCount;
        RacerEntry *racers = race->racers;
        s32 i;

        for (i = 0; i < racerCount; i++) {
            /* kind 1 is a computer rider */
            if (racers[i].kind == 1) {
                self->levels[i] = cupLevels[racers[i].character][cup];
            }
        }
    } else {
        /* for each character: the levels against new, good and very good players */
        s32 levels0_0[3] = {84, -1, -1};
        s32 levels0_1[3] = {87, 88, -1};
        s32 levels0_2[3] = {90, 91, 92};
        s32 levels1_0[3] = {93, -1, -1};
        s32 levels1_1[3] = {96, 97, -1};
        s32 levels1_2[3] = {99, 100, 101};
        s32 levels2_0[3] = {102, -1, -1};
        s32 levels2_1[3] = {105, 106, -1};
        s32 levels2_2[3] = {108, 109, -1};
        s32 levels3_0[3] = {111, -1, -1};
        s32 levels3_1[3] = {114, -1, -1};
        s32 levels3_2[3] = {117, 118, 119};
        s32 levels4_0[3] = {120, -1, -1};
        s32 levels4_1[3] = {123, -1, -1};
        s32 levels4_2[3] = {126, 127, -1};
        s32 levels5_0[3] = {129, -1, -1};
        s32 levels5_1[3] = {132, 133, -1};
        s32 levels5_2[3] = {135, 136, -1};
        s32 levels6_0[3] = {138, -1, -1};
        s32 levels6_1[3] = {141, 142, -1};
        s32 levels6_2[3] = {144, 145, 146};
        s32 levels7_0[3] = {147, 148, -1};
        s32 levels7_1[3] = {150, 151, -1};
        s32 levels7_2[3] = {153, 154, -1};
        s32 levels8_0[3] = {156, -1, -1};
        s32 levels8_1[3] = {159, -1, -1};
        s32 levels8_2[3] = {162, 163, -1};
        s32 levels9_0[3] = {165, -1, -1};
        s32 levels9_1[3] = {168, 169, -1};
        s32 levels9_2[3] = {171, 172, -1};
        s32 levels10_0[3] = {174, -1, -1};
        s32 levels10_1[3] = {177, -1, -1};
        s32 levels10_2[3] = {180, 181, -1};
        s32 levels11_0[3] = {183, -1, -1};
        s32 levels11_1[3] = {186, -1, -1};
        s32 levels11_2[3] = {189, -1, -1};
        s32 levels12_0[3] = {192, -1, -1};
        s32 levels12_1[3] = {195, 196, 197};
        s32 levels12_2[3] = {198, -1, -1};
        s32 levels13_0[3] = {201, -1, -1};
        s32 levels13_1[3] = {204, -1, -1};
        s32 levels13_2[3] = {207, 208, -1};
        s32 levels14_0[3] = {210, -1, -1};
        s32 levels14_1[3] = {213, -1, -1};
        s32 levels14_2[3] = {216, 217, -1};
        s32 *characterLevels[16][3] = {
            {levels0_0, levels0_1, levels0_2},
            {levels0_0, levels0_1, levels0_2},
            {levels1_0, levels1_1, levels1_2},
            {levels2_0, levels2_1, levels2_2},
            {levels3_0, levels3_1, levels3_2},
            {levels4_0, levels4_1, levels4_2},
            {levels5_0, levels5_1, levels5_2},
            {levels6_0, levels6_1, levels6_2},
            {levels7_0, levels7_1, levels7_2},
            {levels8_0, levels8_1, levels8_2},
            {levels9_0, levels9_1, levels9_2},
            {levels10_0, levels10_1, levels10_2},
            {levels11_0, levels11_1, levels11_2},
            {levels12_0, levels12_1, levels12_2},
            {levels13_0, levels13_1, levels13_2},
            {levels14_0, levels14_1, levels14_2},
        };
        s32 candidates[9];
        u8 hasRank[3];
        void *gameData = gGameData;
        s32 playerCount = GameData_GetPlayerCount(gameData);
        s32 racerCount = race->racerCount;
        RacerEntry *racers;
        s32 count;
        s32 i;
        s32 j;
        s32 k;

        /* which kinds of players take part: 2 flag 0x20000 is set, 1 only flag 0x10000 (game finished), 0 neither */
        hasRank[0] = 0;
        hasRank[1] = 0;
        hasRank[2] = 0;
        for (i = 0; i < playerCount; i++) {
            u32 flags = GameData_GetPlayerProfile(gameData, i)->flags;

            if (flags & 0x20000) {
                hasRank[2] = 1;
            } else if (flags & 0x10000) {
                hasRank[1] = 1;
            } else {
                hasRank[0] = 1;
            }
        }
        racers = race->racers;
        for (i = 0; i < racerCount; i++) {
            if (racers[i].kind == 1) {
                /* collect the levels that fit the players of this race; -1 ends a list */
                count = 0;
                for (j = 0; j < 9; j++) {
                    candidates[j] = -1;
                }
                for (j = 0; j < 3; j++) {
                    if (hasRank[j]) {
                        for (k = 0; k < 3 && characterLevels[racers[i].character][j][k] > -1; k++) {
                            candidates[count] = characterLevels[racers[i].character][j][k];
                            count++;
                        }
                    }
                }
                if (count > 0) {
                    /* take one of them at random */
                    self->levels[i] = candidates[rand() % count];
                }
            }
        }
    }
}

/* 801207B8 size 0x40 proven: record of racer a1, 0x9c bytes, or 0 */
s32 AIDifficulty_GetRecord(s32 arg0, s32 arg1) {
    s32 temp_r0;

    if ((arg1 >= 0) && (arg1 < 8)) {
        temp_r0 = M2C_FIELD((arg0 + (arg1 * 4)), s32 *, 0x500);
        if ((temp_r0 >= 0) && (temp_r0 < 8)) {
            return arg0 + (temp_r0 * 0x9C);
        }
    }
    return 0;
}
