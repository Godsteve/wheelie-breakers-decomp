/* lib/libs/revoex_mp_mp_thread__801F44F8.c: MP_ComputePollTime. Belongs to lib/libs/revoex_mp_mp_thread.c, kept apart because its declarations differ from its neighbours'. */
/* 801F44F8 size 0xD4 guess: thread entry / control, call structure */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)


OSTime OSGetTime(void);
u8 MP_PopCount(u32 bits);

/* time a poll may wait in units of 10 microseconds; 0 when it would not end before the next frame */
u16 MP_ComputePollTime(u32 bytesToSend, u16 childSize, u16 pollBitmap) {
    u32 childTime = (childSize + 0x1C) * 4 + 0x66;
    u32 needed;
    u32 time;
    s32 pollTime;
    u32 count;

    if (childSize & 0x8000) {
        childTime = childSize & 0x7FFF;
    }
    count = MP_PopCount(pollBitmap);
    needed = (bytesToSend + 0x22) * 4 + 0x60;
    needed = needed + childTime * count + 0x388;
    pollTime = OSTicksToMicroseconds((u32)WORK->nextFrameTime - (u32)OSGetTime()) / 10 - 20;
    if (pollTime < 0) {
        pollTime = 0;
    }
    if (pollTime * 10 < needed) {
        pollTime = 0;
    }
    return pollTime;
}
