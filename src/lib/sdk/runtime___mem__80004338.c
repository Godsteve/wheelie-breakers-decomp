/* lib/sdk/runtime___mem__80004338.c: memcpy. Belongs to lib/sdk/runtime___mem.c, kept apart because its declarations differ from its neighbours'. */
/* 80004338 size 0x50 exact match: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* source: libs/petari/src/Runtime/__mem.c */
typedef unsigned long size_t;

#pragma section code_type ".init"

/* Copies len bytes and returns pDest. When the source lies before the destination it copies from the end
 * backwards, so overlapping areas are safe. */
void* memcpy(void *pDest, const void *pSrc, size_t len) {
    const char *p;
    char* q;
    int rev = pSrc < pDest;

    /* Forward copy; the pointers start one byte early because they are raised before each access. */
    if (!rev) {
        for (p = (const char*)pSrc - 1, q = (char*)pDest - 1, len++; --len;) {
            *++q = *++p;
        }
    }
    else {
        /* Backward copy, starting at the last byte. */
        for (p = (const char*)pSrc + len, q = (char*)pDest + len, len++; --len;) {
            *--q = *--p;
        }
    }

    return pDest;
}
