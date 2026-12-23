/* lib/sdk/runtime___mem__80004388.c: __fill_mem. Belongs to lib/sdk/runtime___mem.c, kept apart because its declarations differ from its neighbours'. */
/* 80004388 size 0xB4 exact match: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* source: libs/petari/src/Runtime/__mem.c */
#pragma section code_type ".init"

/* Fills n bytes with the byte val. This is the working part of memset: large areas are filled word by word, 32
 * bytes per loop. */
void __fill_mem(void *pDest, int val, unsigned long n) {
    unsigned long v = (unsigned char) val;
    unsigned long i;

    /* The pointer stays one element behind because it is raised before each write. */
    ((unsigned char*)pDest) = ((unsigned char*)pDest) - 1;

    if (n >= 32) {
        /* Write single bytes until the address is a multiple of 4. */
        i = (~(unsigned long)pDest) & 3;

        if (i) {
            n -= i;

            do {
                *++(((unsigned char*)pDest)) = v;
            }
            while (--i);
        }

        if (v != 0) {
            /* Repeat the byte in all four bytes of a word. */
            v |= v << 24 | v << 16 | v <<  8;
        }

        ((unsigned long*)pDest) = ((unsigned long*) (((unsigned char*)pDest) + 1)) - 1;
        /* Blocks of 32 bytes, eight words at a time. */
        i = n >> 5;

        if (i != 0) {
            do {
                *++(((unsigned long*)pDest)) = v;
                *++(((unsigned long*)pDest)) = v;
                *++(((unsigned long*)pDest)) = v;
                *++(((unsigned long*)pDest)) = v;
                *++(((unsigned long*)pDest)) = v;
                *++(((unsigned long*)pDest)) = v;
                *++(((unsigned long*)pDest)) = v;
                *++(((unsigned long*)pDest)) = v;
            }
            while (--i);
        }

        /* The whole words that are left. */
        i = (n & 31) >> 2;

        if (i) {
            do {
                *++(((unsigned long*)pDest)) = v;
            }    
            while (--i);
        }

        ((unsigned char*)pDest) = ((unsigned char*) (((unsigned long*)pDest) + 1)) - 1;
        /* The last 0 to 3 bytes are written by the loop below. */
        n &= 3;
    }

    if (n) {
        do {
            *++(((unsigned char*)pDest)) = v;
        }
        while (--n);
    }
}
