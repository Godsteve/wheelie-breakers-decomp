#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

/* Resets the expected packet number of one console on all 8 ports, for example when it connects again. */
void MPiResetPortByAid(u32 aid) {
    u16 (*sequence)[MP_MAX_NODES] = MP_Work->receiveSequence;
    u32 i;

    for (i = 0; i < 8; i++) {
        sequence[i][aid] = 1;
    }
}
