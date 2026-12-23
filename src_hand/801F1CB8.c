#define WB_R4H_MP
#include "wb/lib_r4h.h"

OSTime OSGetTime(void);
u32 VIGetRetraceCount(void);

/* Returns a time between two beacons, from 184 to 215. The clock and the picture counter make it differ,
 * probably so that several consoles do not always send at the same time. */
u32 MPiGetNewBeaconPeriod(void) {
    return ((OSGetTime() ^ VIGetRetraceCount()) & 0x1F) + 184;
}
