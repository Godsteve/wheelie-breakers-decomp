/* lib/sdk/revolution_os___start__80004028.c: __set_debug_bba. Belongs to lib/sdk/revolution_os___start.c, kept apart because its declarations differ from its neighbours'. */
/* 80004028 size 0xC exact match: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* source: libs/petari/src/RVL_SDK/os/init/__start.c */
extern u8 Debug_BBA;

#pragma section code_type ".init"

/* Remembers that the BBA (network adapter) debugger was chosen, so __start opens it later. */
static void __set_debug_bba(void) {
    Debug_BBA = 1;
}
