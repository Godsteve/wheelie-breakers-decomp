/* lib/sdk/trk_gdev_cc.c  0x80165BE0-0x80165C04. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

void DBInitInterrupts(void);
s32 gdev_cc_initinterrupts(void);

/* 80165BE0 size 0x24 proven: decomp-toolkit library signature match */
s32 gdev_cc_initinterrupts(void) {
    DBInitInterrupts();
    return 0;
}
