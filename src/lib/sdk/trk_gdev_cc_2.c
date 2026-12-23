/* lib/sdk/trk_gdev_cc_2.c  0x80165C74-0x80165D30. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

void DBClose(void);
void DBOpen(void);
s32 gdev_cc_post_stop(void);
s32 gdev_cc_pre_continue(void);

/* 80165C74 size 0x24 proven: decomp-toolkit library signature match */
s32 gdev_cc_post_stop(void) {
    DBOpen();
    return 0;
}

/* 80165C98 size 0x24 proven: decomp-toolkit library signature match */
s32 gdev_cc_pre_continue(void) {
    DBClose();
    return 0;
}

/* 80165CBC size 0x74 proven: decomp-toolkit library signature match */
/* connection of the debugger to a development kit; the errors are negative */
enum { GDEV_ERROR_NOT_OPEN = -10001 };

extern s32 lbl_803B2640;   /* the connection is open */

s32 DBWrite(const void *source, u32 size);

/* Sends length bytes to the PC over the link of the development console. Returns 0, or an error when the link
 * is not open. It stops silently when nothing more can be written. */
int gdev_cc_write(const u8 *bytes, int length) {
    int written;
    int remaining = length;
    u32 source = (u32)bytes;

    if (!lbl_803B2640) {
        return GDEV_ERROR_NOT_OPEN;
    }

    while (remaining > 0) {
        /* each call may take only a part */
        written = DBWrite((const void *)source, remaining);
        if (written == 0) {
            break;
        }
        source += written;
        remaining -= written;
    }
    return 0;
}
