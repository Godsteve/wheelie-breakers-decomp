/* lib/sdk/rvl_exi_exibios_2__8015E0F4.c: EXISync. Belongs to lib/sdk/rvl_exi_exibios_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8015E0F4 size 0x27C proven: decomp-toolkit library signature match */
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
volatile u16 __OSDeviceCode : 0x800030E6;

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
u32 __OSGetDIConfig(void);
u32 OSGetConsoleType(void);

static void CompleteTransfer(s32 chan) {
    EXIControl *exi = &Ecb[chan];
    u8 *buf;
    u32 data;
    int i;
    int len;

    if (exi->state & EXI_STATE_BUSY) {
        if ((exi->state & EXI_STATE_IMM) && exi->immLen != 0) {
            len = exi->immLen;
            buf = exi->immBuf;
            data = REG(chan, EXI_DATA);
            for (i = 0; i < len; i++) {
                *buf++ = (u8)((data >> ((3 - i) * 8)) & 0xFF);
            }
        }
        exi->state &= ~EXI_STATE_BUSY;
    }
}

/* Waits until the transfer on an EXI channel is over. Returns 1 when it was good. Three device numbers read
 * under special conditions are treated as a failure. */
s32 EXISync(s32 chan) {
    EXIControl *exi = &Ecb[chan];
    s32 rc = 0;
    s32 enabled;

    while (exi->state & EXI_STATE_SELECTED) {
        /* bit 0 is cleared by the hardware at the end */
        if ((REG(chan, EXI_CR) & 1) == 0) {
            enabled = OSDisableInterrupts();

            /* an interrupt may have finished the transfer in the meantime */
            if (exi->state & EXI_STATE_SELECTED)
            {
                CompleteTransfer(chan);
                /* a 4-byte answer with one of these device numbers is only accepted on certain hardware */
                if (__OSGetDIConfig() != 0xFF || ((OSGetConsoleType() & 0xf0000000) == 0x20000000) || exi->immLen != 4 || (REG(chan, EXI_CPR) & 0x70) != 0 ||
                    (REG(chan, EXI_DATA) != 0x1010000 && REG(chan, EXI_DATA) != 0x5070000 && REG(chan, EXI_DATA) != 0x4220001) ||
                    __OSDeviceCode == 0x8200)
                {
                    rc = 1;
                }
            }

            OSRestoreInterrupts(enabled);
            break;
        }
    }

    return rc;
}
