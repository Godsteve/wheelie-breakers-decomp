/* game/menu/matchup_match_up_race_settings_part2.c  0x800FAE4C-0x800FB060. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void __sinit_match_up_race_settings(void);
extern char lbl_802A6CF0[];
extern char lbl_802A6CFC[];
extern f32 lbl_803B4CE8;

/* 800FAE4C size 0x1D8 tested: row a1 value through id tables, -1 for others | live: direct calls gave the shown rule, course (Satellite 4, Pipeline 1), laps (3, 5) and -1 for closed music; forced to 1 at Start Race: the race was S */
/* stand-in with the size of the constants that the functions before this one leave in .rodata */
const u8 sEarlierConstants[0x478] = {1};

typedef struct RaceSettings {
    /* 0x000 */ u8 unk0[0x180];
    /* 0x180 */ s32 cursor[4];  /* chosen line of each item */
    /* 0x190 */ u8 unk190[0xD];
    /* 0x19D */ u8 bgmEnabled;
} RaceSettings;

/* Turns the cursor of a setting into the value for the race. item: 0 rule, 1 course id, 2 number of laps, 3
 * music number. Returns -1 for an unknown item and for the music while it is locked. */
s32 CMatchUpRaceSettings_GetValue(RaceSettings *self, s32 item) {
    /* values in the order of the menu */
    s32 modes[2] = {0, 1};
    s32 laps[4] = {3, 5, 7, 9};
    s32 courses[13] = {4, 1, 3, 2, 6, 5, 0, 10, 7, 9, 8, 12, 11};
    s32 bgms[10] = {17, 18, 19, 20, 21, 22, 23, 26, 27, 28};

    switch (item) {
        case 0:
            return modes[self->cursor[item]];
        case 1:
            return courses[self->cursor[item]];
        case 2:
            return laps[self->cursor[item]];
        case 3:
            /* -1 = no own choice of music */
            if (self->bgmEnabled) {
                return bgms[self->cursor[item]];
            }
            return -1;
        default:
            return -1;
    }
}

/* 800FB024 size 0x3C tested: static init, no callers | live: one call from __init_cpp at boot */
/* Sets the start values of two vectors when the program starts. They are the distances of the NEW marks from
 * the setting rows (first vector) and from the music title (second vector). */
void __sinit_match_up_race_settings(void) {
    M2C_FIELD(lbl_802A6CF0, f32 *, 0) = -80.0f;
    M2C_FIELD(lbl_802A6CF0, f32 *, 4) = 0.0f;
    M2C_FIELD(lbl_802A6CF0, f32 *, 8) = -16.0f;
    M2C_FIELD(lbl_802A6CFC, f32 *, 0) = (f32) lbl_803B4CE8;
    M2C_FIELD(lbl_802A6CFC, f32 *, 4) = 0.0f;
    M2C_FIELD(lbl_802A6CFC, f32 *, 8) = 0.0f;
}
