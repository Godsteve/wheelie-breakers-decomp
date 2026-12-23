/* lib/sdk/rvl_vi_vi__8013D000.c: VI_OnShutdown. Belongs to lib/sdk/rvl_vi_vi.c, kept apart because its declarations differ from its neighbours'. */
/* 8013D000 size 0x194 likely: shutdown function of VI, flushes the shadow registers */
#include "wb/sdk.h"

/* wb-flags: -ipa file -use_lmw_stmw off -inline auto,level=8 -fp_contract off -Cpp_exceptions off */
/* source: libs/petari/src/RVL_SDK/vi/vi.c */
#define VI_NUMREGS 0x3B

typedef struct {
    u16 DispPosX;
    u16 DispPosY;
    u16 DispSizeX;
    u16 DispSizeY;
    u16 AdjustedDispPosX;
    u16 AdjustedDispPosY;
    u16 AdjustedDispSizeY;
    u16 AdjustedPanPosY;
    u16 AdjustedPanSizeY;
    u16 FBSizeX;
    u16 FBSizeY;
    u16 PanPosX;
    u16 PanPosY;
    u16 PanSizeX;
    u16 PanSizeY;
    u32 FBMode;
    u32 nonInter;
    u32 tv;
    u8 wordPerLine;
    u8 std;
    u8 wpl;
    u32 bufAddr;
    u32 tfbb;
    u32 bfbb;
    u8 xof;
    s32 black;
    s32 threeD;
    u32 rbufAddr;
    u32 rtfbb;
    u32 rbfbb;
    void * timing;
} HorVer_s;

extern volatile u32 retraceCount;
extern volatile u32 flushFlag;
extern volatile u32 flushFlag3in1;
extern volatile u32 changeMode;
extern volatile u64 changed;
static u16 regs[VI_NUMREGS];
extern volatile u32 shdwChangeMode;
extern volatile u64 shdwChanged;
static u16 shdwRegs[VI_NUMREGS];
static HorVer_s HorVer;
extern u32 NextBufAddr;

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
void VISetRGBModeImm(void);
s32 VI_OnShutdown(s32 final, u32 event);

static s32 cntlzd(u64 bit) {
    u32 hi, lo;
    s32 value;

    hi = (u32)(bit >> 32);
    lo = (u32)(bit & 0xFFFFFFFF);
    value = __cntlzw(hi);

    if (value < 32) {
        return value;
    }

    return (32 + __cntlzw(lo));
}

void VIFlush(void) {
    s32 enabled;
    s32 regIndex;

    enabled = OSDisableInterrupts();
    shdwChangeMode |= changeMode;
    changeMode = 0;
    shdwChanged |= changed;

    while (changed) {
        regIndex = cntlzd(changed);
        shdwRegs[regIndex] = regs[regIndex];
        changed &= ~(1ull << (63 - (regIndex)));
    }

    flushFlag = 1;
    flushFlag3in1 = 1;
    NextBufAddr = HorVer.bufAddr;
    OSRestoreInterrupts(enabled);
}

/* Called when the console is switched off or restarted. For the events 1 to 3 the video output is first set
 * to RGB mode. Returns 1 when the video part is ready, 0 to be asked again. In the last round (final not 0) it is always
 * ready. */
s32 VI_OnShutdown(s32 final, u32 event) {
    s32 retval;
    static s32 first = 1;
    static u32 count;

    if (final == 0) {
        switch (event) {
        case 3:
        case 1:
        case 2:
            /* first call: ask for RGB mode and remember the frame number */
            if (first) {
                VISetRGBModeImm();
                VIFlush();
                count = retraceCount;
                first = 0;
                retval = 0;
            } else {
                /* ready as soon as one more frame has been shown */
                if (count == retraceCount) {
                    retval = 0;
                } else {
                    retval = 1;
                }
            }
            break;

        /* nothing to do for these events */
        case 4:
        case 0:
        case 6:
        case 5:
            retval = 1;
            break;
        }
    } else {
        retval = 1;
    }

    return retval;
}
