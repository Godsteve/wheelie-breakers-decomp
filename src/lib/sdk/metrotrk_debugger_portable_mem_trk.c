/* lib/sdk/metrotrk_debugger_portable_mem_trk.c  0x8000449C-0x800044C0. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 8000449C size 0x24 exact match: byte copy loop used only by TRK */
/* source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Portable/mem_TRK.c */
typedef unsigned long size_t;

/* memcpy of the TRK debugger: copies n bytes forward, one at a time, and returns dst. */
__declspec(section ".init") void* TRK_memcpy(void* dst, const void* src, size_t n) {
    const unsigned char* s = (const unsigned char*)src - 1;
    unsigned char* d = (unsigned char*)dst - 1;

    n++;
    while (--n != 0)
        *++d = *++s;
    return dst;
}
