/* lib/sdk/fdlibm_w_math.c  0x8015D984-0x8015D98C. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

M2C_UNK __ieee754_asin();
M2C_UNK __ieee754_atan2();
void asin(void);
void atan2(void);

/* 8015D984 size 0x4 proven: tail call */
void asin(void) {
    __ieee754_asin();
}

/* 8015D988 size 0x4 proven: tail call */
void atan2(void) {
    __ieee754_atan2();
}
