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
