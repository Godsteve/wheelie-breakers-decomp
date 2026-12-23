/* lib/sdk/rvl_exi_exibios_2__8015E3F4.c: __EXIProbe. Belongs to lib/sdk/rvl_exi_exibios_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8015E3F4 size 0x180 proven: decomp-toolkit library signature match */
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
s64 OSGetTime(void);

/* timer ticks per millisecond: the timer runs at a quarter of the bus clock */
u32 busClock : 0x800000F8;
#define TICKS_PER_MS (busClock / 4 / 1000)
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

/* bits of the control register */
enum { EXI_CPR_REMOVED = 0x800, EXI_CPR_PRESENT = 0x1000 };

/* Tells whether a card is in the slot. A card counts only after it has been in for about 0.3 s,
   because the contacts bounce while it is pushed in; the insert time is noted for that in
   steps of a tenth of a second. */
s32 __EXIProbe(s32 chan) {
    EXIControl *exi = &Ecb[chan];
    s32 enabled;
    s32 present;
    u32 cpr;
    s32 now;

    if (chan == 2) {            /* the third channel has no slot, its device is always there */
        return 1;
    }
    present = 1;
    enabled = OSDisableInterrupts();
    cpr = REG(chan, EXI_CPR);
    if (!(exi->state & EXI_STATE_ATTACHED)) {
        if (cpr & EXI_CPR_REMOVED) {
            AcknowledgeInterrupts(chan, 0, 0, 1);
            insertTimes[chan] = exi->idTime = 0;
        }
        if (cpr & EXI_CPR_PRESENT) {
            now = (s32)(OSGetTime() / TICKS_PER_MS / 100) + 1;
            if (insertTimes[chan] == 0) {
                insertTimes[chan] = now;
            }
            if (now - insertTimes[chan] < 3) {
                present = 0;
            }
        } else {
            insertTimes[chan] = exi->idTime = 0;
            present = 0;
        }
    } else if (!(cpr & EXI_CPR_PRESENT) || (cpr & EXI_CPR_REMOVED)) {
        insertTimes[chan] = exi->idTime = 0;
        present = 0;
    }
    OSRestoreInterrupts(enabled);
    return present;
}
