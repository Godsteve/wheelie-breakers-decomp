/* lib/sdk/rvl_wpad_wpad_3.c  0x80174144-0x80174178. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
u8 WPADGetSensorBarPosition(void);
extern u8 _sensorBarPos;

/* 80174144 size 0x34 guess: returns the byte loaded from SC next to the motor and volume settings */
/* Returns the position of the sensor bar from the console settings (1 or 0), read with interrupts off. The start
 * of the library fills this byte from SCGetWpadSensorBarPosition. */
u8 WPADGetSensorBarPosition(void) {
    s32 enabled = OSDisableInterrupts();
    u8 sensitivity = _sensorBarPos;

    OSRestoreInterrupts(enabled);
    return sensitivity;
}
