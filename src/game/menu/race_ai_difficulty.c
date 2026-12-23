/* game/menu/race_ai_difficulty.c  0x8011F368-0x8011F51C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void AIDifficulty_ParseLine(const char *line, char *key, char *value);
AIDifficulty *AIDifficulty_ctor(AIDifficulty *self);
s32 AIDifficulty_dtor(AIDifficulty *self, s32 arg1);
void __dl__FPv(s32 arg0);
u32 strlen(const char *s);

/* 8011F368 size 0x12C tested: splits "key: value" line and returns the next one | live: called with "Dif x : Very Hard": key "Difx", value "Very Hard"; 1403 calls from ParseFile per race load, one per line */
/* splits "key: value"; spaces are dropped from the key and before the value */
void AIDifficulty_ParseLine(const char *line, char *key, char *value) {
    s32 length = strlen(line);
    s32 count = 0;
    s32 isValue = 0;
    s32 i;

    for (i = 0; i < length; i++) {
        if (isValue == 0) {
            if (line[i] == '\0') {
                key[count] = '\0';
                value[0] = '\0';
                break;
            }
            if (line[i] == ':') {
                key[count] = '\0';
                isValue = 1;
                count = 0;
            } else if (line[i] != '\r' && line[i] != ' ') {
                key[count++] = line[i];
            }
        } else {
            if (line[i] == '\0' || line[i] == '\n') {
                value[count] = '\0';
                break;
            }
            if (line[i] == ' ') {
                if (count != 0) {
                    value[count++] = line[i];
                }
            } else if (line[i] != '\r') {
                value[count++] = line[i];
            }
        }
    }
    if (isValue == 0) {
        key[count] = '\0';
    } else if (isValue == 1) {
        value[count] = '\0';
    }
}

/* 8011F494 size 0x48 proven: racer tables -1 */
AIDifficulty *AIDifficulty_ctor(AIDifficulty *self) {
    self->levelId[0] = -1;
    self->recordIndex[0] = -1;
    self->levelId[1] = -1;
    self->recordIndex[1] = -1;
    self->levelId[2] = -1;
    self->recordIndex[2] = -1;
    self->levelId[3] = -1;
    self->recordIndex[3] = -1;
    self->levelId[4] = -1;
    self->recordIndex[4] = -1;
    self->levelId[5] = -1;
    self->recordIndex[5] = -1;
    self->levelId[6] = -1;
    self->recordIndex[6] = -1;
    self->levelId[7] = -1;
    self->recordIndex[7] = -1;
    return self;
}

/* 8011F4DC size 0x40 proven: delete */
s32 AIDifficulty_dtor(AIDifficulty *self, s32 arg1) {
    if ((self != NULL) && (arg1 > 0)) {
        __dl__FPv((s32) self);
    }
    return (s32) self;
}
