/* lib/sdk/revolution_os___start__800041A8.c: __init_registers. Belongs to lib/sdk/revolution_os___start.c, kept apart because its declarations differ from its neighbours'. */
/* 800041A8 size 0x90 exact match: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* assembly in the original source: libs/petari/src/RVL_SDK/os/init/__start.c */
extern u8 _stack_addr[];
extern u8 _SDA_BASE_[];
extern u8 _SDA2_BASE_[];

#pragma section code_type ".init"

/* Clears the general registers and loads the three fixed ones: r1 = stack, r2 and r13 = bases of the small data
 * areas. */
asm static void __init_registers(void) {
    nofralloc
    li      r0, 0x0
    li      r3, 0x0
    li      r4, 0x0
    li      r5, 0x0
    li      r6, 0x0
    li      r7, 0x0
    li      r8, 0x0
    li      r9, 0x0
    li      r10, 0x0
    li      r11, 0x0
    li      r12, 0x0
    li      r14, 0x0
    li      r15, 0x0
    li      r16, 0x0
    li      r17, 0x0
    li      r18, 0x0
    li      r19, 0x0
    li      r20, 0x0
    li      r21, 0x0
    li      r22, 0x0
    li      r23, 0x0
    li      r24, 0x0
    li      r25, 0x0
    li      r26, 0x0
    li      r27, 0x0
    li      r28, 0x0
    li      r29, 0x0
    li      r30, 0x0
    li      r31, 0x0
    /* r1 = stack pointer, r2 = small constant data, r13 = small variable data. */
    lis     r1, _stack_addr@h 
    ori     r1, r1, _stack_addr@l
    lis     r2, _SDA2_BASE_@h
    ori     r2, r2, _SDA2_BASE_@l
    lis     r13, _SDA_BASE_@h
    ori     r13, r13, _SDA_BASE_@l
    blr
}
