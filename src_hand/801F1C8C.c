#define WB_R4H_MP
#include "wb/lib_r4h.h"

OSTime OSGetTime(void);

/* Returns a new group number for the wireless play: the lower 16 bits of the clock. */
u32 MPiGetNewTgid(void) {
    return OSGetTime() & 0xFFFF;
}
