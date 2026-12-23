/* lib/sdk/rvl_exi_exibios_2__8015E370.c: EXISetExiCallback. Belongs to lib/sdk/rvl_exi_exibios_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8015E370 size 0x84 proven: swaps Ecb.exiCallback */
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

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
void SetExiInterruptMask(s32 chan, EXIControl *exi);

/* Sets the function that is called for a device interrupt of an EXI channel, and returns the old one. Channel 2
 * shares the interrupt settings of channel 0. */
EXICallback EXISetExiCallback(s32 chan, EXICallback exiCallback) {
    EXIControl *exi = &Ecb[chan];
    EXICallback prev;
    s32 enabled;

    enabled = OSDisableInterrupts();
    prev = exi->exiCallback;
    exi->exiCallback = exiCallback;

    if (chan != 2) {
        SetExiInterruptMask(chan, exi);
    }
    else {
        SetExiInterruptMask(0, &Ecb[0]);
    }

    OSRestoreInterrupts(enabled);
    return prev;
}
