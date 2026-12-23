/* lib/libs/revoex_mp_mp_part4.c  0x801F1BF4-0x801F1D50. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801F1BF4 size 0x98 likely: local wireless multi-play layer over WD, call structure */
#define WB_R4H_MP
#include "wb/lib_r4h.h"

/* Returns 1 when two network addresses (6 bytes) are equal, else 0. */
s32 MPiIsEqualMacAddress(const MACAddress *a, const MACAddress *b) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (a->octet[i] != b->octet[i]) {
            return 0;
        }
    }
    return 1;
}

/* 801F1C8C size 0x2C guess: local wireless multi-play layer over WD, call structure */
#define WB_R4H_MP
#include "wb/lib_r4h.h"

OSTime OSGetTime(void);

/* Returns a new group number for the wireless play: the lower 16 bits of the clock. */
u32 MPiGetNewTgid(void) {
    return OSGetTime() & 0xFFFF;
}

/* 801F1CB8 size 0x40 likely: local wireless multi-play layer over WD, call structure */
#define WB_R4H_MP
#include "wb/lib_r4h.h"

OSTime OSGetTime(void);
u32 VIGetRetraceCount(void);

/* Returns a time between two beacons, from 184 to 215. The clock and the picture counter make it differ,
 * probably so that several consoles do not always send at the same time. */
u32 MPiGetNewBeaconPeriod(void) {
    return ((OSGetTime() ^ VIGetRetraceCount()) & 0x1F) + 184;
}

/* 801F1CF8 size 0x58 likely: bit count */
#define WB_R4H_MP
#include "wb/lib_r4h.h"

/* Counts the bits that are 1 in a 32-bit number. */
u8 MP_PopCount(u32 bits) {
    u32 count = bits;

    /* add up neighbours: first pairs of bits, then groups of 4, 8, 16 and 32 */
    count -= (count >> 1) & 0x55555555;
    count = (count & 0x33333333) + ((count >> 2) & 0x33333333);
    count += count >> 4;
    count &= 0x0F0F0F0F;
    count += count >> 8;
    count += count >> 16;
    return count;
}
