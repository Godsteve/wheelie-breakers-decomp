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
