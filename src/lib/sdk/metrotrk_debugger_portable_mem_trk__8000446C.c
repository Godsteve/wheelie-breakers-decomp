/* lib/sdk/metrotrk_debugger_portable_mem_trk__8000446C.c: TRK_memset. Belongs to lib/sdk/metrotrk_debugger_portable_mem_trk.c, kept apart because its declarations differ from its neighbours'. */
/* 8000446C size 0x30 exact match: stores a fill byte by calling TRK_fill_mem, returns dst */
#include "wb/sdk.h"

/* wb-cc: GC/2.7 */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */
/* source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Portable/mem_TRK.c */
typedef unsigned long size_t;

void TRK_fill_mem(void *dst, int val, size_t n);

/* memset of the TRK debugger: fills n bytes with val and returns dst. */
__declspec(section ".init") void* TRK_memset(void* dst, int val, size_t n) {
    TRK_fill_mem(dst, val, n);

    return dst;
}
