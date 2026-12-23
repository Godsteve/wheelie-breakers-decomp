s32 AXFXReverbHiExpInit(void *);
M2C_UNK __FreeDelayLine(void *);
s32 OSDisableInterrupts();
M2C_UNK OSRestoreInterrupts(s32);

/* Sets up the high quality reverb again with new settings: the old delay buffers are freed and new ones are
 * made. Returns 1 on success, 0 when that failed; then the buffers are freed again. */
s32 AXFXReverbHiExpSettings(void *reverb) {
    s32 failInterrupts;
    s32 shutdownInterrupts;
    s32 interrupts;

    interrupts = OSDisableInterrupts();
    /* +0x10C are state bits. Bit 0 is set while the reverb cannot be used */
    M2C_FIELD(reverb, s32 *, 0x10C) = (s32) (M2C_FIELD(reverb, s32 *, 0x10C) | 1);
    shutdownInterrupts = OSDisableInterrupts();
    M2C_FIELD(reverb, s32 *, 0x10C) = (s32) (M2C_FIELD(reverb, s32 *, 0x10C) | 1);
    __FreeDelayLine(reverb);
    OSRestoreInterrupts(shutdownInterrupts);
    /* failed: free everything */
    if (AXFXReverbHiExpInit(reverb) == 0) {
        failInterrupts = OSDisableInterrupts();
        M2C_FIELD(reverb, s32 *, 0x10C) = (s32) (M2C_FIELD(reverb, s32 *, 0x10C) | 1);
        __FreeDelayLine(reverb);
        OSRestoreInterrupts(failInterrupts);
        OSRestoreInterrupts(interrupts);
        return 0;
    }
    /* ready: clear bit 0 and set bit 1, which marks the new settings */
    M2C_FIELD(reverb, s32 *, 0x10C) = (s32) ((M2C_FIELD(reverb, s32 *, 0x10C) | 2) & 0xFFFFFFFE);
    OSRestoreInterrupts(interrupts);
    return 1;
}
