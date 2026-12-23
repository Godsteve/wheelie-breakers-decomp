/* source: libs/petari/src/RVL_SDK/os/init/__start.c */
extern u8 Debug_BBA;

#pragma section code_type ".init"

/* Returns 1 when __start has chosen the BBA debugger. */
static u8 __get_debug_bba(void) {
    return Debug_BBA;
}
