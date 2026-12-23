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
