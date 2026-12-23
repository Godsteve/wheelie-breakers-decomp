/* lib/sdk/rvl_exi_exibios__8015DBEC.c: SetExiInterruptMask. Belongs to lib/sdk/rvl_exi_exibios.c, kept apart because its declarations differ from its neighbours'. */
/* 8015DBEC size 0xF0 proven: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* wb-flags: -O3 -opt noschedule -use_lmw_stmw off -ipa file -inline auto,level=3 */
/* EXIBios.c of the RVL SDK. The whole original file was built with -O3 (no instruction scheduling). */
#define s32 long                /* s32 and u32 are long in the SDK; the compiler treats their products differently from int */
#define u32 unsigned long

typedef void (*EXICallback)(s32 chan, OSContext *context);

typedef struct EXIControl {
    EXICallback exiCallback;    /* 0x00 device interrupt */
    EXICallback tcCallback;     /* 0x04 transfer complete */
    EXICallback extCallback;    /* 0x08 device removed */
    volatile u32 state;         /* 0x0C EXI_STATE_xxx, changed by the interrupt handlers */
    s32 immLen;                 /* 0x10 */
    u8 *immBuf;                 /* 0x14 */
    u32 dev;                    /* 0x18 device that holds the lock */
    u32 id;                     /* 0x1C */
    s32 idTime;                 /* 0x20 time at which the id was read, 0 = unknown */
    s32 items;                  /* 0x24 number of waiting locks */
    struct {
        u32 device;
        EXICallback callback;
    } queue[3];                 /* 0x28 */
} EXIControl;                   /* size 0x40 */

enum {
    EXI_STATE_DMA = 1, EXI_STATE_IMM = 2, EXI_STATE_BUSY = 3,
    EXI_STATE_SELECTED = 4, EXI_STATE_ATTACHED = 8, EXI_STATE_LOCKED = 0x10
};

extern EXIControl Ecb[3];

void *__OSGetInterruptHandler(s16 interrupt);
u32 __OSMaskInterrupts(u32 mask);
u32 __OSUnmaskInterrupts(u32 mask);

/* Switches the device interrupt of an EXI channel on or off. It is on only while somebody wants to be called
 * and the channel is not locked. */
void SetExiInterruptMask(s32 chan, EXIControl *exi) {
    EXIControl *exi2;
    exi2 = &Ecb[2];

    switch (chan) {
        /* channel 0 also stands for the device interrupt of channel 2; the mask bits belong to the interrupts 9 and 15 */
        case 0:
            if ((exi->exiCallback == 0 && exi2->exiCallback == 0) || (exi->state & EXI_STATE_LOCKED)) {
                __OSMaskInterrupts(0x410000);
            }
            else {
                __OSUnmaskInterrupts(0x410000);
            }
            break;

        /* interrupt 12 */
        case 1:
            if (exi->exiCallback == 0 || (exi->state & EXI_STATE_LOCKED)) {
                __OSMaskInterrupts(0x80000);
            }
            else {
                __OSUnmaskInterrupts(0x80000);
            }
            break;

        /* interrupt 25, the one of the debugger */
        case 2:
            if (__OSGetInterruptHandler(25) == NULL || (exi->state & EXI_STATE_LOCKED)) {
                __OSMaskInterrupts(0x40);
            }
            else {
                __OSUnmaskInterrupts(0x40);
            }
            break;
    }
}
