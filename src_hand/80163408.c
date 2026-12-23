/* assembly in the original source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Generic/targimpl.c */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

/* Sets the machine state register. */
asm void __TRK_set_MSR(register u32) {
    nofralloc
    mtmsr r3
    blr
}
