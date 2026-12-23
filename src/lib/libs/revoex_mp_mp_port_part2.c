/* lib/libs/revoex_mp_mp_port_part2.c  0x801F4BA4-0x801F4BE0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801F4BA4 size 0x3C guess: port and callback handling, call structure */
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
