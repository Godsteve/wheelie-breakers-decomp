extern u8 _sensorBarPos;

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);

/* Returns the position of the sensor bar from the console settings (1 or 0), read with interrupts off. The start
 * of the library fills this byte from SCGetWpadSensorBarPosition. */
u8 WPADGetSensorBarPosition(void) {
    s32 enabled = OSDisableInterrupts();
    u8 sensitivity = _sensorBarPos;

    OSRestoreInterrupts(enabled);
    return sensitivity;
}
