/* lib/sdk/runtime___mem__8000443C.c: memset. Belongs to lib/sdk/runtime___mem.c, kept apart because its declarations differ from its neighbours'. */
/* 8000443C size 0x30 exact match: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* source: libs/petari/src/Runtime/__mem.c */
typedef unsigned long size_t;

void __fill_mem(void *dst, int value, unsigned long size);

#pragma section code_type ".init"

/* Fills num bytes with the byte val and returns pDest. */
void* memset(void *pDest, int val, size_t num) {
    __fill_mem(pDest, val, num);
    return pDest;
}
