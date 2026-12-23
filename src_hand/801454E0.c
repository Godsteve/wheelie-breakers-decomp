M2C_UNK __BzeroDelayLines(void *);
M2C_UNK __FreeDelayLine(void *);
s32 __InitParams(void *);
s32 OSDisableInterrupts();
M2C_UNK OSRestoreInterrupts(s32);

/* Takes over new settings of the high quality reverb without making new delay buffers; the old sound in them is
 * cleared. Returns 1 on success, 0 when the settings are not possible; then the buffers are freed. */
s32 AXFXReverbHiExpSettingsUpdate(void *reverb) {
    s32 failInterrupts;
    s32 interrupts;

    interrupts = OSDisableInterrupts();
    /* +0x10C are state bits. Bit 0 is set while the reverb cannot be used */
    M2C_FIELD(reverb, s32 *, 0x10C) = (s32) (M2C_FIELD(reverb, s32 *, 0x10C) | 1);
    __BzeroDelayLines(reverb);
    /* failed: free everything */
    if (__InitParams(reverb) == 0) {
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
