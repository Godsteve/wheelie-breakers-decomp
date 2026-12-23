/* wb-cc: GC/2.7 */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */
/* source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Os/dolphin/dolphin_trk.c */
void OSResetSystem(int reset, u32 reset_code, int force_menu);

/* Lets the TRK debugger reset the console. */
__declspec(section ".init") void __TRK_reset(void) {
    OSResetSystem(0, 0, 0);
}
