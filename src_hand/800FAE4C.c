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
