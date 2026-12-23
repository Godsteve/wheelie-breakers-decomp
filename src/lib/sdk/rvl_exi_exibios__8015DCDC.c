/* lib/sdk/rvl_exi_exibios__8015DCDC.c: EXIImm. Belongs to lib/sdk/rvl_exi_exibios.c, kept apart because its declarations differ from its neighbours'. */
/* 8015DCDC size 0x27C proven: decomp-toolkit library signature match */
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

enum { EXI_READ = 0, EXI_WRITE = 1 };

/* Starts a short transfer of 1 to 4 bytes that goes through the data register instead of memory.
   type is 0 for reading and 1 for writing. The bytes that are read arrive later: the interrupt
   handler or EXISync takes them out of the register and stores them in buffer. */
s32 EXIImm(s32 chan, void *buffer, s32 length, u32 type, EXICallback done) {
    EXIControl *exi = &Ecb[chan];
    s32 enabled = OSDisableInterrupts();

    if ((exi->state & EXI_STATE_BUSY) || !(exi->state & EXI_STATE_SELECTED)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    exi->tcCallback = done;
    if (exi->tcCallback) {
        AcknowledgeInterrupts(chan, 0, 1, 0);
        __OSUnmaskInterrupts(0x200000u >> (3 * chan));
    }
    exi->state |= EXI_STATE_IMM;

    if (type != EXI_READ) {
        u32 data = 0;
        s32 i;

        /* the first byte goes to the top of the register */
        for (i = 0; i < length; i++) {
            data |= ((u8 *)buffer)[i] << ((3 - i) * 8);
        }
        REG(chan, EXI_DATA) = data;
    }
    exi->immBuf = buffer;
    exi->immLen = type != EXI_WRITE ? length : 0;       /* bytes to fetch at the end */
    REG(chan, EXI_CR) = (type << 2) | 1 | ((length - 1) << 4);
    OSRestoreInterrupts(enabled);
    return 1;
}
