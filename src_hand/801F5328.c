#pragma use_lmw_stmw off
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
OSTime OSGetTime(void);

/* keeps the last ten distances between the radio clock and the local clock (units of 64 microseconds) and uses the largest */
void MP_SyncVTSF(u16 tsf) {
    OSTime time;
    s32 index;
    u32 *countPointer;
    u32 *indexPointer;
    u32 next;
    u32 count;
    u16 *history;
    s32 enabled;
    s32 max;
    s32 min;
    u32 i;
    s32 shiftedMax;
    s32 shifted;
    s32 value;

    time = OSGetTime();
    enabled = OSDisableInterrupts();
    history = MP_Work->tsfHistory;
    indexPointer = &MP_Work->tsfIndex;
    countPointer = &MP_Work->tsfCount;
    next = *indexPointer;
    count = *countPointer;
    history[next] = tsf - (OSTicksToMicroseconds(time) >> 6);
    count++;
    index = next;
    if (count > 10) {
        count = 10;
    }
    *countPointer = count;
    next++;
    if (next >= 10) {
        next = 0;
    }
    *indexPointer = next;
    OSRestoreInterrupts(enabled);
    min = 0x7FFFFFFF;
    shiftedMax = -1;
    max = -1;
    for (i = 0; i < count; i++) {
        if (index < 0) {
            index += 10;
        }
        value = history[index];
        if (value < min) {
            min = value;
        }
        if (value > max) {
            max = value;
        }
        shifted = value + 0x8000;
        shifted = (u16)shifted;
        if (shifted > shiftedMax) {
            shiftedMax = shifted;
        }
        index--;
    }
    MP_Work->vtsf = max - min < 0x8000 ? (u16)max : (u16)(shiftedMax - 0x8000);
}
