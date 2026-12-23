/* lib/sdk/rvl_exi_exibios_2__8015E744.c: EXISelect. Belongs to lib/sdk/rvl_exi_exibios_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8015E744 size 0x130 proven: decomp-toolkit library signature match */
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
u32 __OSMaskInterrupts(u32 mask);
s32 __EXIProbe(s32 chan);

/* Selects device dev on an EXI channel for the next transfers with speed freq. Returns 0 when something is
 * selected already, the device is missing, or the channel is not locked for this device. */
s32 EXISelect(s32 chan, u32 dev, u32 freq) {
    EXIControl *exi = &Ecb[chan];
    u32 cpr;
    s32 enabled;

    enabled = OSDisableInterrupts();

    if ((exi->state & EXI_STATE_SELECTED) || chan != 2 && (dev == 0 && !(exi->state & EXI_STATE_ATTACHED) && !__EXIProbe(chan) || !(exi->state & EXI_STATE_LOCKED) || (exi->dev != dev))) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    exi->state |= EXI_STATE_SELECTED;
    cpr = REG(chan, EXI_CPR);
    /* keep the interrupt bits; bit 7 + dev selects the device */
    cpr &= 0x405;
    cpr |= (1 << dev << 7) | (freq << 4);
    REG(chan, EXI_CPR) = cpr;

    /* no "device removed" interrupt while the device is in use */
    if (exi->state & EXI_STATE_ATTACHED) {
        switch (chan) {
            case 0:
                __OSMaskInterrupts(0x100000);
                break;
            case 1:
                __OSMaskInterrupts(0x20000);
                break;
        }
    }

    OSRestoreInterrupts(enabled);
    return 1;
}
