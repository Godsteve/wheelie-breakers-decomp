/* lib/sdk/msl_string.c  0x801574FC-0x80157548. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

char *strncat(char *dst, const char *src, u32 n);

/* 801574FC size 0x4C proven: append with limit */
/* Adds at most n characters of src to the end of dst and always writes an end mark. Returns dst. */
char *strncat(char *dst, const char *src, u32 n) {
    const u8 *p = (const u8 *)src - 1;
    u8 *q = (u8 *)dst - 1;

    /* find the end of dst */
    while (*++q) {
    }
    q--;
    n++;
    while (--n) {
        if (!(*++q = *++p)) {
            q--;
            break;
        }
    }
    *++q = 0;
    return dst;
}
