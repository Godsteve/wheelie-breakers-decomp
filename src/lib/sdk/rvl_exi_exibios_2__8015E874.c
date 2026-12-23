/* lib/sdk/rvl_exi_exibios_2__8015E874.c: EXIDeselect. Belongs to lib/sdk/rvl_exi_exibios_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8015E874 size 0x100 proven: decomp-toolkit library signature match */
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

enum { EXI_CPR, EXI_MAR, EXI_LENGTH, EXI_CR, EXI_DATA };        /* registers of a channel */
volatile u32 __EXIRegs[16] : 0xCD006800;
#define REG(chan, index) (__EXIRegs[(chan) * 5 + (index)])

extern EXIControl Ecb[3];

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
u32 __OSUnmaskInterrupts(u32 mask);
s32 __EXIProbe(s32 chan);

/* Ends the use of the selected device on an EXI channel. Returns 0 when nothing was selected, or when the
 * memory card is no longer there. */
s32 EXIDeselect(s32 chan) {
    EXIControl *exi = &Ecb[chan];
    u32 cpr;
    s32 enabled;
    enabled = OSDisableInterrupts();

    if (!(exi->state & EXI_STATE_SELECTED)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    exi->state &= ~EXI_STATE_SELECTED;
    cpr = REG(chan, EXI_CPR);
    /* keep only the interrupt bits */
    REG(chan, EXI_CPR) = cpr & 0x405;

    /* watch again for a removed device */
    if (exi->state & EXI_STATE_ATTACHED) {
        switch (chan) {
            case 0:
                __OSUnmaskInterrupts(0x100000);
                break;
            case 1:
                __OSUnmaskInterrupts(0x20000);
                break;
        }
    }

    OSRestoreInterrupts(enabled);

    /* device 0 was selected, the one that can be removed: is it still there? */
    if (chan != 2 && (cpr & 0x80)) {
        return __EXIProbe(chan) ? 1 : 0;
    }

    return 1;
}
