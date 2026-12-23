/* lib/sdk/revolution_os___start__80004034.c: __get_debug_bba. Belongs to lib/sdk/revolution_os___start.c, kept apart because its declarations differ from its neighbours'. */
/* 80004034 size 0x8 exact match: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* source: libs/petari/src/RVL_SDK/os/init/__start.c */
extern u8 Debug_BBA;

#pragma section code_type ".init"

/* Returns 1 when __start has chosen the BBA debugger. */
static u8 __get_debug_bba(void) {
    return Debug_BBA;
}
