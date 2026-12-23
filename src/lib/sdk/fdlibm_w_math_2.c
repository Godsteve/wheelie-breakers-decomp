/* lib/sdk/fdlibm_w_math_2.c  0x8015D990-0x8015D998. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

M2C_UNK __ieee754_log();
M2C_UNK __ieee754_log10();
void log(void);
void log10(void);

/* 8015D990 size 0x4 proven: tail call */
void log(void) {
    __ieee754_log();
}

/* 8015D994 size 0x4 proven: tail call */
void log10(void) {
    __ieee754_log10();
}
