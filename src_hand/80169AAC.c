extern s32 hid_803B1ABC;

/* Makes a new memory area of 0x800 bytes for talking to the firmware, taken from the start of the free IPC
 * memory. Returns 0, or -0x16 when there is not enough memory. */
s32 IPCCltReInit(void) {
    u32 heapEnd;
    s32 result;
    s32 bufferLo;
    s32 heapStart;

    result = 0;
    bufferLo = IPCGetBufferLo();
    heapStart = bufferLo;
    heapEnd = bufferLo + 0x800;
    if (heapEnd > IPCGetBufferHi()) {
        result = -0x16;
    } else {
        hid_803B1ABC = iosCreateHeap(heapStart, 0x800);
        IPCSetBufferLo((s32) heapEnd);
    }
    return result;
}
