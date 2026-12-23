/* assembly in the original source: libs/petari/src/MetroTRK/debugger/embedded/MetroTRK/Processor/ppc/Export/targsupp.s */
/* wb-flags: -inline deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

/* the trap instruction makes the debugger carry out the file operation on the PC */
asm void TRKPositionFile(void) {
    nofralloc
    twi 31, r0, 0
    blr
}
