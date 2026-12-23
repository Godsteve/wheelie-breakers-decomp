/* lib/sdk/trk_gdev_cc_2_part2.c  0x80165DE4-0x80165E18. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

s32 gdev_cc_close(void);
s32 gdev_cc_shutdown(void);

/* 80165DE4 size 0x8 proven: decomp-toolkit library signature match */
s32 gdev_cc_close(void) {
    return 0;
}

/* 80165DEC size 0x24 proven: decomp-toolkit library signature match */
enum { GDEV_ERROR_ALREADY_OPEN = -10005 };

extern s32 lbl_803B2640;   /* the connection is open */

/* Opens the link to the PC of the development console. Returns an error when it is open already. */
int gdev_cc_open(void) {
    if (lbl_803B2640) {
        return GDEV_ERROR_ALREADY_OPEN;
    }
    lbl_803B2640 = 1;
    return 0;
}

/* 80165E10 size 0x8 proven: decomp-toolkit library signature match */
s32 gdev_cc_shutdown(void) {
    return 0;
}
