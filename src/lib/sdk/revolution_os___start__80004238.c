/* lib/sdk/revolution_os___start__80004238.c: __init_data. Belongs to lib/sdk/revolution_os___start.c, kept apart because its declarations differ from its neighbours'. */
/* 80004238 size 0xA8 exact match: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* wb-flags: -inline auto,level=8 */
/* source: libs/petari/src/RVL_SDK/os/init/__start.c */
typedef struct __rom_copy_info {
    void *rom;  /* where the section lies after loading */
    void *addr; /* where it has to be */
    u32 size;
} __rom_copy_info;

typedef struct __bss_init_info {
    void *addr;
    u32 size;
} __bss_init_info;

extern __rom_copy_info _rom_copy_info[];
extern __bss_init_info _bss_init_info[];

void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, int value, u32 size);
void __flush_cache(void *addr, u32 size);

#pragma section code_type ".init"

static inline void __copy_rom_section(void *pDest, const void *pSrc, u32 sectionSize) {
    if (sectionSize && (pDest != pSrc)) {
        memcpy(pDest, pSrc, sectionSize);
        __flush_cache(pDest, sectionSize);
    }
}

static inline void __init_bss_section(void *pDest, u32 size) {
    if (size != 0) {
        memset(pDest, 0, size);
    }
}

/* Copies the initialised data sections to their place in memory and clears the .bss sections. Both tables were
 * made by the linker and end with an entry of size 0. */
static void __init_data(void) {
    __rom_copy_info* romInfo;
    __bss_init_info* bssInfo;

    /* Copy every data section from its load address to its run address. */
    romInfo = _rom_copy_info;
    while (1) {
        if (romInfo->size == 0) {
            break;
        }

        __copy_rom_section(romInfo->addr, romInfo->rom, romInfo->size);
        romInfo++;
    }

    /* Clear every section that starts as zero. */
    bssInfo = _bss_init_info;
    while (1) {
        if (bssInfo->size == 0) {
            break;
        }

        __init_bss_section(bssInfo->addr, bssInfo->size);
        bssInfo++;
    }
}
