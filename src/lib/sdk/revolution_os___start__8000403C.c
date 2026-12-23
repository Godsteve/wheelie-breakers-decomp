/* lib/sdk/revolution_os___start__8000403C.c: __start. Belongs to lib/sdk/revolution_os___start.c, kept apart because its declarations differ from its neighbours'. */
/* 8000403C size 0x16C exact match: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* assembly in the original source: libs/petari/src/RVL_SDK/os/init/__start.c */
void __init_registers(void);
void __init_hardware(void);
void __init_data(void);
void __init_user(void);
void __check_pad3(void);
void __set_debug_bba(void);
u8 __get_debug_bba(void);
void DBInit(void);
void OSInit(void);
void InitMetroTRK(void);
void InitMetroTRK_BBA(void);
int main(int argc, char **argv);
void exit(int status);

#pragma section code_type ".init"

/* Entry point of the program. It sets up the registers, hardware and data sections, starts a debugger when one
 * is asked for, builds argc and argv, starts the OS and calls main. */
__declspec(weak) asm void __start(void) {
    nofralloc
    bl __init_registers
    bl __init_hardware
    /* Build the first stack frame; 0xFFFF marks the end of the call chain. */
    li r0, 0xFFFF
    stwu r1, -8(r1)
    stw r0, 4(r1)
    stw r0, 0(r1)
    bl __init_data

    li r0, 0
    /* Clear the word at 0x80000044. */
    lis r6, 0x80000044@ha
    addi r6, r6, 0x80000044@l
    stw r0, 0(r6)

check_trk:
    /* 0x800000F4 points to the boot info block; its word at +0xC is the debug flag. */
    lis r6, 0x800000F4@ha
    addi r6, r6, 0x800000F4@l
    lwz r6, 0(r6)
    cmplwi r6, 0
    beq load_debug_flag
    lwz r7, 0xC(r6)
    b check_debug

load_debug_flag:
    /* No boot info: read the debug flag from 0x800030E8, but only when the arena end at 0x80000034 is set. */
    lis r5, 0x80000034@ha
    addi r5, r5, 0x80000034@l
    lwz r5, 0(r5)
    cmplwi r5, 0
    beq go_to_main

    lis r7, 0x800030E8@ha
    addi r7, r7, 0x800030E8@l
    lwz r7, 0(r7)

check_debug:
    li r5, 0
    /* Debug flag: 2 and 3 start MetroTRK (r5 = 0 or 1), 4 selects the BBA debugger, anything else means no debugger. */
    cmplwi r7, 2
    beq go_to_init_trk
    cmplwi r7, 3
    li r5, 1
    beq go_to_init_trk
    cmplwi r7, 4
    bne go_to_main
    li r5, 2
    bl __set_debug_bba
    b go_to_main

go_to_init_trk:
    lis r6, InitMetroTRK@ha
    addi r6, r6, InitMetroTRK@l
    mtlr r6
    blrl

go_to_main:
    lis r6, 0x800000F4@ha
    addi r6, r6, 0x800000F4@l
    lwz r5, 0(r6)
    cmplwi r5, 0
    beq+ no_args
    /* The word at +8 is the offset of the argument list: first the count (argc), then the string offsets. */
    lwz r6, 8(r5)
    cmplwi r6, 0
    beq+ no_args
    add r6, r5, r6

    lwz r14, 0(r6)
    cmplwi r14, 0
    beq- no_args
    addi r15, r6, 4
    mtctr r14

loop:
    addi r6, r6, 4
    /* Turn each string offset into an address. */
    lwz r7, 0(r6)
    add r7, r7, r5
    stw r7, 0(r6)
    bdnz loop

    lis r5, 0x80000034@ha
    addi r5, r5, 0x80000034@l
    clrrwi r7, r15, 5 
    stw r7, 0(r5)

    /* Lower the memory limits to just below the argument list (rounded down to 32 bytes), so it is not overwritten. */
    lis r5, 0x80003110@ha
    addi r5, r5, 0x80003110@l
    clrrwi r7, r15, 5
    stw r7, 0(r5)

    b end_args

no_args:
    /* No arguments: argc = 0, argv = NULL. */
    li r14, 0
    li r15, 0

end_args:
    bl DBInit
    bl OSInit

    /* Halfword at 0x800030E6: when its top bit is set, the reset button check is done only if the other bits are 1. */
    lis r4, 0x800030E6@ha
    addi r4, r4, 0x800030E6@l
    lhz r3, 0(r4)
    andi. r5, r3, 0x8000
    beq check_pad
    andi. r3, r3, 0x7FFF
    cmplwi r3, 1
    bne skip_crc

check_pad:
    bl __check_pad3

skip_crc:
    bl __get_debug_bba
    cmplwi r3, 1
    bne skip_init
    bl InitMetroTRK_BBA

skip_init:
    bl __init_user

    /* main(argc, argv), then exit with its result. */
    mr r3, r14
    mr r4, r15
    bl main
    b exit
}
