/* game/menu/race_ai_difficulty__8011F580.c: AIDifficulty_ParseFile. Belongs to game/menu/race_ai_difficulty.c, kept apart because its declarations differ from its neighbours'. */
/* 8011F580 size 0x6C4 proven: AIDifficult.txt, key "Difficult" and 0xdb item names into 0x9c byte records */
#include "wb/menu.h"

#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
#pragma pool_strings on
/* what the driver of the computer does in one part of the race */
typedef struct AIPhase {
    f32 rangeStart;
    f32 rangeEnd;               /* 0x04 */
    f32 maxSpeed[4];            /* 0x08 the first has no limit: 9999 */
    struct {
        s16 speed;
        s16 accel;
        s16 handling;
    } levels[4];                /* 0x18 */
} AIPhase;

typedef struct AIDifficultyRecord {
    s16 baseSpeedLevel[2];
    s16 bikeLevel[3];           /* 0x04 */
    s16 unkA;
    AIPhase phases[3];          /* 0x0C */
} AIDifficultyRecord;

typedef struct AIDifficultyData {
    AIDifficultyRecord records[8];
    s32 levels[8];              /* 0x4E0 difficulty of each racer, -1 for none */
    s32 recordIndex[8];         /* 0x500 */
} AIDifficultyData;

typedef struct DifficultyName {
    s32 level;
    char name[0x20];
} DifficultyName;

typedef struct DifficultyNames {
    DifficultyName items[219];
} DifficultyNames;

extern const DifficultyNames lbl_8025E5A0;
u8 *RaceResource_GetAIDifficult(void *files);
s32 RaceResource_GetAIDifficultSize(void *files);
void AIDifficulty_ParseLine(u8 *line, char *key, char *value);
int stricmp(const char *a, const char *b);
int sscanf(const char *text, const char *format, ...);

static inline s32 IsComment(const u8 *text) {
    s32 result = 0;

    if ((s32)text[0] == '/' && (s32)text[1] == '/') {
        result = 1;
    }
    return result;
}

static inline s32 IsLineEnd(const u8 *text) {
    s32 result = 0;

    if ((s32)*text == '\n') {
        result = 1;
    }
    return result;
}

/* Reads AIDifficult.txt and keeps only the sections that one of the eight riders needs. A section starts with a
 * "Difficult" line that names its level; the lines after it give speeds and bike levels for three parts of the
 * race. */
void AIDifficulty_ParseFile(AIDifficultyData *self, void *files) {
    u8 *text = RaceResource_GetAIDifficult(files);

    if (text != NULL) {
        DifficultyNames names = lbl_8025E5A0;
        char key[0x100];
        char value[0x100];
        u8 *end = text + RaceResource_GetAIDifficultSize(files);
        s32 level = -1;
        s32 record = -1;
        s32 count = 0;
        s32 i;
        s32 j;

        /* one line at a time, split into a key and a value */
        while (text < end) {
            if (!IsComment(text)) {
                AIDifficulty_ParseLine(text, key, value);
                if (stricmp(key, "Difficult") == 0) {
                    s32 isUsed = 0;

                    level = -1;
                    /* turn the name of the level into its number */
                    for (i = 0; i < 219; i++) {
                        if (stricmp(value, names.items[i].name) == 0) {
                            level = names.items[i].level;
                            break;
                        }
                    }
                    if (level >= 0) {
                        for (i = 0; i < 8; i++) {
                            /* this rider uses the section: remember where its record is stored */
                            if (level == self->levels[i]) {
                                self->recordIndex[i] = count;
                                isUsed = 1;
                            }
                        }
                    }
                    /* a section that nobody uses is skipped until the next "Difficult" line */
                    if (isUsed) {
                        record = count;
                        count++;
                    } else {
                        level = -1;
                    }
                } else if (key[0] != '\0' && level >= 0) {
                    /* three levels of the Duel Runner */
                    if (stricmp(key, "BikeLevel") == 0) {
                        s32 a;
                        s32 b;
                        s32 c;

                        sscanf(value, "(%d, %d, %d)", &a, &b, &c);
                        self->records[record].bikeLevel[0] = a;
                        self->records[record].bikeLevel[1] = b;
                        self->records[record].bikeLevel[2] = c;
                    } else if (stricmp(key, "BaseSpeedLevel") == 0) {
                        s32 a;
                        s32 b;

                        sscanf(value, "(%d, %d)", &a, &b);
                        self->records[record].baseSpeedLevel[0] = a;
                        self->records[record].baseSpeedLevel[1] = b;
                    /* start and end of the three phases */
                    } else if (stricmp(key, "Range") == 0) {
                        f32 starts[3];
                        f32 ends[3];

                        sscanf(value, "(%f, %f, %f, %f, %f, %f)", &starts[0], &starts[1], &starts[2], &ends[0], &ends[1], &ends[2]);
                        for (i = 0; i < 3; i++) {
                            self->records[record].phases[i].rangeStart = starts[i];
                            self->records[record].phases[i].rangeEnd = ends[i];
                        }
                    /* three speeds for each phase; the first of the four entries is always 9999, so it has no limit */
                    } else if (stricmp(key, "MaxSpeed") == 0) {
                        f32 speeds[3][4];

                        sscanf(value, "(%f, %f, %f, %f, %f, %f, %f, %f, %f)", &speeds[0][1], &speeds[0][2], &speeds[0][3], &speeds[1][1], &speeds[1][2], &speeds[1][3], &speeds[2][1], &speeds[2][2], &speeds[2][3]);
                        speeds[2][0] = speeds[1][0] = speeds[0][0] = 9999.0f;
                        for (i = 0; i < 3; i++) {
                            for (j = 0; j < 4; j++) {
                                self->records[record].phases[i].maxSpeed[j] = speeds[i][j];
                            }
                        }
                    /* Speed, Accel and Handling: four levels for each of the three phases */
                    } else if (stricmp(key, "Speed") == 0) {
                        s32 levels[3][4];

                        sscanf(value, "(%d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d)",
                               &levels[0][0], &levels[0][1], &levels[0][2], &levels[0][3], &levels[1][0], &levels[1][1],
                               &levels[1][2], &levels[1][3], &levels[2][0], &levels[2][1], &levels[2][2], &levels[2][3]);
                        for (i = 0; i < 3; i++) {
                            for (j = 0; j < 4; j++) {
                                self->records[record].phases[i].levels[j].speed = levels[i][j];
                            }
                        }
                    } else if (stricmp(key, "Accel") == 0) {
                        s32 levels[3][4];

                        sscanf(value, "(%d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d)",
                               &levels[0][0], &levels[0][1], &levels[0][2], &levels[0][3], &levels[1][0], &levels[1][1],
                               &levels[1][2], &levels[1][3], &levels[2][0], &levels[2][1], &levels[2][2], &levels[2][3]);
                        for (i = 0; i < 3; i++) {
                            for (j = 0; j < 4; j++) {
                                self->records[record].phases[i].levels[j].accel = levels[i][j];
                            }
                        }
                    } else if (stricmp(key, "Handling") == 0) {
                        s32 levels[3][4];

                        sscanf(value, "(%d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d)",
                               &levels[0][0], &levels[0][1], &levels[0][2], &levels[0][3], &levels[1][0], &levels[1][1],
                               &levels[1][2], &levels[1][3], &levels[2][0], &levels[2][1], &levels[2][2], &levels[2][3]);
                        for (i = 0; i < 3; i++) {
                            for (j = 0; j < 4; j++) {
                                self->records[record].phases[i].levels[j].handling = levels[i][j];
                            }
                        }
                    }
                }
            }
            while (text < end) {
                /* go to the start of the next line */
                s32 isEnd = IsLineEnd(text);

                text++;
                if (isEnd) {
                    break;
                }
            }
        }
    }
}
