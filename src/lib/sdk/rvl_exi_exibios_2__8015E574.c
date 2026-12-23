/* lib/sdk/rvl_exi_exibios_2__8015E574.c: EXIAttach. Belongs to lib/sdk/rvl_exi_exibios_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8015E574 size 0x118 proven: probe and EXIGetID, stores the callback */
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
s32 __EXIProbe(s32 chan);
u32 __OSUnmaskInterrupts(u32 mask);
s32 EXIGetID(s32 chan, u32 dev, u32 *id);

/* Acknowledges the chosen interrupts of a channel. They are cleared by writing a 1; the mask
   keeps the clock and select settings and makes sure no other pending interrupt is lost. */
static void AcknowledgeInterrupts(s32 chan, s32 device, s32 transfer, s32 removal) {
    u32 cpr = REG(chan, EXI_CPR);

    cpr &= 0x7F5;
    if (device) {
        cpr |= 0x2;
    }
    if (transfer) {
        cpr |= 0x8;
    }
    if (removal) {
        cpr |= 0x800;
    }
    REG(chan, EXI_CPR) = cpr;
}

/* Marks the channel as occupied and listens for the removal of the card.
   Fails if it was attached already or if nothing is plugged in. */
static s32 AttachDevice(s32 chan, EXICallback removed) {
    EXIControl *exi = &Ecb[chan];
    s32 enabled = OSDisableInterrupts();

    if ((exi->state & EXI_STATE_ATTACHED) || !__EXIProbe(chan)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    AcknowledgeInterrupts(chan, 1, 0, 0);
    exi->extCallback = removed;
    __OSUnmaskInterrupts(0x100000u >> (3 * chan));
    exi->state |= EXI_STATE_ATTACHED;
    OSRestoreInterrupts(enabled);
    return 1;
}

/* Claims a channel for the card in it and names the function to call when the card is pulled out.
   The ID is read first: a card whose ID could not be read is not ready and is refused. */
s32 EXIAttach(s32 chan, EXICallback removed) {
    EXIControl *exi = &Ecb[chan];
    u32 id;
    s32 enabled;
    s32 attached;

    if (__EXIProbe(chan) && exi->idTime == 0) {
        EXIGetID(chan, 0, &id);
    }
    enabled = OSDisableInterrupts();
    if (exi->idTime == 0) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    attached = AttachDevice(chan, removed);
    OSRestoreInterrupts(enabled);
    return attached;
}
