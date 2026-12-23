/* lib/sdk/msl_string_2.c  0x801576D4-0x801577F8. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 801576D4 size 0x124 proven: bitmap of separators, static pointer */
extern u8 *lbl_803B1A78;                        /* an empty string */
extern u8 *lbl_803B1A7C;                        /* rest of the string of the last call */

#define SET_CHAR(map, c) ((map)[(u8)(c) >> 3] |= (u8)(1 << ((c) & 7)))
#define TEST_CHAR(map, c) ((map)[(u8)(c) >> 3] & (u8)(1 << ((c) & 7)))

/* Cuts a text into parts at the characters in set. The first call gives the text, later calls NULL to go on.
 * Returns the next part, or NULL when there is none. */
char *strtok(char *str, const char *set) {
    /* one bit for each of the 256 characters */
    u8 map[32] = {0};
    u8 *p;
    u8 *q;
    u8 c;

    if (str) {
        lbl_803B1A7C = (u8 *)str;
    }
    p = (u8 *)set - 1;
    while (c = *++p) {
        SET_CHAR(map, c);
    }
    p = lbl_803B1A7C - 1;
    while (c = *++p) {
        /* skip separators in front of the part */
        if (!TEST_CHAR(map, c)) {
            break;
        }
    }
    if (!c) {
        /* nothing left: the next call starts at an empty text */
        lbl_803B1A7C = lbl_803B1A78;
        return NULL;
    }
    q = p;
    while (c = *++p) {
        /* look for the end of the part */
        if (TEST_CHAR(map, c)) {
            break;
        }
    }
    if (!c) {
        lbl_803B1A7C = lbl_803B1A78;
    } else {
        lbl_803B1A7C = p + 1;
        /* put an end mark there */
        *p = 0;
    }
    return (char *)q;
}
