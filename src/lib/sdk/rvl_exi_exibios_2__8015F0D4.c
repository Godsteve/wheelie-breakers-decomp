/* lib/sdk/rvl_exi_exibios_2__8015F0D4.c: EXIGetID. Belongs to lib/sdk/rvl_exi_exibios_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8015F0D4 size 0x3AC proven: decomp-toolkit library signature match */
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
extern u32 IDSerialPort1;        /* ID of the device behind the first serial port, read once at startup */

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
s32 __EXIProbe(s32 chan);
u32 __OSMaskInterrupts(u32 mask);
u32 __OSUnmaskInterrupts(u32 mask);
void SetExiInterruptMask(s32 chan, EXIControl *exi);
void *memmove(void *dst, const void *src, u32 size);
s32 EXILock(s32 chan, u32 dev, EXICallback unlocked);
s32 EXISelect(s32 chan, u32 dev, u32 freq);
s32 EXIDeselect(s32 chan);
s32 EXIImm(s32 chan, void *buffer, s32 length, u32 type, EXICallback done);
s32 EXISync(s32 chan);
void UnlockedHandler(s32 chan, OSContext *context);

/* seconds at which a card was seen in slot A and B, kept in low memory; 0 = no card */
volatile s32 insertTimes[2] : 0x800030C0;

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

/* Ends the use of a card: its interrupts are switched off and the channel counts as empty.
   This fails while the card itself (dev 0) still holds the lock. */
static s32 DetachDevice(s32 chan) {
    EXIControl *exi = &Ecb[chan];
    s32 enabled = OSDisableInterrupts();

    if (!(exi->state & EXI_STATE_ATTACHED)) {
        OSRestoreInterrupts(enabled);
        return 1;
    }
    if ((exi->state & EXI_STATE_LOCKED) && exi->dev == 0) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    exi->state &= ~EXI_STATE_ATTACHED;
    /* both the removal and the device interrupt; each channel has three bits in the mask */
    __OSMaskInterrupts(0x500000u >> (3 * chan));
    OSRestoreInterrupts(enabled);
    return 1;
}

/* Gives up the lock on a channel. If others are waiting for it, the first one leaves the queue
   and its callback runs, so that it can take the lock itself. */
static s32 UnlockChannel(s32 chan) {
    EXIControl *exi = &Ecb[chan];
    s32 enabled = OSDisableInterrupts();
    EXICallback next;

    if (!(exi->state & EXI_STATE_LOCKED)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    exi->state &= ~EXI_STATE_LOCKED;
    SetExiInterruptMask(chan, exi);
    if (exi->items > 0) {
        next = exi->queue[0].callback;
        if (--exi->items > 0) {
            memmove(&exi->queue[0], &exi->queue[1], sizeof(exi->queue[0]) * exi->items);
        }
        next(chan, NULL);
    }
    OSRestoreInterrupts(enabled);
    return 1;
}

/* Asks a device for its ID. For a card slot the answer is kept together with the insert time
   of the card, so the slow question is asked only once per card. Returns 0 on failure; for a
   card slot the good result is the insert time, otherwise 1. */
s32 EXIGetID(s32 chan, u32 dev, u32 *id) {
    EXIControl *exi = &Ecb[chan];
    s32 failed;
    u32 command;
    s32 insertTime;
    s32 enabled;

    if (chan == 0 && dev == 2 && IDSerialPort1 != 0) {
        *id = IDSerialPort1;
        return 1;
    }
    if (chan < 2 && dev == 0) {
        if (!__EXIProbe(chan)) {
            return 0;
        }
        if (exi->idTime == insertTimes[chan]) {
            *id = exi->id;
            return exi->idTime;
        }
        if (!AttachDevice(chan, NULL)) {
            return 0;
        }
        insertTime = insertTimes[chan];
    }

    enabled = OSDisableInterrupts();
    failed = !EXILock(chan, dev, (chan < 2 && dev == 0) ? UnlockedHandler : NULL);
    if (!failed) {
        failed = !EXISelect(chan, dev, 0);
        if (!failed) {
            /* two zero bytes are the request, the four bytes after them the ID */
            command = 0;
            failed |= !EXIImm(chan, &command, 2, 1, NULL);
            failed |= !EXISync(chan);
            failed |= !EXIImm(chan, id, 4, 0, NULL);
            failed |= !EXISync(chan);
            failed |= !EXIDeselect(chan);
        }
        UnlockChannel(chan);
    }
    OSRestoreInterrupts(enabled);

    if (chan < 2 && dev == 0) {
        DetachDevice(chan);
        enabled = OSDisableInterrupts();
        /* another insert time means the card was changed while it was being asked */
        failed |= insertTimes[chan] != insertTime;
        if (!failed) {
            exi->id = *id;
            exi->idTime = insertTime;
        }
        OSRestoreInterrupts(enabled);
        return failed ? 0 : exi->idTime;
    }
    return !failed;
}
