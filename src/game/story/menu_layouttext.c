/* game/story/menu_layouttext.c  0x800B2FE4-0x800B31E4. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void LayoutText_CreateInstance(void);
void LayoutText_Empty(void);
void LayoutText_ParseName(void *self, char *name, s32 *fontSize, s32 *align);
extern s32 gLayoutText;
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);
s32 operator_new(s32 arg0, s32 arg1);
char *strtok(char *text, const char *separators);

/* 800B2FE4 size 0x38 tested: creates the singleton 803B1FA0 | live: pointer 803B1FA0 set to 0, race left: on: new object; off: stays 0 */
void LayoutText_CreateInstance(void) {
    if ((s32) gLayoutText == 0) {
        gLayoutText = operator_new(1, 0);
    }
}

/* 800B301C size 0x4 proven: empty function */
void LayoutText_Empty(void) {

}

/* 800B3020 size 0x1C4 proven: splits font_18_C_a into size index and alignment */
/* Layout nodes are named "<part>_<size>_<align>": a font size of 18, 24, 36 or 14 and C, L or R. */
void LayoutText_ParseName(void *self, char *name, s32 *fontSize, s32 *align) {
    char *parts[10] = {NULL};
    char text[0x40];
    s32 count = 0;
    char *part = strtok(name, "_ ,");

    while (part != NULL) {
        parts[count] = part;
        part = strtok(NULL, "_ ,");
        count++;
        if (count >= 10) {
            break;
        }
    }
    if (count < 3) {
        *fontSize = 0;
        *align = 0;
        return;
    }
    memset(text, 0, sizeof(text));
    memcpy(text, parts[1], 2);
    if (text[0] == '1') {
        if (text[1] == '8') {
            *fontSize = 0;
        } else if (text[1] == '4') {
            *fontSize = 3;
        }
    } else if (text[0] == '2') {
        if (text[1] == '4') {
            *fontSize = 1;
        }
    } else if (text[0] == '3') {
        if (text[1] == '6') {
            *fontSize = 2;
        }
    }
    memset(text, 0, sizeof(text));
    memcpy(text, parts[2], 1);
    if (text[0] == 'C') {
        *align = 2;
    } else if (text[0] == 'L') {
        *align = 0;
    } else if (text[0] == 'R') {
        *align = 1;
    }
}
