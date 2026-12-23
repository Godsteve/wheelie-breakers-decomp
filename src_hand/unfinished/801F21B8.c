s32 WD_ReceiveFrame(void* buffer, u16 size);

/* Asks the wireless driver for one received frame and returns its result.
 * Not finished: the original keeps a normal call and a comparison whose result is not used; here the compiler
 * makes a jump of it. */
s32 MPiReceiveFrame(void* buffer, u32 size) {
    s32 result = WD_ReceiveFrame(buffer, size);

    /* No effect; probably the rest of a check. */
    if (result == 0) {
        result = 0;
    }
    return result;
}
