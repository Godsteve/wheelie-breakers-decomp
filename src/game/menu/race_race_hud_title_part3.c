/* game/menu/race_race_hud_title_part3.c  0x800E5040-0x800E52B4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800E5040 size 0x274 tested: +30 text by race id, table holds championship and cup round names | live: rule 1: Bronze Cup Round 1; rule 2: Silver Cup Round 2; rule 3/4: 2/3 Player Match; rule 0: Virtual Arena; rule 5: Test Ride;  */
typedef struct TextKey {
    /* 0x0 */ s32 bank;
    /* 0x4 */ s32 group;
    /* 0x8 */ s32 id;
} TextKey;

typedef struct RaceTitle {
    /* 0x0 */ u8 unk0_[0x4];
    /* 0x4 */ s32 rule;
    /* 0x8 */ u8 unk8_[0x28];
    /* 0x30 */ const char *raceName;
} RaceTitle;

/* stand-in with the size of the tables that the functions before this one leave in .rodata */
const u8 sEarlierConstants[0xF4] = {1};
extern void *gTextData;
const char *TextData_GetText(void *self, s32 bank, s32 group, s32 id);

/* Sets the race name of the race title from the text table of the rule. A negative number removes the name. */
void RaceTitleHud_SetRaceName(RaceTitle *self, s32 race) {
    if (race >= 0) {
        /* text numbers for story races (rule 0) */
        TextKey storyRaces[3] = {
            {10, 0, 0x413},
            {10, 0, 0x414},
            {10, 0, 0x415},
        };
        /* text numbers for Grand Prix races (rules 1 and 2) */
        TextKey grandPrixRaces[18] = {
            {10, 0, 0x424},
            {10, 0, 0x425},
            {10, 0, 0x426},
            {10, 0, 0x427},
            {10, 0, 0x41F},
            {10, 0, 0x420},
            {10, 0, 0x421},
            {10, 0, 0x422},
            {10, 0, 0x423},
            {10, 0, 0x41A},
            {10, 0, 0x41B},
            {10, 0, 0x41C},
            {10, 0, 0x41D},
            {10, 0, 0x41E},
            {10, 0, 0x416},
            {10, 0, 0x417},
            {10, 0, 0x418},
            {10, 0, 0x419},
        };
        /* text numbers for matchup races (rules 3 and 4) */
        TextKey matchupRaces[4] = {
            {10, 0, 0x428},
            {10, 0, 0x429},
            {10, 0, 0x42A},
            {10, 0, 0x42B},
        };
        /* test ride (rule 5) */
        TextKey testRides[1] = {
            {10, 0, 0x584},
        };

        /* take the name from the table of the rule */
        switch (self->rule) {
        case 0:
            self->raceName = TextData_GetText(gTextData, storyRaces[race].bank, storyRaces[race].group, storyRaces[race].id);
            break;
        case 1:
            self->raceName = TextData_GetText(gTextData, grandPrixRaces[race].bank, grandPrixRaces[race].group, grandPrixRaces[race].id);
            break;
        case 2:
            self->raceName = TextData_GetText(gTextData, grandPrixRaces[race].bank, grandPrixRaces[race].group, grandPrixRaces[race].id);
            break;
        case 3:
            self->raceName = TextData_GetText(gTextData, matchupRaces[race].bank, matchupRaces[race].group, matchupRaces[race].id);
            break;
        case 4:
            self->raceName = TextData_GetText(gTextData, matchupRaces[race].bank, matchupRaces[race].group, matchupRaces[race].id);
            break;
        case 5:
            self->raceName = TextData_GetText(gTextData, testRides[race].bank, testRides[race].group, testRides[race].id);
            break;
        }
    } else {
        self->raceName = NULL;
    }
}
