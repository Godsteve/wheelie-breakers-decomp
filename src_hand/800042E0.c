/* assembly in the original source: libs/petari/src/RVL_SDK/os/init/__ppc_eabi_init.cpp */
void __OSPSInit(void);
void __OSFPRInit(void);
void __OSCacheInit(void);

#pragma section code_type ".init"

/* Turns on the floating point unit and then sets up the paired singles, the FPU registers and the caches. */
asm void __init_hardware(void) {
    nofralloc
    mfmsr r0
    /* Bit 0x2000 of the machine state register switches the FPU on. */
    ori r0, r0, 0x2000
    mtmsr r0
    /* No stack is used here, so the return address is kept in r31. */
    mflr r31
    bl __OSPSInit
    bl __OSFPRInit
    bl __OSCacheInit
    mtlr r31
    blr
}
