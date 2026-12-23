#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

OSTime OSGetTime(void);

/* start of the next frame on the radio clock in units of 64 microseconds */
u32 MP_UpdateVTSF(void) {
    MPWork *work = WORK;
    OSTime time = work->nextFrameTime;

    if (OSGetTime() > time) {
        time += OSMicrosecondsToTicks(16720);
    }
    return work->vtsf + (OSTicksToMicroseconds(time) >> 6);
}
