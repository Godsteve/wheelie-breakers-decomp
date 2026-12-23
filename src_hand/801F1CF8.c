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
