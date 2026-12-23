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
