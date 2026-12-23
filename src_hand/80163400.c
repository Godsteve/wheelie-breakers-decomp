/* assembly in the original source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

/* Returns the machine state register. */
asm u32 __TRK_get_MSR() {
    nofralloc
    mfmsr r3
    blr
}
