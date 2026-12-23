/* Translates remote and Nunchuk buttons to the matching Classic Controller buttons. The result uses the high 16
 * bits, as the other pad functions expect. */
s32 Pad_ConvertToClassic(Pad *self, s32 buttons) {
    s32 result = 0;

    /* The directional pad: up, down, left, right. */
    if (buttons & 8) {
        result |= 0x10000;
    }
    if (buttons & 4) {
        result |= 0x40000000;
    }
    if (buttons & 1) {
        result |= 0x20000;
    }
    if (buttons & 2) {
        result |= 0x80000000;
    }
    /* A stays A and B stays B. */
    if (buttons & 0x800) {
        result |= 0x100000;
    }
    if (buttons & 0x400) {
        result |= 0x400000;
    }
    /* Nunchuk C becomes Y and Nunchuk Z becomes X. */
    if (buttons & 0x4000) {
        result |= 0x200000;
    }
    if (buttons & 0x2000) {
        result |= 0x80000;
    }
    /* Plus and minus. */
    if (buttons & 0x10) {
        result |= 0x04000000;
    }
    if (buttons & 0x1000) {
        result |= 0x10000000;
    }
    return result;
}
