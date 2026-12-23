/* source: libs/petari/src/RVL_SDK/os/init/__start.c */
extern u8 Debug_BBA;

#pragma section code_type ".init"

/* Remembers that the BBA (network adapter) debugger was chosen, so __start opens it later. */
static void __set_debug_bba(void) {
    Debug_BBA = 1;
}
