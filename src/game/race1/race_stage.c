/* game/race1/race_stage.c  0x8004F0C4-0x8004F1DC. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void Stage_SplitKeyValue(const char *line, char *key, char *value);
u32 strlen(const char *text);

/* 8004F0C4 size 0x118 likely: splits a "key: value" text line | live: ran only where expected */
/* Splits "key: value" into the two buffers. Blanks in the key and before the value are dropped. */
void Stage_SplitKeyValue(const char *line, char *key, char *value) {
    s32 length = strlen(line);
    s32 pos = 0;
    s32 part = 0;
    s32 i;

    for (i = 0; i < length; i++) {
        if (part == 0) {
            if (*line == '\0') {
                key[pos] = '\0';
                value[0] = '\0';
                break;
            }
            if (*line == ':') {
                key[pos] = '\0';
                part = 1;
                pos = 0;
            } else if (*line != ' ') {
                key[pos++] = *line;
            }
        } else {
            if (*line == '\0' || *line == '\n') {
                value[pos] = '\0';
            } else if (*line == ' ') {
                if (pos != 0) {
                    value[pos++] = *line;
                }
            } else {
                value[pos++] = *line;
            }
        }
        line++;
    }
    if (part == 0) {
        key[pos] = '\0';
    } else if (part == 1) {
        value[pos] = '\0';
    }
}
