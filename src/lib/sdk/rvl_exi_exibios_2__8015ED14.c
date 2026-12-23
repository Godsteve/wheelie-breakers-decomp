/* lib/sdk/rvl_exi_exibios_2__8015ED14.c: EXIInit. Belongs to lib/sdk/rvl_exi_exibios_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8015ED14 size 0x1C4 proven: decomp-toolkit library signature match */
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
s32 __EXIProbeStartTime[2] : 0x800030C0;
extern s32 __OSInIPL;
extern u32 IDSerialPort1;
extern const char *__EXIVersion;

u32 __OSMaskInterrupts(u32 mask);
void *__OSSetInterruptHandler(s16 interrupt, void (*handler)(s16 interrupt, OSContext *context));
void EXIIntrruptHandler(s16 interrupt, OSContext *context);
void TCIntrruptHandler(s16 interrupt, OSContext *context);
void EXTIntrruptHandler(s16 interrupt, OSContext *context);
s32 EXIGetID(s32 chan, u32 dev, u32 *id);
s32 __EXIProbe(s32 chan);
void __OSEnableBarnacle(s32 chan, u32 dev);
void OSRegisterVersion(const char *version);

static void EXIProbeReset(void) {
    __EXIProbeStartTime[0] = __EXIProbeStartTime[1] = 0;
    Ecb[0].idTime = Ecb[1].idTime = 0;
    __EXIProbe(0);
    __EXIProbe(1);
}

/* Starts the EXI bus (memory card slots and inner devices): resets the three channels and sets the interrupt
 * functions. A special debugging device is switched on when it is found. */
void EXIInit(void) {
    u32 id;

    /* wait until no transfer is running */
    while ((REG(0, EXI_CR) & 1) == 1 || (REG(1, EXI_CR) & 1) == 1 || (REG(2, EXI_CR) & 1) == 1) {
    }

    /* switch off the interrupts 9 to 16 */
    __OSMaskInterrupts(0x7F8000);
    REG(0, EXI_CPR) = 0;
    REG(1, EXI_CPR) = 0;
    REG(2, EXI_CPR) = 0;
    REG(0, EXI_CPR) = 0x2000;

    /* three for each channel: device, transfer done, device removed */
    __OSSetInterruptHandler(9, EXIIntrruptHandler);
    __OSSetInterruptHandler(10, TCIntrruptHandler);
    __OSSetInterruptHandler(11, EXTIntrruptHandler);
    __OSSetInterruptHandler(12, EXIIntrruptHandler);
    __OSSetInterruptHandler(13, TCIntrruptHandler);
    __OSSetInterruptHandler(14, EXTIntrruptHandler);
    __OSSetInterruptHandler(15, EXIIntrruptHandler);
    __OSSetInterruptHandler(16, TCIntrruptHandler);

    EXIGetID(0, 2, &IDSerialPort1);

    if (__OSInIPL) {
        EXIProbeReset();
    }
    else {
        /* 0x07010000 is the number of the debugging device */
        if (EXIGetID(0, 0, &id) && id == 0x07010000) {
            __OSEnableBarnacle(1, 0);
        }
        else if (EXIGetID(1, 0, &id) && id == 0x07010000) {
            __OSEnableBarnacle(0, 2);
        }
    }

    OSRegisterVersion(__EXIVersion);
}
