/* lib/sdk/rvl_exi_exibios_2__8015EED8.c: EXILock. Belongs to lib/sdk/rvl_exi_exibios_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8015EED8 size 0xFC proven: decomp-toolkit library signature match */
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
void SetExiInterruptMask(s32 chan, EXIControl *exi);

/* Reserves a channel for one device. If it is taken and a callback was given, the caller is put
   in the queue (once per device) and the callback runs as soon as the channel is free.
   Returns 1 only when the lock was taken right away. */
s32 EXILock(s32 chan, u32 dev, EXICallback unlocked) {
    EXIControl *exi = &Ecb[chan];
    s32 i;
    s32 enabled = OSDisableInterrupts();

    if (exi->state & EXI_STATE_LOCKED) {
        if (unlocked) {
            for (i = 0; i < exi->items; i++) {
                if (exi->queue[i].device == dev) {
                    OSRestoreInterrupts(enabled);
                    return 0;
                }
            }
            exi->queue[exi->items].callback = unlocked;
            exi->queue[exi->items].device = dev;
            exi->items++;
        }
        OSRestoreInterrupts(enabled);
        return 0;
    }
    exi->state |= EXI_STATE_LOCKED;
    exi->dev = dev;
    SetExiInterruptMask(chan, exi);
    OSRestoreInterrupts(enabled);
    return 1;
}
